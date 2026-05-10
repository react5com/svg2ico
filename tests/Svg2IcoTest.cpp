#include <catch2/catch_test_macros.hpp>
#include "Svg2Ico.hpp"
#include <filesystem>
#include <fstream>

TEST_CASE("Svg2Ico::ReadUtf8File") {
    // Create a temporary test file
    auto testPath = std::filesystem::temp_directory_path() / "test.svg";
    std::ofstream file(testPath);
    file << "<svg></svg>";
    file.close();

    std::string content = svg2ico::ReadUtf8File(testPath);
    REQUIRE(content == "<svg></svg>");
    
    std::filesystem::remove(testPath);
}

TEST_CASE("Svg2Ico::ReadUtf8File with missing file") {
    auto testPath = std::filesystem::temp_directory_path() / "nonexistent.svg";
    std::string content = svg2ico::ReadUtf8File(testPath);
    REQUIRE(content.empty());
}
