#include <iostream>
#include <string>
#include <algorithm>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <format>

#include "tui.h"
#include "text_editor.h"

void TextEditor::update_buffer(int current_char) {

    if (tui::is_printable(current_char)) {                  // Printable
        buffer[cursor.y].insert(cursor.x, 1, current_char);
        cursor.x++;
    } else if (current_char == tui::Key::newline) {         // New Line

        if (cursor.x == buffer[cursor.y].size()) {
            cursor.x = 0;
            cursor.y++;
            buffer.insert(buffer.begin() + cursor.y, "");
        } else {
            std::string& line = buffer[cursor.y];
            std::string n_line = line.substr(cursor.x);

            line.erase(line.begin() + cursor.x, line.end());

            buffer.insert(buffer.begin() + cursor.y + 1, n_line);
            cursor.x = 0;
            cursor.y++;
        }

    } else if (current_char == tui::Key::backsp) {          // Backspace

        if (cursor.x == 0 && cursor.y != 0) {                   // Removing the newline
            cursor.x = buffer[cursor.y - 1].size();
            buffer[cursor.y - 1] += buffer[cursor.y];
            buffer.erase(buffer.begin() + cursor.y);
            cursor.y--;
        } else if (cursor.x != 0) {                             // Removing any character except newline
            cursor.x--;
            std::string& line = buffer[cursor.y];
            line.erase(line.begin() + cursor.x);
        }

    }

}

void TextEditor::verify() {

    if (cursor.y >= buffer.size()) cursor.y = buffer.size() - 1;
    else if (cursor.y < 0) cursor.y = 0;

    if (cursor.x > buffer[cursor.y].size()) cursor.x = buffer[cursor.y].size();
    else if (cursor.x < 0) cursor.x = 0;

}

void TextEditor::handle_other_keys(int current_char) {

    if (current_char == tui::Key::left) {                   // Left key

        if (cursor.x == 0 && cursor.y != 0) {
            cursor.y--;
            cursor.x = buffer[cursor.y].size();
        } else if (cursor.x != 0) {
            cursor.x--;
        }

    } else if (current_char == tui::Key::right) {           // Right key

        if (cursor.x == buffer[cursor.y].size() && cursor.y != buffer.size() - 1) {
            cursor.y++;
            cursor.x = 0;
        } else if (cursor.x != buffer[cursor.y].size()) {
            cursor.x++;
        }

    } else if (current_char == tui::Key::up && cursor.y != 0) {              // Up key
        cursor.y--;
        cursor.x = std::min<unsigned int>(buffer[cursor.y].size(), temp_col);
    } else if (current_char == tui::Key::down && cursor.y != buffer.size() - 1) {
        cursor.y++;
        cursor.x = std::min<unsigned int>(buffer[cursor.y].size(), temp_col);
    }

    // ... for virutal column tracking
    if (current_char != tui::Key::up && current_char != tui::Key::down) {
        temp_col = cursor.x;
    }
}

std::filesystem::path TextEditor::generate_unique_file() const {

    auto now = std::chrono::system_clock::now();
    return std::format("backup_{:%Y%m%d_%H_%M_%S}.txt", now);
}

bool TextEditor::load_from_file(const std::filesystem::path& file_path) {

    if (!std::filesystem::is_regular_file(file_path)) {
        tui::print("{}", tui::c_text("File could not be found!", tui::Color::red));
        tui::print("Press any key to continue...");
        tui::getch();
        return false;
    }

    std::ifstream file(file_path);
    
    if (!file.is_open()) {
        tui::print("{}", tui::c_text("File could not be opened!", tui::Color::red));
        tui::press_key_cont();
        return false;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        buffer.push_back(line);
    }
    return true;
}

void TextEditor::save_backup() const {
    std::filesystem::path dir_path = "backups";
    std::filesystem::path file_path = generate_unique_file();

    if (!std::filesystem::is_directory(dir_path)) {
        if (!std::filesystem::create_directory(dir_path)) {
            tui::print("{}\n", tui::c_text("Backup folder couldn't be created!", tui::Color::red));
            return;
        }
    }

    save_to_file(dir_path / file_path, true);
    
}

void TextEditor::save_to_file(const std::filesystem::path& file_path, bool is_backup) const {
    std::ofstream file(file_path);

    if (!file.is_open() && !is_backup) {
        tui::print("{}\n", tui::c_text("File could not be saved!", tui::Color::red));
        tui::print("Saving to backup!\n");

        save_backup();
        tui::press_key_cont();
        return;
    } else if (!file.is_open()) {
        tui::print("{}\n", tui::c_text("Backup could not be saved!", tui::Color::red));
        return;
    }

    for (auto& line : buffer) {
        file << line << "\n";
    }

    tui::print("{}: {}", tui::c_text("Saved to file!", tui::Color::green), file_path.string());
    tui::press_key_cont();
}

void TextEditor::display() {
    for (auto& str : buffer) {
        tui::print("{}\n", str);
    }
}

void TextEditor::edit() {
    bool editing = true;
    int current_char{};

    while (editing) {
        // display
        tui::clear_screen();
        display();
        // position
        tui::position_cursor(cursor.y + 1, cursor.x + 1);

        // input
        current_char = tui::validate(tui::getch());
        if (current_char == tui::Key::esc) {
            // save_screen();
            break;
        }
        // update
        update_buffer(current_char);
        handle_other_keys(current_char);
        verify();
    }
}

std::filesystem::path TextEditor::ask_file() const {

    std::string file_path_str;
    std::filesystem::path fpath;
    while (true) {
        tui::clear_screen();
        tui::print("Enter the path of the file: ");
        std::getline(std::cin, file_path_str);
        fpath = file_path_str;
        if (!file_path_str.contains('\0') && !fpath.empty()) break;

        tui::print("{}\n", tui::c_text("Invalid file path", tui::Color::red));
        tui::press_key_cont();
    }
    return fpath;
}

void TextEditor::run() {
    int dec{};
    while (running) {
        tui::clear_screen();
        std::cout << "N. New File\nO. Open File\nE. Exit\n";
        dec = tui::to_upper(tui::getch());

        if (dec == 'N') {
            buffer.clear();
            buffer.emplace_back("");    
            edit();
        } else if (dec == 'O') {
            buffer.clear();
            current_file_path = ask_file();
            if (load_from_file(current_file_path))
                edit();
        } else if (dec == 'E' || dec == tui::Key::esc) {
            running = false;
        }
    }
}