#include "hpm/core/package.h"
#include <algorithm>
#include <sstream>
#include <stdexcept>

namespace hpm::core {

// BuildSystem utility functions
std::string build_system_to_string(BuildSystem bs) {
  switch (bs) {
  case BuildSystem::NINJA:
    return "ninja";
  case BuildSystem::MSVC:
    return "msvc";
  case BuildSystem::GCC:
    return "gcc";
  case BuildSystem::CLANG:
    return "clang";
  case BuildSystem::CMAKE:
    return "cmake";
  case BuildSystem::MAKE:
    return "make";
  case BuildSystem::UNKNOWN:
    return "unknown";
  default:
    return "unknown";
  }
}

BuildSystem string_to_build_system(const std::string &str) {
  std::string lower = str;
  std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

  if (lower == "ninja")
    return BuildSystem::NINJA;
  if (lower == "msvc")
    return BuildSystem::MSVC;
  if (lower == "gcc")
    return BuildSystem::GCC;
  if (lower == "clang")
    return BuildSystem::CLANG;
  if (lower == "cmake")
    return BuildSystem::CMAKE;
  if (lower == "make")
    return BuildSystem::MAKE;

  return BuildSystem::UNKNOWN;
}

// Version implementation
std::string Version::to_string() const {
  std::ostringstream oss;
  oss << major << "." << minor << "." << patch;
  if (!prerelease.empty()) {
    oss << "-" << prerelease;
  }
  return oss.str();
}

bool Version::operator<(const Version &other) const {
  if (major != other.major)
    return major < other.major;
  if (minor != other.minor)
    return minor < other.minor;
  if (patch != other.patch)
    return patch < other.patch;

  // Prereleases have lower precedence than releases
  if (prerelease.empty() && !other.prerelease.empty())
    return false;
  if (!prerelease.empty() && other.prerelease.empty())
    return true;

  return prerelease < other.prerelease;
}

bool Version::operator==(const Version &other) const {
  return major == other.major && minor == other.minor && patch == other.patch &&
         prerelease == other.prerelease;
}

// Package implementation
Package::Package(const std::string &id, BuildSystem build_system,
                 const std::string &source)
    : id_(id), name_(id) // Default name to id
      ,
      version_(0, 1, 0) // Default version
      ,
      build_system_(build_system), source_(source), installed_(false) {}

bool Package::validate() const {
  // ID must not be empty
  if (id_.empty()) {
    return false;
  }

  // Name must not be empty
  if (name_.empty()) {
    return false;
  }

  // Version must be valid (non-negative)
  if (version_.major < 0 || version_.minor < 0 || version_.patch < 0) {
    return false;
  }

  // Source must not be empty
  if (source_.empty()) {
    return false;
  }

  // Build system must not be UNKNOWN
  if (build_system_ == BuildSystem::UNKNOWN) {
    return false;
  }

  return true;
}

bool Package::has_dependency(const std::string &package_id) const {
  for (const auto &dep : dependencies_) {
    if (dep.package_id == package_id) {
      return true;
    }
  }
  return false;
}

std::string Package::to_json() const {
  std::ostringstream oss;

  oss << "{\n";
  oss << "  \"id\": \"" << id_ << "\",\n";
  oss << "  \"name\": \"" << name_ << "\",\n";
  oss << "  \"version\": \"" << version_.to_string() << "\",\n";
  oss << "  \"build_system\": \"" << build_system_to_string(build_system_)
      << "\",\n";
  oss << "  \"source\": \"" << source_ << "\"";

  if (!description_.empty()) {
    oss << ",\n  \"description\": \"" << description_ << "\"";
  }

  if (!license_.empty()) {
    oss << ",\n  \"license\": \"" << license_ << "\"";
  }

  if (!homepage_.empty()) {
    oss << ",\n  \"homepage\": \"" << homepage_ << "\"";
  }

  if (!authors_.empty()) {
    oss << ",\n  \"authors\": [";
    for (size_t i = 0; i < authors_.size(); ++i) {
      if (i > 0)
        oss << ", ";
      oss << "\"" << authors_[i] << "\"";
    }
    oss << "]";
  }

  if (!dependencies_.empty()) {
    oss << ",\n  \"dependencies\": [\n";
    for (size_t i = 0; i < dependencies_.size(); ++i) {
      if (i > 0)
        oss << ",\n";
      oss << "    {\n";
      oss << "      \"package\": \"" << dependencies_[i].package_id << "\"";
      if (!dependencies_[i].version_constraint.empty()) {
        oss << ",\n      \"version\": \"" << dependencies_[i].version_constraint
            << "\"";
      }
      if (dependencies_[i].optional) {
        oss << ",\n      \"optional\": true";
      }
      oss << "\n    }";
    }
    oss << "\n  ]";
  }

  oss << "\n}";

  return oss.str();
}

Package Package::from_json(const std::string &json_str) {
  // TODO: Implement proper JSON parsing using nlohmann/json or similar
  // For now, return a placeholder
  throw std::runtime_error(
      "from_json not yet implemented - requires JSON library");
}

} // namespace hpm::core