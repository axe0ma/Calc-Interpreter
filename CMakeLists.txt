cmake_minimum_required( VERSION 4.4.0 )
project(calc)

set(CMAKE_CXX_STANDARD 23)

file( GLOB cppfiles CONFIGURE_DEPENDS
    "*.cpp"
)
add_executable( ${PROJECT_NAME} 
    src/main.cpp

    src/lexer.cpp
    src/parser.cpp
    src/interpreter.cpp
)


#for g++ from MinGW
target_link_libraries( ${PROJECT_NAME} PRIVATE "-lstdc++exp" )
