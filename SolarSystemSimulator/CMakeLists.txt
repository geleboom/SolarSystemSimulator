cmake_minimum_required(VERSION 3.20)
project(SolarSystemSimulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)
find_package(GLEW REQUIRED)
find_package(glm CONFIG REQUIRED)

add_executable(SolarSystemSimulator
    src/main.cpp
    src/Planet.cpp
    src/Camera.cpp
    src/Mesh.cpp
    src/Lighting.cpp
    src/Texture.cpp
    src/Algorithms2D.cpp
    src/SolarSystem.cpp
    src/Interface.cpp
)

target_include_directories(SolarSystemSimulator PRIVATE include)

if(TARGET GLUT::GLUT)
    set(FREEGLUT_TARGET GLUT::GLUT)
else()
    set(FREEGLUT_TARGET ${GLUT_LIBRARIES})
    target_include_directories(SolarSystemSimulator PRIVATE ${GLUT_INCLUDE_DIRS})
endif()

if(TARGET GLEW::GLEW)
    set(GLEW_TARGET GLEW::GLEW)
else()
    set(GLEW_TARGET ${GLEW_LIBRARIES})
    target_include_directories(SolarSystemSimulator PRIVATE ${GLEW_INCLUDE_DIRS})
endif()

if(TARGET glm::glm)
    set(GLM_TARGET glm::glm)
else()
    set(GLM_TARGET glm)
endif()

target_link_libraries(SolarSystemSimulator PRIVATE
    OpenGL::GL
    OpenGL::GLU
    ${FREEGLUT_TARGET}
    ${GLEW_TARGET}
    ${GLM_TARGET}
)

target_compile_definitions(SolarSystemSimulator PRIVATE
    SOLAR_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/textures"
)

if(MSVC)
    target_compile_options(SolarSystemSimulator PRIVATE /W4 /permissive-)
else()
    target_compile_options(SolarSystemSimulator PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_custom_command(TARGET SolarSystemSimulator POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/textures"
        "$<TARGET_FILE_DIR:SolarSystemSimulator>/textures"
)
