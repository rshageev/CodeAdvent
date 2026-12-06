#include "Runner.h"

import std;
import utils;

namespace
{
    using Connections = std::unordered_set<int>;
    using Graph = std::unordered_map<int, Connections>;

    Graph LoadData(const std::filesystem::path& input)
    {
        Graph graph;
        for (std::string_view line : ReadLines(input)) {
            int from = Read<int>(line);
            Skip(line, "-");
            while (!line.empty()) {
                int to = Read<int>(line);
                graph[from].insert(to);
                graph[to].insert(from);
                Skip(line, ",");
            }
        }
        return graph;
    }

    auto Solve_1(const std::filesystem::path& input)
    {
        auto graph = LoadData(input);

        std::unordered_set<int> visited;
        std::queue<int> q;

        // start with corners
        for (const auto& [id, con] : graph) {
            if (con.size() == 2) { 
                visited.insert(id);
                q.push(id);
            }
        }

        // the last element traversed with BFS is the grid center
        while (q.size() > 1) {
            int id = q.front();
            q.pop();
            for (int to : graph[id]) {
                if (visited.insert(to).second) {
                    q.push(to);
                }
            }
        }
        return q.front();
    }

    const Point FirstPositions[] = {
        { 47,30 },
        { 29,59 },
        { 56,35 },
    };
    const Point FirstPositionsTest[] = {
        { 11,20 },
        { 10,22 },
        { 12,20 },
    };

    std::optional<Point> IsOrientedCorrect(const Array2D<int>& grid, std::span<const Point> first_pos)
    {
        Point realPos1 = FindInArray2D(grid, 1);
        Point targetPos1 = first_pos[0];
        Point offset = targetPos1 - realPos1;

        for (int idx = 1; idx < first_pos.size(); ++idx) {
            int id = idx + 1;
            Point expectPos = first_pos[idx] - offset;
            if (!grid.Contains(expectPos) || grid[expectPos] != id)
                return std::nullopt;
        }
        return { offset };
    }


    std::vector<int> FindPath(const Graph& graph, int from, int to)
    {
        std::vector<int> path;
        std::unordered_map<int, int> visited = { { from, -1 } };

        std::queue<int> q;
        q.push(from);

        while (!q.empty()) {
            int cur = q.front();
            q.pop();

            for (int next : graph.at(cur)) {
                if (!visited.contains(next)) {
                    visited[next] = cur;

                    if (next == to) {               
                        int id = to;
                        while (id != from) {
                            path.push_back(id);
                            id = visited[id];
                        }
                        path.push_back(from);
                        std::reverse(path.begin(), path.end());
                        return path;
                    }

                    q.push(next);
                }
            }
        }

        return path;
    }

    Array2D<int> RotateArray(const Array2D<int>& arr)
    {
        Array2D<int> out = arr;
        const int side = arr.Height();
        for (Point in_pos : to_cell_coords(arr)) {
            Point out_pos = { in_pos.y, side - in_pos.x - 1 };
            out[out_pos] = arr[in_pos];
        }
        return out;
    }

    std::string Solve_2(const std::filesystem::path& input)
    {
        const bool is_test = (input.filename() != "input.txt");

        const int TargetID = is_test ? 7 : 2026;
        const std::span<const Point> CheckPos = is_test ? FirstPositionsTest : FirstPositions;

        auto graph = LoadData(input);

        int side = std::sqrt(graph.size());

        Array2D<int> grid(side, side, -1);

        // find corners
        std::vector<int> corners;
        for (const auto& [id, con] : graph) {
            if (con.size() == 2) corners.push_back(id);
        }

        // place first corner
        grid[{0, 0}] = corners[0];

        // find sides and opposite corner
        std::vector<std::vector<int>> side_paths;
        for (int cid = 1; cid <= 3; ++cid) {
            auto path = FindPath(graph, corners[0], corners[cid]);
            if (path.size() > side) {
                // fill the opposite corner
                grid[{side-1, side-1}] = corners[cid];
            } else {
                side_paths.push_back(std::move(path));
            }
        }
        
        // fill in horizontal side
        for (int x = 0; x < side; ++x) {
            grid[{x, 0}] = side_paths[0][x];
        }
        for (int y = 0; y < side; ++y) {
            grid[{0, y}] = side_paths[1][y];
        }

        // sides from the opposite corner
        {
            // rightmost edge
            auto path = FindPath(graph, grid[{side-1, 0}], grid[{side - 1, side - 1}]);
            for (int y = 0; y < side; ++y) {
                grid[{side - 1, y}] = path[y];
            }
        }

        // fill horizontal lines
        for (int y = 1; y < side; ++y) {
            auto path = FindPath(graph, grid[{0, y}], grid[{side - 1, y}]);
            for (int x = 0; x < side; ++x) {
                grid[{x, y}] = path[x];
            }
        }
        
        // Grid complete at this point!


        const std::vector<Point> positions = {
            FindInArray2D(grid, 1),
            FindInArray2D(grid, 2),
            FindInArray2D(grid, 3),
        };

      
        std::vector<Array2D<int>> grids = { grid };
        for (int i = 0; i < 3; ++i) {
            grid = RotateArray(grid);
            grids.push_back(grid);
        }
        FlipArrayVertical(grid);
        grids.push_back(grid);
        for (int i = 0; i < 3; ++i) {
            grid = RotateArray(grid);
            grids.push_back(grid);
        }

        for (const auto& arr : grids) {
            if (auto offset = IsOrientedCorrect(arr, CheckPos); offset.has_value()) {
                auto targetPos = FindInArray2D(arr, TargetID) + *offset;
                return std::format("{},{}", targetPos.x, targetPos.y);
            }
        }

        return "0,0";
    }

    REGISTER_SOLUTION(2026, 6, 1, Solve_1);
    REGISTER_SOLUTION(2026, 6, 2, Solve_2);
}
