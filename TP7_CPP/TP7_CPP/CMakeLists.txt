# CMakeList.txt : CMake project for TP7_CPP, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (TP7_CPP "main.cpp" "FileHandling.hpp" "FileHandling.cpp" "ExtractWrods.h" "CIndex.h")
# Copie le dossier textes a cote de l'executable, la ou le programme s'execute
file(COPY "${CMAKE_SOURCE_DIR}/textes" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")
if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET TP7_CPP PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
