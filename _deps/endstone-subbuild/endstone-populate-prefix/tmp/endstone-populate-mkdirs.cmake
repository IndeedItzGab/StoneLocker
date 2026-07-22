# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "/home/lenovo/Desktop/Programming Stuff/cpp-example-plugin/_deps/endstone-src")
  file(MAKE_DIRECTORY "/home/lenovo/Desktop/Programming Stuff/cpp-example-plugin/_deps/endstone-src")
endif()
file(MAKE_DIRECTORY
  "/home/lenovo/Desktop/Programming Stuff/cpp-example-plugin/_deps/endstone-build"
  "/home/lenovo/Desktop/Programming Stuff/cpp-example-plugin/_deps/endstone-subbuild/endstone-populate-prefix"
  "/home/lenovo/Desktop/Programming Stuff/cpp-example-plugin/_deps/endstone-subbuild/endstone-populate-prefix/tmp"
  "/home/lenovo/Desktop/Programming Stuff/cpp-example-plugin/_deps/endstone-subbuild/endstone-populate-prefix/src/endstone-populate-stamp"
  "/home/lenovo/Desktop/Programming Stuff/cpp-example-plugin/_deps/endstone-subbuild/endstone-populate-prefix/src"
  "/home/lenovo/Desktop/Programming Stuff/cpp-example-plugin/_deps/endstone-subbuild/endstone-populate-prefix/src/endstone-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/lenovo/Desktop/Programming Stuff/cpp-example-plugin/_deps/endstone-subbuild/endstone-populate-prefix/src/endstone-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/lenovo/Desktop/Programming Stuff/cpp-example-plugin/_deps/endstone-subbuild/endstone-populate-prefix/src/endstone-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
