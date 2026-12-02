#include "Runner.h"

import std;
import utils;

namespace
{
    constexpr std::string_view waypoints = "roygbvroygbv";

    auto Solve_1(const std::filesystem::path& input)
    {
        size_t dist = 0;
        size_t current = 0;
        for (char ch : ReadText(input)) {
            size_t next = waypoints.find(ch, current + 1);
            dist += (next - current);
            current = next % 6;
        }
        return dist;
    }

    auto Solve_2(const std::filesystem::path& input)
    {
        const std::string prog = ReadText(input);
        std::unordered_map<char, int> counts;
        for (char ch : prog) {
            counts[ch]++;
        }

        size_t total_dist = 0;
        size_t current = 0;
        for (size_t i = 0; i < prog.size(); ++i)
        {
            for (size_t dist = 6; dist > 0; --dist) {
                size_t next = current + dist;
                char next_ch = waypoints[next];           
                auto& count = counts[next_ch];
                if (count > 0) {
                    current = next % 6;
                    total_dist += dist;
                    --count;
                    break;
                }
            }
        }

        return total_dist;
    }

    REGISTER_SOLUTION(2026, 2, 1, Solve_1);
    REGISTER_SOLUTION(2026, 2, 2, Solve_2);
}
