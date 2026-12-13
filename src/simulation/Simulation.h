#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "Material.h"
#include "Random.h"

struct Cell {
    ParticleType type = ParticleType::Empty;
    // Step in which the cell was last updated. A particle that moved into a cell the loop has not
    // reached yet carries the current clock, so it is not updated twice in one step.
    std::uint8_t clock = 0;
    // Random per-particle value, used for colour variation.
    std::uint8_t shade = 0;
    // Falling speed in cells per step; grows while the particle falls freely.
    std::uint8_t velocity = 0;
    // Last sideways flow direction of liquids and gases (-1 or +1); keeps the flow smooth.
    std::int8_t direction = 1;
    // Remaining lifetime of short-lived particles (fire, smoke, steam).
    std::uint16_t life = 0;
};

// Falling-sand simulation on a single grid, updated in place.
//
// Rows are processed bottom-up and the column order alternates, so there is no side bias.
// Every move is a swap of two cells, so particles are never duplicated or lost.
// Movement depends only on the material's State and density (see Material.h), and every
// interaction between two types comes from the table in Reactions.h.
class Simulation {
public:
    Simulation(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }
    std::uint32_t stepCount() const { return stepCount_; }

    bool inside(int x, int y) const { return x >= 0 && x < width_ && y >= 0 && y < height_; }
    const Cell& at(int x, int y) const { return cells_[index(x, y)]; }
    const std::vector<Cell>& cells() const { return cells_; }

    // Puts a particle into an empty cell; occupied cells are left alone.
    void spawn(int x, int y, ParticleType type);
    // Puts a particle into a cell, replacing whatever was there.
    void place(int x, int y, ParticleType type);
    void erase(int x, int y);
    void clear();

    std::size_t countParticles() const;

    void step();

private:
    std::size_t index(int x, int y) const { return static_cast<std::size_t>(y) * width_ + x; }
    Cell& cellAt(int x, int y) { return cells_[index(x, y)]; }

    Cell makeCell(ParticleType type);
    void transform(Cell& cell, ParticleType type);

    void updateCell(int x, int y);
    void decay(Cell& cell);
    bool react(int x, int y);

    void movePowder(int x, int y);
    void moveLiquid(int x, int y, const Material& mat, bool lazy);
    void moveGas(int x, int y, const Material& mat);

    bool canDisplace(const Cell& mover, const Cell& target) const;
    bool tryMove(int& x, int& y, int dx, int dy);
    bool fall(int& x, int& y);
    void spread(int x, int y, int distance, int verticalDir);
    bool flow(int& x, int& y, int dir, int distance, int verticalDir);

    int width_;
    int height_;
    std::vector<Cell> cells_;
    Random rng_;
    std::uint8_t clock_ = 0;
    std::uint32_t stepCount_ = 0;
};
