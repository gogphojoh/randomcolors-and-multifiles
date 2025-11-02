cmake_minimum_required(VERSION 3.16)
project(randomcolors_and_multifiles C)

set(CMAKE_C_STANDARD 11)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

# SDL source is inside vendored/SDL
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
add_subdirectory(vendored/SDL3_image EXCLUDE_FROM_ALL)


# Your executable
add_executable(randomcolors_and_multifiles main.c)

# Link SDL
target_link_libraries(randomcolors_and_multifiles PRIVATE SDL3::SDL3 SDL3_image::SDL3_image)