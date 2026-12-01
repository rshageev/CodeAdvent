#include "Runner.h"

import std;
import utils;

namespace
{
    auto Solve(auto pred, const std::filesystem::path& input)
    {
        std::vector<std::pair<int, int>> counts;
        counts.resize(1000);
        for (int n = 0; n < 1000; ++n) {
            counts[n] = { n, 0 };
        }
        for (const auto& line : ReadLines(input)) {
            int num = to_int(line);
            counts[num].second++;
        }
        std::erase_if(counts, [](const auto& p) { return p.second == 0; });
        stdr::sort(counts, pred, tuple_get<1>);
        return counts[0].first * counts[1].first * counts[2].first;
    }

    auto Solve_1(const std::filesystem::path& input) {
        return Solve(std::greater{}, input);
    }

    auto Solve_2(const std::filesystem::path& input) {
        return Solve(std::less{}, input);
    }

    REGISTER_SOLUTION(2026, 1, 1, Solve_1);
    REGISTER_SOLUTION(2026, 1, 2, Solve_2);
}
