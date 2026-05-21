get_filename_component(PACKAGE_PREFIX_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../" ABSOLUTE)
include(CMakeFindDependencyMacro)
find_dependency(common-utils REQUIRED)
if(NOT TARGET signal_filters::signal_filters)
  add_library(signal_filters::signal_filters INTERFACE IMPORTED)
  set_target_properties(signal_filters::signal_filters PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${PACKAGE_PREFIX_DIR}/include")
  target_link_libraries(signal_filters::signal_filters INTERFACE
    common-utils::common-utils
    "${PACKAGE_PREFIX_DIR}/lib/libsignal_filters.a")
endif()
