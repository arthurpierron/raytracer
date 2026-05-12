/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** PluginLoader
*/

#include "PluginLoader.hpp"
#include "PluginConfig.hpp"
#include "ShapeFactory.hpp"
#include <dlfcn.h>
#include <dirent.h>
#include <iostream>
#include <string>

namespace RayTracer {

std::vector<void*>& PluginLoader::handles()
{
    static std::vector<void*> h;
    return h;
}

void PluginLoader::load(const std::string& path)
{
    void* handle = dlopen(path.c_str(), RTLD_LAZY | RTLD_LOCAL);
    if (!handle) {
        std::cerr << "[plugin] cannot load " << path << ": " << dlerror() << std::endl;
        return;
    }

    auto getType = reinterpret_cast<GetShapeTypeFn>(
        dlsym(handle, "getShapeType"));
    auto createFn = reinterpret_cast<CreateShapeWithConfigFn>(
        dlsym(handle, "createShapeWithConfig"));

    if (!getType || !createFn) {
        // Legacy plugin without the new interface — silently skip
        dlclose(handle);
        return;
    }

    const char* type = getType();
    ShapeFactory::registerPlugin(type, createFn);
    handles().push_back(handle);  // keep alive: vtables live in the .so
    std::cerr << "[plugin] registered: " << type << " (" << path << ")" << std::endl;
}

void PluginLoader::loadAll(const std::string& dir)
{
    DIR* d = opendir(dir.c_str());
    if (!d)
        return;  // no plugins directory — not an error

    struct dirent* entry;
    while ((entry = readdir(d)) != nullptr) {
        std::string name = entry->d_name;
        if (name.size() < 4 || name.substr(name.size() - 3) != ".so")
            continue;
        load(dir + "/" + name);
    }
    closedir(d);
}

} // namespace RayTracer
