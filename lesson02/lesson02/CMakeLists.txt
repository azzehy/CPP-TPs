# CMakeList.txt : CMake project for lesson02, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (lesson02 "lesson02.cpp" "lesson02.h" "Rectangle.h" "Rectangle.cpp" "Product.h" "Product.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET lesson02 PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
