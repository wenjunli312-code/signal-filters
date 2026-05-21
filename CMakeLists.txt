cmake_minimum_required(VERSION 3.16)
project(signal-filters VERSION 1.0.0)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(common-utils REQUIRED)
add_library(signal_filters STATIC src/moving_average.cpp)
target_include_directories(signal_filters PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)
target_link_libraries(signal_filters PUBLIC common-utils::common-utils)

include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/signal-filtersConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY AnyNewerVersion
)

install(TARGETS signal_filters
    EXPORT signal-filtersTargets
    ARCHIVE DESTINATION lib)
install(EXPORT signal-filtersTargets
    FILE signal-filtersTargets.cmake
    NAMESPACE signal-filters::
    DESTINATION lib/cmake/signal-filters)
install(DIRECTORY include/signal_filters/ DESTINATION include/signal_filters)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/signal-filtersConfigVersion.cmake
    DESTINATION lib/cmake/signal-filters)

# Tests
enable_testing()
add_subdirectory(tests)
