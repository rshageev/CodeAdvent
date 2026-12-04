#include "Runner.h"

import std;
import utils;

namespace
{
    bool HasSquare(const Array2D<char>& map, Point base, Point side)
    {
        const Point vs[] = {
            base,
            base + side,
            { base.x + side.y, base.y - side.x },
            { base.x + side.x + side.y, base.y + side.y - side.x }
        };
        return stdr::all_of(vs, [&](Point v) { return map.Contains(v) && map[v] == '#'; });
    }

    auto Solve_1(const std::filesystem::path& input)
    {
        const auto map = ReadArray2D(input);

        int count = 0;
        for (Point pt : to_cell_coords(map)) {
            for (int sz = 1; sz < map.Width() - pt.x; ++sz) {
                Point side(0, sz);
                if (HasSquare(map, pt, side)) {
                    ++count;
                }
            }
        }
        return count;
    }

    auto Solve_2(const std::filesystem::path& input)
    {
        const auto map = ReadArray2D(input);
        
        int count = 0;
        for (Point pt : to_cell_coords(map)) {
            Rect r{ pt.x, pt.y + 1, map.Width() - pt.x, map.Height() - pt.y };
            for (Point pt2 : to_cell_coords(r)) {
                Point side = pt2 - pt;
                if (HasSquare(map, pt, side)) {
                    ++count;
                }
            }
        }
        return count;
    }

    REGISTER_SOLUTION(2026, 3, 1, Solve_1);
    REGISTER_SOLUTION(2026, 3, 2, Solve_2);
}
