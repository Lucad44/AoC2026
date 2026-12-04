#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <string>

#include "day01/day01.hpp"
#include "day02/day02.hpp"
#include "day03/day03.hpp"
#include "day04/day04.hpp"
#include "day05/day05.hpp"
#include "day06/day06.hpp"
#include "day07/day07.hpp"
#include "day08/day08.hpp"
#include "day09/day09.hpp"
#include "day10/day10.hpp"
#include "day11/day11.hpp"
#include "day12/day12.hpp"

#ifndef AOC_ROOT
#define AOC_ROOT "."
#endif

using Clock = std::chrono::steady_clock;

static double msSince(Clock::time_point start) {
    return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

template <typename Input>
static void runPart(int n, std::string (*part)(const Input&), const Input& input) {
    try {
        auto start = Clock::now();
        std::string result = part(input);
        double ms = msSince(start);
        if (result.empty())
            std::printf("  Part %d: -\n", n);
        else
            std::printf("  Part %d: %-20s [%8.2f ms]\n", n, result.c_str(), ms);
    } catch (const std::exception& e) {
        std::printf("  Part %d: error: %s\n", n, e.what());
    }
}

// Parses the input once, then hands the result to both parts.
// Templated so every day can pick its own Input type.
template <typename Input,
          Input (*Parse)(const std::string&),
          std::string (*Part1)(const Input&),
          std::string (*Part2)(const Input&)>
static void solve(const std::string& path) {
    Input input;
    try {
        auto start = Clock::now();
        input = Parse(path);
        std::printf("  Parse:  %-20s [%8.2f ms]\n", "", msSince(start));
    } catch (const std::exception& e) {
        std::printf("  Parse:  error: %s\n", e.what());
        return;
    }
    runPart(1, Part1, input);
    runPart(2, Part2, input);
}

#define DAY(n, ns) {n, solve<ns::Input, ns::parse, ns::part1, ns::part2>}

struct Day {
    int number;
    void (*solve)(const std::string& path);
};

static const Day DAYS[] = {
    DAY(1, day01),
    DAY(2, day02),
    DAY(3, day03),
    DAY(4, day04),
    DAY(5, day05),
    DAY(6, day06),
    DAY(7, day07),
    DAY(8, day08),
    DAY(9, day09),
    DAY(10, day10),
    DAY(11, day11),
    DAY(12, day12),
};

static void run(const Day& day, const std::string& inputFile) {
    char dir[8];
    std::snprintf(dir, sizeof dir, "day%02d", day.number);
    std::string path = std::string(AOC_ROOT) + "/" + dir + "/" + inputFile;

    if (!std::filesystem::exists(path) || std::filesystem::is_empty(path)) {
        std::printf("Day %2d: (no input at %s)\n", day.number, path.c_str());
        return;
    }
    std::printf("Day %2d\n", day.number);
    day.solve(path);
}

// Usage: ./aoc              run every day
//        ./aoc 3            run day 3
//        ./aoc 3 test.txt   run day 3 on day03/test.txt
int main(int argc, char** argv) {
    std::string inputFile = argc > 2 ? argv[2] : "input.txt";
    if (argc > 1) {
        int n = std::atoi(argv[1]);
        for (const Day& d : DAYS)
            if (d.number == n) { run(d, inputFile); return 0; }
        std::fprintf(stderr, "Unknown day: %s\n", argv[1]);
        return 1;
    }
    for (const Day& d : DAYS) run(d, inputFile);
    return 0;
}
