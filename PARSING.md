# Parsing & Build — Baptiste (P4)

## Compiler

```bash
# installer libconfig++ si pas déjà fait
sudo apt-get install -y libconfig++-dev

make        # compile le binaire + les plugins .so
make clean  # supprime les objets
make fclean # supprime tout (binaire + plugins)
make re     # recompile from scratch

./raytracer scenes/demo.cfg
```

Le binaire est généré à la racine, les plugins `.so` dans `plugins/`.

---

## Format du fichier de scène (.cfg)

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
  cones = (
    { x = 0; y = 0; z = 0; r = 0.785; color = { r = 255; g = 255; b = 0; }; }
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

Notes libconfig++ :
- les listes utilisent `( ... )`, les groupes `{ ... }`
- `72.0` et `72` sont des types différents — mettre `.0` pour les flottants
- pour les plans, `position` est la valeur scalaire et `axis` vaut `"X"`, `"Y"` ou `"Z"`

---

## Ce qui est fait côté parsing

- **SceneParser** : lit le `.cfg` avec libconfig++ et remplit la scène
- **SceneBuilder** (pattern Builder) : assemble et valide la scène avant de la retourner
- **ShapeFactory / LightFactory** (pattern Factory) : instancient les objets depuis les plugins
- **PluginLoader** : charge tous les `.so` dans `plugins/` au démarrage via `dlopen`
- **ColoredShape** (Decorator) : wraps n'importe quel `IShape` pour lui attacher une couleur

Les primitives (`Sphere`, `Plane`, `Cylinder`, `Cone`) sont compilées en plugins `.so` depuis `primitives/`. Chaque plugin expose `getShapeType()` et `createShapeWithConfig()`.

`Scene::render()` dans `src/Scene.cpp` est un stub PPM — c'est P1 qui l'implémente.

---

## Pour P1 — implémenter le moteur de rendu

Tout est dans `src/Scene.cpp`, méthode `Scene::render(std::ostream& out)`.

La résolution est dans `scene.width` / `scene.height` (plus dans la camera).
Les rayons se génèrent via `camera.getRay(u, v)` où `u` et `v` sont des coordonnées normalisées entre 0 et 1.

La couleur d'une primitive est dans `inter.color` (RGB 0-255) — elle est remplie automatiquement par le `ColoredShape` decorator, P1 n'a pas à s'en occuper.

```cpp
void Scene::render(std::ostream& out) const
{
    out << "P3\n" << width << " " << height << "\n255\n";

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double u = (x + 0.5) / width;
            double v = (y + 0.5) / height;
            Ray ray = camera.getRay(u, v);

            Intersection closest;
            for (const auto& shape : shapes) {
                Intersection inter;
                if (shape->intersect(ray, inter))
                    if (!closest.hit || inter.t < closest.t)
                        closest = inter;
            }

            if (closest.hit)
                out << (int)closest.color.x << " "
                    << (int)closest.color.y << " "
                    << (int)closest.color.z << "\n";
            else
                out << "0 0 0\n";
        }
    }
}
```

`lights`, `ambientIntensity` et `diffuseIntensity` sont disponibles dans `scene` pour le calcul d'éclairage.
