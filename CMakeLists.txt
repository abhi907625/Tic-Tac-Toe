cmake_minimum_required(VERSION 3.28)
project(CMakeSFMLProject LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Specify the source directory for the font file
set(FONT_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/KeepSinging-ao1K.ttf")

# Specify the destination directory in the build folder
set(FONT_DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/bin/Debug/Resources/font")

# Create the font directory in the build folder
file(MAKE_DIRECTORY ${FONT_DESTINATION})

# Copy the font file to the build directory
configure_file(${FONT_SOURCE} ${FONT_DESTINATION}/KeepSinging-ao1K.ttf COPYONLY)


include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.1
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(main src/main.cpp)
target_compile_features(main PRIVATE cxx_std_17)
target_link_libraries(main PRIVATE SFML::Graphics)