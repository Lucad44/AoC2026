#include "day01.hpp"
#include <unordered_map>

namespace day01 {

std::string part1(const std::string& inputPath) {
    auto lines = intReadLines(inputPath);
    std::unordered_map<int, int> counter_map;
    for (int x : lines) {
        counter_map[x]++;
    }
    std::vector<std::pair<int, int>> counter(counter_map.begin(), counter_map.end());
    sort(counter.begin(), counter.end(), [&](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    int p = counter[0].first * counter[1].first * counter[2].first;
    return std::to_string(p);
}

std::string part2(const std::string& inputPath) {
    auto lines = intReadLines(inputPath);
    std::unordered_map<int, int> counter_map;
    for (int x : lines) {
        counter_map[x]++;
    }
    std::vector<std::pair<int, int>> counter(counter_map.begin(), counter_map.end());
    sort(counter.begin(), counter.end(), [&](const auto& a, const auto& b) {
        return a.second < b.second;
    });
    int p = counter[0].first * counter[1].first * counter[2].first;
    return std::to_string(p);
}

}  // namespace day01
