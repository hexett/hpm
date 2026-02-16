#pragma once
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>
#include <cctype>
#include <vendor/semver.hpp>

namespace hpm::util {
    using Version = semver::version<uint16_t>;

    
    
    inline std::optional<Version> parse(std::string verString) noexcept {
        // Strip 'v' prefix if present (common in git tags)
        if (!verString.empty() && verString[0] == 'v') {
            verString = verString.substr(1);
        }
        
        Version ver;
        if(semver::parse(verString, ver)) {
            return ver;
        }
        return std::nullopt;
    }
    
    static Version parse_strict(std::string verString) {
        auto result = parse(verString);
        if(!result) {
            throw std::invalid_argument("Invalid Version String " + verString);
        }
        return *result;
    }
    
    static bool is_valid(std::string version_str) noexcept {
        return parse(version_str).has_value();
    }
    
    static int compare(const Version& v1, const Version& v2) noexcept {
        if (v1 < v2) return -1;
        if (v1 > v2) return 1;
        return 0;
    }
    
    static int compare(std::string v1, std::string v2) {
        return compare(parse_strict(v1), parse_strict(v2));
    }
    
    // Range operators for package management
    enum class RangeOp {
        EXACT,      // ==1.2.3 or 1.2.3
        GTE,        // >=1.2.3
        GT,         // >1.2.3
        LTE,        // <=1.2.3
        LT,         // <1.2.3
        CARET,      // ^1.2.3 (compatible: >=1.2.3 <2.0.0)
        TILDE,      // ~1.2.3 (approximately: >=1.2.3 <1.3.0)
        LATEST      // latest (get newest version)
    };
    
    // Helper for C++17 compatibility
    inline bool starts_with(std::string_view str, std::string_view prefix) {
        return str.size() >= prefix.size() && 
               str.compare(0, prefix.size(), prefix) == 0;
    }
    
    struct VersionRange {
        RangeOp op;
        std::optional<Version> version;  // nullopt for LATEST
        
        bool satisfies(const Version& v) const {
            if (op == RangeOp::LATEST) {
                return true;  // latest matches everything
            }
            
            if (!version) return false;
            
            switch (op) {
                case RangeOp::EXACT:
                    return v == *version;
                case RangeOp::GTE:
                    return v >= *version;
                case RangeOp::GT:
                    return v > *version;
                case RangeOp::LTE:
                    return v <= *version;
                case RangeOp::LT:
                    return v < *version;
                case RangeOp::CARET:
                    return satisfies_caret(v);
                case RangeOp::TILDE:
                    return satisfies_tilde(v);
                case RangeOp::LATEST:
                    return true;
            }
            return false;
        }
        
    private:
        bool satisfies_caret(const Version& v) const {
            if (!version || v < *version) return false;
            
            // ^1.2.3 := >=1.2.3 <2.0.0
            if (version->major() > 0) {
                return v.major() == version->major();
            }
            // ^0.2.3 := >=0.2.3 <0.3.0
            if (version->minor() > 0) {
                return v.major() == 0 && v.minor() == version->minor();
            }
            // ^0.0.3 := >=0.0.3 <0.0.4
            return v.major() == 0 && v.minor() == 0 && v.patch() == version->patch();
        }
        
        bool satisfies_tilde(const Version& v) const {
            if (!version || v < *version) return false;
            // ~1.2.3 := >=1.2.3 <1.3.0
            return v.major() == version->major() && v.minor() == version->minor();
        }
    };
    
    // Package specification from command line
    struct PackageSpec {
        std::string name;           // "vim"
        std::string constraint;     // ">=1.2", "latest", "^1.0.0", etc.
        VersionRange range;
        
        // Check if this spec wants the latest version
        bool wants_latest() const {
            return range.op == RangeOp::LATEST;
        }
    };

    static std::optional<VersionRange> parse_range(std::string_view range_str) {
        if (range_str.empty()) return std::nullopt;
        
        // Check for "latest"
        if (range_str == "latest") {
            return VersionRange{RangeOp::LATEST, std::nullopt};
        }
        
        RangeOp op = RangeOp::EXACT;
        std::string_view ver_str = range_str;
        
        // Determine operator (using C++17 compatible starts_with)
        if (starts_with(range_str, ">=")) {
            op = RangeOp::GTE;
            ver_str = range_str.substr(2);
        } else if (starts_with(range_str, "<=")) {
            op = RangeOp::LTE;
            ver_str = range_str.substr(2);
        } else if (starts_with(range_str, ">")) {
            op = RangeOp::GT;
            ver_str = range_str.substr(1);
        } else if (starts_with(range_str, "<")) {
            op = RangeOp::LT;
            ver_str = range_str.substr(1);
        } else if (starts_with(range_str, "^")) {
            op = RangeOp::CARET;
            ver_str = range_str.substr(1);
        } else if (starts_with(range_str, "~")) {
            op = RangeOp::TILDE;
            ver_str = range_str.substr(1);
        } else if (starts_with(range_str, "==")) {
            op = RangeOp::EXACT;
            ver_str = range_str.substr(2);
        }
        
        // Trim whitespace
        while (!ver_str.empty() && std::isspace(ver_str.front())) {
            ver_str = ver_str.substr(1);
        }
        
        auto version = parse(std::string(ver_str));
        if (!version) return std::nullopt;
        
        return VersionRange{op, *version};
    }
    
    // Parse "package@constraint" format (e.g., "vim@>=1.2", "vim@latest")
    static std::optional<PackageSpec> parse_package_spec(std::string_view spec) {
        auto at_pos = spec.find('@');
        
        // No @ means install latest
        if (at_pos == std::string_view::npos) {
            std::string name(spec);
            return PackageSpec{
                name,
                "latest",
                VersionRange{RangeOp::LATEST, std::nullopt}
            };
        }
        
        std::string name(spec.substr(0, at_pos));
        std::string_view constraint_str = spec.substr(at_pos + 1);
        
        // Check for "latest" keyword
        if (constraint_str == "latest") {
            return PackageSpec{
                name,
                "latest",
                VersionRange{RangeOp::LATEST, std::nullopt}
            };
        }
        
        // Parse as version range
        auto range = parse_range(constraint_str);
        if (!range) return std::nullopt;
        
        return PackageSpec{
            name,
            std::string(constraint_str),
            *range
        };
    }
    
    // Check if version satisfies range
    static bool is_in_range(std::string version_str, std::string_view range_str) {
        auto version = parse(version_str);
        auto range = parse_range(range_str);
        
        return version && range && range->satisfies(*version);
    }
    
    // Filter versions that match a range
    static std::vector<Version> filter_by_range(
        const std::vector<Version>& versions,
        const VersionRange& range
    ) {
        std::vector<Version> result;
        std::copy_if(versions.begin(), versions.end(),
                     std::back_inserter(result),
                     [&range](const Version& v) { return range.satisfies(v); });
        return result;
    }
    
    // Get the latest version that satisfies a range
    static std::optional<Version> latest_satisfying(
        const std::vector<Version>& versions,
        const VersionRange& range
    ) {
        auto matching = filter_by_range(versions, range);
        if (matching.empty()) return std::nullopt;
        
        return *std::max_element(matching.begin(), matching.end());
    }
    
    // Resolve a package spec to a specific version from available versions
    static std::optional<Version> resolve_version(
        const PackageSpec& spec,
        const std::vector<Version>& available_versions
    ) {
        if (available_versions.empty()) return std::nullopt;
        
        // If wants latest, return the newest version
        if (spec.wants_latest()) {
            return *std::max_element(available_versions.begin(), available_versions.end());
        }
        
        // Otherwise find latest that satisfies the constraint
        return latest_satisfying(available_versions, spec.range);
    }
    
    // Parse multiple git tags into versions
    static std::vector<Version> parse_tags(const std::vector<std::string>& tags) {
        std::vector<Version> versions;
        for (const auto& tag : tags) {
            if (auto v = parse(tag)) {
                versions.push_back(*v);
            }
        }
        // Sort descending (newest first)
        std::sort(versions.begin(), versions.end(), std::greater<Version>());
        return versions;
    }
    
    // Filter to only stable versions (no prereleases)
    static std::vector<Version> stable_only(const std::vector<Version>& versions) {
        std::vector<Version> result;
        std::copy_if(versions.begin(), versions.end(),
                     std::back_inserter(result),
                     [](const Version& v) { return v.prerelease_tag().empty(); });
        return result;
    }
    
    // Check if version is prerelease
    static bool is_prerelease(const Version& v) noexcept {
        return !v.prerelease_tag().empty();
    }
    
    // Get major/minor/patch components (these are member variables, not functions)
    static uint16_t major(const Version& v) noexcept { return v.major(); }
    static uint16_t minor(const Version& v) noexcept { return v.minor(); }
    static uint16_t patch(const Version& v) noexcept { return v.patch(); }
};