// tests/test_command_handler.cpp
#include <cassert>
#include <iostream>
#include <sstream>
#include <cstring>
#include <vector>
#include <string>
#include <hpm/core/command_handler.h>

using namespace hpm::core;

// ANSI color codes
#define RED     "\033[0;31m"
#define GREEN   "\033[0;32m"
#define YELLOW  "\033[0;33m"
#define BLUE    "\033[0;34m"
#define CYAN    "\033[0;36m"
#define RESET   "\033[0m"

// Helper to create argv from strings
char** make_argv(const std::vector<std::string>& args, int& argc) {
    argc = args.size();
    char** argv = new char*[argc];
    for (int i = 0; i < argc; ++i) {
        argv[i] = new char[args[i].length() + 1];
        std::strcpy(argv[i], args[i].c_str());
    }
    return argv;
}

void free_argv(char** argv, int argc) {
    for (int i = 0; i < argc; ++i) {
        delete[] argv[i];
    }
    delete[] argv;
}

void test_no_arguments() {
    std::cout << CYAN << "Testing no arguments..." << RESET << "\n";
    
    int argc;
    auto argv = make_argv({"hpm"}, argc);
    
    CommandHandler handler(argc, argv, "1.0.0");
    int exit_code = handler.parse_commands();
    
    assert(exit_code == 1); // Should fail with no command
    
    free_argv(argv, argc);
    std::cout << GREEN << "  ✓ No arguments test passed" << RESET << "\n";
}

void test_version_command() {
    std::cout << CYAN << "Testing version command..." << RESET << "\n";
    
    std::vector<std::vector<std::string>> version_args = {
        {"hpm", "version"},
        {"hpm", "--version"},
        {"hpm", "-v"}
    };
    
    for (const auto& args : version_args) {
        int argc;
        auto argv = make_argv(args, argc);
        
        CommandHandler handler(argc, argv, "1.0.0");
        int exit_code = handler.parse_commands();
        
        assert(exit_code == 0);
        free_argv(argv, argc);
    }
    
    std::cout << GREEN << "  ✓ Version command tests passed" << RESET << "\n";
}

void test_help_command() {
    std::cout << CYAN << "Testing help command..." << RESET << "\n";
    
    std::vector<std::vector<std::string>> help_args = {
        {"hpm", "help"},
        {"hpm", "--help"},
        {"hpm", "-h"}
    };
    
    for (const auto& args : help_args) {
        int argc;
        auto argv = make_argv(args, argc);
        
        CommandHandler handler(argc, argv, "1.0.0");
        int exit_code = handler.parse_commands();
        
        assert(exit_code == 0);
        free_argv(argv, argc);
    }
    
    std::cout << GREEN << "  ✓ Help command tests passed" << RESET << "\n";
}

void test_install_command() {
    std::cout << CYAN << "Testing install command..." << RESET << "\n";
    
    // With package name
    {
        int argc;
        auto argv = make_argv({"hpm", "install", "vim"}, argc);
        
        CommandHandler handler(argc, argv, "1.0.0");
        int exit_code = handler.parse_commands();
        
        assert(exit_code == 0);
        free_argv(argv, argc);
    }
    
    // Without package name (should fail)
    {
        int argc;
        auto argv = make_argv({"hpm", "install"}, argc);
        
        CommandHandler handler(argc, argv, "1.0.0");
        int exit_code = handler.parse_commands();
        
        assert(exit_code == 1);
        free_argv(argv, argc);
    }
    
    std::cout << GREEN << "  ✓ Install command tests passed" << RESET << "\n";
}

void test_remove_command() {
    std::cout << CYAN << "Testing remove command..." << RESET << "\n";
    
    // With package name
    {
        int argc;
        auto argv = make_argv({"hpm", "remove", "vim"}, argc);
        
        CommandHandler handler(argc, argv, "1.0.0");
        int exit_code = handler.parse_commands();
        
        assert(exit_code == 0);
        free_argv(argv, argc);
    }
    
    // Without package name (should fail)
    {
        int argc;
        auto argv = make_argv({"hpm", "remove"}, argc);
        
        CommandHandler handler(argc, argv, "1.0.0");
        int exit_code = handler.parse_commands();
        
        assert(exit_code == 1);
        free_argv(argv, argc);
    }
    
    std::cout << GREEN << "  ✓ Remove command tests passed" << RESET << "\n";
}

void test_list_command() {
    std::cout << CYAN << "Testing list command..." << RESET << "\n";
    
    int argc;
    auto argv = make_argv({"hpm", "list"}, argc);
    
    CommandHandler handler(argc, argv, "1.0.0");
    int exit_code = handler.parse_commands();
    
    assert(exit_code == 0);
    free_argv(argv, argc);
    
    std::cout << GREEN << "  ✓ List command test passed" << RESET << "\n";
}

void test_update_command() {
    std::cout << CYAN << "Testing update command..." << RESET << "\n";
    
    int argc;
    auto argv = make_argv({"hpm", "update"}, argc);
    
    CommandHandler handler(argc, argv, "1.0.0");
    int exit_code = handler.parse_commands();
    
    assert(exit_code == 0);
    free_argv(argv, argc);
    
    std::cout << GREEN << "  ✓ Update command test passed" << RESET << "\n";
}

void test_search_command() {
    std::cout << CYAN << "Testing search command..." << RESET << "\n";
    
    // With query
    {
        int argc;
        auto argv = make_argv({"hpm", "search", "vim"}, argc);
        
        CommandHandler handler(argc, argv, "1.0.0");
        int exit_code = handler.parse_commands();
        
        assert(exit_code == 0);
        free_argv(argv, argc);
    }
    
    // Without query (should fail)
    {
        int argc;
        auto argv = make_argv({"hpm", "search"}, argc);
        
        CommandHandler handler(argc, argv, "1.0.0");
        int exit_code = handler.parse_commands();
        
        assert(exit_code == 1);
        free_argv(argv, argc);
    }
    
    std::cout << GREEN << "  ✓ Search command tests passed" << RESET << "\n";
}

void test_info_command() {
    std::cout << CYAN << "Testing info command..." << RESET << "\n";
    
    // With package name
    {
        int argc;
        auto argv = make_argv({"hpm", "info", "vim"}, argc);
        
        CommandHandler handler(argc, argv, "1.0.0");
        int exit_code = handler.parse_commands();
        
        assert(exit_code == 0);
        free_argv(argv, argc);
    }
    
    // Without package name (should fail)
    {
        int argc;
        auto argv = make_argv({"hpm", "info"}, argc);
        
        CommandHandler handler(argc, argv, "1.0.0");
        int exit_code = handler.parse_commands();
        
        assert(exit_code == 1);
        free_argv(argv, argc);
    }
    
    std::cout << GREEN << "  ✓ Info command tests passed" << RESET << "\n";
}

void test_build_command() {
    std::cout << CYAN << "Testing build command..." << RESET << "\n";
    
    // With package name
    {
        int argc;
        auto argv = make_argv({"hpm", "build", "vim"}, argc);
        
        CommandHandler handler(argc, argv, "1.0.0");
        int exit_code = handler.parse_commands();
        
        assert(exit_code == 0);
        free_argv(argv, argc);
    }
    
    // Without package name (should fail)
    {
        int argc;
        auto argv = make_argv({"hpm", "build"}, argc);
        
        CommandHandler handler(argc, argv, "1.0.0");
        int exit_code = handler.parse_commands();
        
        assert(exit_code == 1);
        free_argv(argv, argc);
    }
    
    std::cout << GREEN << "  ✓ Build command tests passed" << RESET << "\n";
}

void test_unknown_command() {
    std::cout << CYAN << "Testing unknown command..." << RESET << "\n";
    
    int argc;
    auto argv = make_argv({"hpm", "unknown"}, argc);
    
    CommandHandler handler(argc, argv, "1.0.0");
    int exit_code = handler.parse_commands();
    
    assert(exit_code == 1);
    free_argv(argv, argc);
    
    std::cout << GREEN << "  ✓ Unknown command test passed" << RESET << "\n";
}

int main() {
    std::cout << BLUE << "==============================" << RESET << "\n";
    std::cout << BLUE << "Running Command Handler Tests" << RESET << "\n";
    std::cout << BLUE << "==============================" << RESET << "\n\n";
    
    try {
        test_no_arguments();
        test_version_command();
        test_help_command();
        test_install_command();
        test_remove_command();
        test_list_command();
        test_update_command();
        test_search_command();
        test_info_command();
        test_build_command();
        test_unknown_command();
        
        std::cout << "\n" << GREEN << "✓ All command handler tests passed!" << RESET << "\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n" << RED << "🗙 Test failed: " << e.what() << RESET << "\n";
        return 1;
    }
}