# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/dubearck/mipt-c++-3sem/Контест_3/Project/build/_deps/sfml-src"
  "/home/dubearck/mipt-c++-3sem/Контест_3/Project/build/_deps/sfml-build"
  "/home/dubearck/mipt-c++-3sem/Контест_3/Project/build/_deps/sfml-subbuild/sfml-populate-prefix"
  "/home/dubearck/mipt-c++-3sem/Контест_3/Project/build/_deps/sfml-subbuild/sfml-populate-prefix/tmp"
  "/home/dubearck/mipt-c++-3sem/Контест_3/Project/build/_deps/sfml-subbuild/sfml-populate-prefix/src/sfml-populate-stamp"
  "/home/dubearck/mipt-c++-3sem/Контест_3/Project/build/_deps/sfml-subbuild/sfml-populate-prefix/src"
  "/home/dubearck/mipt-c++-3sem/Контест_3/Project/build/_deps/sfml-subbuild/sfml-populate-prefix/src/sfml-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/dubearck/mipt-c++-3sem/Контест_3/Project/build/_deps/sfml-subbuild/sfml-populate-prefix/src/sfml-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/dubearck/mipt-c++-3sem/Контест_3/Project/build/_deps/sfml-subbuild/sfml-populate-prefix/src/sfml-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
