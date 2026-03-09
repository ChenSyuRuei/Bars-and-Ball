cmake_minimum_required(VERSION 3.22)
project(Bars_And_Ball)

set(CMAKE_CXX_STANDARD 14)

link_directories("D:/OpenGL/GLFW/lib-mingw-w64")
link_directories("D:/OpenGL/SFML/lib")
include_directories("D:/OpenGL/GLFW/include")
include_directories("D:/OpenGL/GLAD/include")
include_directories("D:/OpenGL/GLM")
include_directories("D:/OpenGL/SFML/include")

set(CMAKE_EXE_LINKER_FLAGS "-static")
add_executable(Bars_And_Ball main.cpp D:/OpenGL/GLAD/src/glad.c Shader.cpp Shader.h)
target_link_libraries(Bars_And_Ball glfw3.dll)