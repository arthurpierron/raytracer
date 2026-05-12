/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Factory pattern — creates ILight from a type string + libconfig setting
*/

#pragma once

#include <memory>
#include <string>
#include <libconfig.h++>
#include "interfaces/ILight.hpp"

namespace RayTracer {

class LightFactory {
public:
    // Throws std::runtime_error on unknown type or missing config fields
    static std::shared_ptr<ILight> create(const std::string& type,
                                          const libconfig::Setting& cfg);
};

} // namespace RayTracer
