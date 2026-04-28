#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <vector>
#include <sstream>

namespace fs = std::filesystem;

std::string current_dir = fs::current_path().string();

void print_help() {
    std::cout << "Commands: ls, cd <dir>, pwd, mkdir <name>, rm <file>, cat <file>, exit\n";
}

void ls() {
    for (const auto& entry : fs::directory_iterator(current_dir)) {
        std::string filename = entry.path().filename().string();
        if (fs::is_directory(entry)) {
            std::cout << filename << "/\n";
        } else {
            std::cout << filename << " " << fs::file_size(entry)/1024 << "KB\n";
        }
    }
}

void pwd() {
    std::cout << current_dir << "\n";
}

void cd(const std::string& dir) {
    fs::path new_path;
    if (dir[0] == '/') {
        new_path = fs::path(dir);
    } else {
        new_path = fs::path(current_dir) / dir;
    }
    
    if (fs::is_directory(new_path)) {
        current_dir = new_path.string();
    } else {
        std::cout << "No such directory\n";
    }
}

void mkdir_cmd(const std::string& name) {
    fs::path new_dir = fs::path(current_dir) / name;
    fs::create_directory(new_dir);
    std::cout << "Directory created\n";
}

void rm(const std::string& name) {
    fs::path target = fs::path(current_dir) / name;
    if (fs::is_directory(target)) {
        fs::remove_all(target);
    } else {
        fs::remove(target);
    }
    std::cout << "Deleted\n";
}

void cat(const std::string& name) {
    fs::path file = fs::path(current_dir) / name;
    if (fs::exists(file) && fs::is_regular_file(file)) {
        std::ifstream in(file);
        std::string line;
        while (std::getline(in, line)) {
            std::cout << line << "\n";
        }
    } else {
        std::cout << "File not found\n";
    }
}

int main() {
    std::string cmd, arg;
    print_help();
    while (true) {
        std::cout << current_dir << "$ ";
        std::cin >> cmd;
        try {
            if (cmd == "ls") ls();
            else if (cmd == "pwd") pwd();
            else if (cmd == "exit") break;
            else if (cmd == "mkdir") { std::cin >> arg; mkdir_cmd(arg); }
            else if (cmd == "rm") { std::cin >> arg; rm(arg); }
            else if (cmd == "cat") { std::cin >> arg; cat(arg); }
            else if (cmd == "cd") { std::cin >> arg; cd(arg); }
            else print_help();
        } catch (const fs::filesystem_error& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
    return 0;
}