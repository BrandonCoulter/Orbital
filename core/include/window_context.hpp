#pragma once

#include <vector>

#include "camera.hpp"
#include "celestial_body.hpp"
#include "ui.hpp"

struct WindowContext {
    Camera* camera = nullptr;
    std::vector<CelestialBody>* celestialBodies = nullptr;
    UI* ui = nullptr;

    int selectedBodyIndex = -1;
};