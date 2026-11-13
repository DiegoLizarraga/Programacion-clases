cmake_minimum_required(VERSION 3.16)
project(tc2038_hull_lab CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)   # timings are meaningless without optimizations
endif()
find_package(CGAL REQUIRED)

add_library(hull hull.cpp)
add_executable(hull_main main_hull.cpp)
target_link_libraries(hull_main hull)
add_executable(app app.cpp)
target_link_libraries(app hull)

# Pregunta 5b: calipers_check reutiliza las funciones de app.cpp; aqui app.cpp se compila
# otra vez con su main renombrado para que no choque con el main de calipers_check.cpp
add_library(orchard_functions OBJECT app.cpp)
target_compile_definitions(orchard_functions PRIVATE main=orchardMain)
add_executable(calipers_check calipers_check.cpp $<TARGET_OBJECTS:orchard_functions>)
target_link_libraries(calipers_check hull)

add_executable(cgal_hello cgal_hello.cpp)
target_link_libraries(cgal_hello CGAL::CGAL)
add_executable(stress stress.cpp)
target_link_libraries(stress hull CGAL::CGAL)
add_executable(bench bench.cpp)
target_link_libraries(bench hull CGAL::CGAL)
add_executable(robust robust.cpp)
target_link_libraries(robust CGAL::CGAL)
add_executable(hull3d hull3d.cpp)
target_link_libraries(hull3d CGAL::CGAL)
