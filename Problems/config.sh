#!/bin/bash
# Central compiler configuration for all problems
# Source this file or modify these values to change compiler across all builds

export CXX="clang++"
export CXXFLAGS="-std=c++11 -Wall -Wextra -g"

# Common alternatives:
# export CXX="g++"
# export CXX="g++-13"
# export CXX="/usr/local/bin/g++-12"
# export CXXFLAGS="-std=c++14 -Wall -Wextra -g -O2"
# export CXXFLAGS="-std=c++17 -Wall -Wextra -g -fsanitize=address"
