cmake_minimum_required(VERSION 3.16)
project(connect-four CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# All the code is in the headers included by Source.cpp.
add_executable(connect-four Source.cpp)
target_link_libraries(connect-four sfml-graphics sfml-window sfml-system)

# The game loads its fonts from the working directory. They are not part of the
# repository (see README); copy them next to the executable if they are present.
foreach(font INVASION2000.TTF gomarice_game_music_love.ttf)
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${font})
        configure_file(${font} ${CMAKE_CURRENT_BINARY_DIR}/${font} COPYONLY)
    else()
        message(WARNING "${font} not found - text will not be shown (see README)")
    endif()
endforeach()
