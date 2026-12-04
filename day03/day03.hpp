#pragma once

#include "common.hpp"

namespace day03 {
// parse() reads the input file once; its result is passed to both parts.
// Each part returns its answer as a string (use std::to_string for numbers).
// Return an empty string while a part is unsolved.
using Input = std::vector<std::vector<char>>;

Input parse(const std::string& inputPath);
std::string part1(const Input& input);
std::string part2(const Input& input);
}
