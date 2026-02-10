#pragma once

#include <string>
#include <vector>
#include <memory>

namespace hpm::core {

enum class BuildSystem {
    NINJA,
    MSVC,
    GCC,
    CLANG,
    CMAKE,
    MAKE,
    UNKNOWN
};

// Convert BuildSystem enum to string
std::string build_system_to_string(BuildSystem bs);

// Parse string to BuildSystem enum
BuildSystem string_to_build_system(const std::string& str);

// Dependency structure
struct Dependency {
    std::string package_id;
    std::string version_constraint;  // e.g., ">=1.0.0", "~2.3.0"
    bool optional;

    Dependency(const std::string& id, 
               const std::string& version = "", 
               bool opt = false)
        : package_id(id), version_constraint(version), optional(opt) {}
};

// Version information
struct Version {
    int major;
    int minor;
    int patch;
    std::string prerelease;  // e.g., "alpha", "beta.1"

    Version(int maj = 0, int min = 0, int pat = 0, const std::string& pre = "")
        : major(maj), minor(min), patch(pat), prerelease(pre) {}

    std::string to_string() const;
    
    // Comparison operators
    bool operator<(const Version& other) const;
    bool operator==(const Version& other) const;
    bool operator<=(const Version& other) const { return *this < other || *this == other; }
    bool operator>(const Version& other) const { return !(*this <= other); }
    bool operator>=(const Version& other) const { return !(*this < other); }
};

class Package {
public:
    // Constructor
    Package(const std::string& id, 
            BuildSystem build_system, 
            const std::string& source);

    // Destructor
    ~Package() = default;

    // Getters
    const std::string& get_id() const { return id_; }
    const std::string& get_name() const { return name_; }
    const Version& get_version() const { return version_; }
    BuildSystem get_build_system() const { return build_system_; }
    const std::string& get_source() const { return source_; }
    const std::string& get_description() const { return description_; }
    const std::vector<Dependency>& get_dependencies() const { return dependencies_; }
    const std::vector<std::string>& get_authors() const { return authors_; }
    const std::string& get_license() const { return license_; }
    const std::string& get_homepage() const { return homepage_; }
    bool is_installed() const { return installed_; }
    const std::string& get_install_path() const { return install_path_; }

    // Setters
    void set_name(const std::string& name) { name_ = name; }
    void set_version(const Version& version) { version_ = version; }
    void set_description(const std::string& desc) { description_ = desc; }
    void set_license(const std::string& license) { license_ = license; }
    void set_homepage(const std::string& homepage) { homepage_ = homepage; }
    void set_installed(bool installed) { installed_ = installed; }
    void set_install_path(const std::string& path) { install_path_ = path; }

    // Add dependencies and authors
    void add_dependency(const Dependency& dep) { dependencies_.push_back(dep); }
    void add_author(const std::string& author) { authors_.push_back(author); }

    // Operations
    bool validate() const;
    bool has_dependency(const std::string& package_id) const;
    
    // Serialization
    std::string to_json() const;
    static Package from_json(const std::string& json_str);

private:
    std::string id_;                          // Unique package identifier
    std::string name_;                        // Display name
    Version version_;                         // Package version
    BuildSystem build_system_;                // Build system to use
    std::string source_;                      // Git URL or source location
    std::string description_;                 // Package description
    std::vector<Dependency> dependencies_;    // Package dependencies
    std::vector<std::string> authors_;        // Package authors
    std::string license_;                     // License type
    std::string homepage_;                    // Project homepage
    bool installed_;                          // Installation status
    std::string install_path_;                // Where package is installed
};

} // namespace hpm::core