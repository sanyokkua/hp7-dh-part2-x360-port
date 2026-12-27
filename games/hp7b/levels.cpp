// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// A level file is one zlib stream. Unpacked, big-endian: the size of the name table, the number of names, then for each its number and its
// zero-ended text, not aligned; behind them the level's things. An effect is a list of techniques {passes, number, FFFFFFFF, name}, then the
// compiled shaders of all their passes in that order: a vertex shader and its pixel shader, or a vertex shader alone where only depth is
// written. The last technique has no such record; one with 16 passes before it may lack one, too.
#include "levels.h"

#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <zlib.h>

namespace
{
using Bytes = std::vector<uint8_t>;
constexpr uint32_t CONTAINER = 0x102A1100, VERTEX = 1, NOBODY = 0xFFFFFFFF, MOST_PASSES = 64;
constexpr const char *LAST = "HAL9000";                         // a view of the developers' tools

uint32_t word(const Bytes &b, size_t at)
{
    uint32_t v = 0;
    if (at < b.size() && b.size() - at >= 4) memcpy(&v, &b[at], 4);
    return __builtin_bswap32(v);
}

bool read_names(const Bytes &b, std::map<uint32_t, std::string> &names)
{
    const size_t end = word(b, 0) + (size_t)4;
    const uint32_t count = word(b, 4);
    if (end < 8 || end > b.size() || count > (end - 8) / 5) return false;
    size_t at = 8;
    for (uint32_t i = 0; i < count; i++)
    {
        if (at + 4 >= end) return false;
        const void *stop = memchr(&b[at + 4], 0, end - at - 4);
        if (!stop) return false;
        const char *text = (const char *)&b[at + 4];
        names.emplace(word(b, at), std::string(text, (const char *)stop));
        at = (size_t)((const uint8_t *)stop - b.data()) + 1;
    }
    return true;
}
}   // namespace

Bytes unpack_level(const std::string &path)
{
    constexpr size_t MOST = 512u << 20, PART = 32u << 20;       // the largest: 254 MB
    std::ifstream f(path, std::ios::binary);
    const std::streamoff size = f.seekg(0, std::ios::end).tellg();
    if (size <= 0 || size > (std::streamoff)MOST) return {};
    Bytes packed((size_t)size);
    if (!f.seekg(0).read((char *)packed.data(), size)) return {};
    Bytes out;
    z_stream z = {};
    z.next_in = const_cast<Bytef *>(packed.data()), z.avail_in = (uInt)packed.size();
    if (inflateInit(&z) != Z_OK) return {};
    int state = Z_OK;
    while (state == Z_OK && out.size() < MOST)
    {
        const size_t had = out.size();
        out.resize(had + PART);
        z.next_out = &out[had], z.avail_out = PART;
        state = inflate(&z, Z_NO_FLUSH);
        out.resize(out.size() - z.avail_out);
    }
    inflateEnd(&z);
    return state == Z_STREAM_END ? out : Bytes();
}

bool read_level_passes(const Bytes &b, std::vector<LevelPass> &passes)
{
    std::map<uint32_t, std::string> names;
    if (!read_names(b, names)) return false;
    std::vector<std::string> techniques;                        // of the effect being read, one entry a pass
    std::vector<LevelPass> effect;
    const auto finish = [&] {
        for (size_t i = 0; i < effect.size(); i++)
            effect[i].technique = i < techniques.size() ? techniques[i] : i + 1 == effect.size() ? LAST : "MainLAB";
        passes.insert(passes.end(), std::make_move_iterator(effect.begin()), std::make_move_iterator(effect.end()));
        if (!effect.empty()) techniques.clear();
        effect.clear();
    };
    for (size_t at = (word(b, 0) + (size_t)7) & ~(size_t)3; at + 8 <= b.size(); at += 4)
    {
        const uint32_t v = word(b, at);
        if (v == NOBODY && at >= 8)
        {
            const uint32_t count = word(b, at - 8);
            if (!count || count > MOST_PASSES) continue;
            const auto name = names.find(word(b, at + 4));
            if (name == names.end() || name->second.find_first_of(":|") != std::string::npos) continue;
            if (!effect.empty()) finish();
            techniques.insert(techniques.end(), count, name->second);
        }
        else if ((v & ~VERTEX) == CONTAINER)
        {
            gpu::DiscShader shader;
            if (!gpu::read_container(&b[at], b.size() - at, shader)) continue;     // other data that looks like one
            if (!shader.pixel) effect.push_back({{}, std::move(shader), {}});
            else if (effect.empty() || !effect.back().pixel.code.empty()) return false;
            else effect.back().pixel = std::move(shader);
            at += word(b, at + 4) + (size_t)word(b, at + 8) - 4;
            at &= ~(size_t)3;
        }
    }
    finish();
    return true;
}
