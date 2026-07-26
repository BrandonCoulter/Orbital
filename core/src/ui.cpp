#include "ui.hpp"
#include <algorithm>
#include "camera.hpp"
#include "celestial_body.hpp"

UI::UI() : context(nullptr), initialized(false) {}

UI::~UI() {
    if (initialized) {
        ImGui_ImplOpenGL2_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }
}

void UI::init(GLFWwindow* window) {
    if (initialized) return;

    context = ImGui::CreateContext();
    ImGui::SetCurrentContext(context);
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL2_Init();
    ImGui::StyleColorsDark();
    initialized = true;
}

void UI::beginFrame() {
    if (!initialized) return;
    ImGui_ImplOpenGL2_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void UI::endFrame() {
    if (!initialized) return;
    ImGui::Render();
    ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
}

void UI::render(
        Camera& camera,
        float& zoom,
        float& moveStep,
        std::vector<CelestialBody>& celestialBodies,
        int& selectedBodyIndex)
    {
    ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(400, 760), ImGuiCond_FirstUseEver);
    ImGui::Begin("Orbital Simulator", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize);

    if (ImGui::CollapsingHeader("Controls", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Text("Arrow keys: pan the orbital plane");
        ImGui::Text("Mouse wheel: zoom in/out");
        if (camera.isPerspective()) {
            ImGui::Text("Right-drag: orbit the 3D camera");
            ImGui::Text("W/S: move target along Z");
        }
        ImGui::Text("Left-click scene: add body at z = 0");
        ImGui::Text("R: reset camera   Escape: close");
    }

    ImGui::Spacing();
    if (ImGui::CollapsingHeader("View Mode", ImGuiTreeNodeFlags_DefaultOpen)) {
        int selectedMode = camera.isPerspective() ? 1 : 0;
        if (ImGui::RadioButton("2D Orthographic", selectedMode == 0)) {
            camera.setProjectionMode(Camera::ProjectionMode::Orthographic);
        }
        ImGui::SameLine();
        if (ImGui::RadioButton("3D Perspective", selectedMode == 1)) {
            camera.setProjectionMode(Camera::ProjectionMode::Perspective);
        }
        ImGui::Text("Press P to switch modes");
        ImGui::Checkbox("Show Grid", &showGrid);
        ImGui::Checkbox("Show Body Labels", &showBodyLabels);
    }

    ImGui::Spacing();
    if (ImGui::CollapsingHeader("Camera Info", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Text("Mode: %s", camera.isPerspective() ? "3D Perspective" : "2D Orthographic");
        ImGui::Text("Target: (%.2f, %.2f, %.2f)", camera.getX(), camera.getY(), camera.getZ());
        if (camera.isPerspective()) {
            ImGui::Text("Yaw: %.1f  Pitch: %.1f", camera.getYaw(), camera.getPitch());
        }
        ImGui::SliderFloat("Zoom##slider", &zoom, 0.1f, 10.0f, "%.2f");
        ImGui::SliderFloat("Move Step##slider", &moveStep, 1.0f, 1000.0f, "%.1f");
        camera.setZoom(zoom);
    }

    ImGui::Spacing();
    if (ImGui::CollapsingHeader("Add Celestial Body", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::InputText("Name", newBodyName, IM_COUNTOF(newBodyName));
        ImGui::SliderFloat("Radius##newBody", &newBodyRadius, 1.0f, 10000.0f, "%.1f");
        ImGui::SliderFloat("Mass##newBody", &newBodyMass, 0.0f, 1.0e37f, "%.2e");
        if (ImGui::Button("Add Body At View Center")) {
            CelestialBody newBody(
                newBodyName,
                newBodyMass,
                newBodyRadius,
                camera.getX(),
                camera.getY(),
                0.0f);
            newBody.setColor(0.5f, 0.5f, 0.5f);
            celestialBodies.push_back(newBody);
        }
    }

    ImGui::Spacing();
    if (ImGui::CollapsingHeader(
            "Selected Body",
            ImGuiTreeNodeFlags_DefaultOpen))
    {
        if (selectedBodyIndex >= 0 &&
            selectedBodyIndex <
                static_cast<int>(celestialBodies.size()))
        {
            const CelestialBody& selectedBody =
                celestialBodies[
                    static_cast<std::size_t>(
                        selectedBodyIndex)];

            ImGui::Text(
                "Name: %s",
                selectedBody.getName().c_str());

            ImGui::Separator();

            ImGui::Text(
                "Mass: %.6e",
                selectedBody.getMass());

            ImGui::Text(
                "Radius: %.3f",
                selectedBody.getRadius());

            ImGui::Text(
                "Position X: %.3f",
                selectedBody.getX());

            ImGui::Text(
                "Position Y: %.3f",
                selectedBody.getY());

            ImGui::Text(
                "Position Z: %.3f",
                selectedBody.getZ());

            ImGui::Spacing();

            if (ImGui::Button("Clear Selection")) {
                selectedBodyIndex = -1;
            }
            ImGui::SameLine();
            if (ImGui::Button("Remove Body")) {
                celestialBodies.erase(celestialBodies.begin() + static_cast<std::size_t>(selectedBodyIndex));
                selectedBodyIndex = -1;
            }
        }
        else {
            ImGui::TextDisabled(
                "Click a celestial body to inspect it.");
        }
    }

    ImGui::Spacing();
    if (ImGui::CollapsingHeader("Celestial Bodies", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Text("Count: %d", static_cast<int>(celestialBodies.size()));
        ImGui::Separator();
        const float childHeight = std::max(150.0f,
            static_cast<float>(celestialBodies.size()) * 20.0f + 10.0f);
        ImGui::BeginChild("Bodies List", ImVec2(350, childHeight), true);
        for (const auto& body : celestialBodies) {
            ImGui::Text("%s: (%.1f, %.1f, %.1f) R=%.1f",
                        body.getName().c_str(), body.getX(), body.getY(), body.getZ(),
                        body.getRadius());
        }
        ImGui::EndChild();
    }

    ImGui::End();
}
