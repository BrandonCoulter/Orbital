#pragma once

#include <algorithm>
#include <cmath>
#include <GLFW/glfw3.h>

class Camera {
public:
    enum class ProjectionMode { Orthographic, Perspective };

    struct Vec3 {
        float x;
        float y;
        float z;
    };

    Camera()
        : x(0.0f), y(0.0f), z(0.0f), zoom(0.1f),
          mode(ProjectionMode::Orthographic), yaw(0.0f), pitch(-35.0f) {}

    void move(float dx, float dy, float dz = 0.0f) {
        x += dx;
        y += dy;
        z += dz;
    }

    void orbit(float deltaYaw, float deltaPitch) {
        yaw += deltaYaw;
        pitch = std::clamp(pitch + deltaPitch, -89.0f, 89.0f);
    }

    void setZoom(float newZoom) { zoom = std::clamp(newZoom, 0.1f, 10.0f); }
    float getZoom() const { return zoom; }

    float getX() const { return x; }
    float getY() const { return y; }
    float getZ() const { return z; }
    float getYaw() const { return yaw; }
    float getPitch() const { return pitch; }

    void setPosition(float newX, float newY, float newZ = 0.0f) {
        x = newX;
        y = newY;
        z = newZ;
    }

    void setProjectionMode(ProjectionMode newMode) { mode = newMode; }
    ProjectionMode getProjectionMode() const { return mode; }
    bool isPerspective() const { return mode == ProjectionMode::Perspective; }

    void toggleProjectionMode() {
        mode = isPerspective() ? ProjectionMode::Orthographic : ProjectionMode::Perspective;
    }

    void reset() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        zoom = 0.1f;
        yaw = 0.0f;
        pitch = -35.0f;
    }

    float getViewDistance() const { return 2000.0f / zoom; }

    Vec3 getForward() const {
        const float yawRadians = degreesToRadians(yaw);
        const float pitchRadians = degreesToRadians(pitch);

        return normalize({
            -std::sin(yawRadians) * std::cos(pitchRadians),
            std::sin(pitchRadians),
            -std::cos(yawRadians) * std::cos(pitchRadians)
        });
    }

    Vec3 getRight() const {
        return normalize(cross(getForward(), {0.0f, 1.0f, 0.0f}));
    }

    Vec3 getUp() const {
        return normalize(cross(getRight(), getForward()));
    }

    Vec3 getEyePosition() const {
        const Vec3 forward = getForward();
        const float distance = getViewDistance();
        return {x - forward.x * distance, y - forward.y * distance, z - forward.z * distance};
    }

    void update() const {
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        if (isPerspective()) {
            glTranslatef(0.0f, 0.0f, -getViewDistance());
            glRotatef(-pitch, 1.0f, 0.0f, 0.0f);
            glRotatef(-yaw, 0.0f, 1.0f, 0.0f);
            glTranslatef(-x, -y, -z);
        } else {
            glTranslatef(-x, -y, 0.0f);
        }
    }

    bool screenToOrbitalPlane(
    float screenX,
    float screenY,
    int framebufferWidth,
    int framebufferHeight,
    float& worldX,
    float& worldY,
    float& worldZ) const
{
    if (framebufferWidth <= 0 || framebufferHeight <= 0) {
        return false;
    }

    if (!isPerspective()) {
        worldX = x + (
            screenX - framebufferWidth * 0.5f
        ) / zoom;

        worldY = y + (
            screenY - framebufferHeight * 0.5f
        ) / zoom;

        worldZ = 0.0f;
        return true;
    }

    const float aspect =
        static_cast<float>(framebufferWidth) /
        static_cast<float>(framebufferHeight);

    const float ndcX =
        (2.0f * screenX / framebufferWidth) - 1.0f;

    const float ndcY =
        (2.0f * screenY / framebufferHeight) - 1.0f;

    const float tanHalfFov =
        std::tan(degreesToRadians(45.0f * 0.5f));

    const Vec3 forward = getForward();
    const Vec3 right = getRight();
    const Vec3 up = getUp();

    Vec3 rayDirection = normalize({
        forward.x +
            right.x * ndcX * aspect * tanHalfFov +
            up.x * ndcY * tanHalfFov,

        forward.y +
            right.y * ndcX * aspect * tanHalfFov +
            up.y * ndcY * tanHalfFov,

        forward.z +
            right.z * ndcX * aspect * tanHalfFov +
            up.z * ndcY * tanHalfFov
    });

    const Vec3 origin = getEyePosition();

    if (std::fabs(rayDirection.y) < 0.00001f) {
        return false;
    }

    const float distance = -origin.y / rayDirection.y;

    if (distance < 0.0f) {
        return false;
    }

    worldX = origin.x + rayDirection.x * distance;
    worldY = 0.0f;
    worldZ = origin.z + rayDirection.z * distance;

    return true;
}

private:
    static float degreesToRadians(float degrees) {
        return degrees * 3.14159265358979323846f / 180.0f;
    }

    static Vec3 cross(const Vec3& a, const Vec3& b) {
        return {
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        };
    }

    static Vec3 normalize(const Vec3& value) {
        const float length = std::sqrt(value.x * value.x + value.y * value.y + value.z * value.z);
        if (length <= 0.000001f) {
            return {0.0f, 0.0f, 0.0f};
        }
        return {value.x / length, value.y / length, value.z / length};
    }

    float x;
    float y;
    float z;
    float zoom;
    ProjectionMode mode;
    float yaw;
    float pitch;
};
