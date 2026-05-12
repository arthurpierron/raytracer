/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** PluginLoader
*/

#pragma once

#include <string>
#include <vector>

namespace RayTracer {

class PluginLoader {
public:
    static void loadAll(const std::string& dir);

private:
    static void              load(const std::string& path);
    static std::vector<void*>& handles();  // keeps dlopen handles alive
};

} // namespace RayTracer
