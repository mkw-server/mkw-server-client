#pragma once

#include <Common.hh>

#include <game/util/Registry.hh>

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

// Length of race mode for VS races depending on the number of local players per aid.
constexpr u32 ReplayRaceModeVSOnePlayerLen = 0xa;
constexpr u32 ReplayRaceModeVSTwoPlayerLen = 0xf;

struct __attribute__((packed)) ReplayRaceModeVS {
    u16 hasFinishTime : 13;
    u16 confirmedFinished : 13;
    u16 disconnectedPlayers : 13;
    u8 localPlayerCount : 2;
    u8 p1PlayerId : 4;
    u8 p1FinishTimeMinutes : 6;
    u8 p1FinishTimeSeconds : 6;
    u16 p1FinishTimeMS : 10;
    u16 p1PlayersAhead : 13;
    u8 p2PlayerId : 4;
    u8 p2FinishTimeMinutes : 6;
    u8 p2FinishTimeSeconds : 6;
    u16 p2FinishTimeMS : 10;
    u16 p2PlayersAhead : 13;
};
static_assert(sizeof(ReplayRaceModeVS) == ReplayRaceModeVSTwoPlayerLen);

// TODO: Trim battle record length.
struct ReplayRaceModeBattle {
    u8 _00[0x28 - 0x00];
};

constexpr u32 CalcRaceModeLen(Registry::GameMode gameMode, u8 localPlayerCount) {
    if (Registry::IsBattle(gameMode)) {
        return sizeof(ReplayRaceModeBattle);
    }

    // Assumes the gamemode is VS
    if (localPlayerCount == 2) {
        return ReplayRaceModeVSTwoPlayerLen;
    } else if (localPlayerCount == 1) {
        return ReplayRaceModeVSOnePlayerLen;
    }
    // invalid
    return 0;
}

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

constexpr u32 FixedLen(u8 localPlayerCount, u32 raceModeLen) {
    return sizeof(ReplayRacePacketHeader) + sizeof(ReplayRaceInfo) + raceModeLen +
            (sizeof(ReplayRaceData) * localPlayerCount) + (sizeof(ReplayItem) * localPlayerCount);
}

} // namespace MKWServer
