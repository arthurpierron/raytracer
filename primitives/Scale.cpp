/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Scale.cpp
*/

#include "interfaces/IShape.hpp"
#include "PluginConfig.hpp"

class Scale : public IShape {
private:
    IShape* child;
    Vector3D scaleFactor;

public:
    Scale(IShape* shapeToScale, Vector3D s) : child(shapeToScale), scaleFactor(s) {}

    ~Scale() {
        delete child;
    }

    bool intersect(const Ray& ray, Intersection& inter) const override {
        if (!child) return false;

        Ray scaledRay;
        scaledRay.origin = Vector3D(
            ray.origin.x / scaleFactor.x,
            ray.origin.y / scaleFactor.y,
            ray.origin.z / scaleFactor.z
        );
        scaledRay.direction = Vector3D(
            ray.direction.x / scaleFactor.x,
            ray.direction.y / scaleFactor.y,
            ray.direction.z / scaleFactor.z
        );
        if (child->intersect(scaledRay, inter)) {

            inter.point = Vector3D(
                inter.point.x * scaleFactor.x,
                inter.point.y * scaleFactor.y,
                inter.point.z * scaleFactor.z
            );
            
            Vector3D diff(
                inter.point.x - ray.origin.x,
                inter.point.y - ray.origin.y,
                inter.point.z - ray.origin.z
            );
            inter.t = diff.length(); 

            Vector3D rawNormal(
                inter.normal.x / scaleFactor.x,
                inter.normal.y / scaleFactor.y,
                inter.normal.z / scaleFactor.z
            );
            inter.normal = rawNormal.normalize();

            return true;
        }
        return false;
    }
};

extern "C" {
    const char* getShapeType() {
        return "scale";
    }
}