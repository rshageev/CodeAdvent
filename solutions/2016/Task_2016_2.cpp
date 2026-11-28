#include "Runner.h"

import std;
import utils;

namespace
{
    const Array2D<char> Pad1 = Array2DFromString("123\n456\n789");
    const Array2D<char> Pad2 = Array2DFromString("**1**\n*234*\n56789\n*ABC*\n**D**");

    Point ProcessLine(Point pos, std::string_view line, const Array2D<char>& pad)
    {
        for (char ch : line) {
            auto dir = CharToDir(ch, "LRUD");
            auto pos2 = MovePoint(pos, dir);
            if (Contains(pad.Area(), pos2) && pad[pos2] != '*') {
                pos = pos2;
            }
        }
        return pos;
    }

    std::string Solve(Point start_pos, const Array2D<char>& keypad, const std::filesystem::path& input)
    {
        std::string result;
        Point pos{ 1, 1 };
        for (const auto& line : ReadLines(input)) {
            pos = ProcessLine(pos, line, keypad);
            result.push_back(keypad[pos]);
        }
        return result;
    }

	REGISTER_SOLUTION(2016, 2, 1, std::bind_front(Solve, Point(1, 1), Pad1));
	REGISTER_SOLUTION(2016, 2, 2, std::bind_front(Solve, Point(0, 2), Pad2));
}