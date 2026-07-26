#pragma once
#include <cmath>
#include <GLFW/glfw3.h>

class Sphere {
    public:
        Sphere(float radius) : radius(radius) {}

        Sphere(float radius, float centerX, float centerY, float centerZ)
            : radius(radius), currentCenterX(centerX), currentCenterY(centerY), currentCenterZ(centerZ) {}

        ~Sphere() = default;

        double getVolume() const {
            return (4.0 / 3.0) * PI * std::pow(radius, 3);
        }

        double getSurfaceArea() const {
            return 4 * PI * std::pow(radius, 2);
        }

        void draw() const {
            const int stacks = 20;
            const int slices = 20;

            glPushMatrix();
            glTranslatef(currentCenterX, currentCenterY, currentCenterZ);

            for (int lat = 0; lat < stacks; ++lat)
            {
                const float theta1 = static_cast<float>(lat) * PI / static_cast<float>(stacks);
                const float theta2 = static_cast<float>(lat + 1) * PI / static_cast<float>(stacks);

                glBegin(GL_TRIANGLE_STRIP);
                for (int lon = 0; lon <= slices; ++lon)
                {
                    const float phi = static_cast<float>(lon) * 2.0f * PI / static_cast<float>(slices);
                    const float sinTheta1 = std::sin(theta1);
                    const float cosTheta1 = std::cos(theta1);
                    const float sinTheta2 = std::sin(theta2);
                    const float cosTheta2 = std::cos(theta2);

                    const float x1 = std::cos(phi) * sinTheta1;
                    const float y1 = cosTheta1;
                    const float z1 = std::sin(phi) * sinTheta1;

                    const float x2 = std::cos(phi) * sinTheta2;
                    const float y2 = cosTheta2;
                    const float z2 = std::sin(phi) * sinTheta2;

                    glNormal3f(x1, y1, z1);
                    glVertex3f(
                        x1 * radius,
                        y1 * radius,
                        z1 * radius
                    );

                    glNormal3f(x2, y2, z2);
                    glVertex3f(
                        x2 * radius,
                        y2 * radius,
                        z2 * radius
                    );
                }
                glEnd();
            }

            glPopMatrix();
        }

    private:
        float PI = 3.14159265358979323846f;
        double radius;
        float currentCenterX = 0.0f;
        float currentCenterY = 0.0f;
        float currentCenterZ = 0.0f;
};