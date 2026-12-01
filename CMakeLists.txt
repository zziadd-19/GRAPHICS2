cmake_minimum_required(VERSION 3.16)
project(HauntedHouse LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# ---------------------------------------------------------------------------
# Dependencies. All of them live in external/ and are committed to git, so a
# fresh clone builds with nothing installed beyond a compiler, CMake and Git.
# ---------------------------------------------------------------------------

# GLFW: built from source. The lab 5 template ships a prebuilt glfw3.lib, but
# that binary is MSVC-only, so it would not link under MinGW.
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(external/glfw)

# GLM: header only.
add_subdirectory(external/glm)

# Assimp: only the importers we need, so the first build stays as short as
# possible. Everything else is turned off.
set(BUILD_SHARED_LIBS                        OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_TESTS                       OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS                OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL                           OFF CACHE BOOL "" FORCE)
set(ASSIMP_WARNINGS_AS_ERRORS                OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ZLIB                        ON  CACHE BOOL "" FORCE)
set(ASSIMP_NO_EXPORT                         ON  CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT    OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_OBJ_IMPORTER                ON  CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_FBX_IMPORTER                ON  CACHE BOOL "" FORCE)
add_subdirectory(external/assimp)

# The OpenGL stub the OS ships with. glad fills in the real functions later.
find_package(OpenGL REQUIRED)

# glad: one generated C file (glad 1, OpenGL 4.6 core, from the lab 5 template).
add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

# Dear ImGui: core plus the GLFW and OpenGL3 backends.
# Not from the labs: the project needs on-screen view buttons and a HUD, and no
# lab covers UI drawing.
add_library(imgui STATIC
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/backends/imgui_impl_glfw.cpp
    external/imgui/backends/imgui_impl_opengl3.cpp)
target_include_directories(imgui PUBLIC external/imgui external/imgui/backends)
target_link_libraries(imgui PUBLIC glfw)

# ---------------------------------------------------------------------------
# The game
# ---------------------------------------------------------------------------

file(GLOB_RECURSE SOURCES ${CMAKE_SOURCE_DIR}/src/*.cpp)
add_executable(HauntedHouse ${SOURCES})

target_include_directories(HauntedHouse PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/external/stb)

target_link_libraries(HauntedHouse PRIVATE
    glad
    glfw
    assimp
    imgui
    OpenGL::GL
    glm::glm)

# Absolute paths, so the exe finds its files no matter which folder it runs from.
target_compile_definitions(HauntedHouse PRIVATE
    ASSET_DIR="${CMAKE_SOURCE_DIR}/assets/"
    SHADER_DIR="${CMAKE_SOURCE_DIR}/shaders/")
