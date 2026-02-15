#pragma once

#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <vendor/semver.hpp>


namespace hpm::util {

    using Version = semver::version<uint16_t>;
    
    inline std::optional<Version> parse(std::string verString) noexcept {
        Version ver;
        if(semver::parse(verString, ver)) {
            return ver;
        }
        return std::nullopt;
    }
    
    static Version parse_strict(std::string verString) {
        auto result = parse(verString);
        if(!result) {
            throw std::invalid_argument("Invalid Version String " + std::string(verString));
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

};