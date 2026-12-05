#include "Runner.h"

import std;
import utils;

namespace
{
    namespace Btn {
        struct Set { int digit; };
        struct Mul { int mul; };
        struct Div { int div; };
        struct Repl { char from, to; };
        struct Bksp {};
        struct Oct {};
    }

    int OnPress(int num, Btn::Set btn) {
        return num * 10 + btn.digit;
    }
    int OnPress(int num, Btn::Mul btn) {
        return num * btn.mul;
    }
    int OnPress(int num, Btn::Div btn) {
        return num / btn.div;
    }
    int OnPress(int num, Btn::Repl btn) {
        std::string str = std::to_string(num);
        std::replace(str.begin(), str.end(), btn.from, btn.to);
        return to_int(str);
    }
    int OnPress(int num, Btn::Bksp btn) {
        return num / 10;
    }
    int OnPress(int num, Btn::Oct btn) {
        std::string str;
        while (num > 0) {
            str.push_back('0' + char(num % 8));
            num = num / 8;
        }
        std::reverse(str.begin(), str.end());
        return to_int(str);
    }
    
    using Button = std::variant<Btn::Set, Btn::Mul, Btn::Div, Btn::Repl, Btn::Bksp, Btn::Oct>;

    int OnPress(int num, Button btn) {
        return std::visit([num](auto b) { return OnPress(num, b); }, btn);
    }

    Button ParseButton(std::string_view btn_str)
    {
        if (btn_str == "bksp") {
            return Btn::Bksp{};
        }
        if (btn_str == "oct") {
            return Btn::Oct{};
        }
        if (btn_str.starts_with('*')) {
            return Btn::Mul{ to_int(btn_str.substr(1)) };
        }
        if (btn_str.starts_with('/')) {
            return Btn::Div{ to_int(btn_str.substr(1)) };
        }
        if (btn_str.contains("->")) {
            return Btn::Repl{ btn_str.front(), btn_str.back() };
        }
        return Btn::Set{ to_int(btn_str) };
    }

    std::vector<Button> ParseInput(std::string_view line)
    {
        std::vector<Button> btns;
        for (std::string_view str : Split(line, " ")) {
            btns.push_back(ParseButton(str.substr(1, str.size() - 2)));
        }
        return btns;
    }

    auto Solve_1(const std::filesystem::path& input)
    {
        const auto buttons = ParseInput(ReadText(input));

        std::unordered_set<int> current = { 0 };
        std::unordered_set<int> all = current;

        for (int i = 1; i <= 3; ++i) {
            std::unordered_set<int> next;
            for (const auto num : current) {
                for (auto btn : buttons) {
                    int num2 = OnPress(num, btn);
                    next.insert(num2);
                }
            }

            all.insert_range(next);
            current = std::move(next);
        }

        return Sum(all);
    }

    auto Solve_2(const std::filesystem::path& input)
    {
        static constexpr int MaxNumber = 9999;

        const auto buttons = ParseInput(ReadText(input));

        std::queue<int> q;
        q.push(0);

        std::bitset<MaxNumber + 1> visited;

        while (!q.empty()) {
            int num = q.front();
            q.pop();

            for (auto btn : buttons) {
                int num2 = OnPress(num, btn);
                if (num2 <= MaxNumber && !visited[num2]) {
                    visited.set(num2);
                    q.push(num2);
                }             
            }
        }

        int res = 0;
        for (size_t i = 0; i < visited.size(); ++i) {
            if (visited[i]) res += i;
        }
        return res;
    }

    REGISTER_SOLUTION(2026, 5, 1, Solve_1);
    REGISTER_SOLUTION(2026, 5, 2, Solve_2);
}
