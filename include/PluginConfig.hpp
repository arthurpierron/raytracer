/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** PluginConfig
*/

#pragma once

#include "interfaces/IShape.hpp"

struct PluginConfig {
    double x, y, z;   // center / position
    double r;          // radius (sphere/cylinder) ou position scalaire (plane)
    char   axis[4];    // "X"/"Y"/"Z" pour les plans
    double color[3];   // RGB 0-255
};

using GetShapeTypeFn           = const char* (*)();
using CreateShapeWithConfigFn  = IShape*     (*)(const PluginConfig*);
