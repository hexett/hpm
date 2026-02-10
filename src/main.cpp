#include "hpm/core/package.h"
#include <iostream>
#include <string>

constexpr const char *HPM_VERSION = "0.1.0";

void print_usage() {
  std::cout << "HPM - Hex Package Manager v" << HPM_VERSION << "\n\n";
  std::cout << "Usage: hpm [command] [options]\n\n";
  std::cout << "Commands:\n";
  std::cout << "  install <package>  Install a package\n";
  std::cout << "  remove <package>   Remove a package\n";
  std::cout << "  update             Update package list\n";
  std::cout << "  list               List installed packages\n";
  std::cout << "  search <query>     Search for packages\n";
  std::cout << "  info <package>     Show package information\n";
  std::cout << "  build <package>    Build a package from source\n";
  std::cout << "  version            Show version information\n";
  std::cout << "  help               Show this help message\n";
}

void print_version() {
  std::cout << "HPM version " << HPM_VERSION << "\n";
  std::cout << "A fast, git-enabled cross-platform package manager\n";
  std::cout
      << "Build systems supported: GCC, Clang, MSVC, Make, CMake, Ninja\n";
}

void demo_package() {
  using namespace hpm::core;

  std::cout << "\n=== Package Demo ===\n";

  // Create a sample package
  Package pkg("example-lib", BuildSystem::CMAKE,
              "https://github.com/user/example-lib.git");
  pkg.set_name("Example Library");
  pkg.set_version(Version(1, 2, 3));
  pkg.set_description("An example C++ library");
  pkg.set_license("MIT");
  pkg.add_author("John Doe");

  // Add dependencies
  pkg.add_dependency(Dependency("boost", ">=1.70.0", false));
  pkg.add_dependency(Dependency("fmt", "~9.0.0", false));

  // Display package info
  std::cout << "\nPackage ID: " << pkg.get_id() << "\n";
  std::cout << "Name: " << pkg.get_name() << "\n";
  std::cout << "Version: " << pkg.get_version().to_string() << "\n";
  std::cout << "Build System: "
            << build_system_to_string(pkg.get_build_system()) << "\n";
  std::cout << "Source: " << pkg.get_source() << "\n";
  std::cout << "Description: " << pkg.get_description() << "\n";
  std::cout << "License: " << pkg.get_license() << "\n";

  std::cout << "\nDependencies:\n";
  for (const auto &dep : pkg.get_dependencies()) {
    std::cout << "  - " << dep.package_id;
    if (!dep.version_constraint.empty()) {
      std::cout << " (" << dep.version_constraint << ")";
    }
    if (dep.optional) {
      std::cout << " [optional]";
    }
    std::cout << "\n";
  }

  std::cout << "\nJSON representation:\n";
  std::cout << pkg.to_json() << "\n";

  std::cout << "\nValidation: " << (pkg.validate() ? "PASSED" : "FAILED")
            << "\n";
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    print_usage();
    return 1;
  }

  std::string command = argv[1];

  if (command == "version" || command == "--version" || command == "-v") {
    print_version();
    return 0;
  }

  if (command == "help" || command == "--help" || command == "-h") {
    print_usage();
    return 0;
  }

  if (command == "demo") {
    demo_package();
    return 0;
  }

  if (command == "install") {
    if (argc < 3) {
      std::cerr << "Error: Package name required\n";
      return 1;
    }
    std::cout << "Installing package: " << argv[2] << "\n";
    std::cout << "(Not yet implemented)\n";
    std::cout << "\nImplementation steps:\n";
    std::cout << "1. Parse package manifest from registry\n";
    std::cout << "2. Resolve dependencies\n";
    std::cout << "3. Clone git repository\n";
    std::cout << "4. Build using specified build system\n";
    std::cout << "5. Install to local package directory\n";
    return 0;
  }

  if (command == "remove") {
    if (argc < 3) {
      std::cerr << "Error: Package name required\n";
      return 1;
    }
    std::cout << "Removing package: " << argv[2] << "\n";
    std::cout << "(Not yet implemented)\n";
    return 0;
  }

  if (command == "list") {
    std::cout << "Installed packages:\n";
    std::cout << "(Not yet implemented)\n";
    std::cout << "\nWill list packages from: ~/.hpm/installed/\n";
    return 0;
  }

  if (command == "update") {
    std::cout << "Updating package registry...\n";
    std::cout << "(Not yet implemented)\n";
    std::cout << "\nWill fetch latest package list from remote registry\n";
    return 0;
  }

  if (command == "search") {
    if (argc < 3) {
      std::cerr << "Error: Search query required\n";
      return 1;
    }
    std::cout << "Searching for: " << argv[2] << "\n";
    std::cout << "(Not yet implemented)\n";
    return 0;
  }

  if (command == "info") {
    if (argc < 3) {
      std::cerr << "Error: Package name required\n";
      return 1;
    }
    std::cout << "Package information for: " << argv[2] << "\n";
    std::cout << "(Not yet implemented)\n";
    return 0;
  }

  if (command == "build") {
    if (argc < 3) {
      std::cerr << "Error: Package name required\n";
      return 1;
    }
    std::cout << "Building package: " << argv[2] << "\n";
    std::cout << "(Not yet implemented)\n";
    return 0;
  }

  std::cerr << "Error: Unknown command '" << command << "'\n";
  std::cerr << "Run 'hpm help' for usage information\n";
  return 1;
}