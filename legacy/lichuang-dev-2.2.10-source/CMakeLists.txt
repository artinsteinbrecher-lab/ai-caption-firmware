# The following lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.16)

# Add this line to disable the specific warning
add_compile_options(-Wno-missing-field-initializers)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
# "Trim" the build. Include the minimal set of components, main, and anything it depends on.
idf_build_set_property(MINIMAL_BUILD ON)
# Keep managed-component resolution reproducible and usable with the checked-in
# component cache.  Without this, ESP-IDF may re-resolve every dependency when
# a release build starts.
idf_build_set_property(DEPENDENCIES_LOCK dependencies.lock)

set(PROJECT_VER "2.2.10")
project(xiaozhi)
