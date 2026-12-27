// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// levels.cpp: a made-up level with one effect, and damaged ones. With level files as arguments, it prints what they hold.
#include "../levels.cpp"
#include <cstdio>
#include <set>

static int failures;
#define CHECK(x) ((x) ? (void)0 : (void)(failures++, printf("levels_test.cpp:%d: %s\n", __LINE__, #x)))

static void add(Bytes &b, uint32_t v) { for (int s = 24; s >= 0; s -= 8) b.push_back((uint8_t)(v >> s)); }
static void add_name(Bytes &b, uint32_t id, const char *s) { add(b, id), b.insert(b.end(), s, s + strlen(s) + 1); }
// The smallest container: a header, no inputs, one unit of code.
static void add_shader(Bytes &b, bool vertex)
{
    const size_t from = b.size();
    for (const uint32_t v : {CONTAINER | (uint32_t)vertex, 0x60u, 12u, 0u, 0u, 0u, 0x24u, 0u, 0u}) add(b, v);
    add(b, 0), add(b, 12);                                      // where the code starts, and its bytes
    b.resize(from + 0x60 + 12);
}
static Bytes level()
{
    Bytes names;
    add(names, 3);
    add_name(names, 7, "Main"), add_name(names, 9, "ShadowmapDepth_Opaque"), add_name(names, 11, "TEX:a");
    Bytes b;
    add(b, (uint32_t)names.size()), b.insert(b.end(), names.begin(), names.end());
    b.resize((b.size() + 3) & ~(size_t)3);
    add(b, 2), add(b, 6), add(b, NOBODY), add(b, 7);
    add(b, 1), add(b, 8), add(b, NOBODY), add(b, 9);
    for (const bool vertex : {true, false, true, false, true, true, false}) add_shader(b, vertex);
    return b;
}

int main(int count, char **files)
{
    std::vector<LevelPass> passes;
    CHECK(read_level_passes(level(), passes));
    CHECK(passes.size() == 4);
    if (passes.size() == 4)
    {
        CHECK(passes[0].technique == "Main" && passes[1].technique == "Main" && passes[2].technique == "ShadowmapDepth_Opaque" && passes[3].technique == LAST);
        CHECK(!passes[1].pixel.code.empty() && passes[2].pixel.code.empty());
    }
    Bytes b = level();
    b.resize(20), CHECK(!read_level_passes(b, passes));
    b = level(), b[4] = 0x7F, CHECK(!read_level_passes(b, passes));
    CHECK(!read_level_passes({}, passes));
    CHECK(!read_level_passes({0, 0, 0, 0}, passes));           // a header that is cut off
    for (size_t cut = 0; cut < level().size(); cut++) b = level(), b.resize(cut), passes.clear(), read_level_passes(b, passes);
    CHECK(unpack_level("/nowhere").empty());
    for (int i = 1; i < count; i++)
    {
        passes.clear();
        const bool good = read_level_passes(unpack_level(files[i]), passes);
        CHECK(good);
        std::map<std::string, int> techniques;
        for (const LevelPass &p : passes) techniques[p.technique + (p.pixel.code.empty() ? " (depth)" : "")]++;
        printf("%s: %zu passes\n", files[i], passes.size());
        for (const auto &[name, n] : techniques) printf("  %s %d", name.c_str(), n);
        printf("\n");
    }
    printf(failures ? "levels_test: FAILED\n" : "levels_test: ok\n");
    return failures != 0;
}
