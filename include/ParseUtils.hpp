/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Shared libconfig++ helpers (inline — included by factories and parser)
*/

#pragma once

#include <libconfig.h++>
#include "math/Vector3D.hpp"

namespace RayTracer {

inline double readDouble(const libconfig::Setting& s)
{
    if (s.getType() == libconfig::Setting::TypeFloat)
        return static_cast<double>(s);
    return static_cast<double>(static_cast<int>(s));
}

inline Vector3D readVec3(const libconfig::Setting& s)
{
    return Vector3D(readDouble(s["x"]), readDouble(s["y"]), readDouble(s["z"]));
}

inline Vector3D readColor(const libconfig::Setting& s)
{
    return Vector3D(
        static_cast<double>(static_cast<int>(s["r"])),
        static_cast<double>(static_cast<int>(s["g"])),
        static_cast<double>(static_cast<int>(s["b"]))
    );
}

} // namespace RayTracer
