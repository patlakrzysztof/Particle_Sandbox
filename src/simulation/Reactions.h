#pragma once

#include "Material.h"

// Every interaction between two particle types lives in this one table.
//
// `a` is the active particle: every step it looks at its 4 neighbours. When one of them is `b`,
// then with probability `chance` per step `a` turns into `aBecomes` and `b` into `bBecomes`.
// Adding a new interaction is one new row here; no other code needs to change.
struct Reaction {
    ParticleType a;
    ParticleType b;
    ParticleType aBecomes;
    ParticleType bBecomes;
    float chance;
};

// clang-format off
inline constexpr Reaction kReactions[] = {
    // fire sets wood smouldering and is put out by water
    {ParticleType::Fire,  ParticleType::Wood,  ParticleType::Fire,  ParticleType::Ember, 0.05f},
    {ParticleType::Fire,  ParticleType::Oil,   ParticleType::Fire,  ParticleType::Fire,  0.30f},
    {ParticleType::Fire,  ParticleType::Gas,   ParticleType::Fire,  ParticleType::Fire,  0.90f},
    {ParticleType::Fire,  ParticleType::Water, ParticleType::Steam, ParticleType::Water, 0.80f},

    // embers creep through wood, throw flames into the air and go out in water
    {ParticleType::Ember, ParticleType::Wood,  ParticleType::Ember, ParticleType::Ember, 0.02f},
    {ParticleType::Ember, ParticleType::Empty, ParticleType::Ember, ParticleType::Fire,  0.10f},
    {ParticleType::Ember, ParticleType::Oil,   ParticleType::Ember, ParticleType::Fire,  0.30f},
    {ParticleType::Ember, ParticleType::Gas,   ParticleType::Ember, ParticleType::Fire,  0.90f},
    {ParticleType::Ember, ParticleType::Water, ParticleType::Wood,  ParticleType::Steam, 0.50f},

    // lava cools down in water and ignites everything flammable
    {ParticleType::Lava,  ParticleType::Water, ParticleType::Stone, ParticleType::Steam, 0.50f},
    {ParticleType::Lava,  ParticleType::Wood,  ParticleType::Lava,  ParticleType::Ember, 0.05f},
    {ParticleType::Lava,  ParticleType::Oil,   ParticleType::Lava,  ParticleType::Fire,  0.30f},
    {ParticleType::Lava,  ParticleType::Gas,   ParticleType::Lava,  ParticleType::Fire,  0.90f},

    // acid dissolves solids (and is used up doing it), leaving fumes behind
    {ParticleType::Acid,  ParticleType::Sand,  ParticleType::Empty, ParticleType::Smoke, 0.05f},
    {ParticleType::Acid,  ParticleType::Stone, ParticleType::Empty, ParticleType::Smoke, 0.015f},
    {ParticleType::Acid,  ParticleType::Wood,  ParticleType::Empty, ParticleType::Smoke, 0.04f},
};
// clang-format on
