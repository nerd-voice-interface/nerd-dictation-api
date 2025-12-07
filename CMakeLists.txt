cmake_minimum_required(VERSION 3.14)
project(nerd-dictation-api VERSION 1.0.0 LANGUAGES C)

# Header-only library
add_library(nerd-dictation-api INTERFACE)

target_include_directories(nerd-dictation-api INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Installation
install(DIRECTORY include/nerd_dictation
    DESTINATION include
)

install(TARGETS nerd-dictation-api
    EXPORT nerd-dictation-api-targets
)

install(EXPORT nerd-dictation-api-targets
    FILE nerd-dictation-api-config.cmake
    NAMESPACE nerd-dictation::
    DESTINATION lib/cmake/nerd-dictation-api
)
