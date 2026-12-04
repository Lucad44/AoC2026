#include "day03.hpp"

namespace day03 {

Input parse(const std::string& inputPath) {
    return readGrid(inputPath);
}

std::string part1(const Input& input) {
    const size_t m = input.size(), n = input[0].size();
    int squares = 0;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (input[i][j] == '.') 
                continue;
            for (int ki = i + 1, kj = j + 1; ki < m && kj < n; ++ki, ++kj) {
                if (input[ki][j] == '#' && input[i][kj] == '#' && input[ki][kj] == '#')
                    squares++;
            }
        }
    }
    return std::to_string(squares);
}

std::string part2(const Input& input) {
    const size_t m = input.size(), n = input[0].size();
    int squares = 0;
    for (int ai = 0; ai < m; ++ai) {
        for (int aj = 0; aj < n; ++aj) {
            if (input[ai][aj] == '.')
                continue;
            for (int bi = ai; bi < m; ++bi) {
                for (int bj = aj + 1; bj < n; ++bj) {
                    if (input[bi][bj] == '.')
                        continue;
                    Vec2 A = Vec2(ai, aj);
                    Vec2 B = Vec2(bi, bj);
                    Vec2 u = B - A;
                    Vec2 v = u.rotate90();
                    Vec2 C = A + u + v;
                    Vec2 D = A + v;
                    int ci = C.getX(), cj = C.getY();
                    int di = D.getX(), dj = D.getY();
                    if (ci < 0 || ci >= m || cj < 0 || cj >= n ||
                        di < 0 || di >= m || dj < 0 || dj >= n) continue;
                    if (input[ci][cj] == '#' && input[di][dj] == '#')
                        squares++;
                }
            }
        }
    }
    return std::to_string(squares);
}

}  // namespace day03
