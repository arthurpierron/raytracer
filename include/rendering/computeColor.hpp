/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer-15
** File description:
** computeColor.hpp
*/

#pragma once
#include "scene/Color.hpp"
#include "math/Ray.hpp"
#include "scene/Intersection.hpp"
#include "interfaces/IMaterial.hpp"
#include "scene/Scene.hpp"

Color computeColor(const Ray& ray,
                   const Intersection& hit,
                   const IMaterial& material,
                   const RayTracer::Scene& scene);
