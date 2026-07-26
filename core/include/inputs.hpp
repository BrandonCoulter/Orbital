#pragma once

#include <algorithm>
#include <iostream>
#include <imgui.h>
#include <limits>
#include <GLFW/glfw3.h>

#include "body_labels.hpp"
#include "camera.hpp"
#include "celestial_body.hpp"
#include "ui.hpp"
#include "window_context.hpp"

inline float gZoom = 0.1f;
inline float moveStep = 10.0f;

inline void scrollCallback(GLFWwindow* window, double, double yoffset)
{
    auto* context = static_cast<WindowContext*>(glfwGetWindowUserPointer(window));
    if (!context || !context->camera) {
        return;
    }
    if (ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureMouse) {
        return;
    }

    gZoom = std::clamp(gZoom + static_cast<float>(yoffset) * 0.1f, 0.1f, 10.0f);
    context->camera->setZoom(gZoom);
}

inline void mouse_button_callback(
    GLFWwindow* window,
    int button,
    int action,
    int)
{
    if (button != GLFW_MOUSE_BUTTON_LEFT ||
        action != GLFW_PRESS)
    {
        return;
    }

    if (ImGui::GetCurrentContext() &&
        ImGui::GetIO().WantCaptureMouse)
    {
        return;
    }

    auto* context =
        static_cast<WindowContext*>(
            glfwGetWindowUserPointer(window));

    if (!context ||
        !context->camera ||
        !context->ui ||
        !context->celestialBodies)
    {
        return;
    }

    double cursorX = 0.0;
    double cursorY = 0.0;

    glfwGetCursorPos(
        window,
        &cursorX,
        &cursorY);

    int windowWidth = 0;
    int windowHeight = 0;
    int framebufferWidth = 0;
    int framebufferHeight = 0;

    glfwGetWindowSize(
        window,
        &windowWidth,
        &windowHeight);

    glfwGetFramebufferSize(
        window,
        &framebufferWidth,
        &framebufferHeight);

    if (windowWidth <= 0 ||
        windowHeight <= 0 ||
        framebufferWidth <= 0 ||
        framebufferHeight <= 0)
    {
        return;
    }

    /*
     * First check whether the cursor overlaps a visible body.
     *
     * ImGui and glfwGetCursorPos() both use logical window
     * coordinates, so no framebuffer conversion is needed here.
     */
    int clickedBodyIndex = -1;
    float closestDepth = std::numeric_limits<float>::max();

    for (std::size_t index = 0;
         index < context->celestialBodies->size();
         ++index)
    {
        const CelestialBody& body =
            (*context->celestialBodies)[index];

        float bodyScreenX = 0.0f;
        float bodyScreenY = 0.0f;
        float bodyRadiusPixels = 0.0f;
        float bodyDepth = 0.0f;

        if (!getBodyScreenBounds(
                body,
                windowWidth,
                windowHeight,
                framebufferWidth,
                framebufferHeight,
                bodyScreenX,
                bodyScreenY,
                bodyRadiusPixels,
                bodyDepth))
        {
            continue;
        }

        const float differenceX =
            static_cast<float>(cursorX) - bodyScreenX;

        const float differenceY =
            static_cast<float>(cursorY) - bodyScreenY;

        const float distanceSquared =
            differenceX * differenceX +
            differenceY * differenceY;

        const float clickableRadius =
            std::max(bodyRadiusPixels, 10.0f);

        if (distanceSquared <=
                clickableRadius * clickableRadius &&
            bodyDepth < closestDepth)
        {
            clickedBodyIndex =
                static_cast<int>(index);

            closestDepth = bodyDepth;
        }
    }

    /*
     * A body was clicked. Select it and do not create
     * a new planet.
     */
    if (clickedBodyIndex >= 0) {
        context->selectedBodyIndex = clickedBodyIndex;
        return;
    }

    /*
     * No body was clicked. Clear the current selection
     * and use the existing click-to-place behavior.
     */
    context->selectedBodyIndex = -1;

    const float framebufferX =
        static_cast<float>(cursorX) *
        framebufferWidth /
        windowWidth;

    const float framebufferY =
        framebufferHeight -
        static_cast<float>(cursorY) *
        framebufferHeight /
        windowHeight;

    float worldX = 0.0f;
    float worldY = 0.0f;
    float worldZ = 0.0f;

    if (!context->camera->screenToOrbitalPlane(
            framebufferX,
            framebufferY,
            framebufferWidth,
            framebufferHeight,
            worldX,
            worldY,
            worldZ))
    {
        return;
    }

    CelestialBody body(
        UI::newBodyName,
        UI::newBodyMass,
        UI::newBodyRadius,
        worldX,
        worldY,
        worldZ);

    body.setColor(1.0f, 1.0f, 1.0f);

    context->celestialBodies->push_back(body);
}

inline void processInput(GLFWwindow* window, Camera& camera)
{
    const bool keyboardCaptured = ImGui::GetCurrentContext() &&
        (ImGui::GetIO().WantCaptureKeyboard || ImGui::GetIO().WantTextInput);

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
    if (keyboardCaptured) {
        return;
    }

    static bool pWasPressed = false;
    const bool pIsPressed = glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS;
    if (pIsPressed && !pWasPressed) {
        camera.toggleProjectionMode();
    }
    pWasPressed = pIsPressed;

    static bool gWasPressed = false;
    const bool gIsPressed = glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS;
    if (gIsPressed && !gWasPressed) {
        UI::showGrid = !UI::showGrid;
    }
    gWasPressed = gIsPressed;

    static bool lWasPressed = false;
    const bool lIsPressed = glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS;
    if (lIsPressed && !lWasPressed) {
        UI::showBodyLabels = !UI::showBodyLabels;
    }
    lWasPressed = lIsPressed;

    static bool rWasPressed = false;
    const bool rIsPressed = glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS;
    if (rIsPressed && !rWasPressed) {
        camera.reset();
        gZoom = camera.getZoom();
        moveStep = 10.0f;
    }
    rWasPressed = rIsPressed;

    if (glfwGetKey(window, GLFW_KEY_EQUAL) == GLFW_PRESS) {
        moveStep = std::min(1000.0f, moveStep + 1.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_MINUS) == GLFW_PRESS) {
        moveStep = std::max(1.0f, moveStep - 1.0f);
    }

    auto* context =static_cast<WindowContext*>(glfwGetWindowUserPointer(window));

    if (!context ||
        !context->camera ||
        !context->ui ||
        !context->celestialBodies)
    {
        return;
    }
    
    if (context->selectedBodyIndex >= 0) {
        if (glfwGetKey(window, GLFW_KEY_DELETE) == GLFW_PRESS || (glfwGetKey(window, GLFW_KEY_BACKSPACE) == GLFW_PRESS)) {
            context->celestialBodies->erase(context->celestialBodies->begin() + static_cast<std::size_t>(context->selectedBodyIndex));
            context->selectedBodyIndex = -1;
        }
    }
}

inline void processTranslate(GLFWwindow* window, Camera& camera)
{
    if (ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureKeyboard) {
        return;
    }
    
    
    // If the camera is perspective, movement is in 3D space, Left/Right controls X, Shift/Space controls Y, Up/Down controls Z.

    if (camera.isPerspective()) {
        // Move up (along Y axis) when Space is pressed, down when Left Shift or Right Shift is pressed
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) camera.move(0.0f, 0.0f, -moveStep);
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) camera.move(0.0f, 0.0f, moveStep);
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) camera.move(0.0f, moveStep, 0.0f);
        if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS || (glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS)) {
            camera.move(0.0f, -moveStep, 0.0f);
        }
    }
    // If the camera is orthographic, movement is restricted to XY plane, Left/Right controls X, Up/Down controls Y.
    else {
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) camera.move(0.0f, moveStep);
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) camera.move(0.0f, -moveStep);
    }

    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) camera.move(-moveStep, 0.0f);
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) camera.move(moveStep, 0.0f);

}

inline void processOrbit(GLFWwindow* window, Camera& camera)
{
    static bool dragging = false;
    static double previousX = 0.0;
    static double previousY = 0.0;

    if (!camera.isPerspective() ||
        (ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureMouse)) {
        dragging = false;
        return;
    }

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) != GLFW_PRESS) {
        dragging = false;
        return;
    }

    double currentX = 0.0;
    double currentY = 0.0;
    glfwGetCursorPos(window, &currentX, &currentY);
    if (!dragging) {
        dragging = true;
        previousX = currentX;
        previousY = currentY;
        return;
    }

    camera.orbit(
        static_cast<float>(currentX - previousX) * 0.25f,
        static_cast<float>(currentY - previousY) * 0.25f);
    previousX = currentX;
    previousY = currentY;
}
