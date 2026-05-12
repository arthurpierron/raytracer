/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** C-compatible plugin API — passed across .so boundaries without ABI issues
*/

#pragma once

#include "interfaces/IShape.hpp"

// Flat struct — every field is a plain C type
struct PluginConfig {
    double x, y, z;   // center (sphere) or ignored (plane)
    double r;          // radius (sphere) or scalar position (plane)
    char   axis[4];    // "X"/"Y"/"Z" for planes, empty for others
    double color[3];   // RGB 0-255
};

// Function pointer types expected from each plugin .so
using GetShapeTypeFn           = const char* (*)();
using CreateShapeWithConfigFn  = IShape*     (*)(const PluginConfig*);
