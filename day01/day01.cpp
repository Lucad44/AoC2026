#include "day01.hpp"

namespace day01 {

Input parse(const std::string& inputPath) {
    return intReadLines(inputPath);
}

std::string part1(const Input& input) {
    std::unordered_map<int, int> counter_map;
    for (int x : input) {
        counter_map[x]++;
    }
    std::vector<std::pair<int, int>> counter(counter_map.begin(), counter_map.end());
    sort(counter.begin(), counter.end(), [&](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    int p = counter[0].first * counter[1].first * counter[2].first;
    return std::to_string(p);
}

std::string part2(const Input& input) {
    std::unordered_map<int, int> counter_map;
    for (int x : input) {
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
