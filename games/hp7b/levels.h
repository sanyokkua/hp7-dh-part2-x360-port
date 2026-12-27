// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// The shaders in a level file of this engine (*.bin.gz). Both Deathly Hallows games use this format: nothing here is of one game only.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

#include "gpu/disc_shaders.h"

struct LevelPass
{
    std::string technique;                  // Main, MainLAB, LP_NxyzE, ShadowmapDepth...
    gpu::DiscShader vertex, pixel;          // no pixel code: only depth is written
};
// Unpacks a level file. Empty: it cannot be read, is damaged or far too large.
std::vector<uint8_t> unpack_level(const std::string &path);
// Every pass of every effect in an unpacked level, in the file's order. False: the file is damaged.
bool read_level_passes(const std::vector<uint8_t> &level, std::vector<LevelPass> &passes);
