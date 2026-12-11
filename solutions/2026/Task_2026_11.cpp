#include "Runner.h"

import std;
import utils;

namespace
{
    struct Instruction
    {
        int64 mul = 1;
        int64 value = 0;
        int cond = 0; // 0 - none, 1 - less than, 2 - greater than
        int64 cond_value;
    };

    Instruction ParseLine(const std::string& line)
    {
        static const std::regex reg(R"(acc = (acc|-?\d+) (\+|-) (acc|-?\d+)( if acc (>|<) (-?\d+))?)");
        Instruction op;

        std::smatch match;
        std::regex_match(line, match, reg);

        op.mul = (match[2] == "+") ? 1 : -1;
        
        if (match[1] != "acc") op.value = to_int64(match[1]);
        if (match[3] != "acc") op.value = to_int64(match[3]);

        if (match[4].length() > 0) {
            op.cond = (match[5] == "<") ? 1 : 2;
            op.cond_value = to_int64(match[6]);
        }

        return op;
    }

    auto LoadProgram(const std::filesystem::path& input)
    {
        return ReadLines(input) | stdv::transform(ParseLine) | stdr::to<std::vector>();
    }

    int64 RunOp(int64 acc, const Instruction& op)
    {
        if (op.cond == 1 && acc >= op.cond_value) return acc;
        if (op.cond == 2 && acc <= op.cond_value) return acc;
        return acc * op.mul + op.value;
    }

    int64 Solve_1(const std::filesystem::path& input)
    {
        return stdr::fold_left(LoadProgram(input), int64(2026), RunOp);
    }


    struct Range {
        int64 from = 1;
        int64 to = 0;

        bool Valid() const { return from <= to; }
    };

    int64 Solve_2(const std::filesystem::path& input)
    {
        const auto program = LoadProgram(input);

        std::vector<Range> acc = { { 2026, 2026  } };

        for (const auto& op : program | stdv::reverse)
        {
            std::vector<Range> acc_prev;
            for (const auto& cur : acc)
            {  
                Range prev = { (cur.from - op.value) / op.mul, (cur.to - op.value) / op.mul };
                if (prev.from > prev.to) std::swap(prev.from, prev.to);

                Range prev_cond;
                Range prev_skip = prev;

                if (op.cond == 1) // acc_prev < cond_value
                {
                    prev_cond = { prev.from, std::min(op.cond_value - 1, prev.to) };
                    prev_skip = { std::max(cur.from, op.cond_value), cur.to };
                }
                else if (op.cond == 2) // acc_prev > cond_value
                {
                    prev_cond = { std::max(op.cond_value + 1, prev.from), prev.to };
                    prev_skip = { cur.from, std::min(op.cond_value, cur.to) };
                }

                if (prev_cond.Valid())
                    acc_prev.push_back(prev_cond);
                if (prev_skip.Valid())
                    acc_prev.push_back(prev_skip);
            }

            acc.clear();
            stdr::sort(acc_prev, std::less{}, &Range::from);
            Range merged = acc_prev[0];
            for (const auto& rng : acc_prev | stdv::drop(1)) {
                if (rng.from <= merged.to + 1) {
                    merged.to = rng.to;
                } else {
                    acc.push_back(merged);
                    merged = rng;  
                }
            }
            acc.push_back(merged);
        }

        int64 res = 0;
        for (const auto& rng : acc) {
            res += (rng.to - rng.from  + 1);
        }
        return res;
    }

    REGISTER_SOLUTION(2026, 11, 1, Solve_1);
    REGISTER_SOLUTION(2026, 11, 2, Solve_2);
}
