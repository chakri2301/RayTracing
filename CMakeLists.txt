cmake_minimum_required(VERSION 4.0.0)
project("RayTracing")
add_executable("main" "main.cpp")
target_link_libraries(main X11)
