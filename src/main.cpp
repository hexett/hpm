#include "hpm/core/package.h"
#include "hpm/core/command_handler.h"
#include <iostream>
#include <string>

constexpr const char *HPM_VERSION = "0.1.0";

int main(int argc, char *argv[])
{
  hpm::core::CommandHandler handler(argc, argv, HPM_VERSION);
  return handler.parse_commands();
}