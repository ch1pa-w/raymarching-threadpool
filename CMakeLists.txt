cmake_minimum_required(VERSION 3.25)
project(raymarching_threadpool LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

find_package(Threads REQUIRED)

include(FetchContent)

option(GLFW_BUILD_DOCS "" OFF)
option(GLFW_BUILD_TESTS "" OFF)
option(GLFW_BUILD_EXAMPLES "" OFF)
option(GLFW_INSTALL "" OFF)
option(GLM_BUILD_LIBRARY "" OFF)
option(GLM_BUILD_TESTS "" OFF)

FetchContent_Declare(glfw
  URL    https://github.com/glfw/glfw/releases/download/3.4/glfw-3.4.zip
  SYSTEM)
FetchContent_Declare(glm
  URL    https://github.com/g-truc/glm/archive/refs/tags/1.0.1.tar.gz
  SYSTEM)
FetchContent_MakeAvailable(glfw glm)

add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad SYSTEM PUBLIC external/glad/include)
target_link_libraries(glad PUBLIC ${CMAKE_DL_LIBS})

add_library(raymarch_core STATIC
  src/Scene.cpp
  src/SceneObjects.cpp
  src/Render.cpp
  src/Tasks.cpp
  src/ThreadPool.cpp)
target_include_directories(raymarch_core PUBLIC include)
target_link_libraries(raymarch_core PUBLIC glm::glm Threads::Threads)

add_executable(raymarching
  src/main.cpp
  src/RayMarchingApp.cpp
  src/Presenter.cpp)
target_link_libraries(raymarching PRIVATE raymarch_core glad glfw)
