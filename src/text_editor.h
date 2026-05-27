#pragma once

#include <string>
#include <vector>
#include <filesystem>

struct Vec2 {
    int x {}, y {};
};

class TextEditor {
private:

    std::string current_file_path;
    std::vector<std::string> buffer;
    unsigned int temp_col { 0 };
    bool running { true };
    Vec2 cursor { 0, 0 };

    std::filesystem::path ask_file() const;
    std::filesystem::path generate_unique_file() const;

    void edit();
    void verify();
    void display();
    void save_backup() const;
    bool load_from_file(const std::filesystem::path& file_path);
    void save_to_file(const std::filesystem::path&file_path, bool is_backup = false) const;
    void update_buffer(int current_char);
    void handle_other_keys(int current_char);

public:
    void run();
};