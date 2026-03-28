add_library(argparser ArgParser.cpp ArgParser.hpp)

target_include_directories(argparser PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_library(argparser::argparser ALIAS argparser)
