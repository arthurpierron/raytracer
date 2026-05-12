/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-raytracer
** File description:
** Entry point
*/

#include <iostream>
#include <fstream>
#include <libconfig.h++>
#include "PluginLoader.hpp"
#include "SceneParser.hpp"

static void usage(const char* prog)
{
    std::cerr << "Usage: " << prog << " <SCENE_FILE>" << std::endl;
}

int main(int argc, char* argv[])
{
    if (argc != 2) {
        usage(argv[0]);
        return 84;
    }

    try {
        RayTracer::PluginLoader::loadAll("plugins");

        RayTracer::SceneParser parser;
        RayTracer::Scene scene = parser.parseFile(argv[1]);
        std::ofstream outFile("output.ppm");
        if (!outFile) {
            std::cerr << "Erreur : Impossible de créer le fichier output.ppm" << std::endl;
            return 84;
        }
        scene.render(outFile);
        outFile.close();
    } catch (const libconfig::FileIOException& e) {
        std::cerr << "Error: cannot read file '" << argv[1] << "': " << e.what() << std::endl;
        return 84;
    } catch (const libconfig::ParseException& e) {
        std::cerr << "Error: parse error in '" << e.getFile()
                  << "' at line " << e.getLine()
                  << ": " << e.getError() << std::endl;
        return 84;
    } catch (const libconfig::SettingNotFoundException& e) {
        std::cerr << "Error: missing setting '" << e.getPath() << "' in scene file" << std::endl;
        return 84;
    } catch (const libconfig::SettingTypeException& e) {
        std::cerr << "Error: wrong type for setting '" << e.getPath() << "'" << std::endl;
        return 84;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }

    return 0;
}