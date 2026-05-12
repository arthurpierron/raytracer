# Parsing & Architecture — G-OOP-400 RayTracer

> Responsable : P4 (Baptiste)
> Branche : `feature/parsing`

Ce document explique tout ce qui a été implémenté côté parsing, build et architecture.
**Lisez la section qui vous concerne** (P1, P2 ou P3).

---

## Sommaire

1. [Build — comment compiler](#1-build--comment-compiler)
2. [Structure des fichiers](#2-structure-des-fichiers)
3. [Flux d'exécution](#3-flux-dexécution)
4. [Design patterns implémentés](#4-design-patterns-implémentés)
5. [Pour P1 — le moteur de rendu](#5-pour-p1--le-moteur-de-rendu)
6. [Pour P2 — ajouter Cylinder et Cone](#6-pour-p2--ajouter-cylinder-et-cone)
7. [Pour P3 — les lumières](#7-pour-p3--les-lumières)
8. [Format du fichier .cfg](#8-format-du-fichier-cfg)
9. [Bugs identifiés dans le code existant](#9-bugs-identifiés-dans-le-code-existant)

---

## 1. Build — comment compiler

```bash
# Dépendance système (à installer une fois)
sudo apt-get install -y libconfig++-dev

# Compiler le binaire + tous les plugins
make

# Nettoyer les objets
make clean

# Tout supprimer (binaire + plugins)
make fclean

# Recompiler from scratch
make re

# Lancer
./raytracer scenes/demo.cfg
```

Le binaire `./raytracer` est généré à la racine.
Les plugins `.so` sont générés dans `plugins/`.

---

## 2. Structure des fichiers

```
RayTracer/
│
├── include/                   # Tous les headers
│   ├── IShape.hpp             # Interface primitive (P2)
│   ├── ILight.hpp             # Interface lumière (P3)
│   ├── Ray.hpp                # (existant)
│   ├── Vector3D.hpp           # (existant)
│   ├── Intersection.hpp       # (modifié : +color)
│   │
│   ├── Camera.hpp             # Struct caméra
│   ├── Scene.hpp              # Struct scène complète
│   ├── ColoredShape.hpp       # Decorator : IShape + couleur
│   ├── ParseUtils.hpp         # Helpers libconfig++ (readDouble, readVec3, readColor)
│   ├── SceneParser.hpp        # Parser principal
│   ├── SceneBuilder.hpp       # Builder pattern
│   ├── ShapeFactory.hpp       # Factory pattern formes
│   ├── LightFactory.hpp       # Factory pattern lumières
│   ├── PluginLoader.hpp       # Chargement dynamique .so
│   ├── PluginConfig.hpp       # Struct C-compatible pour plugins
│   │
│   ├── shapes/
│   │   ├── Sphere.hpp         # Déclaration Sphere (namespace RayTracer)
│   │   └── Plane.hpp          # Déclaration Plane  (namespace RayTracer)
│   │
│   └── lights/
│       ├── PointLight.hpp     # Lumière ponctuelle
│       └── DirectionalLight.hpp
│
├── src/                       # Implémentations (compilées dans le binaire)
│   ├── main.cpp
│   ├── Scene.cpp              # render() — stub PPM noir, à remplacer par P1
│   ├── SceneParser.cpp
│   ├── SceneBuilder.cpp
│   ├── ShapeFactory.cpp
│   ├── LightFactory.cpp
│   ├── PluginLoader.cpp
│   ├── shapes/
│   │   ├── Sphere.cpp
│   │   └── Plane.cpp
│   └── lights/
│       ├── PointLight.cpp
│       └── DirectionalLight.cpp
│
├── plugins_src/               # Sources des plugins propres
│   ├── sphere.cpp             # → plugins/Sphere.so
│   └── plane.cpp              # → plugins/Plane.so
│
├── primitives/                # Code P2 (compilé en .so legacy)
│   ├── Sphere.cpp             # → ignoré (remplacé par plugins_src/sphere.cpp)
│   ├── Plan.cpp               # → ignoré (remplacé par plugins_src/plane.cpp)
│   ├── Cylinder.cpp           # → plugins/Cylinder.so (legacy, pas encore intégré)
│   ├── Cone.cpp               # → plugins/Cone.so    (legacy, pas encore intégré)
│   ├── rotation.cpp           # Compilé dans le binaire (décorateur)
│   └── Translation.cpp        # Compilé dans le binaire (décorateur)
│
├── plugins/                   # .so générés par make
├── scenes/
│   └── demo.cfg               # Scène de test
└── Makefile
```

---

## 3. Flux d'exécution

```
./raytracer scenes/demo.cfg
      │
      ▼
main()
  ├─ PluginLoader::loadAll("plugins")
  │     ├─ dlopen(Sphere.so) → getShapeType()="sphere" → ShapeFactory::registerPlugin
  │     ├─ dlopen(Plane.so)  → getShapeType()="plane"  → ShapeFactory::registerPlugin
  │     ├─ dlopen(Cylinder.so) → pas de getShapeType() → ignoré silencieusement
  │     └─ dlopen(Cone.so)   → idem → ignoré silencieusement
  │
  ├─ SceneParser::parseFile("scenes/demo.cfg")
  │     ├─ libconfig::Config::readFile()     (lève exception si fichier invalide)
  │     ├─ SceneBuilder::setCamera(parseCamera())
  │     ├─ parsePrimitives() ──► ShapeFactory::create("sphere", setting)
  │     │                   ──► ShapeFactory::create("plane",  setting)
  │     ├─ parseLights()    ──► LightFactory::create("point",  setting)
  │     └─ SceneBuilder::build()             (valide la scène, lève si incohérente)
  │
  └─ Scene::render(std::cout)                ← À IMPLÉMENTER PAR P1
        └─ écrit un PPM sur stdout
```

---

## 4. Design patterns implémentés

### Decorator — `ColoredShape`

`include/ColoredShape.hpp`

Wraps n'importe quel `IShape` et injecte la couleur dans `Intersection` au moment du hit.
P2 n'a pas à stocker de couleur dans ses primitives — c'est `ColoredShape` qui s'en charge.

```cpp
auto shape = std::make_unique<Sphere>(center, radius);
auto colored = std::make_unique<ColoredShape>(std::move(shape), Vector3D(255, 0, 0));
// colored->intersect() appelle sphere->intersect() et écrit inter.color = {255,0,0}
```

### Factory — `ShapeFactory` / `LightFactory`

`include/ShapeFactory.hpp`, `include/LightFactory.hpp`

Création d'objets à partir d'un type string + config.
Vérifie d'abord le registre plugin, fallback sur le built-in.

```cpp
// Utilisé par SceneParser — il ne connaît aucun type concret
auto shape = ShapeFactory::create("sphere", cfgSetting);
auto light = LightFactory::create("point",  cfgSetting);
```

Pour ajouter un nouveau type : un seul `if` à ajouter dans la factory. Le parser n'est pas touché.

### Builder — `SceneBuilder`

`include/SceneBuilder.hpp`

Accumule les composants et valide avant de retourner la `Scene`.

```cpp
SceneBuilder builder;
builder.setCamera(cam)
       .addShape(std::move(sphere))
       .addLight(pointLight)
       .setAmbient(0.4)
       .setDiffuse(0.6);
Scene scene = builder.build();  // lève si résolution <= 0 ou fov hors (0,180)
```

---

## 5. Pour P1 — le moteur de rendu

### Ce que tu reçois

`Scene::render(std::ostream& out)` est le point d'entrée. Elle est actuellement un stub PPM noir dans `src/Scene.cpp`.
**Tu dois remplacer ce stub par ton moteur de raycast.**

### La struct `Scene`

```cpp
// include/Scene.hpp
struct Scene {
    Camera   camera;
    std::vector<std::shared_ptr<IShape>>  shapes;   // toutes les primitives
    std::vector<std::shared_ptr<ILight>>  lights;   // toutes les lumières
    double   ambientIntensity;   // valeur de "ambient" dans le .cfg (ex: 0.4)
    double   diffuseIntensity;   // valeur de "diffuse" dans le .cfg (ex: 0.6)

    void render(std::ostream& out) const;  // ← ton code va ici
};
```

### La struct `Camera`

```cpp
// include/Camera.hpp
struct Camera {
    int      width, height;     // résolution
    Vector3D position;          // position dans le monde
    Vector3D rotation;          // rotation en degrés (x, y, z)
    double   fieldOfView;       // angle en degrés
};
```

### Récupérer la couleur au hit

`Intersection` contient maintenant un champ `color` :

```cpp
// include/Intersection.hpp
struct Intersection {
    bool     hit;
    double   t;
    Vector3D point;
    Vector3D normal;
    Vector3D color;      // ← RGB 0-255, rempli par ColoredShape
    const IShape* shape;
};
```

### Exemple de boucle de rendu

```cpp
void Scene::render(std::ostream& out) const
{
    out << "P3\n" << camera.width << " " << camera.height << "\n255\n";

    for (int y = 0; y < camera.height; ++y) {
        for (int x = 0; x < camera.width; ++x) {
            Ray ray = /* calculer le rayon depuis camera pour pixel (x,y) */;

            Intersection closest;
            closest.hit = false;

            for (const auto& shape : shapes) {
                Intersection inter;
                if (shape->intersect(ray, inter)) {
                    if (!closest.hit || inter.t < closest.t)
                        closest = inter;
                }
            }

            if (closest.hit) {
                // closest.color = couleur de la primitive (RGB 0-255)
                // closest.normal = normale au point d'impact
                // utiliser lights, ambientIntensity, diffuseIntensity pour l'éclairage
                out << (int)closest.color.x << " "
                    << (int)closest.color.y << " "
                    << (int)closest.color.z << "\n";
            } else {
                out << "0 0 0\n";
            }
        }
    }
}
```

---

## 6. Pour P2 — ajouter Cylinder et Cone

### Pourquoi tes primitives ne sont pas dans le binaire

Tes `.cpp` définissent tous `extern "C" IShape* createShape()` — même nom de symbole.
Impossible de les lier ensemble dans un seul binaire (conflit linker).
**Solution** : ils sont compilés en plugins `.so` séparés et chargés dynamiquement.

### Comment ajouter Cylinder dans la pipeline complète

**Étape 1** — Créer `include/shapes/Cylinder.hpp` :

```cpp
#pragma once
#include "IShape.hpp"

namespace RayTracer {

class Cylinder : public IShape {
public:
    Cylinder(Vector3D center, double radius);
    bool intersect(const Ray& ray, Intersection& inter) const override;
private:
    Vector3D _center;
    double   _radius;
};

}
```

**Étape 2** — Créer `src/shapes/Cylinder.cpp` avec l'implémentation.

**Étape 3** — Créer `plugins_src/cylinder.cpp` :

```cpp
#include "PluginConfig.hpp"
#include "ColoredShape.hpp"
#include "shapes/Cylinder.hpp"
#include <memory>

using namespace RayTracer;

extern "C" {
    const char* getShapeType() { return "cylinder"; }

    IShape* createShapeWithConfig(const PluginConfig* p)
    {
        Vector3D center(p->x, p->y, p->z);
        Vector3D color(p->color[0], p->color[1], p->color[2]);
        auto cyl = std::make_unique<Cylinder>(center, p->r);
        return new ColoredShape(std::move(cyl), color);
    }
}
```

**Étape 4** — Ajouter la règle dans le `Makefile` :

```makefile
$(PLUGIN_DIR)/Cylinder.so: plugins_src/cylinder.cpp src/shapes/Cylinder.cpp
    $(CXX) $(CXXFLAGS) -fPIC -shared $^ -o $@
```

**Étape 5** — Débloquer dans `ShapeFactory.cpp` (supprimer le throw) :
```cpp
if (type == "cylinder") {
    // le plugin s'en occupe désormais, cette ligne ne sera jamais atteinte
    // si le plugin est chargé
    throw std::runtime_error("Cylinder plugin not loaded");
}
```

**Format .cfg attendu pour cylinder :**
```
cylinders = (
  { x = 0; y = 0; z = 0; r = 5; color = { r = 0; g = 255; b = 0; }; }
);
```

> Même logique pour Cone. Le champ `r` du `PluginConfig` sert de rayon.

### Bug dans `Cone.cpp`

Deux bugs dans le code actuel :
1. `k2` utilisé dans `intersect()` mais jamais initialisé — le constructeur calcule `k` mais ne l'assigne pas à `k2` → comportement indéfini au rendu
2. Ligne 51 : `false;` au lieu de `return false;` → une branche ne retourne rien

---

## 7. Pour P3 — les lumières

Les lumières sont déjà implémentées avec des stubs dans `src/lights/`.
Si tu veux remplacer les implémentations, voici les fichiers :

| Fichier | Classe | Comportement actuel |
|---|---|---|
| `src/lights/PointLight.cpp` | `PointLight` | `getDirection(hit)` = normalize(pos − hit) |
| `src/lights/DirectionalLight.cpp` | `DirectionalLight` | direction constante normalisée |

**Ce que le parser lit depuis le .cfg :**
- `ambient = 0.4` → `scene.ambientIntensity` (scalaire, pas un objet lumière)
- `diffuse = 0.6` → `scene.diffuseIntensity`
- `point = ( { x; y; z; } )` → `PointLight` avec couleur blanche par défaut
- `directional = ( { x; y; z; } )` → `DirectionalLight` avec la direction donnée

**Pour ajouter un nouveau type de lumière :**
1. Créer `include/lights/SpotLight.hpp` + `src/lights/SpotLight.cpp`
2. Ajouter un `if (type == "spotlight")` dans `src/LightFactory.cpp`
3. Ajouter la section dans le `.cfg` sous `lights:`

---

## 8. Format du fichier .cfg

```
camera:
{
  resolution = { width = 1920; height = 1080; };
  position   = { x = 0; y = -100; z = 20; };
  rotation   = { x = 0; y = 0; z = 0; };
  fieldOfView = 72.0;
};

primitives:
{
  spheres = (
    { x = 60; y = 5; z = 40; r = 25; color = { r = 255; g = 64; b = 64; }; }
  );
  planes = (
    { axis = "Z"; position = -20; color = { r = 64; g = 64; b = 255; }; }
  );
  cylinders = (
    { x = 0; y = 0; z = 0; r = 5; color = { r = 0; g = 255; b = 0; }; }
  );
};

lights:
{
  ambient = 0.4;
  diffuse = 0.6;
  point       = ( { x = 400; y = 100; z = 500; } );
  directional = ( { x = 1; y = -1; z = 0; } );
};
```

**Règles libconfig++ à respecter :**
- Listes avec `( ... )`, groupes avec `{ ... }`
- Entiers et flottants sont des types distincts — `72.0` ≠ `72`
- Les valeurs entières dans le .cfg sont lues comme `int`, pas `double`
  (le parser gère la coercition automatiquement via `readDouble()`)

---

## 9. Bugs identifiés dans le code existant

| Fichier | Ligne | Problème |
|---|---|---|
| `primitives/Cone.cpp` | 19 | `k` calculé mais non assigné à `k2` → `k2` indéfini, UB au rendu |
| `primitives/Cone.cpp` | 51 | `false;` au lieu de `return false;` → chemin sans retour |
| `primitives/rotation.cpp` | 42 | `IShape* shape` raw pointer avec `delete` dans le destructeur → utiliser `unique_ptr` |
| `primitives/Translation.cpp` | 15 | Même problème raw pointer |
