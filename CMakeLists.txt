cmake_minimum_required(VERSION 3.16)
project(FlappyBird)

set(CMAKE_CXX_STANDARD 17)

set(SOURCES
    source/main.cpp
    source/Bird.cpp
    source/Pillar.cpp
    source/Walls.cpp
)

add_executable(FlappyBird ${SOURCES})

if(EMSCRIPTEN)
    # Use Emscripten's built-in SFML port
    set_target_properties(FlappyBird PROPERTIES
        SUFFIX ".html"
    )

    target_compile_options(FlappyBird PRIVATE
        -O2
        -sUSE_SFML=1
    )

    target_link_options(FlappyBird PRIVATE
        -sUSE_SFML=1
        -sALLOW_MEMORY_GROWTH=1
        -sASYNCIFY
        # Embed arial.ttf so it's available at runtime
        --embed-file ${CMAKE_SOURCE_DIR}/arial.ttf@arial.ttf
        # Canvas size
        -sINITIAL_MEMORY=67108864
        -O2
    )
else()
    # Desktop fallback — requires SFML installed locally
    find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
    target_link_libraries(FlappyBird sfml-graphics sfml-window sfml-system)
endif()
