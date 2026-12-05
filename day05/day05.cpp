#include "day05.hpp"
#include <regex>
#include <sstream>

namespace day05 {

Input parse(const std::string& inputPath) {
    std::string input = readFile(inputPath);
    std::regex pattern(R"(\[([^\]]*)\])");
    auto begin = std::sregex_iterator(input.begin(), input.end(), pattern);
    auto end = std::sregex_iterator();
    std::vector<std::string> out;
    for (auto it = begin; it != end; ++it)
    {
        std::string step = (*it)[1].str();
        out.push_back(step);
    }
    return out;
}

int pressButton(int display, const std::string& button) {
    if (button[0] == '*') {
        return display * std::stoi(button.substr(1));
    } else if (button[0] == '/') {
        return display / std::stoi(button.substr(1));
    } else if (button.contains("->")) {
        int a = button[0] - '0';
        int b = button[3] - '0';
        int result = 0;
        int place = 1;
        do {
            int digit = display % 10;
            result += (digit == a ? b : digit) * place;
            display /= 10;
            place *= 10;
        } while (display > 0);
        return result;
    } else if (button == "oct") {
        std::stringstream ss;
        ss << std::oct << display;
        return std::stoi(ss.str());
    } else if (button == "bksp") {
        return display / 10;
    } else {
        return display * 10 + std::stoi(button);
    }
}

std::string part1(const Input& input) {
    std::unordered_set<int> seen;
    std::unordered_map<int, int> minPresses;

    auto dfs = [&](this auto&& self, int display, int presses) -> void {
        auto [it, inserted] = minPresses.emplace(display, presses);
        if (!inserted) {
            if (it->second <= presses)
                return;
            it->second = presses;
        }
        seen.insert(display);
        if (presses == 3)
            return;
        for (const std::string& button : input) {
            self(pressButton(display, button), presses + 1);
        }
    };

    dfs(0, 0);
    int ans = 0;
    for (int x : seen)
        ans += x;
    return std::to_string(ans);
}

std::string part2(const Input& input) {
    std::unordered_set<int> seen;
    std::unordered_map<int, int> minPresses;

    auto dfs = [&](this auto&& self, int display, int presses) -> void {
        if (display >= 10000)
            return;
        auto [it, inserted] = minPresses.emplace(display, presses);
        if (!inserted) {
            if (it->second <= presses)
                return;
            it->second = presses;
        }
        seen.insert(display);
        for (const std::string& button : input) {
            self(pressButton(display, button), presses + 1);
        }
    };

    dfs(0, 0);
    int ans = 0;
    for (int x : seen)
        ans += x;
    return std::to_string(ans);
}

}  // namespace day05
