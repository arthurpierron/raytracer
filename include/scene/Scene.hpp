/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** Scene.hpp
*/

#pragma once
#include "interfaces/ILight.hpp"
#include "interfaces/IShape.hpp"
#include <vector>
#include <memory>

struct Scene {
    std::vector<std::shared_ptr<ILight>> lights;
    std::vector<std::shared_ptr<IShape>> shapes;
};
