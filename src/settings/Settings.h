#pragma once

// World settings. Changing them means rebuilding the world, so the UI edits a copy and applies it
// with a button. Everything that can change while the simulation runs lives in App.
struct Settings {
    int worldWidth = 960;  // simulation area in pixels
    int worldHeight = 720;
    int particleSize = 3;  // pixels per particle

    int gridWidth() const { return worldWidth / particleSize; }
    int gridHeight() const { return worldHeight / particleSize; }

    bool operator==(const Settings&) const = default;
};
