// tests/test_version_util.cpp
#include <cassert>
#include <iostream>
#include <vector>
#include <hpm/util/versionparse.h>

using namespace hpm::util;

// ANSI color codes
#define RED     "\033[0;31m"
#define GREEN   "\033[0;32m"
#define YELLOW  "\033[0;33m"
#define BLUE    "\033[0;34m"
#define CYAN    "\033[0;36m"
#define RESET   "\033[0m"

void test_parse() {
    std::cout << CYAN << "Testing parse()..." << RESET << "\n";
    
    // Valid versions
    auto v1 = parse("1.2.3");
    assert(v1.has_value());
    assert(v1->major() == 1);
    assert(v1->minor() == 2);
    assert(v1->patch() == 3);
    
    // With 'v' prefix
    auto v2 = parse("v2.0.0");
    assert(v2.has_value());
    assert(v2->major() == 2);
    
    // Invalid version
    auto v3 = parse("invalid");
    assert(!v3.has_value());
    
    std::cout << GREEN << "  ✓ parse() tests passed" << RESET << "\n";
}

void test_parse_strict() {
    std::cout << CYAN << "Testing parse_strict()..." << RESET << "\n";
    
    auto v1 = parse_strict("1.2.3");
    assert(v1.major() == 1);
    
    try {
        auto v2 = parse_strict("invalid");
        assert(false); // Should throw
    } catch (const std::invalid_argument& e) {
        // Expected
    }
    
    std::cout << GREEN << "  ✓ parse_strict() tests passed" << RESET << "\n";
}

void test_is_valid() {
    std::cout << CYAN << "Testing is_valid()..." << RESET << "\n";
    
    assert(is_valid("1.2.3"));
    assert(is_valid("v1.2.3"));
    assert(is_valid("0.0.1"));
    assert(!is_valid("1.2"));
    assert(!is_valid("invalid"));
    assert(!is_valid(""));
    
    std::cout << GREEN << "  ✓ is_valid() tests passed" << RESET << "\n";
}

void test_compare() {
    std::cout << CYAN << "Testing compare()..." << RESET << "\n";
    
    auto v1 = parse_strict("1.2.3");
    auto v2 = parse_strict("1.2.4");
    auto v3 = parse_strict("2.0.0");
    
    assert(compare(v1, v2) < 0);
    assert(compare(v2, v1) > 0);
    assert(compare(v1, v1) == 0);
    assert(compare(v1, v3) < 0);
    
    // String version
    assert(compare("1.2.3", "1.2.4") < 0);
    assert(compare("2.0.0", "1.9.9") > 0);
    
    std::cout << GREEN << "  ✓ compare() tests passed" << RESET << "\n";
}

void test_parse_range() {
    std::cout << CYAN << "Testing parse_range()..." << RESET << "\n";
    
    auto r1 = parse_range(">=1.2.3");
    assert(r1.has_value());
    assert(r1->op == RangeOp::GTE);
    
    auto r2 = parse_range("^1.0.0");
    assert(r2.has_value());
    assert(r2->op == RangeOp::CARET);
    
    auto r3 = parse_range("latest");
    assert(r3.has_value());
    assert(r3->op == RangeOp::LATEST);
    
    auto r4 = parse_range("1.2.3");
    assert(r4.has_value());
    assert(r4->op == RangeOp::EXACT);
    
    std::cout << GREEN << "  ✓ parse_range() tests passed" << RESET << "\n";
}

void test_range_satisfies() {
    std::cout << CYAN << "Testing range satisfies()..." << RESET << "\n";
    
    auto v1_2_3 = parse_strict("1.2.3");
    auto v1_5_0 = parse_strict("1.5.0");
    auto v2_0_0 = parse_strict("2.0.0");
    
    // Exact
    auto exact = parse_range("1.2.3").value();
    assert(exact.satisfies(v1_2_3));
    assert(!exact.satisfies(v1_5_0));
    
    // Greater than or equal
    auto gte = parse_range(">=1.2.3").value();
    assert(gte.satisfies(v1_2_3));
    assert(gte.satisfies(v1_5_0));
    assert(gte.satisfies(v2_0_0));
    
    // Less than
    auto lt = parse_range("<2.0.0").value();
    assert(lt.satisfies(v1_2_3));
    assert(lt.satisfies(v1_5_0));
    assert(!lt.satisfies(v2_0_0));
    
    // Caret (^1.2.3 means >=1.2.3 <2.0.0)
    auto caret = parse_range("^1.2.3").value();
    assert(caret.satisfies(v1_2_3));
    assert(caret.satisfies(v1_5_0));
    assert(!caret.satisfies(v2_0_0));
    
    // Tilde (~1.2.3 means >=1.2.3 <1.3.0)
    auto tilde = parse_range("~1.2.3").value();
    assert(tilde.satisfies(v1_2_3));
    auto v1_2_9 = parse_strict("1.2.9");
    assert(tilde.satisfies(v1_2_9));
    auto v1_3_0 = parse_strict("1.3.0");
    assert(!tilde.satisfies(v1_3_0));
    
    // Latest
    auto latest = parse_range("latest").value();
    assert(latest.satisfies(v1_2_3));
    assert(latest.satisfies(v2_0_0));
    
    std::cout << GREEN << "  ✓ range satisfies() tests passed" << RESET << "\n";
}

void test_is_in_range() {
    std::cout << CYAN << "Testing is_in_range()..." << RESET << "\n";
    
    assert(is_in_range("1.2.3", ">=1.0.0"));
    assert(is_in_range("1.5.0", "^1.0.0"));
    assert(!is_in_range("2.0.0", "^1.0.0"));
    assert(is_in_range("1.2.5", "~1.2.0"));
    assert(!is_in_range("1.3.0", "~1.2.0"));
    assert(is_in_range("v1.5.0", ">=1.2.0"));
    
    std::cout << GREEN << "  ✓ is_in_range() tests passed" << RESET << "\n";
}

void test_parse_package_spec() {
    std::cout << CYAN << "Testing parse_package_spec()..." << RESET << "\n";
    
    // No version specified (latest)
    auto spec1 = parse_package_spec("vim");
    assert(spec1.has_value());
    assert(spec1->name == "vim");
    assert(spec1->wants_latest());
    
    // Explicit latest
    auto spec2 = parse_package_spec("vim@latest");
    assert(spec2.has_value());
    assert(spec2->name == "vim");
    assert(spec2->wants_latest());
    
    // Version constraint
    auto spec3 = parse_package_spec("vim@>=1.2.0");
    assert(spec3.has_value());
    assert(spec3->name == "vim");
    assert(spec3->constraint == ">=1.2.0");
    assert(!spec3->wants_latest());
    
    // Caret
    auto spec4 = parse_package_spec("react@^18.0.0");
    assert(spec4.has_value());
    assert(spec4->name == "react");
    assert(spec4->range.op == RangeOp::CARET);
    
    // Exact version
    auto spec5 = parse_package_spec("lodash@4.17.21");
    assert(spec5.has_value());
    assert(spec5->name == "lodash");
    assert(spec5->range.op == RangeOp::EXACT);
    
    std::cout << GREEN << "  ✓ parse_package_spec() tests passed" << RESET << "\n";
}

void test_parse_tags() {
    std::cout << CYAN << "Testing parse_tags()..." << RESET << "\n";
    
    std::vector<std::string> tags = {
        "v1.0.0",
        "v2.5.1",
        "v1.8.3",
        "v2.1.0"
    };
    
    auto versions = parse_tags(tags);
    assert(versions.size() == 4);
    
    // Should be sorted descending
    assert(versions[0].major() == 2);
    assert(versions[0].minor() == 5);
    assert(versions[3].major() == 1);
    assert(versions[3].minor() == 0);
    
    std::cout << GREEN << "  ✓ parse_tags() tests passed" << RESET << "\n";
}

void test_filter_by_range() {
    std::cout << CYAN << "Testing filter_by_range()..." << RESET << "\n";
    
    std::vector<std::string> tags = {
        "v1.0.0", "v1.2.5", "v1.5.0", "v2.0.0", "v2.1.3"
    };
    auto versions = parse_tags(tags);
    
    auto range = parse_range("^1.0.0").value();
    auto filtered = filter_by_range(versions, range);
    
    // Should only include 1.x versions
    assert(filtered.size() == 3);
    for (const auto& v : filtered) {
        assert(v.major() == 1);
    }
    
    std::cout << GREEN << "  ✓ filter_by_range() tests passed" << RESET << "\n";
}

void test_latest_satisfying() {
    std::cout << CYAN << "Testing latest_satisfying()..." << RESET << "\n";
    
    std::vector<std::string> tags = {
        "v1.0.0", "v1.2.5", "v1.5.0", "v2.0.0", "v2.1.3"
    };
    auto versions = parse_tags(tags);
    
    auto range1 = parse_range("^1.0.0").value();
    auto latest1 = latest_satisfying(versions, range1);
    assert(latest1.has_value());
    assert(latest1->major() == 1);
    assert(latest1->minor() == 5);
    
    auto range2 = parse_range(">=2.0.0").value();
    auto latest2 = latest_satisfying(versions, range2);
    assert(latest2.has_value());
    assert(latest2->major() == 2);
    assert(latest2->minor() == 1);
    
    std::cout << GREEN << "  ✓ latest_satisfying() tests passed" << RESET << "\n";
}

void test_resolve_version() {
    std::cout << CYAN << "Testing resolve_version()..." << RESET << "\n";
    
    std::vector<std::string> tags = {
        "v1.0.0", "v1.2.5", "v1.5.0", "v2.0.0", "v2.1.3"
    };
    auto versions = parse_tags(tags);
    
    // Latest
    auto spec1 = parse_package_spec("vim@latest").value();
    auto resolved1 = resolve_version(spec1, versions);
    assert(resolved1.has_value());
    assert(resolved1->major() == 2);
    assert(resolved1->minor() == 1);
    
    // Constraint
    auto spec2 = parse_package_spec("vim@^1.0.0").value();
    auto resolved2 = resolve_version(spec2, versions);
    assert(resolved2.has_value());
    assert(resolved2->major() == 1);
    assert(resolved2->minor() == 5);
    
    std::cout << GREEN << "  ✓ resolve_version() tests passed" << RESET << "\n";
}

void test_stable_only() {
    std::cout << CYAN << "Testing stable_only()..." << RESET << "\n";
    
    std::vector<std::string> tags = {
        "v1.0.0",
        "v2.0.0-alpha.1",
        "v2.0.0-beta.1",
        "v2.0.0",
        "v2.1.0"
    };
    auto versions = parse_tags(tags);
    auto stable = stable_only(versions);
    
    // Should only have stable versions
    assert(stable.size() == 3);
    for (const auto& v : stable) {
        assert(!is_prerelease(v));
    }
    
    std::cout << GREEN << "  ✓ stable_only() tests passed" << RESET << "\n";
}

void test_is_prerelease() {
    std::cout << CYAN << "Testing is_prerelease()..." << RESET << "\n";
    
    auto stable = parse_strict("1.2.3");
    auto alpha = parse_strict("2.0.0-alpha.1");
    auto beta = parse_strict("2.0.0-beta");
    
    assert(!is_prerelease(stable));
    assert(is_prerelease(alpha));
    assert(is_prerelease(beta));
    
    std::cout << GREEN << "  ✓ is_prerelease() tests passed" << RESET << "\n";
}

void test_component_accessors() {
    std::cout << CYAN << "Testing component accessors..." << RESET << "\n";
    
    auto v = parse_strict("1.2.3");
    assert(major(v) == 1);
    assert(minor(v) == 2);
    assert(patch(v) == 3);
    
    std::cout << GREEN << "  ✓ component accessor tests passed" << RESET << "\n";
}

int main() {
    std::cout << BLUE << "==============================" << RESET << "\n";
    std::cout << BLUE << "Running Version Utility Tests" << RESET << "\n";
    std::cout << BLUE << "==============================" << RESET << "\n\n";
    
    try {
        test_parse();
        test_parse_strict();
        test_is_valid();
        test_compare();
        test_parse_range();
        test_range_satisfies();
        test_is_in_range();
        test_parse_package_spec();
        test_parse_tags();
        test_filter_by_range();
        test_latest_satisfying();
        test_resolve_version();
        test_stable_only();
        test_is_prerelease();
        test_component_accessors();
        
        std::cout << "\n" << GREEN << "✓ All version utility tests passed!" << RESET << "\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n" << RED << "🗙 Test failed: " << e.what() << RESET << "\n";
        return 1;
    }
}