#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <string>

#include <GLFW/glfw3.h>
#include <imgui.h>

#include "celestial_body.hpp"

struct ScreenPosition {
    float x;
    float y;
    float depth;
};

inline std::array<float, 4> multiplyMatrixVector(
    const float matrix[16],
    const std::array<float, 4>& vector)
{
    return {
        matrix[0] * vector[0] +
            matrix[4] * vector[1] +
            matrix[8] * vector[2] +
            matrix[12] * vector[3],

        matrix[1] * vector[0] +
            matrix[5] * vector[1] +
            matrix[9] * vector[2] +
            matrix[13] * vector[3],

        matrix[2] * vector[0] +
            matrix[6] * vector[1] +
            matrix[10] * vector[2] +
            matrix[14] * vector[3],

        matrix[3] * vector[0] +
            matrix[7] * vector[1] +
            matrix[11] * vector[2] +
            matrix[15] * vector[3]
    };
}

inline bool worldToScreen(
    float worldX,
    float worldY,
    float worldZ,
    int framebufferWidth,
    int framebufferHeight,
    ScreenPosition& screenPosition)
{
    float modelView[16];
    float projection[16];

    glGetFloatv(GL_MODELVIEW_MATRIX, modelView);
    glGetFloatv(GL_PROJECTION_MATRIX, projection);

    const std::array<float, 4> worldPosition = {
        worldX,
        worldY,
        worldZ,
        1.0f
    };

    const std::array<float, 4> viewPosition =
        multiplyMatrixVector(modelView, worldPosition);

    const std::array<float, 4> clipPosition =
        multiplyMatrixVector(projection, viewPosition);

    // A non-positive W means the point is behind the camera.
    if (clipPosition[3] <= 0.00001f) {
        return false;
    }

    const float inverseW = 1.0f / clipPosition[3];

    const float ndcX = clipPosition[0] * inverseW;
    const float ndcY = clipPosition[1] * inverseW;
    const float ndcZ = clipPosition[2] * inverseW;

    // Reject positions outside the visible clipping volume.
    if (ndcX < -1.0f || ndcX > 1.0f ||
        ndcY < -1.0f || ndcY > 1.0f ||
        ndcZ < -1.0f || ndcZ > 1.0f)
    {
        return false;
    }

    screenPosition.x =
        (ndcX * 0.5f + 0.5f) *
        static_cast<float>(framebufferWidth);

    // OpenGL has its origin at the bottom-left.
    // ImGui has its origin at the top-left.
    screenPosition.y =
        (1.0f - (ndcY * 0.5f + 0.5f)) *
        static_cast<float>(framebufferHeight);

    screenPosition.depth = ndcZ;

    return true;
}

inline bool getBodyScreenBounds(
    const CelestialBody& body,
    int windowWidth,
    int windowHeight,
    int framebufferWidth,
    int framebufferHeight,
    float& centerX,
    float& centerY,
    float& radiusPixels,
    float& depth)
{
    ScreenPosition centerPosition;

    if (!worldToScreen(
            body.getX(),
            body.getY(),
            body.getZ(),
            framebufferWidth,
            framebufferHeight,
            centerPosition))
    {
        return false;
    }

    if (windowWidth <= 0 || windowHeight <= 0 ||
        framebufferWidth <= 0 || framebufferHeight <= 0)
    {
        return false;
    }

    const float scaleX =
        static_cast<float>(windowWidth) /
        static_cast<float>(framebufferWidth);

    const float scaleY =
        static_cast<float>(windowHeight) /
        static_cast<float>(framebufferHeight);

    centerX = centerPosition.x * scaleX;
    centerY = centerPosition.y * scaleY;
    depth = centerPosition.depth;

    float modelView[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, modelView);

    // Camera-up direction expressed in world coordinates.
    const float cameraUpX = modelView[1];
    const float cameraUpY = modelView[5];
    const float cameraUpZ = modelView[9];

    ScreenPosition edgePosition;

    if (!worldToScreen(
            body.getX() + cameraUpX * body.getRadius(),
            body.getY() + cameraUpY * body.getRadius(),
            body.getZ() + cameraUpZ * body.getRadius(),
            framebufferWidth,
            framebufferHeight,
            edgePosition))
    {
        radiusPixels = 6.0f;
        return true;
    }

    const float edgeX = edgePosition.x * scaleX;
    const float edgeY = edgePosition.y * scaleY;

    const float differenceX = edgeX - centerX;
    const float differenceY = edgeY - centerY;

    radiusPixels = std::sqrt(
        differenceX * differenceX +
        differenceY * differenceY);

    // Small planets should still be clickable.
    radiusPixels = std::max(radiusPixels, 8.0f);

    return true;
}

inline void drawBodyLabel(
    const CelestialBody& body,
    int windowWidth,
    int windowHeight,
    int framebufferWidth,
    int framebufferHeight)
{
    ScreenPosition centerPosition;

    if (!worldToScreen(
            body.getX(),
            body.getY(),
            body.getZ(),
            framebufferWidth,
            framebufferHeight,
            centerPosition))
    {
        return;
    }

    /*
     * worldToScreen returns framebuffer coordinates, but ImGui uses
     * logical window coordinates. This matters on Retina/high-DPI
     * displays where framebuffer size may be twice the window size.
     */
    const float scaleX =
        static_cast<float>(windowWidth) /
        static_cast<float>(framebufferWidth);

    const float scaleY =
        static_cast<float>(windowHeight) /
        static_cast<float>(framebufferHeight);

    const float centerX = centerPosition.x * scaleX;
    const float centerY = centerPosition.y * scaleY;

    float radiusPixels = 0.0f;

    /*
     * Project a second point displaced along the camera's screen-up
     * direction. This measures the apparent radius without assuming
     * that world +Y is screen-up.
     */
    float modelView[16];

    glGetFloatv(GL_MODELVIEW_MATRIX, modelView);

    /*
     * The second column of the inverse camera rotation corresponds to
     * camera-up in world space. Because the model-view matrix contains
     * an orthonormal camera rotation, its rows provide the world-space
     * camera axes.
     */
    const float cameraUpX = modelView[1];
    const float cameraUpY = modelView[5];
    const float cameraUpZ = modelView[9];

    ScreenPosition radiusPosition;

    if (worldToScreen(
            body.getX() + cameraUpX * body.getRadius(),
            body.getY() + cameraUpY * body.getRadius(),
            body.getZ() + cameraUpZ * body.getRadius(),
            framebufferWidth,
            framebufferHeight,
            radiusPosition))
    {
        const float radiusX = radiusPosition.x * scaleX;
        const float radiusY = radiusPosition.y * scaleY;

        const float differenceX = radiusX - centerX;
        const float differenceY = radiusY - centerY;

        radiusPixels = std::sqrt(
            differenceX * differenceX +
            differenceY * differenceY);
    }

    // Retain a minimum separation for small or distant bodies.
    radiusPixels = std::max(radiusPixels, 8.0f);

    const std::string& name = body.getName();
    const ImVec2 textSize = ImGui::CalcTextSize(name.c_str());

    const float labelPadding = 5.0f;

    const ImVec2 textPosition(
        centerX - textSize.x * 0.5f,
        centerY - radiusPixels - textSize.y - labelPadding);

    ImDrawList* drawList = ImGui::GetForegroundDrawList();

    const float backgroundPaddingX = 5.0f;
    const float backgroundPaddingY = 3.0f;

    drawList->AddRectFilled(
        ImVec2(
            textPosition.x - backgroundPaddingX,
            textPosition.y - backgroundPaddingY),
        ImVec2(
            textPosition.x + textSize.x + backgroundPaddingX,
            textPosition.y + textSize.y + backgroundPaddingY),
        IM_COL32(15, 15, 20, 190),
        4.0f);

    drawList->AddText(
        ImVec2(
            textPosition.x + 1.0f,
            textPosition.y + 1.0f),
        IM_COL32(0, 0, 0, 230),
        name.c_str());

    drawList->AddText(
        textPosition,
        IM_COL32(255, 255, 255, 255),
        name.c_str());
}

inline void drawBodySelectionIndicator(
    const CelestialBody& body,
    int windowWidth,
    int windowHeight,
    int framebufferWidth,
    int framebufferHeight)
{
    float centerX = 0.0f;
    float centerY = 0.0f;
    float radiusPixels = 0.0f;
    float depth = 0.0f;

    if (!getBodyScreenBounds(
            body,
            windowWidth,
            windowHeight,
            framebufferWidth,
            framebufferHeight,
            centerX,
            centerY,
            radiusPixels,
            depth))
    {
        return;
    }

    ImDrawList* drawList =
        ImGui::GetForegroundDrawList();

    drawList->AddCircle(
        ImVec2(centerX, centerY),
        radiusPixels + 5.0f,
        IM_COL32(255, 220, 80, 255),
        48,
        2.0f);
}