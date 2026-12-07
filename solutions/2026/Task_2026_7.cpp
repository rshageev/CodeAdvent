#include "Runner.h"

import std;
import utils;

namespace
{
    namespace Inst {
        struct At { Point pos; };
        struct From { Point off; std::string name;  };
        struct Between { std::string name1, name2; };
    }
    using Instruction = std::variant<Inst::At, Inst::From, Inst::Between>;


    auto LoadData(const std::filesystem::path& input)
    {
        std::regex reg_at("([A-z]+) is at (\\d+),(\\d+)");
        std::regex reg_from("([A-Z]+) is \\+?(-?[\\d]+),\\+?(-?[\\d]+) from ([A-Z]+)");
        std::regex reg_between("([A-z]+) is between ([A-z]+) and ([A-z]+)");

        std::vector<std::pair<std::string, Instruction>> vec;

        for (const auto& line : ReadLines(input)) {
            std::smatch match;
            if (std::regex_match(line, match, reg_at)) {
                Point pos = { to_int(match[2]), to_int(match[3]) };
                Instruction inst = Inst::At{ pos };
                vec.emplace_back(match[1].str(), inst);
            }
            else if (std::regex_match(line, match, reg_from)) {
                Point pos = { to_int(match[2]), to_int(match[3]) };
                Instruction inst = Inst::From{ pos, match[4].str() };
                vec.emplace_back(match[1].str(), inst);
            }
            else if (std::regex_match(line, match, reg_between)) {
                Instruction inst = Inst::Between{ match[2].str(), match[3].str() };
                vec.emplace_back(match[1].str(), inst);
            }
        }

        return vec;
    }

    std::string Solve_1(const std::filesystem::path& input)
    {
        const auto instructions = LoadData(input);

        std::unordered_map<std::string, Point> locs;

        while (!locs.contains("SHOVEL")) {
            for (const auto& [name, inst] : instructions) {
                if (!locs.contains(name)) {
                    if (auto* at = std::get_if<Inst::At>(&inst)) {
                        locs[name] = at->pos;
                    }
                    else if (auto* from = std::get_if<Inst::From>(&inst)) {
                        if (locs.contains(from->name)) {
                            locs[name] = locs[from->name] + from->off;
                        }
                    }
                    else if (auto* btw = std::get_if<Inst::Between>(&inst)) {
                        if (locs.contains(btw->name1) && locs.contains(btw->name2)) {
                            Point p1 = locs[btw->name1];
                            Point p2 = locs[btw->name2];
                            locs[name] = (p1 + p2) / 2;
                        }
                    }
                }
            }
        }
        Point shovel_pos = locs["SHOVEL"];
        return std::format("{},{}", shovel_pos.x, shovel_pos.y);
    }

    std::string Solve_2(const std::filesystem::path& input)
    {
        if (input.filename() != "input.txt") return "";

        const auto instructions = LoadData(input);

        // collect names and assign them indexes
        int idx = 0;
        std::unordered_map<std::string, int> name_idx;
        auto add_name = [&](const std::string& name) {
            auto [itr, inserted] = name_idx.emplace(name, 0);
            if (inserted) {
                itr->second = idx++;
            }
        };
        for (const auto& [name, inst] : instructions) {
            add_name(name);
            if (auto* from = std::get_if<Inst::From>(&inst)) {
                add_name(from->name);
            }
            else if (auto* btw = std::get_if<Inst::Between>(&inst)) {
                add_name(btw->name1);
                add_name(btw->name2);
            }
        }

        // create equation systems
        const size_t var_count = name_idx.size();
        std::vector<std::vector<double>> equationsX;
        std::vector<std::vector<double>> equationsY;
        for (const auto& [name, inst] : instructions)
        {
            std::vector<double> eqX(var_count + 1, 0.0);
            std::vector<double> eqY(var_count + 1, 0.0);

            int a_idx = name_idx[name];

            if (auto* at = std::get_if<Inst::At>(&inst)) {
                eqX[a_idx] = eqY[a_idx] = 1.0;
                eqX.back() = at->pos.x;
                eqY.back() = at->pos.y;
            }
            else if (auto* from = std::get_if<Inst::From>(&inst)) {
                int f_idx = name_idx[from->name];
                eqX[a_idx] = eqY[a_idx] = 1.0;
                eqX[f_idx] = eqY[f_idx] = -1.0;
                eqX.back() = from->off.x;
                eqY.back() = from->off.y;
            }
            else if (auto* btw = std::get_if<Inst::Between>(&inst)) {
                int n1 = name_idx[btw->name1];
                int n2 = name_idx[btw->name2];
                eqX[a_idx] = eqY[a_idx] = 2.0;
                eqX[n1] = eqY[n1] = -1.0;
                eqX[n2] = eqY[n2] = -1.0;
            }

            equationsX.push_back(std::move(eqX));
            equationsY.push_back(std::move(eqY));
        }

        // and finally solve
        auto resX = SolveSystemEigen(equationsX);
        auto resY = SolveSystemEigen(equationsY);

        int x_idx = name_idx["X"];
        return std::format("{},{}", resX[x_idx], resY[x_idx]);
    }


    REGISTER_SOLUTION(2026, 7, 1, Solve_1);
    REGISTER_SOLUTION(2026, 7, 2, Solve_2);
}
