/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** LightFactory
*/

#pragma once

#include <memory>
#include <string>
#include <libconfig.h++>
#include "interfaces/ILight.hpp"

namespace RayTracer {

class LightFactory {
public:
    static std::shared_ptr<ILight> create(const std::string& type,
                                          const libconfig::Setting& cfg);
};

} // namespace RayTracer
