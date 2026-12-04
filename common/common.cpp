#include "common.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

Vec2::Vec2(int x, int y) : x(x), y(y) {}

int Vec2::getX() const {
    return x;
}

int Vec2::getY() const {
    return y;
}

Vec2 Vec2::operator+(const Vec2& other) const {
    return Vec2(this->x + other.x, this->y + other.y);
}

Vec2 Vec2::operator-(const Vec2& other) const {
    return Vec2(this->x - other.x, this->y - other.y);
}

Vec2 Vec2::rotate90() const {
    return Vec2(-y, x);
}

std::string readFile(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("cannot open " + path);
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

std::vector<std::string> readLines(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("cannot open " + path);
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(line);
    }
    return lines;
}

std::vector<int> intReadLines(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("cannot open " + path);
    std::vector<int> lines;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(std::stoi(line));
    }
    return lines;
}

std::vector<std::vector<char>> readGrid(const std::string& path) {
    std::vector<std::vector<char>> grid;
    for (const auto& line : readLines(path)) {
        if (line.empty()) continue;
        grid.emplace_back(line.begin(), line.end());
    }
    return grid;
}

std::vector<std::string> split(const std::string& s, char delim) {
    std::vector<std::string> out;
    std::string cur;
    std::istringstream ss(s);
    while (std::getline(ss, cur, delim)) out.push_back(cur);
    return out;
}
