#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

// Every particle type in the sandbox. The order must match kMaterials below.
enum class ParticleType : std::uint8_t {
    Empty,
    Sand,
    Stone,
    Wood,
    Water,
    Oil,
    Lava,
    Acid,
    Gas,
    Fire,
    Ember,
    Smoke,
    Steam,
    Count
};

inline constexpr std::size_t kMaterialCount = static_cast<std::size_t>(ParticleType::Count);

// How a particle moves. Movement is written once per state, not once per particle type,
// so a new material usually needs only a new row in kMaterials.
enum class State : std::uint8_t {
    Empty,  // nothing
    Solid,  // never moves (stone, wood)
    Powder, // falls and piles up (sand)
    Liquid, // falls and flows sideways (water, oil, lava, acid)
    Gas     // rises and spreads (gas, fire, smoke, steam)
};

struct Rgb {
    std::uint8_t r;
    std::uint8_t g;
    std::uint8_t b;
};

struct Material {
    const char* name;
    const char* description;
    Rgb color;
    State state;
    // Powders and liquids sink through lighter liquids and gases.
    // Gases rise through heavier gases.
    std::uint8_t density;
    // How many cells per step a liquid or gas may flow sideways.
    std::uint8_t dispersion;
    // Chance to move in a step. Below 1 makes the particle lazy: viscous lava, flickering fire.
    float moveChance;
    // Random per-particle brightness variation (+/-), purely visual.
    std::uint8_t shadeVariation;
    // Lifetime in steps; 0 means the particle lives forever.
    std::uint16_t lifeMin;
    std::uint16_t lifeMax;
    // What the particle turns into when its life ends (with decayChance, otherwise it vanishes).
    ParticleType decaysInto;
    float decayChance;
};

// clang-format off
inline constexpr std::array<Material, kMaterialCount> kMaterials{{
    // name      description                                   color            state          dens disp  move  shade life       decays into          chance
    {"Puste",  "",                                             {0, 0, 0},       State::Empty,    0,  0, 1.00f,  0,    0,   0, ParticleType::Empty, 0.00f},
    {"Piasek", "Sypie się i tonie w cieczach.",                {222, 190, 128}, State::Powder,  90,  0, 1.00f, 18,    0,   0, ParticleType::Empty, 0.00f},
    {"Kamień", "Nieruchomy. Rozpuszcza go tylko kwas.",        {118, 118, 128}, State::Solid,  255,  0, 1.00f, 14,    0,   0, ParticleType::Empty, 0.00f},
    {"Drewno", "Nieruchome i palne.",                          {124, 78, 40},   State::Solid,  255,  0, 1.00f, 12,    0,   0, ParticleType::Empty, 0.00f},
    {"Woda",   "Płynie i gasi ogień.",                         {48, 118, 220},  State::Liquid,  30,  6, 1.00f,  6,    0,   0, ParticleType::Empty, 0.00f},
    {"Olej",   "Lżejszy od wody i bardzo łatwo się pali.",     {104, 76, 36},   State::Liquid,  20,  3, 1.00f,  6,    0,   0, ParticleType::Empty, 0.00f},
    {"Lawa",   "Gęsta i gorąca. Z wodą zastyga w kamień.",     {240, 90, 20},   State::Liquid,  60,  2, 0.30f, 25,    0,   0, ParticleType::Empty, 0.00f},
    {"Kwas",   "Rozpuszcza piasek, kamień i drewno.",          {110, 230, 60},  State::Liquid,  35,  4, 1.00f, 10,    0,   0, ParticleType::Empty, 0.00f},
    {"Gaz",    "Unosi się. Wybucha w kontakcie z ogniem.",     {120, 150, 100}, State::Gas,      8,  3, 0.80f, 12,    0,   0, ParticleType::Empty, 0.00f},
    {"Ogień",  "Unosi się, podpala i gaśnie w dym.",           {255, 140, 30},  State::Gas,      2,  1, 0.60f, 40,   20,  60, ParticleType::Smoke, 0.25f},
    {"Żar",    "Tlące się drewno. Długo sieje ogień.",          {200, 60, 20},   State::Solid,   255,  0, 1.00f, 20,  120, 260, ParticleType::Smoke, 0.40f},
    {"Dym",    "Unosi się i powoli znika.",                    {72, 72, 78},    State::Gas,      6,  2, 0.50f, 10,   80, 220, ParticleType::Empty, 0.00f},
    {"Para",   "Unosi się i skrapla w krople wody.",           {200, 210, 225}, State::Gas,      4,  3, 0.70f, 10,  200, 400, ParticleType::Water, 0.30f},
}};
// clang-format on

static_assert(kMaterials.back().name != nullptr, "kMaterials must have one row per ParticleType");

constexpr std::size_t toIndex(ParticleType type) {
    return static_cast<std::size_t>(type);
}

constexpr const Material& material(ParticleType type) {
    return kMaterials[toIndex(type)];
}
