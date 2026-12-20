cmake_minimum_required(VERSION 3.20)
project(RobotNavigation3D LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_DOC OFF CACHE BOOL "" FORCE)
FetchContent_Declare(sfml
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.1
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(sfml)

add_executable(RobotNavigation3D src/main.cpp)
target_link_libraries(RobotNavigation3D PRIVATE sfml-graphics sfml-window sfml-system)
enable_testing()
add_executable(StructureTests tests/structures_test.cpp)
add_test(NAME StructureTests COMMAND StructureTests)
add_executable(SimulationTests tests/simulation_test.cpp)
add_test(NAME SimulationTests COMMAND SimulationTests)
add_executable(ViewTests tests/view_test.cpp)
target_link_libraries(ViewTests PRIVATE sfml-system)
add_test(NAME ViewTests COMMAND ViewTests)
add_executable(FileTests tests/file_test.cpp)
add_test(NAME FileTests COMMAND FileTests)
if(WIN32 AND BUILD_SHARED_LIBS)
    add_custom_command(TARGET RobotNavigation3D POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:sfml-graphics> $<TARGET_FILE:sfml-window>
        $<TARGET_FILE:sfml-system> $<TARGET_FILE_DIR:RobotNavigation3D>)
endif()
