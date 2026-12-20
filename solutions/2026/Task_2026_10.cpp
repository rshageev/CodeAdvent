#include "Runner.h"

import std;
import utils;

namespace
{
    auto LoadData(const std::filesystem::path& input)
    {
        auto blocks = ReadLineBlocks(input);
        std::vector<Array2D<char>> maps;
        for (const auto& block : blocks) {
            maps.push_back(Array2DFromLines(block));
        }
        return maps;
    }

    Array2D<int> CalcDistMap(const Array2D<char>& map)
    {
        const int MaxDist = std::numeric_limits<int>::max();
        Array2D<int> dist_map(map.Area(), MaxDist);
        std::queue<std::pair<Point, int>> q;

        for (Point pt : to_cell_coords(map)) {
            if (map[pt] == 'S') {
                q.emplace(pt, 0);
                dist_map[pt] = 0;
            }
        }

        while (!q.empty()) {
            auto [pos, dist] = q.front();
            q.pop();
            for (auto [dir, off] : Neighbours4) {
                Point npt = pos + off;
                if (map.Contains(npt) && map[npt] != '#' && dist_map[npt] == MaxDist) {
                    q.emplace(npt, dist + 1);
                    dist_map[npt] = dist + 1;
                }
            }
        }

        return dist_map;
    }

    auto Solve_1(const std::filesystem::path& input)
    {
        const auto maps = LoadData(input);

        int64 res = 1;
        for (const auto& map : maps) {      
            const auto dist_map = CalcDistMap(map);
            int reg_len = 0;
            for (Point pt : to_cell_coords(map)) {
                if (map[pt] == '@') {
                    reg_len += dist_map[pt];
                }
            }
            res *= reg_len;
        }      
        return res;
    }

    int FindPath(const Array2D<char>& map)
    {
        const auto dist_map = CalcDistMap(map);

        std::vector<Point> start_pos;
        std::vector<Point> end_pos;
        for (Point pos : to_cell_coords(map)) {
            if (map[pos] == '@') {
                start_pos.push_back(pos);
            }
            if (map[pos] == 'S') {
                end_pos.push_back(pos);
            }
        }

        struct State {
            std::vector<Point> positions;
            int dist;
            int dist_to_end;
        };

        auto dist_to_end = [&](const std::vector<Point>& vec) {
            int max_dist = 0;
            for (Point pt : vec) {
                max_dist = std::max(max_dist, dist_map[pt]);
            }
            return max_dist;
        };
        auto is_better = [](const State& s1, const State& s2) {
            return (s1.dist + s1.dist_to_end) > (s2.dist + s2.dist_to_end);
        };

        std::unordered_map<std::vector<Point>, int, VecHash> visited;
        visited.emplace(start_pos, 0);

        std::priority_queue<State, std::vector<State>, decltype(is_better)> q(is_better);
        q.emplace(start_pos, 0, dist_to_end(start_pos));

        while (!q.empty()) {
            State cur = q.top();
            q.pop();

            if (cur.positions == end_pos) {
                return cur.dist;
            }

            for (auto [dir, off] : Neighbours4) {
                std::vector<Point> next = cur.positions;
                for (Point& pos : next) {
                    Point npt = pos + off;
                    if (map.Contains(npt) && map[npt] != '#') {
                        pos = npt;
                    }
                }

                int next_dist = cur.dist + 1;
                auto [itr, inserted] = visited.try_emplace(next, next_dist);
                if (inserted || next_dist < itr->second) {
                    itr->second = next_dist;
                    q.emplace(next, next_dist, dist_to_end(next));
                }
            }
        }

        return 0;
    }

    int64 Solve_2(const std::filesystem::path& input)
    {
        const auto maps = LoadData(input);

        int64 res = 1;
        for (const auto& map : maps) {
            int reg_len = FindPath(map);
            res *= reg_len;
        }

        return res;
    }

    REGISTER_SOLUTION(2026, 10, 1, Solve_1);
    REGISTER_SOLUTION(2026, 10, 2, Solve_2);
}
