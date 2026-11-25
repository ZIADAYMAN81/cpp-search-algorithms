cmake_minimum_required(VERSION 3.16)
project(cpp_search_algorithms LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
  add_compile_options(/W4 /permissive-)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(search src/nqueens.cpp src/race_game.cpp)
target_include_directories(search PUBLIC include)

add_executable(nqueens apps/nqueens_cli.cpp)
target_link_libraries(nqueens PRIVATE search)

add_executable(race_game apps/race_game_cli.cpp)
target_link_libraries(race_game PRIVATE search)

enable_testing()
add_executable(tests tests/tests.cpp)
target_link_libraries(tests PRIVATE search)
add_test(NAME tests COMMAND tests)
