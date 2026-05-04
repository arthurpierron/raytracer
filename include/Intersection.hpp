/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Intersection.hpp
*/

#pragma once
#include "Vector3D.hpp"

class IShape; 

struct Intersection {
    bool hit;
    double t;
    Vector3D point;
    Vector3D normal;
    

    const IShape* shape = nullptr; 

    Intersection() : hit(false), t(0.0) {}
};