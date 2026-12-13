#pragma once

#include <cstdint>
#include <vector>

#include "../simulation/Simulation.h"

// Turning the simulation into colours. It has no SFML dependency, so it can be tested on its own.

Rgb backgroundColor(int y, int height);

// Colour of a single particle. `index` and `step` drive the animated effects (fire flicker, lava glow).
Rgb particleColor(const Cell& cell, std::uint32_t index, std::uint32_t step, Rgb background);

// Writes one RGBA pixel per cell into `rgba` (resized as needed).
void paintPixels(const Simulation& simulation, std::vector<std::uint8_t>& rgba);
