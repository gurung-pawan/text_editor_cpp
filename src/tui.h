#pragma once
#include <string>
#include <print>
#include <iostream>

namespace tui {
    enum class Color : int {
        red = 31,
        green,
        yellow,
        blue,
        magenta,
        cyan,
        white,
        RESET = 39
    };

    enum class Key : int {
        up = -1, down = -2, left = -3, right = -4, esc = -5, undefined = -6,
        ctrl_s = 19, ctrl_c = 3, newline = 13, backsp = 127
    };

    std::string _make_ansi(int code);
    std::string c_text(const std::string& text, Color color);
    int key_to_int(Key key);

    void clear_screen();
    int validate(int val);
    int to_upper(int val);
    int getch();
    void position_cursor(unsigned int row, unsigned int col);
    void press_key_cont();
    bool is_printable(int val);

    bool operator==(int val, Key k);
    auto operator<=>(int val, Key k);

    template <typename... Args>
    inline void print(std::string_view fmt, Args&&... args) {
        std::print("{}", std::vformat(fmt, std::make_format_args(args...)));
        std::cout.flush();
    }
}