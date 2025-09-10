#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "ModernTUI::moderntui" for configuration "Release"
set_property(TARGET ModernTUI::moderntui APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(ModernTUI::moderntui PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libmoderntui.a"
  )

list(APPEND _IMPORT_CHECK_TARGETS ModernTUI::moderntui )
list(APPEND _IMPORT_CHECK_FILES_FOR_ModernTUI::moderntui "${_IMPORT_PREFIX}/lib/libmoderntui.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
