##
## EPITECH PROJECT, 2025
## G-OOP-400-LIL-4-1-raytracer
## File description:
## Makefile
##

NAME			=	raytracer

CXX				=	g++
CXXFLAGS		=	-Wall -Wextra -std=c++17 -Iinclude
LDFLAGS			=	-lconfig++ -ldl

SRC_DIR			=	src
OBJ_DIR			=	obj
PLUGIN_DIR		=	plugins
PRIM_DIR		=	primitives
PLUGIN_SRC_DIR	=	plugins_src

## ── Main binary ──────────────────────────────────────────────────────────────

SRCS	=	$(shell find $(SRC_DIR) -name '*.cpp' 2>/dev/null)
OBJS	=	$(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

## Decorator sources compiled into the binary (not plugins — no createShape symbol)
DECO_SRCS	=	$(PRIM_DIR)/rotation.cpp \
				$(PRIM_DIR)/Translation.cpp
DECO_OBJS	=	$(patsubst $(PRIM_DIR)/%.cpp, $(OBJ_DIR)/decorators/%.o, $(DECO_SRCS))

## ── Plugins (.so) ────────────────────────────────────────────────────────────
## Sphere and Plane: built from plugins_src/ — expose full plugin API
## Cylinder and Cone: built from primitives/ — legacy plugins (no typed API)

PLUGINS	=	$(PLUGIN_DIR)/Sphere.so \
			$(PLUGIN_DIR)/Plane.so \
			$(PLUGIN_DIR)/Cylinder.so \
			$(PLUGIN_DIR)/Cone.so

## ── Rules ────────────────────────────────────────────────────────────────────

.PHONY: all clean fclean re plugins

all: $(NAME) plugins

## Link main binary
$(NAME): $(OBJS) $(DECO_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

## Compile src/ objects (handles subdirs via mkdir -p)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

## Compile decorator objects
$(OBJ_DIR)/decorators/%.o: $(PRIM_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

## ── Plugin rules ─────────────────────────────────────────────────────────────

plugins: $(PLUGINS)

## Full-API plugins (plugins_src/ + their shape implementation from src/shapes/)
$(PLUGIN_DIR)/Sphere.so: $(PLUGIN_SRC_DIR)/sphere.cpp $(SRC_DIR)/shapes/Sphere.cpp
	$(CXX) $(CXXFLAGS) -fPIC -shared $^ -o $@

$(PLUGIN_DIR)/Plane.so: $(PLUGIN_SRC_DIR)/plane.cpp $(SRC_DIR)/shapes/Plane.cpp
	$(CXX) $(CXXFLAGS) -fPIC -shared $^ -o $@

## Legacy plugins (primitives/ — no getShapeType/createShapeWithConfig, just loaded)
$(PLUGIN_DIR)/Cylinder.so: $(PRIM_DIR)/Cylinder.cpp
	$(CXX) $(CXXFLAGS) -fPIC -shared $< -o $@

$(PLUGIN_DIR)/Cone.so: $(PRIM_DIR)/Cone.cpp
	$(CXX) $(CXXFLAGS) -fPIC -shared $< -o $@

## ── Cleaning ─────────────────────────────────────────────────────────────────

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)
	rm -f $(PLUGIN_DIR)/*.so

re: fclean all
