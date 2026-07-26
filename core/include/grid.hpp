#pragma once

#include <cmath>
#include <GLFW/glfw3.h>

inline float snapToGrid(float value, float spacing) {
    return std::floor(value / spacing) * spacing;
}

inline void drawGrid(
    bool perspectiveMode,
    float cameraX,
    float cameraY,
    float cameraZ,
    float spacing = 500.0f,
    int lineCount = 100)
{
    const bool lightingWasEnabled = glIsEnabled(GL_LIGHTING);
    const bool textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    const float extent =
        static_cast<float>(lineCount) * spacing;

    float centerX = snapToGrid(cameraX, spacing);
    float centerY = snapToGrid(cameraY, spacing);
    float centerZ = snapToGrid(cameraZ, spacing);

    glLineWidth(1.0f);
    glBegin(GL_LINES);

    for (int i = -lineCount; i <= lineCount; ++i) {
        const bool majorLine = (i % 10 == 0);

        if (majorLine) {
            glColor3f(0.35f, 0.35f, 0.40f);
        } else {
            glColor3f(0.18f, 0.18f, 0.22f);
        }

        if (perspectiveMode) {
            const float offset = i * spacing;

            // Lines parallel to the X-axis.
            const float z = centerZ + offset;

            glVertex3f(centerX - extent, 0.0f, z);
            glVertex3f(centerX + extent, 0.0f, z);

            // Lines parallel to the Z-axis.
            const float x = centerX + offset;

            glVertex3f(x, 0.0f, centerZ - extent);
            glVertex3f(x, 0.0f, centerZ + extent);
        } else {
            const float offset = i * spacing;

            // Horizontal lines.
            const float y = centerY + offset;

            glVertex3f(centerX - extent, y, 0.0f);
            glVertex3f(centerX + extent, y, 0.0f);

            // Vertical lines.
            const float x = centerX + offset;

            glVertex3f(x, centerY - extent, 0.0f);
            glVertex3f(x, centerY + extent, 0.0f);
        }
    }

    glEnd();

    // Draw world-origin axes separately.
    glLineWidth(2.0f);
    glBegin(GL_LINES);

    if (perspectiveMode) {
        // World X-axis.
        glColor3f(0.65f, 0.20f, 0.20f);
        glVertex3f(centerX - extent, 0.0f, 0.0f);
        glVertex3f(centerX + extent, 0.0f, 0.0f);

        // World Z-axis.
        glColor3f(0.20f, 0.35f, 0.70f);
        glVertex3f(0.0f, 0.0f, centerZ - extent);
        glVertex3f(0.0f, 0.0f, centerZ + extent);
    } else {
        // World X-axis.
        glColor3f(0.65f, 0.20f, 0.20f);
        glVertex3f(centerX - extent, 0.0f, 0.0f);
        glVertex3f(centerX + extent, 0.0f, 0.0f);

        // World Y-axis.
        glColor3f(0.20f, 0.65f, 0.25f);
        glVertex3f(0.0f, centerY - extent, 0.0f);
        glVertex3f(0.0f, centerY + extent, 0.0f);
    }

    glEnd();

    glLineWidth(1.0f);

    if (lightingWasEnabled) {
        glEnable(GL_LIGHTING);
    }

    if (textureWasEnabled) {
        glEnable(GL_TEXTURE_2D);
    }
}