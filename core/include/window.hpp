#pragma once

#include <cmath>
#include <iostream>
#include <GLFW/glfw3.h>

#include "camera.hpp"

inline void configureProjection(GLFWwindow* window, const Camera& camera)
{
    int width = 0;
    int height = 0;
    glfwGetFramebufferSize(window, &width, &height);
    if (width <= 0 || height <= 0) {
        return;
    }

    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (camera.isPerspective()) {
        const float aspect = static_cast<float>(width) / static_cast<float>(height);
        const float nearPlane = 1.0f;
        const float farPlane = 100000.0f;
        const float top = std::tan(45.0f * 0.5f * 3.14159265f / 180.0f) * nearPlane;
        const float right = top * aspect;
        glFrustum(-right, right, -top, top, nearPlane, farPlane);
    } else {
        const float halfWidth = static_cast<float>(width) * 0.5f / camera.getZoom();
        const float halfHeight = static_cast<float>(height) * 0.5f / camera.getZoom();
        glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight, -100000.0, 100000.0);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

inline void framebufferSizeCallback(GLFWwindow*, int width, int height)
{
    glViewport(0, 0, width, height);
}

inline GLFWwindow* createWindow(int width=1200, int height=800, const char* title="Orbital Simulation")
{
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return nullptr;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    GLFWwindow* window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return nullptr;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    return window;
}

inline void destroyWindow(GLFWwindow* window)
{
    if (window) {
        glfwDestroyWindow(window);
    }
    glfwTerminate();
}
