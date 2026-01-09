#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include "Timer.h"

namespace fs = std::filesystem;

void SearchFile (const fs::path& file, const std::string& key) {
    std::ifstream infile(file);
    if (!infile.is_open()) {
        std::cerr << "Failed to open file : " << file << std::endl;
        return;
    }
    std::string line;
    size_t line_number = 1;
    while (std::getline(infile, line)) {
        if (line.find(key) != std::string::npos) {
            std::cout << "Found in " << file << " at line " << line_number << ": " << line << std::endl;
        }
        line_number++;
    }
}

int main (int argc, char* argv[]) {
    Timer timer;
    fs::path search_path;
    std::string key;
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " [path] [key]" << std::endl;
        return 1;
    }
    else {
        search_path = argv[1];
        key = argv[2];
        if (!fs::exists(search_path)) {
            std::cerr << "Path does not exist: " << search_path << std::endl;
            return 1;
        }
        for (auto& entry : fs::recursive_directory_iterator(search_path, fs::directory_options::skip_permission_denied)) {
            if (!fs::is_regular_file(entry) || entry.path().extension() != ".txt") continue;
            SearchFile(entry.path(), key);
        }
        return 0;
    }
}