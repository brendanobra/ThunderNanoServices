cmake_minimum_required(VERSION 3.15)

project(RustHello)

# Thunder core package
find_package(Thunder REQUIRED)

# Versioning
project_version(1.0.0)

# Module (plugin) name: ThunderRustHello
set(MODULE_NAME ${NAMESPACE}${PROJECT_NAME})
message("Setup ${MODULE_NAME} v${PROJECT_VERSION}")

# Autostart mode exposed as a CMake option
set(PLUGIN_RUSTHELLO_STARTMODE "Activated" CACHE STRING "Automatically start RustHello plugin")

# Thunder plugin deps
find_package(${NAMESPACE}Plugins REQUIRED)
find_package(${NAMESPACE}Definitions REQUIRED)
find_package(CompileSettingsDebug CONFIG REQUIRED)

# Source files
add_library(${MODULE_NAME} SHARED
    RustHello.cpp
    Module.cpp
)

set_target_properties(${MODULE_NAME} PROPERTIES
    CXX_STANDARD 11
    CXX_STANDARD_REQUIRED YES
)

target_include_directories(${MODULE_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

#
# --- RUST LIBRARY LINKING (CONFIGURABLE) ---
#
# User supplies the full path to librust_hello.so:
#   cmake .. -DRUSTHELLO_SO=/path/to/librust_hello.so
#
set(RUSTHELLO_SO ""
    CACHE FILEPATH "Path to the Rust shared library librust_hello.so")

if (NOT RUSTHELLO_SO)
    message(FATAL_ERROR
        "RUSTHELLO_SO is not set.\n"
        "Invoke cmake with: -DRUSTHELLO_SO=/full/path/to/librust_hello.so")
endif()

if (NOT EXISTS "${RUSTHELLO_SO}")
    message(FATAL_ERROR
        "Rust shared lib not found: ${RUSTHELLO_SO}\n"
        "Did you run 'cargo build --release'?")
endif()

#
# Link against Thunder + the Rust .so
#
target_link_libraries(${MODULE_NAME}
    PRIVATE
        CompileSettingsDebug::CompileSettingsDebug
        ${NAMESPACE}Plugins::${NAMESPACE}Plugins
        ${NAMESPACE}Definitions::${NAMESPACE}Definitions
        ${RUSTHELLO_SO}          # <-- IMPORTANT
)

#
# Install the plugin into Thunder's plugin directory
#
install(TARGETS ${MODULE_NAME}
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/${STORAGE_DIRECTORY}/plugins
    COMPONENT ${NAMESPACE}_Runtime
)

#
# Install Rust .so so Thunder can find it via LD_LIBRARY_PATH
#
install(FILES ${RUSTHELLO_SO}
    DESTINATION ${CMAKE_INSTALL_LIBDIR}
    COMPONENT ${NAMESPACE}_Runtime
)

#
# Config generator (ignored in dynamic-config-disabled mode,
# but necessary for future use)
#
write_config()

