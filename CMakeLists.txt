cmake_minimum_required(VERSION 3.21)

project(ProjectWorld LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT SFML_DIR AND DEFINED ENV{SFML_DIR})
    set(SFML_DIR "$ENV{SFML_DIR}")
endif()

if(SFML_DIR)
    cmake_path(NORMAL_PATH SFML_DIR)
    if(EXISTS "${SFML_DIR}/SFMLConfig.cmake")
        # SFML_DIR already points to the directory containing SFMLConfig.cmake.
    elseif(EXISTS "${SFML_DIR}/SFML/SFMLConfig.cmake")
        set(SFML_DIR "${SFML_DIR}/SFML")
    elseif(EXISTS "${SFML_DIR}/lib/cmake/SFML/SFMLConfig.cmake")
        set(SFML_DIR "${SFML_DIR}/lib/cmake/SFML")
    endif()
endif()

foreach(_project_sfml_prefix
    "${CMAKE_CURRENT_SOURCE_DIR}/SFML"
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/SFML"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/SFML")
    if(IS_DIRECTORY "${_project_sfml_prefix}")
        list(PREPEND CMAKE_PREFIX_PATH "${_project_sfml_prefix}")
    endif()
endforeach()

find_package(SFML 3 REQUIRED COMPONENTS Graphics)

file(GLOB_RECURSE PROJECTWORLD_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
add_executable(ProjectWorld ${PROJECTWORLD_SOURCES})
target_include_directories(ProjectWorld PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(ProjectWorld PRIVATE SFML::Graphics)

set_target_properties(ProjectWorld PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_SOURCE_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${CMAKE_SOURCE_DIR}"
)

if(WIN32)
    add_custom_command(TARGET ProjectWorld POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:ProjectWorld>
            $<TARGET_FILE_DIR:ProjectWorld>
        COMMAND_EXPAND_LISTS
    )
endif()

