cmake_minimum_required(VERSION 3.16)
project(shmup CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# Detecta cross-compile automaticamente
if(CMAKE_CROSSCOMPILING)
    message(STATUS "Cross-compilando para ${CMAKE_SYSTEM_PROCESSOR}")

    # Aponta diretamente para as libs do sysroot
    set(SDL2_INCLUDE_DIRS    ${CMAKE_SYSROOT}/usr/include/SDL2 ${CMAKE_SYSROOT}/usr/include/aarch64-linux-gnu/SDL2)
    set(SDL2_LIBRARIES       ${CMAKE_SYSROOT}/usr/lib/libSDL2.so)
    set(SDL2_IMAGE_INCLUDE_DIRS ${CMAKE_SYSROOT}/usr/include/SDL2 ${CMAKE_SYSROOT}/usr/include/aarch64-linux-gnu/SDL2)
    set(SDL2_IMAGE_LIBRARIES ${CMAKE_SYSROOT}/usr/lib/libSDL2_image.so)
    set(SDL2_MIXER_INCLUDE_DIRS ${CMAKE_SYSROOT}/usr/include/SDL2 ${CMAKE_SYSROOT}/usr/include/aarch64-linux-gnu/SDL2)
    set(SDL2_MIXER_LIBRARIES ${CMAKE_SYSROOT}/usr/lib/libSDL2_mixer.so)
else()
    message(STATUS "Compilando para host (x86_64)")
    find_package(SDL2 REQUIRED)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SDL2_IMAGE REQUIRED SDL2_image)
    pkg_check_modules(SDL2_MIXER REQUIRED SDL2_mixer)
endif()

add_executable(shmup
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Camera.cpp
    src/TileMap.cpp
    src/ResourceManager.cpp
    src/Projectile.cpp
    src/Enemy.cpp
    src/EntityManager.cpp
    src/HUD.cpp
    src/RaycastRenderer.cpp
)

target_include_directories(shmup PRIVATE
    ${SDL2_INCLUDE_DIRS}
    ${SDL2_IMAGE_INCLUDE_DIRS}
    ${SDL2_MIXER_INCLUDE_DIRS}
)

target_link_libraries(shmup
    ${SDL2_LIBRARIES}
    ${SDL2_IMAGE_LIBRARIES}
    ${SDL2_MIXER_LIBRARIES}
)
