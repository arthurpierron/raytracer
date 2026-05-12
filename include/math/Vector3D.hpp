/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Vec3.hpp
*/

#pragma once
#include <cmath>

class Vector3D {
    public:
        double x, y, z;

        Vector3D() : x(0), y(0), z(0) {}
        Vector3D(double x, double y, double z) : x(x), y(y), z(z) {}

        Vector3D operator+(const Vector3D& v) const {
            return Vector3D(x + v.x, y + v.y, z + v.z);
        }

        Vector3D operator-(const Vector3D& v) const {
            return Vector3D(x - v.x, y - v.y, z - v.z);
        }

        Vector3D operator*(double t) const {
            return Vector3D(x * t, y * t, z * t);
        }

        Vector3D operator/(double t) const {
            return Vector3D(x / t, y / t, z / t);
        }

        double dot(const Vector3D& v) const {
            return x * v.x + y * v.y + z * v.z;
        }

        Vector3D cross(const Vector3D& v) const {
            return Vector3D(
                y * v.z - z * v.y,
                z * v.x - x * v.z,
                x * v.y - y * v.x
            );
        }

        double length() const {
            return std::sqrt(x * x + y * y + z * z);
        }

        Vector3D normalize() const {
            double len = length();
            if (len == 0) return Vector3D(0, 0, 0); 
            return Vector3D(x / len, y / len, z / len);
        }
};

inline Vector3D operator*(double t, const Vector3D& v) {
    return v * t;
}