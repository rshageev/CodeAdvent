#include "Runner.h"

import std;
import utils;

namespace
{
    auto LoadData(const std::filesystem::path& input, size_t start_offset = 0)
    {
        auto lines = ReadLines(input);
        std::string seed = lines[0].substr(6);
        size_t start = to_uint64(lines[1].substr(16));
        size_t len = to_uint64(lines[2].substr(17));
        return std::tuple(seed, start + start_offset - 1, len);
    }

    std::string Extend(std::string_view str, size_t step)
    {
        std::string result(str);
        std::string_view sub = str.substr(step, step + 1);
        std::reverse_copy(sub.begin(), sub.end(), std::back_inserter(result));
        return result;
    }

    auto Solve_1(const std::filesystem::path& input)
    {
        auto [seed, start, len] = LoadData(input);
        size_t req_len = start + len;
        std::string str = seed;
        size_t step = 0;
        while (str.size() < req_len) {
            str = Extend(str, step++);
        }
        return str.substr(start, len);
    }

    char FindChar(std::string_view seed, size_t n)
    {
        while (n > seed.size())
        {
            // at which step nth character was generated
            size_t chars_added = n - seed.size(); 
            size_t step = std::ceil((std::sqrt(8.0 * chars_added + 1.0) - 1.0) / 2.0);
            // length of the string at this step
            size_t total_len = seed.size() + step * (step + 1) / 2;
            // nth character was at this position in the copied portion of the string (at the destination)
            size_t n_rel = n - (total_len - step);
            // we copied this portion from [step, step + step] range in reverse, so this character
            // was copied from this position
            size_t n_prev = 2 * step - n_rel;

            n = n_prev;
        }

        return seed[n - 1];
    }

    auto Solve_2(const std::filesystem::path& input)
    {
        auto [seed, start, len] = LoadData(input, 100'000'000'000'000);

        std::string pass;
        for (size_t i = 0; i < len; ++i) {
            pass.push_back(FindChar(seed, start + i + 1));
        }
        return pass;
    }

    REGISTER_SOLUTION(2026, 8, 1, Solve_1);
    REGISTER_SOLUTION(2026, 8, 2, Solve_2);
}
