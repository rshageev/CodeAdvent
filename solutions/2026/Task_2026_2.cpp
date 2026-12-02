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
        std::string prog = ReadText(input);

        std::unordered_map<char, int> counts;
        for (char ch : ReadText(input)) {
            counts[ch]++;
        }

        size_t total_dist = 0;
        size_t current = 0;
        for (size_t i = 0; i < prog.size(); ++i)
        {
            auto best_itr = counts.begin();
            size_t best_dist = 0;
            for (auto itr = counts.begin(); itr != counts.end(); ++itr)
            {
                size_t next = waypoints.find(itr->first, current + 1);
                size_t dist = (next - current);
                if (dist > best_dist) {
                    best_itr = itr;
                    best_dist = dist;
                }
            }

            current = (current + best_dist) % 6;
            if (--best_itr->second == 0) {
                counts.erase(best_itr);
            }
            total_dist += best_dist;
        }

        return total_dist;
    }

    REGISTER_SOLUTION(2026, 2, 1, Solve_1);
    REGISTER_SOLUTION(2026, 2, 2, Solve_2);
}
