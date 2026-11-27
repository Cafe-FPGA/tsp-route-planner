cmake_minimum_required(VERSION 3.16)
project(TSP)

set(CMAKE_CXX_STANDARD 17)

# timing is way slower in debug so default to release
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# on windows the exe wouldnt open outside of msys without this
if(MINGW)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static")
endif()

# picks up every .cpp in src/ so nobody has to edit this when they add files
file(GLOB SOURCES CONFIGURE_DEPENDS src/*.cpp)
list(REMOVE_ITEM SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)

add_library(tsp_lib ${SOURCES})
target_include_directories(tsp_lib PUBLIC src)

add_executable(Main src/main.cpp)
target_link_libraries(Main tsp_lib)

# catch2 for the tests
include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.2
)
FetchContent_MakeAvailable(Catch2)

add_executable(Tests test/test.cpp)
target_link_libraries(Tests PRIVATE tsp_lib Catch2::Catch2WithMain)
