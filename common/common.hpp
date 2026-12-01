#pragma once

#include <string>
#include <vector>
#include <iostream>
#include <ranges>
#include <algorithm>

// Helpers for reading input files.
std::string readFile(const std::string& path);

std::vector<std::string> readLines(const std::string& path);

std::vector<int> intReadLines(const std::string& path);

std::vector<std::string> split(const std::string& s, char delim);
