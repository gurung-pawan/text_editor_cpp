#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <string>
#include <print>

#include "tui.h"

std::string tui::_make_ansi(int code) {
    return "\033[" + std::to_string(code) + "m";
}

std::string tui::c_text(const std::string& text, Color color) {
    return _make_ansi(static_cast<int>(color)) + text + _make_ansi(static_cast<int>(Color::RESET));
}

auto tui::operator<=>(int val, Key k) {
    return key_to_int(k) <=> val;
}

int tui::key_to_int(Key key) {
    return static_cast<int>(key);
}

void tui::press_key_cont() {
    tui::print("Press any key to continue..");
    getch();
}

void tui::clear_screen() {
    std::print("\033c");
}

int tui::validate(int val) { 
    if (val >= key_to_int(Key::undefined) && val <= 255) return val;
    return key_to_int(Key::undefined);
}

bool tui::is_printable(int val) {
    return val >= 32 && val <= 126;
}

void tui::position_cursor(unsigned int row, unsigned int col) {
    tui::print("\033[{};{}H", row, col);
}

int tui::to_upper(int val) {
    int vval = validate(val);
    if (vval < 0) return vval;
    return std::toupper(vval);
}

int tui::getch() {
    termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;

    newt.c_lflag &= ~(ICANON | ECHO | ISIG);
    newt.c_iflag &= ~(IXON | IXOFF | ICRNL);

    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    if (ch == '\x1b') {
        fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);

        int next = getchar();

        if (next == '[') {
            int code = getchar();
            switch (code) {
                case 'A':
                    ch = key_to_int(Key::up);
                    break;
                case 'B':
                    ch = key_to_int(Key::down);
                    break;
                case 'C':
                    ch = key_to_int(Key::right);
                    break;
                case 'D':
                    ch = key_to_int(Key::left);
                    break;
                default: ch = key_to_int(Key::undefined);
            }
        }
        else if (next == EOF) ch = key_to_int(Key::esc);
        else ch = key_to_int(Key::undefined);

        // drain the buffer
        while (getchar() != EOF);
        fcntl(STDIN_FILENO, F_SETFL, 0);

    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    return ch;
}

bool tui::operator==(int val, Key k) {
    return val == key_to_int(k);
}