cmake_minimum_required(VERSION 3.28)
project(CMakeSFMLProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)   
set(CMAKE_CXX_EXTENSIONS OFF)
         
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(FONT_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/KeepSinging-ao1K.ttf")
set(FONT_DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/bin/Debug/Resources/font")
file(MAKE_DIRECTORY ${FONT_DESTINATION})

configure_file(${FONT_SOURCE} ${FONT_DESTINATION}/KeepSinging-ao1K.ttf COPYONLY)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.1
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)
    
add_executable( main 
                src/main.cpp
                src/Game.cpp
                src/GamePiece.cpp
                src/AI.cpp
                src/GameLogic.cpp
                src/Utility.cpp
            )
target_include_directories(main PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(main PRIVATE SFML::Graphics)

enable_testing()

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(
    TicTacToe_tests
    tests/TestGameLogic.cpp
    tests/TestAI.cpp
    src/GameLogic.cpp
    src/GamePiece.cpp
    src/AI.cpp
)
target_include_directories(TicTacToe_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

target_link_libraries(
    TicTacToe_tests
    PRIVATE
    gtest_main
    SFML::Graphics
)

include(GoogleTest)
gtest_discover_tests(TicTacToe_tests)
