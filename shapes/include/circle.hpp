#pragma once
#include <cmath>
#include <GLFW/glfw3.h>

class Circle {
    public:
        // Constructor to initialize the circle with a given radius
        Circle(float radius) : radius(radius) {}

        Circle(float radius, float centerX, float centerY) : radius(radius), currentCenterX(centerX), currentCenterY(centerY) {}

        // Destructor
        ~Circle() = default;

        // Get the area of the circle
        double getArea() const {
            return PI * radius * radius;
        }

        // Get the circumference of the circle
        double getCircumference() const {
            return 2 * PI * radius;
        }

        // Get Res
        int getResolution() const {
            return res;
        }

        // Set Res
        void setResolution(int newRes) {
            res = newRes;
        }

        // Draw the circle at the specified center coordinates
        void draw() const {
            glBegin(GL_TRIANGLE_FAN);
            glVertex2d(currentCenterX, currentCenterY); 

            for (int i = 0; i <= res; ++i)
            {
                double angle = 2.0 * PI * (static_cast<double>(i) / res);
                double x = currentCenterX + cos(angle) * radius;
                double y = currentCenterY + sin(angle) * radius;
                glVertex2d(x, y);
            }

            glEnd();
        }

    private:
        float PI = 3.14159265358979323846;
        
        int res = 40; // Higher resolution for smoother circle; Lower for performance
        double radius;
        float currentCenterX = 0.0f;
        float currentCenterY = 0.0f;

};