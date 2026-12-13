#pragma once

#include <Common.hh>

namespace MKWServer {

// This file contains all constant length records used in replay race packets. The goal is to make
// these records as small as possible to reduce replay file size, such that replays sync with the
// live race. RaceData and Item lengths vary by the local player count. This is almost but not quite
// the entire replay race packet; this file is missing the Event record (the single variable length
// record).

struct ReplayRacePacketHeader {
    u8 eventLength;
};

// TODO: Might need lagFrames?
struct ReplayRaceInfo {
    u16 time;
};

// TODO: Trim.
struct ReplayRaceMode {
    u8 _00[0x28 - 0x00];
};

// TODO: Trim.
// One or two exist depending on the local player count.
struct ReplayRaceData {
    u8 _00[0x40 - 0x00];
};

// TODO: Trim.
// One or two exist depending on the local player count.
struct ReplayItem {
    u8 _0[0x8 - 0x0];
};

constexpr u32 FixedLen(u8 localPlayerCount) {
    return sizeof(ReplayRacePacketHeader) + sizeof(ReplayRaceInfo) + sizeof(ReplayRaceMode) +
            (sizeof(ReplayRaceData) * localPlayerCount) + (sizeof(ReplayItem) * localPlayerCount);
}

} // namespace MKWServer
