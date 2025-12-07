cmake_minimum_required(VERSION 3.10)

project(RustHello)

# In ThunderNanoServices, the parent CMakeLists typically already does:
#   find_package(Thunder REQUIRED)
# and sets NAMESPACE, THUNDER_INCLUDE_DIRS, etc.
# So we usually don't need another find_package here.

add_library(${PROJECT_NAME} SHARED
    RustHello.cpp
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${THUNDER_INCLUDE_DIRS}
)

# Link against Thunder core libs and the Rust cdylib
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        ${NAMESPACE}Core       # e.g. ThunderCore
        ${NAMESPACE}Plugins    # e.g. ThunderPlugins
        rust_hello             # our Rust cdylib
)

# Make sure the linker can find librust_hello.so
target_link_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_INSTALL_PREFIX}/lib
)

install(TARGETS ${PROJECT_NAME}
    DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/Thunder/Plugins
)

