#include "ParticleColors.h"

#include <algorithm>

namespace {

std::uint8_t clamp8(int value) {
    return static_cast<std::uint8_t>(std::clamp(value, 0, 255));
}

Rgb shift(Rgb color, int amount) {
    return {clamp8(color.r + amount), clamp8(color.g + amount), clamp8(color.b + amount)};
}

Rgb mix(Rgb from, Rgb to, float t) {
    const auto lerp = [t](std::uint8_t a, std::uint8_t b) {
        return clamp8(static_cast<int>(a + (b - a) * t + 0.5f));
    };
    return {lerp(from.r, to.r), lerp(from.g, to.g), lerp(from.b, to.b)};
}

std::uint32_t hash(std::uint32_t a, std::uint32_t b) {
    std::uint32_t h = a * 0x9E3779B1u ^ (b + 0x7F4A7C15u) * 0x85EBCA77u;
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    return h;
}

// Triangle wave in [-amplitude, amplitude] with the given period.
int wave(std::uint32_t t, int period, int amplitude) {
    const int phase = static_cast<int>(t % static_cast<std::uint32_t>(period));
    const int half = period / 2;
    const int up = phase < half ? phase : period - phase; // 0..half
    return (up * 2 * amplitude) / half - amplitude;
}

} // namespace

Rgb backgroundColor(int y, int height) {
    const float t = height > 1 ? static_cast<float>(y) / static_cast<float>(height - 1) : 0.0f;
    return mix({24, 24, 36}, {10, 10, 15}, t);
}

Rgb particleColor(const Cell& cell, std::uint32_t index, std::uint32_t step, Rgb background) {
    const Material& mat = material(cell.type);
    const int variation = mat.shadeVariation;
    const int shade = variation > 0 ? (cell.shade * (2 * variation + 1)) / 256 - variation : 0;

    switch (cell.type) {
        case ParticleType::Fire: {
            // young fire is bright yellow, it turns orange and then dark red as it burns out
            const float t = mat.lifeMax > 0 ? static_cast<float>(cell.life) / mat.lifeMax : 0.0f;
            const Rgb hot{255, 236, 140};
            const Rgb warm{255, 130, 20};
            const Rgb cold{170, 30, 10};
            const Rgb color = t > 0.5f ? mix(warm, hot, (t - 0.5f) * 2.0f) : mix(cold, warm, t * 2.0f);
            const int flicker = static_cast<int>(hash(index, step) & 63u) - 32;
            return shift(color, flicker);
        }
        case ParticleType::Ember: {
            // dark red, glowing up now and then
            const int glow = static_cast<int>(hash(index, step / 4) & 63u);
            return shift(mix({110, 25, 10}, {255, 120, 30}, glow / 63.0f), shade);
        }
        case ParticleType::Lava: {
            // slow glow, every particle with its own phase
            const int glow = wave(cell.shade + step / 2, 80, 22);
            const Rgb color = mix(mat.color, {255, 200, 60}, (glow + 22) / 110.0f);
            return shift(color, shade / 2);
        }
        case ParticleType::Water:
        case ParticleType::Acid:
            return shift(mat.color, shade + wave(cell.shade * 3u + step, 48, 5));
        case ParticleType::Gas:
            return mix(background, shift(mat.color, shade), 0.75f);
        case ParticleType::Smoke:
        case ParticleType::Steam: {
            // fade into the background during the last 60 steps of life
            const float t = std::min(1.0f, cell.life / 60.0f);
            return mix(background, shift(mat.color, shade), 0.85f * t);
        }
        default:
            return shift(mat.color, shade);
    }
}

void paintPixels(const Simulation& simulation, std::vector<std::uint8_t>& rgba) {
    const int width = simulation.width();
    const int height = simulation.height();
    const std::vector<Cell>& cells = simulation.cells();
    const std::uint32_t step = simulation.stepCount();

    rgba.resize(cells.size() * 4);

    std::uint8_t* out = rgba.data();
    for (int y = 0; y < height; ++y) {
        const Rgb background = backgroundColor(y, height);
        for (int x = 0; x < width; ++x) {
            const std::uint32_t index = static_cast<std::uint32_t>(y * width + x);
            const Cell& cell = cells[index];
            const Rgb color =
                cell.type == ParticleType::Empty ? background : particleColor(cell, index, step, background);
            out[0] = color.r;
            out[1] = color.g;
            out[2] = color.b;
            out[3] = 255;
            out += 4;
        }
    }
}
