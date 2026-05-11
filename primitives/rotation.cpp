/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Rotation.cpp
*/

#include "interfaces/IShape.hpp"
#include <cmath>

class Rotation : public IShape {
private:
    IShape* shape;
    Vector3D angles;

    Vector3D rotateX(const Vector3D& v, double angle) const {
        double c = std::cos(angle);
        double s = std::sin(angle);
        return Vector3D(v.x, v.y * c - v.z * s, v.y * s + v.z * c);
    }

    Vector3D rotateY(const Vector3D& v, double angle) const {
        double c = std::cos(angle);
        double s = std::sin(angle);
        return Vector3D(v.x * c + v.z * s, v.y, -v.x * s + v.z * c);
    }

    Vector3D rotateZ(const Vector3D& v, double angle) const {
        double c = std::cos(angle);
        double s = std::sin(angle);
        return Vector3D(v.x * c - v.y * s, v.x * s + v.y * c, v.z);
    }

    Vector3D applyRotation(const Vector3D& v, const Vector3D& rotAngles) const {
        Vector3D result = rotateX(v, rotAngles.x);
        result = rotateY(result, rotAngles.y);
        result = rotateZ(result, rotAngles.z);
        return result;
    }

public:
    Rotation(IShape* s, Vector3D a) : shape(s), angles(a) {}

    ~Rotation() {
        delete shape;
    }

    bool intersect(const Ray& ray, Intersection& inter) const override {
        Vector3D invAngles = angles * -1.0;
        
        Ray localRay;
        localRay.origin = applyRotation(ray.origin, invAngles);
        localRay.direction = applyRotation(ray.direction, invAngles);

        if (shape->intersect(localRay, inter)) {
            inter.point = applyRotation(inter.point, angles);
            inter.normal = applyRotation(inter.normal, angles);
            return true;
        }

        return false;
    }
};