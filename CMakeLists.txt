cmake_minimum_required(VERSION 3.20)
project(Cpp_algorithms LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
if(NOT MSVC)
  add_compile_options(-Wall -Wextra)
  if(SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
  endif()
endif()

enable_testing()

# add_program(<name> <source> <sample>): builds the program and tests it on
# tests/samples/<sample>.in against tests/samples/<sample>.out.
function(add_program name source sample)
  add_executable(${name} ${source})
  add_test(NAME ${name}
    COMMAND ${CMAKE_COMMAND}
      -DPROGRAM=$<TARGET_FILE:${name}>
      -DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/tests/samples/${sample}.in
      -DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/tests/samples/${sample}.out
      -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/run_sample.cmake)
endfunction()

add_program(prim src/graphs/prim.cpp prim)
add_program(dijkstra src/graphs/dijkstra.cpp dijkstra)
add_program(kruskal src/graphs/kruskal.cpp kruskal)
add_program(count_inversions src/divide-and-conquer/count_inversions.cpp count_inversions)
add_program(closest_pair src/divide-and-conquer/closest_pair.cpp closest_pair)
add_program(disjoint_sets src/data-structures/disjoint_sets.cpp disjoint_sets)
add_program(array_demo src/data-structures/array.cpp array)
add_program(array_and_heap src/data-structures/array_and_heap.cpp array_and_heap)
add_program(knapsack src/dynamic-programming/knapsack.cpp knapsack)
add_program(matrix_chain src/dynamic-programming/matrix_chain.cpp matrix_chain)
add_program(edit_distance src/dynamic-programming/edit_distance.cpp edit_distance)
add_program(knapsack_branch_bound src/backtracking/knapsack_branch_bound.cpp knapsack)
add_program(permutations src/backtracking/permutations.cpp permutations)
add_program(eight_queens src/backtracking/eight_queens.cpp eight_queens)
