cmake_minimum_required(VERSION 3.15)

project(RustHello)

find_package(Thunder)

project_version(1.0.0)

# MODULE_NAME is what ends up as the plugin library name, e.g. libWPEFrameworkRustHello.so
set(MODULE_NAME ${NAMESPACE}${PROJECT_NAME})

message("Setup ${MODULE_NAME} v${PROJECT_VERSION}")

# Optional: plugin start mode knob, same style as Dictionary
set(PLUGIN_RUSTHELLO_STARTMODE "Activated" CACHE STRING "Automatically start RustHello plugin")

# These packages match the Dictionary plugin pattern
find_package(${NAMESPACE}Plugins REQUIRED)
find_package(${NAMESPACE}Definitions REQUIRED)
find_package(CompileSettingsDebug CONFIG REQUIRED)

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

# Link against the same Thunder/WPE bits as Dictionary
target_link_libraries(${MODULE_NAME}
    PRIVATE
        CompileSettingsDebug::CompileSettingsDebug
        ${NAMESPACE}Plugins::${NAMESPACE}Plugins
        ${NAMESPACE}Definitions::${NAMESPACE}Definitions
        # Add your Rust static lib when you're ready, for example:
        # ${RUSTHELLO_LIB_DIR}/librust_hello.a
)

install(TARGETS ${MODULE_NAME}
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/${STORAGE_DIRECTORY}/plugins
    COMPONENT ${NAMESPACE}_Runtime
)

# Generate the plugin config JSON etc. (same macro used by other NanoServices)
write_config()

