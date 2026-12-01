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

using Part = std::string (*)(const std::string&);

struct Day {
    int number;
    Part part1;
    Part part2;
};

static const Day DAYS[] = {
    {1, day01::part1, day01::part2},
    {2, day02::part1, day02::part2},
    {3, day03::part1, day03::part2},
    {4, day04::part1, day04::part2},
    {5, day05::part1, day05::part2},
    {6, day06::part1, day06::part2},
    {7, day07::part1, day07::part2},
    {8, day08::part1, day08::part2},
    {9, day09::part1, day09::part2},
    {10, day10::part1, day10::part2},
    {11, day11::part1, day11::part2},
    {12, day12::part1, day12::part2},
};

static void runPart(int n, Part part, const std::string& path) {
    try {
        auto start = std::chrono::steady_clock::now();
        std::string result = part(path);
        auto ms = std::chrono::duration<double, std::milli>(
                      std::chrono::steady_clock::now() - start).count();
        if (result.empty())
            std::printf("  Part %d: -\n", n);
        else
            std::printf("  Part %d: %-20s [%8.2f ms]\n", n, result.c_str(), ms);
    } catch (const std::exception& e) {
        std::printf("  Part %d: error: %s\n", n, e.what());
    }
}

static void run(const Day& day, const std::string& inputFile) {
    char dir[8];
    std::snprintf(dir, sizeof dir, "day%02d", day.number);
    std::string path = std::string(AOC_ROOT) + "/" + dir + "/" + inputFile;

    if (!std::filesystem::exists(path) || std::filesystem::is_empty(path)) {
        std::printf("Day %2d: (no input at %s)\n", day.number, path.c_str());
        return;
    }
    std::printf("Day %2d\n", day.number);
    runPart(1, day.part1, path);
    runPart(2, day.part2, path);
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
