// XGetGameRegion answers as a USA console does (XC_GAME_REGION_NA_ALL, 0xFF)
// for the USA release: Deathly Hallows - Part 1 shows US English text
// (frontend_eng_us) only for exactly 0xFF, British English for anything else
// (the old "all regions" 0x03FF). A source check of
// runtime/kernel/imports_unleashed.cpp, given as the argument. From the repo root:
//   clang++ -std=c++20 -O2 tests/game_region_test.cpp -o build/game_region_test
//   build/game_region_test runtime/kernel/imports_unleashed.cpp
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        std::printf("usage: game_region_test runtime/kernel/imports_unleashed.cpp\n");
        return 2;
    }
    std::ifstream f(argv[1]);
    std::stringstream ss;
    ss << f.rdbuf();
    const std::string src = ss.str();
    const size_t at = src.find("uint32_t XGetGameRegion()");
    if (at == std::string::npos)
    {
        std::printf("FAIL: XGetGameRegion not found\n");
        return 1;
    }
    const std::string body = src.substr(at, src.find('}', at) - at);
    if (body.find("region::IsPalEs() ? 0x03FF : 0x00FF") == std::string::npos)
    {
        std::printf("FAIL: XGetGameRegion must answer 0x00FF (North America) for the USA release:\n%s\n", body.c_str());
        return 1;
    }
    std::printf("game_region_test: passed\n");
    return 0;
}
