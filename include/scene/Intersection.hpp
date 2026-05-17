/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Intersection.hpp
*/

#pragma once
#include "math/Vector3D.hpp"

class IShape;
class IMaterial;

struct Intersection {
    bool hit;
    double t;
    Vector3D point;
    Vector3D normal;
    Vector3D color = {255, 255, 255};
    const IShape*    shape    = nullptr;
    const IMaterial* material = nullptr;

    Intersection() : hit(false), t(0.0) {}
};
