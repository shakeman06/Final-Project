cmake_minimum_required(VERSION 3.16)

# Sets project name
project(projects_gearup LANGUAGES CXX C)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Sets C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Specifies required Qt components
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Gui)
find_package(Qt6 REQUIRED COMPONENTS OpenGL)
find_package(Qt6 REQUIRED COMPONENTS OpenGLWidgets)
find_package(Qt6 REQUIRED COMPONENTS Xml)

# Allows you to include files from within those directories, without prefixing their filepaths
include_directories(src)

# Specifies .cpp and .h files to be passed to the compiler
add_executable(${PROJECT_NAME}
    src/main.cpp

    src/realtime.cpp
    src/mainwindow.cpp
    src/settings.cpp
    src/utils/scenefilereader.cpp
    src/utils/sceneparser.cpp

    src/mainwindow.h
    src/realtime.h
    src/settings.h

    src/utils/scenedata.h
    src/utils/scenefilereader.h
    src/utils/sceneparser.h
    src/utils/aspectratiowidget/aspectratiowidget.hpp

    src/camera.h
    src/camera.cpp

    src/shapes/shapes.h src/shapes/shapes.cpp

    src/shapes/Cone.cpp src/shapes/Cone.h
    src/shapes/Cube.cpp src/shapes/Cube.h
    src/shapes/Cylinder.cpp src/shapes/Cylinder.h
    src/shapes/Sphere.cpp src/shapes/Sphere.h

    src/gl/meshrenderer.h src/gl/meshrenderer.cpp
    src/gl/shapemesh.h src/gl/shapemesh.cpp
    src/shaderloader.h
    src/gl/shadersetter.h src/gl/shadersetter.cpp

    resources/shaders/particle.frag
    resources/shaders/particle.vert
    src/gl/particle.h
    src/gl/particle.cpp

    src/instancing/instancing.cpp
    src/instancing/instancing.h
    src/postprocessing/postprocessing.cpp
    src/postprocessing/postprocessing.h
    src/postprocessing/ascii.cpp
    src/postprocessing/ascii.h
    src/postprocessing/bloom.cpp
    src/postprocessing/bloom.h

    src/lsystem/lsystemgenerator.h src/lsystem/lsystemgenerator.cpp
    src/lsystem/turtle.h src/lsystem/turtle.cpp
    src/lsystem/lsystemmesher.h src/lsystem/lsystemmesher.cpp
    src/lsystem/lsystemoperation.h src/lsystem/lsystemoperation.cpp
    src/lsystem/lsystempreset.h src/lsystem/lsystempreset.cpp
    src/lsystem/lsystems.h src/lsystem/lsystems.cpp
    src/lsystem/plantrenderer.h src/lsystem/plantrenderer.cpp
)

# Lets the app find scenefiles/ no matter which directory it's launched from
target_compile_definitions(${PROJECT_NAME} PRIVATE PROJECT_ROOT="${CMAKE_SOURCE_DIR}")

# GLM: this creates its library and allows you to `#include "glm/..."`
add_subdirectory(glm)

# GLEW: this creates its library and allows you to `#include "GL/glew.h"`
add_library(StaticGLEW STATIC glew/src/glew.c)
include_directories(${PROJECT_NAME} PRIVATE glew/include)

# Specifies libraries to be linked (Qt components, glew, etc)
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt::Core
    Qt::Gui
    Qt::OpenGL
    Qt::OpenGLWidgets
    Qt::Xml
    StaticGLEW
)

# Specifies other files
qt6_add_resources(${PROJECT_NAME} "Resources"
    PREFIX
        "/"
    FILES
        resources/shaders/default.frag
        resources/shaders/default.vert
        resources/shaders/particle.frag
        resources/shaders/particle.vert
        resources/shaders/phong_instanced.vert
        resources/shaders/passthrough.frag
        resources/shaders/texture.vert
        resources/shaders/ascii.frag
        resources/shaders/dog.frag
        resources/shaders/sobel.frag
        resources/shaders/brightpass.frag
        resources/shaders/blur.frag
        resources/shaders/bloomcombine.frag
        resources/shaders/tonemap.frag
        resources/images/ascii_atlas.png
        resources/images/edge_atlas.png
)

# GLEW: this provides support for Windows (including 64-bit)
if (WIN32)
  add_compile_definitions(GLEW_STATIC)
  target_link_libraries(${PROJECT_NAME} PRIVATE
    opengl32
    glu32
  )
endif()

# Set this flag to silence warnings on Windows
if (MSVC OR MSYS OR MINGW)
  set(CMAKE_CXX_FLAGS "-Wno-volatile")
endif()
# Set this flag to silence warnings on MacOS
if (APPLE)
  set(CMAKE_CXX_FLAGS "-Wno-deprecated-volatile")
endif()