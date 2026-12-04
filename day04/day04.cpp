#include "day04.hpp"

namespace day04 {

std::string rainbow = "roygbv";

Input parse(const std::string& inputPath) {
    return readLines(inputPath);
}

bool makesString(const std::string& s, const std::string& base) {
    for (int i = 0; i < s.length(); ++i) {
        if (s[i] != '?' && s[i] != base[i % base.size()]) {
            return false;
        }
    }
    return true;
}

bool fillAndCheck(const std::string& s, std::string& base, int i = 0) {
    if (i == base.length())
        return makesString(s, base);
    if (base[i] == '?') {
        for (char c : rainbow) {
            base[i] = c;
            if (fillAndCheck(s, base, i + 1)) {
                return true;
            }
        }
        base[i] = '?';
        return false;
    } else {
        return fillAndCheck(s, base, i + 1);
    }
}

std::string part1(const Input& input) {
    int ans = 0;
    for (const std::string& s : input) {
        bool found = false;
        for (int i = 0; i + 1 < s.length(); ++i) {
            std::string base = s.substr(0, i + 1);
            if (fillAndCheck(s, base)) {
                found = true;
                ans += base.length();
                break;
            }
        }
        if (!found)
            ans += s.length();
    }
    return std::to_string(ans);
}

std::string part2(const Input& input) {
    std::string s;
    for (const auto& barcode : input)
        s += barcode;
    for (int i = 0; i + 1 < s.length(); ++i) {
        std::string base = s.substr(0, i + 1);
        if (fillAndCheck(s, base))
            return std::to_string(base.length());
    }
    return std::to_string(s.length());
}

}  // namespace day04