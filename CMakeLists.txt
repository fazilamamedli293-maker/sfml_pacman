cmake_minimum_required(VERSION 3.20)
project(sfml-packman)

add_subdirectory(SFML_source)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build static libraries" FORCE)

function(add_sample NAME)

    file(GLOB SAMPLE_SRC "${NAME}/*.cpp" "${NAME}/*.h" "${NAME}/*.c")

    if(NOT SAMPLE_SRC)
        return()
    endif()

    add_executable(${NAME} ${SAMPLE_SRC})
    target_compile_features(${NAME} PUBLIC cxx_std_17)

    find_package(Threads REQUIRED)
    target_link_libraries(${NAME} PRIVATE
            sfml-graphics
            sfml-window
            sfml-system
            Threads::Threads
            ${CMAKE_DL_LIBS}
    )
endfunction()

add_sample(pacman_)

file(COPY res DESTINATION ${CMAKE_BINARY_DIR})
