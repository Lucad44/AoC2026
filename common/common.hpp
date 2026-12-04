#pragma once

#include <string>
#include <vector>
#include <iostream>
#include <ranges>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>

class Vec2 {
private:
    int x, y;

public:
    Vec2(int x = 0, int y = 0);

    int getX() const;
    int getY() const;

    Vec2 operator+(const Vec2& other) const;
    Vec2 operator-(const Vec2& other) const;

    Vec2 rotate90() const;
};

// Helpers for reading input files.
std::string readFile(const std::string& path);

std::vector<std::string> readLines(const std::string& path);

std::vector<int> intReadLines(const std::string& path);

// Reads a grid of characters; each line becomes a row. Empty lines are skipped.
std::vector<std::vector<char>> readGrid(const std::string& path);

std::vector<std::string> split(const std::string& s, char delim);
