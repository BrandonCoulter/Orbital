#pragma once

#include <string>
#include <vector>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl2.h>

#include <GLFW/glfw3.h>

class Camera;
class CelestialBody;

class UI {
    public:
        UI();
        ~UI();
        
        void init(GLFWwindow* window);
        void beginFrame();
        void endFrame();
        
        void render(
            Camera& camera,
            float& zoom,
            float& moveStep,
            std::vector<CelestialBody>& celestialBodies,
            int& selectedBodyIndex);
        
        inline static float newBodyRadius = 1.0f; // Default radius for new celestial bodies
        inline static float newBodyMass = 0.0f; // Default mass for new celestial bodies
        inline static char newBodyName[64] = "New Body";
        inline static bool showGrid = true;
        inline static bool showBodyLabels = true;
    private:
        ImGuiContext* context;
        bool initialized;

};