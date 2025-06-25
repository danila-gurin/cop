cmake_minimum_required(VERSION 3.10)
project(ShakespeareFetch)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Correct include path for BRIDGES
include_directories(${CMAKE_SOURCE_DIR}/bridges-cxx-3.4.5-arm64-apple-darwin23.6.0/include)
include_directories(/opt/homebrew/include)

# Create executable
add_executable(ShakespeareFetch main.cpp)

# Find libraries with correct paths
find_library(BRIDGES_LIBRARY bridges HINTS ${CMAKE_SOURCE_DIR}/bridges-cxx-3.4.5-arm64-apple-darwin23.6.0/lib)
find_library(CURL_LIBRARY curl HINTS /opt/homebrew/lib)
find_library(JSONCPP_LIBRARY jsoncpp HINTS /opt/homebrew/lib)

# Check if libraries were found
if (NOT BRIDGES_LIBRARY)
    message(FATAL_ERROR "BRIDGES library not found")
endif()
if (NOT CURL_LIBRARY)
    message(FATAL_ERROR "CURL library not found")
endif()
if (NOT JSONCPP_LIBRARY)
    message(FATAL_ERROR "JSONCPP library not found")
endif()

# Link libraries
target_link_libraries(ShakespeareFetch PRIVATE ${BRIDGES_LIBRARY} ${CURL_LIBRARY} ${JSONCPP_LIBRARY})