cmake_minimum_required(VERSION 3.5)

project(Calculator_CMake LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Calculator_CMake 
   MyException.h
   Variable.h
   Token.h
   Function.h
   Token_Stream.h
   
   Function.cpp
   main.cpp
   Token_Stream.cpp
   Symbol_table.h
   Symbol_table.cpp)

include(GNUInstallDirs)
install(TARGETS Calculator_CMake
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
