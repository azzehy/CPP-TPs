# CMakeList.txt : CMake project for TP4_CPP, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (TP4_CPP   "CStack.h" "CStack.cpp" "CPile.h" "CPile.cpp" "CContainer.h" "CContainer.cpp" "CFile.h" "CFile.cpp" "main.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET TP4_CPP PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
