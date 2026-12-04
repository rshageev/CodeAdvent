#include "Runner.h"

import std;
import utils;

namespace
{
    bool IsNPeriodic(std::string_view code, size_t n)
    {
        for (size_t off = 0; off < n; ++off) {
            char color = '?';
            for (char ch : code | stdv::drop(off) | stdv::stride(n)) {
                if (ch != '?') {
                    if (color == '?')
                        color = ch;
                    if (color != ch)
                        return false;
                }
            }
        }
        return true;
    }

    constexpr size_t MinPeriod(std::string_view code)
    {
        for (size_t n = 1; n < code.size(); ++n) {
            if (IsNPeriodic(code, n))
                return n;
        }
        return code.size();
    }

    auto Solve_1(const std::filesystem::path& input)
    {
        size_t total = 0;
        for (const auto& line : ReadLines(input)) {
            total += MinPeriod(line);
        }
        return total;
    }

    auto Solve_2(const std::filesystem::path& input)
    {
        auto code = ReadText(input);
        std::erase(code, '\n');
        return MinPeriod(code);
    }

    REGISTER_SOLUTION(2026, 4, 1, Solve_1);
    REGISTER_SOLUTION(2026, 4, 2, Solve_2);
}
