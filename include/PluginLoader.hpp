/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** PluginLoader — scans a directory and registers shape plugins into ShapeFactory
*/

#pragma once

#include <string>
#include <vector>

namespace RayTracer {

class PluginLoader {
public:
    // Opens every .so in dir, calls getShapeType + createShapeWithConfig,
    // and registers them with ShapeFactory. Skips .so files missing those symbols.
    static void loadAll(const std::string& dir);

private:
    static void              load(const std::string& path);
    static std::vector<void*>& handles();  // keeps dlopen handles alive
};

} // namespace RayTracer
