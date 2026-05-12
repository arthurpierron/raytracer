##
## EPITECH PROJECT, 2025
## G-OOP-400-LIL-4-1-raytracer-15
## File description:
## Makefile
##

CXX         = g++
CXXFLAGS    = -Wall -Wextra -std=c++20 -I./include -g
NAME        = raytracer

SRC         = src/main.cpp		\
			  src/Camera.cpp	\
			  src/lights/AmbientLight.cpp	\
			  src/lights/DirectionalLight.cpp	\
			  src/lights/PointLight.cpp		\
			  src/materials/FlatMaterial.cpp	\
			  src/rendering/Color.cpp	\
			  src/rendering/computeColor.cpp	\
			  src/rendering/LightFactory.cpp

OBJ         = $(SRC:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(OBJ) -o $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)
	rm -f output.ppm

re: fclean all

.PHONY: all clean fclean re