# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "src/CMakeFiles/VlinuxThemeManager_autogen.dir/AutogenUsed.txt"
  "src/CMakeFiles/VlinuxThemeManager_autogen.dir/ParseCache.txt"
  "src/VlinuxThemeManager_autogen"
  )
endif()
