#pragma once
#include <cmath>

class PhysicsObject {
    public:
        // Virtual Constructor to allow for polymorphic behavior
        PhysicsObject(float mass, float radius) : mass(mass), radius(radius) {}
        virtual ~PhysicsObject() = default;

        // Get the mass of the object
        float getMass() const {
            return mass;
        }

        // Get the radius of the object
        float getRadius() const {
            return radius;
        }

    private:
        float mass;
        float radius;
};