#include "day02.hpp"

namespace day02 {

std::string pattern = "roygbv";

std::unordered_map<char, int> rainbow = {
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5}
};

Input parse(const std::string& inputPath) {
    return readFile(inputPath);
}

std::string part1(const Input& input) {
    int distance = 0, i = 0;
    for (char c : input) {
        int diff = rainbow[c] - rainbow[pattern[i]];
        distance += diff == 0 ? 6 : ((diff % 6) + 6) % 6;
        i = rainbow[c];
    }
    return std::to_string(distance);
}

std::string part2(const Input& input) {
    std::string sorted = input;
    std::sort(sorted.begin(), sorted.end(), [&](char a, char b) {
        if (a == 'r' && b != 'r')
            return true;
        if (a != 'r' && b == 'r')
            return false;
        return rainbow[a] > rainbow[b];
    });
    return part1(sorted);
}

}  // namespace day02
