#include "Simulation.h"

#include <algorithm>
#include <array>
#include <random>
#include <utility>

#include "Reactions.h"

namespace {

constexpr std::uint8_t kMaxVelocity = 8;

// kReactions turned into a lookup table: table.entries[a][b] answers "what happens when a touches b"
// in O(1), and table.active[a] lets particles without any reaction skip the neighbour check.
struct ReactionTable {
    struct Entry {
        ParticleType aBecomes = ParticleType::Empty;
        ParticleType bBecomes = ParticleType::Empty;
        float chance = 0.0f;
    };

    std::array<std::array<Entry, kMaterialCount>, kMaterialCount> entries{};
    std::array<bool, kMaterialCount> active{};
};

ReactionTable buildReactionTable() {
    ReactionTable table;
    for (const Reaction& reaction : kReactions) {
        table.entries[toIndex(reaction.a)][toIndex(reaction.b)] = {reaction.aBecomes, reaction.bBecomes,
                                                                   reaction.chance};
        table.active[toIndex(reaction.a)] = true;
    }
    return table;
}

const ReactionTable& reactionTable() {
    static const ReactionTable table = buildReactionTable();
    return table;
}

} // namespace

Simulation::Simulation(int width, int height)
    : width_(width),
      height_(height),
      cells_(static_cast<std::size_t>(width) * height),
      rng_(std::random_device{}()) {}

// ---------------------------------------------------------------------------------------------
// Editing
// ---------------------------------------------------------------------------------------------

void Simulation::spawn(int x, int y, ParticleType type) {
    if (!inside(x, y)) return;
    Cell& cell = cellAt(x, y);
    if (cell.type == ParticleType::Empty) cell = makeCell(type);
}

void Simulation::place(int x, int y, ParticleType type) {
    if (inside(x, y)) cellAt(x, y) = makeCell(type);
}

void Simulation::erase(int x, int y) {
    if (inside(x, y)) cellAt(x, y) = Cell{};
}

void Simulation::clear() {
    std::fill(cells_.begin(), cells_.end(), Cell{});
}

std::size_t Simulation::countParticles() const {
    return static_cast<std::size_t>(std::count_if(cells_.begin(), cells_.end(), [](const Cell& cell) {
        return cell.type != ParticleType::Empty;
    }));
}

// A new cell is stamped with the current clock: created during a step it waits for the next one,
// created between steps (by the brush) it is updated in the next step as usual.
Cell Simulation::makeCell(ParticleType type) {
    Cell cell;
    cell.type = type;
    cell.clock = clock_;
    if (type == ParticleType::Empty) return cell;

    const std::uint32_t random = rng_.next();
    cell.shade = static_cast<std::uint8_t>(random & 0xFFu);
    cell.direction = (random & 0x100u) != 0 ? 1 : -1;

    const Material& mat = material(type);
    if (mat.lifeMax > 0) {
        const std::uint32_t span = static_cast<std::uint32_t>(mat.lifeMax - mat.lifeMin) + 1;
        cell.life = static_cast<std::uint16_t>(mat.lifeMin + (random >> 16) % span);
    }
    return cell;
}

// Changes a cell's type. A cell that keeps its type keeps its state too (a burning fire keeps
// its remaining life).
void Simulation::transform(Cell& cell, ParticleType type) {
    if (cell.type != type)
        cell = makeCell(type);
    else
        cell.clock = clock_;
}

// ---------------------------------------------------------------------------------------------
// Step
// ---------------------------------------------------------------------------------------------

void Simulation::step() {
    ++clock_;
    ++stepCount_;

    for (int y = height_ - 1; y >= 0; --y) {
        // Alternate the column direction every row and every step: no side is preferred.
        if (((static_cast<std::uint32_t>(y) + stepCount_) & 1u) != 0) {
            for (int x = 0; x < width_; ++x) updateCell(x, y);
        } else {
            for (int x = width_ - 1; x >= 0; --x) updateCell(x, y);
        }
    }
}

void Simulation::updateCell(int x, int y) {
    Cell& cell = cellAt(x, y);
    if (cell.type == ParticleType::Empty || cell.clock == clock_) return;
    cell.clock = clock_;

    const Material& mat = material(cell.type);

    if (mat.lifeMax > 0) {
        if (cell.life == 0) {
            decay(cell);
            return;
        }
        --cell.life;
    }

    if (react(x, y)) return;

    const bool lazy = mat.moveChance < 1.0f && !rng_.chance(mat.moveChance);

    switch (mat.state) {
        case State::Powder:
            movePowder(x, y);
            break;
        case State::Liquid:
            moveLiquid(x, y, mat, lazy);
            break;
        case State::Gas:
            if (!lazy) moveGas(x, y, mat);
            break;
        default:
            break;
    }
}

void Simulation::decay(Cell& cell) {
    const Material& mat = material(cell.type);
    if (mat.decayChance > 0.0f && rng_.chance(mat.decayChance))
        cell = makeCell(mat.decaysInto);
    else
        cell = makeCell(ParticleType::Empty);
}

bool Simulation::react(int x, int y) {
    const ReactionTable& table = reactionTable();
    Cell& self = cellAt(x, y);
    const std::size_t a = toIndex(self.type);
    if (!table.active[a]) return false;

    static constexpr int kDirections[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    const std::uint32_t start = rng_.next() & 3u;

    for (std::uint32_t k = 0; k < 4; ++k) {
        const int* d = kDirections[(start + k) & 3u];
        const int nx = x + d[0];
        const int ny = y + d[1];
        if (!inside(nx, ny)) continue;

        Cell& other = cellAt(nx, ny);
        const ReactionTable::Entry& entry = table.entries[a][toIndex(other.type)];
        if (entry.chance <= 0.0f || !rng_.chance(entry.chance)) continue;

        transform(self, entry.aBecomes);
        transform(other, entry.bBecomes);
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------------------------
// Movement
// ---------------------------------------------------------------------------------------------

void Simulation::movePowder(int x, int y) {
    if (fall(x, y)) return;
    const int dir = rng_.coin() ? 1 : -1;
    if (tryMove(x, y, dir, 1)) return;
    tryMove(x, y, -dir, 1);
}

void Simulation::moveLiquid(int x, int y, const Material& mat, bool lazy) {
    if (fall(x, y)) return;
    if (lazy) return; // viscous liquids still fall, but flow sideways only now and then
    const int dir = rng_.coin() ? 1 : -1;
    if (tryMove(x, y, dir, 1) || tryMove(x, y, -dir, 1)) return;
    spread(x, y, mat.dispersion, 1);
}

void Simulation::moveGas(int x, int y, const Material& mat) {
    const int wobble = rng_.range(-1, 1); // gases rise in a slightly random direction
    if (tryMove(x, y, wobble, -1)) return;
    if (wobble != 0 && tryMove(x, y, 0, -1)) return;
    spread(x, y, mat.dispersion, -1);
}

// The single rule that decides who may push whom.
bool Simulation::canDisplace(const Cell& mover, const Cell& target) const {
    const Material& a = material(mover.type);
    const Material& b = material(target.type);

    switch (b.state) {
        case State::Empty:
            return true;
        case State::Liquid:
        case State::Gas:
            break;
        default:
            return false; // solids and powders are never pushed aside
    }

    if (a.state == State::Gas) return b.state == State::Gas && a.density < b.density;
    return a.density > b.density; // powders and liquids sink into lighter liquids and gases
}

// Moves the particle at (x, y) by (dx, dy) if allowed, by swapping it with the target cell.
// On success x and y point to the particle's new position.
bool Simulation::tryMove(int& x, int& y, int dx, int dy) {
    const int nx = x + dx;
    const int ny = y + dy;
    if (!inside(nx, ny)) return false;

    Cell& from = cellAt(x, y);
    Cell& to = cellAt(nx, ny);
    if (!canDisplace(from, to)) return false;

    std::swap(from, to);
    from.clock = clock_; // the displaced particle has had its turn too
    x = nx;
    y = ny;
    return true;
}

// Falls straight down. Free fall accelerates; sinking through a liquid is slow.
bool Simulation::fall(int& x, int& y) {
    const std::uint8_t velocity = cellAt(x, y).velocity;
    const int steps = 1 + velocity / 2;
    int moved = 0;
    bool throughMedium = false;

    while (moved < steps && inside(x, y + 1)) {
        throughMedium = cellAt(x, y + 1).type != ParticleType::Empty;
        if (!tryMove(x, y, 0, 1)) break;
        ++moved;
        if (throughMedium) break;
    }

    Cell& cell = cellAt(x, y);
    if (moved == 0) {
        cell.velocity = 0;
        return false;
    }
    if (throughMedium || moved < steps)
        cell.velocity = 0;
    else
        cell.velocity = static_cast<std::uint8_t>(std::min<int>(velocity + 1, kMaxVelocity));
    return true;
}

// Flows sideways, keeping the previous direction while it can: smoother than picking a random
// side every step, which makes liquid surfaces jitter.
void Simulation::spread(int x, int y, int distance, int verticalDir) {
    if (distance <= 0) return;
    int dir = cellAt(x, y).direction;
    if (flow(x, y, dir, distance, verticalDir)) return;

    dir = -dir;
    flow(x, y, dir, distance, verticalDir);
    cellAt(x, y).direction = static_cast<std::int8_t>(dir);
}

bool Simulation::flow(int& x, int& y, int dir, int distance, int verticalDir) {
    int moved = 0;
    while (moved < distance && tryMove(x, y, dir, 0)) {
        ++moved;
        // Stop as soon as there is room to fall (or rise); the next step takes care of it.
        const int vy = y + verticalDir;
        if (inside(x, vy) && canDisplace(cellAt(x, y), cellAt(x, vy))) break;
    }
    return moved > 0;
}
