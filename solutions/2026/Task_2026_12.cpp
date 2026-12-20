#include "Runner.h"

import std;
import utils;

namespace
{
    namespace Side {
        constexpr int R = 0;
        constexpr int U = 1;
        constexpr int L = 2;
        constexpr int D = 3;
    }

    struct RoomDistances
    {
        std::array<int64, 6> dist;

        int64& operator[](const std::pair<int, int>& sides) {
            return dist[IndexForPair(sides.first, sides.second)];
        }

        int64 operator[](const std::pair<int, int>& sides) const {
            return dist[IndexForPair(sides.first, sides.second)];
        }

    private:
        static size_t IndexForPair(int a, int b) {
            static constexpr int DistanceIndex[4][4] = {
                { -1, 0,  1,  2 },
                { 0, -1,  3,  4 },
                { 1,  3, -1,  5 },
                { 2,  4,  5, -1 }
            };
            return DistanceIndex[a][b];
        }
    };

    auto LoadData(const std::filesystem::path& input)
    {
        std::unordered_map<char, Array2D<char>> rec_maps;
        std::unordered_map<char, Array2D<char>> mundane_maps;

        const auto blocks = ReadLineBlocks(input);

        auto itr = blocks.begin();
        while (itr != blocks.end()) {
            if (itr->empty()) ++itr;

            char name = (*itr++)[0][6];

            rec_maps[name] = Array2DFromLines(*itr++);
            mundane_maps[name] = Array2DFromLines(*itr++);
        }
        return std::pair(rec_maps, mundane_maps);
    }

    Array2D<int> MakeDistMap(const Array2D<char>& map, Point start)
    {
        Array2D<int> dist_map(map.Area(), -1);
        std::queue<std::pair<Point, int>> q;
        q.emplace(start, 0);
        while (!q.empty()) {
            auto [pos, dist] = q.front();
            q.pop();
            for (auto [dir, off] : Neighbours4) {
                Point npt = pos + off;
                if (map.Contains(npt) && map[npt] == '.' && dist_map[npt] < 0) {
                    dist_map[npt] = dist + 1;
                    q.emplace(npt, dist + 1);
                }
            }
        }
        return dist_map;
    }

    auto MakeDistMap(const Array2D<RoomDistances>& map, Point start_cell, int start_side)
    {
        Array2D<std::array<int64, 4>> distances(map.Area());
        for (auto& dist : distances) dist.fill(-1);

        struct State {
            Point cell;
            int side;
            int64 dist;

            bool operator<(const State& rhs) const { return dist > rhs.dist; }
        };

        std::priority_queue<State, std::vector<State>> q;
        q.emplace(start_cell, start_side, 0);
        distances[start_cell][start_side] = 0;

        while (!q.empty()) {
            auto cur = q.top();
            q.pop();

            auto try_queue = [&](Point next_cell, int next_side, int64 next_dist) {
                auto& dist = distances[next_cell][next_side];
                if (dist < 0 || dist > next_dist) {
                    dist = next_dist;
                    q.emplace(next_cell, next_side, next_dist);
                }
            };

            // can move to another side in the same room
            for (int side = 0; side < 4; ++side) {
                if (side != cur.side) {
                    if (int64 dist_to = map[cur.cell][{cur.side, side}]; dist_to > 0) {
                        try_queue(cur.cell, side, cur.dist + dist_to);
                    }
                }
            }

            // can move to adjacent room
            static constexpr Point offsets[] = { {1,0}, {0,1}, {-1,0}, {0,-1} };
            Point npos = cur.cell + offsets[cur.side];
            if (map.Contains(npos)) {
                try_queue(npos, (cur.side + 2) % 4, cur.dist + 1);
            }
        }
        return distances;
    }

    RoomDistances RoomConnections(const Array2D<RoomDistances>& map)
    {
        RoomDistances room_dist;
        const Point right_exit{ map.Width() - 1, map.Height() / 2 };
        const Point up_exit{ map.Width() / 2, map.Height() - 1 };
        const Point left_exit{ 0, map.Height() / 2 };
        const Point down_exit{ map.Width() / 2, 0 };

        {
            auto dist_map = MakeDistMap(map, right_exit, Side::R);
            room_dist[{Side::R, Side::U}] = dist_map[up_exit][Side::U];
            room_dist[{Side::R, Side::L}] = dist_map[left_exit][Side::L];
            room_dist[{Side::R, Side::D}] = dist_map[down_exit][Side::D];
        }
        {
            auto dist_map = MakeDistMap(map, up_exit, Side::U);
            room_dist[{Side::U, Side::L}] = dist_map[left_exit][Side::L];
            room_dist[{Side::U, Side::D}] = dist_map[down_exit][Side::D];
        }
        {
            auto dist_map = MakeDistMap(map, left_exit, Side::L);
            room_dist[{Side::L, Side::D}] = dist_map[down_exit][Side::D];
        }
        return room_dist;

    }

    RoomDistances RoomConnections(const Array2D<char>& map)
    {
        RoomDistances room_dist;

        Point right_exit{ map.Width() - 1, map.Height() / 2 };
        Point up_exit{ map.Width() / 2, map.Height() - 1};
        Point left_exit{ 0, map.Height() / 2 };
        Point down_exit{ map.Width() / 2, 0 };

        {
            Array2D<int> dist_map = MakeDistMap(map, right_exit);
            room_dist[{Side::R, Side::U}] = dist_map[up_exit];
            room_dist[{Side::R, Side::L}] = dist_map[left_exit];
            room_dist[{Side::R, Side::D}] = dist_map[down_exit];
        }
        {
            Array2D<int> dist_map = MakeDistMap(map, up_exit);
            room_dist[{Side::U, Side::L}] = dist_map[left_exit];
            room_dist[{Side::U, Side::D}] = dist_map[down_exit];
        }
        {
            Array2D<int> dist_map = MakeDistMap(map, left_exit);
            room_dist[{Side::L, Side::D}] = dist_map[down_exit];
        }
        return room_dist;
    }

    struct RoomC {
        Array2D<char> rec_map;
        RoomDistances conn;
    };

    RoomDistances ExpandRoom(const Array2D<char>& map, const std::unordered_map<char, RoomDistances>& all_rooms)
    {
        Array2D<RoomDistances> exp(map.Area());
        for (Point pt : to_cell_coords(map)) {
            exp[pt] = all_rooms.at(map[pt]);
        }
        return RoomConnections(exp);
    }

    int64 Solve_1(const std::filesystem::path& input)
    {
        const auto [rec_maps, mundane_maps] = LoadData(input);

        std::unordered_map<char, RoomDistances> rooms;
        for (const auto& [name, map] : mundane_maps) {
            rooms[name] = RoomConnections(map);
        }

        for (int i = 0; i < 9; ++i) {
            std::unordered_map<char, RoomDistances> rooms_next;
            for (auto& [name, map] : rec_maps) {
                rooms_next[name] = ExpandRoom(map, rooms);
            }
            rooms = std::move(rooms_next);
        }

        return rooms['T'][{Side::L, Side::R}];
    }

    REGISTER_SOLUTION(2026, 12, 1, Solve_1);
}
