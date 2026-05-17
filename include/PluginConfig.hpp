/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** PluginConfig
*/

#pragma once

#include "interfaces/IShape.hpp"

struct PluginConfig {
    double x, y, z;        // center / position
    double r;               // radius ou position scalaire (plane)
    double h = 0.0;      // height (cylinder, cone)
    char axis[4] = {};    // "X"/"Y"/"Z" pour les plans
    double color[3] = {};   // RGB 0-255
    double v0[3] = {};      // triangle vertex 0
    double v1[3] = {};      // triangle vertex 1
    double v2[3] = {};      // triangle vertex 2
    double sx = 1.0;        // scale X
    double sy = 1.0;        // scale Y
    double sz = 1.0;        // scale Z
    double rx = 0.0;        // rotation x
    double ry = 0.0;        // rotation y
    double rz = 0.0;        // rotation z
};

using GetShapeTypeFn           = const char* (*)();
using CreateShapeWithConfigFn  = IShape*     (*)(const PluginConfig*);
