#pragma once

#include <string>
#include <utility>
#include "physics_object.hpp"
#include "circle.hpp"
#include "sphere.hpp"

class CelestialBody : public PhysicsObject {
public:
    CelestialBody(std::string name="Generic", float mass=1.0f, float radius=1.0f,
                  float x=0.0f, float y=0.0f, float z=0.0f)
        : PhysicsObject(mass, radius), circle(radius, x, y), sphere(radius, x, y, z),
          name(std::move(name)), x(x), y(y), z(z), r(1.0f), g(1.0f), b(1.0f) {}

    std::string getName() const { return name; }
    float getX() const { return x; }
    float getY() const { return y; }
    float getZ() const { return z; }

    void setColor(float red, float green, float blue) {
        r = red;
        g = green;
        b = blue;
    }

    void draw(bool drawAsSphere) const {
        glColor3f(r, g, b);
        if (drawAsSphere) {
            sphere.draw();
        } else {
            circle.draw();
        }
    }

private:
    Circle circle;
    Sphere sphere;
    std::string name;
    float x;
    float y;
    float z;
    float r;
    float g;
    float b;
};
