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

# Hand-crafted Config.cmake with INTERFACE IMPORTED
install(TARGETS signal_filters ARCHIVE DESTINATION lib)
install(DIRECTORY include/signal_filters/ DESTINATION include/signal_filters)
install(FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/signal-filtersConfig.cmake
    DESTINATION lib/cmake/signal-filters)

enable_testing()
add_subdirectory(tests)
