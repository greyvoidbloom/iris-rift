cmake_minimum_required(VERSION 3.16)
project(rift)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
    GIT_TAG main
)
FetchContent_MakeAvailable(ftxui)

file (GLOB_RECURSE SOURCES "src/*.cpp")
# --- my executables ---
add_executable(rift ${SOURCES})   

# --- library linking ---
target_link_libraries(rift
    PRIVATE
        ftxui::screen
        ftxui::dom
        ftxui::component
)