#pragma once

#include <cstdint>

// Small and very fast xorshift generator. The simulation draws several random numbers per
// particle per step, so std::uniform_*_distribution would be a noticeable part of the frame.
class Random {
public:
    explicit Random(std::uint32_t seed) : state_(seed != 0 ? seed : 0x9E3779B9u) {}

    std::uint32_t next() {
        std::uint32_t x = state_;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        state_ = x;
        return x;
    }

    bool coin() { return (next() >> 31) != 0; }

    // Uniform float in [0, 1).
    float unit() { return static_cast<float>(next() >> 8) * (1.0f / 16777216.0f); }

    bool chance(float probability) { return unit() < probability; }

    // Uniform int in [low, high].
    int range(int low, int high) {
        return low + static_cast<int>(next() % static_cast<std::uint32_t>(high - low + 1));
    }

private:
    std::uint32_t state_;
};
