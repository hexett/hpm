#pragma once
#include <iostream>
#include <string>

namespace hpm::core
{
    class CommandHandler
    {
    public:
        CommandHandler(int argc, char *argv[], const char *version);
        ~CommandHandler() = default;

        void print_usage();
        void print_version();
        int parse_commands(); // Return exit code instead of calling exit()

    private:
        int m_argc;
        char **m_argv;
        const char *m_version;
    };
};