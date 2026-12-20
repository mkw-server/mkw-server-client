# mkw-server

mkw-server is an experimental rework of Mario Kart Wii's (MKW) online play. It replaces the game's peer-to-peer (P2P) netcode with a client-server model while keeping the vanilla experience intact. Ideally, players shouldn't notice any difference from vanilla gameplay, apart from the benefits of better anti-cheat and possibly less lag.

This document covers the project's goals, components at a high level, and current status. Details live in separate documents:

- matchmaking.md *(planned)*: matchmaking changes for mkw-server
- replays.md *(planned)*: replay files and verification
- items.md *(planned)*: server-side item decisions
- setup.md *(planned)*: building and running the project

## Goals

### Remove P2P connections

In vanilla, every client in a room connects directly to every other client. That brings NAT problems, failed connections between specific pairs of players, buggy behavior from P2P matchmaking, IP addresses exposed to everyone in the room, etc. With mkw-server, clients only talk to servers, so this whole class of problems goes away.

### Anti-cheat

- **Replay verification:** MKW is deterministic. This means the same inputs and same received packets produce the same race. mkw-server records each player's inputs, physics state, and received packets, allowing any race to be replayed. A replay that doesn't match what was recorded points to cheating. This catches cheats that change physics or game state, an entire class of cheats. It can't catch cheats that don't impact the race (cosmetic cheats, such as invisible walls, player and item trackers, etc.) or cheats that only produce valid inputs (macros, input bots).
- **Server-side item decisions (anti item-spy):** In vanilla, each client decides which item it gets from an item box, which requires every client to know what everyone else is holding. That's exactly what makes item-spy cheats possible. The plan is for mkw-server to track every player's items and decide what each player gets from item boxes, which would stop item spy. This should still match the vanilla item system 1-to-1.

### Lag improvements (to be determined)

In vanilla, each client sends a race packet to one other client every other frame, round robin. With mkw-server, every client sends one race packet per frame and the server forwards them right away. Updates should arrive more often and more evenly, which should mean less noticeable lag. The cost is an extra hop (client --> server --> client, instead of client --> client), which adds latency, especially for players far from the server. Whether lag actually improves is something we'll have to wait and see.

## Components

| Component | Repository | Role |
|---|---|---|
| **Client** | [mkw-server-client](https://github.com/mkw-server/mkw-server-client) | Mod of the game with the client-side changes that mkw-server's features need. Fork of [MKW-SP](https://mkw-sp.com/). |
| **wfc-server** | [wfc-server](https://github.com/mkw-server/wfc-server) | The central server. A fork of [WiiLink's](https://wiilink.ca/) [wfc-server](https://github.com/WiiLink24/wfc-server) that provides the game's online services (login, friends, matchmaking, etc.) and manages an mkw-server instance for each room. |
| **mkw-server** | [mkw-server](https://github.com/mkw-server/mkw-server) | A standalone executable, one instance per room. Relays race packets between clients, synchronizes the race start, and records each race to a replay file. Each race will then be verified from its replay file *(planned)*. |
| **Patcher** | [wfc-patcher](https://github.com/mkw-server/wfc-patcher) | The payload the client downloads at login. It's being merged into the client (see issue [wfc-patcher#1](https://github.com/mkw-server/wfc-patcher/issues/1)). |

### Communication flow

```mermaid
flowchart LR
    Clients[Clients]
    Clients <-- "login, friends,<br/>matchmaking, etc." --> WFC[wfc-server]
    Clients <-- "race packets" --> MS[mkw-server]
    WFC -- "manages lifecycle" --> MS
    WFC <-- "adding/removing clients" --> MS
```

From client login to racing:

1. Clients log in to wfc-server.
2. Clients enter matchmaking and ask wfc-server for a room with parameters (public room search, join a friend's room, create a private room, etc.).
3. wfc-server places them in a room. When a room is created, wfc-server starts an mkw-server instance for it.
4. wfc-server tells each client mkw-server's address, and tells mkw-server whenever a client joins or leaves.
5. Once connected to mkw-server, clients send all race packets to mkw-server, which forwards them to the rest of the room. Races can start from here.
6. When the room closes, wfc-server stops the room's mkw-server instance.

## Status

*As of December 19, 2026.*

### Implemented

- Matchmaking done entirely by wfc-server.
- Race packets relayed through mkw-server instead of P2P.

### In development

- Replay files and playback: mkw-server writes a replay file after every race and client can play back replays in a special build with desync logging. See [#35](https://github.com/mkw-server/mkw-server-client/issues/35).

### Planned

- **Automated verification**: mkw-server launches a specialized Dolphin fork that loads a replay and reports whether it stayed in sync. A faster verifier based on Kinoko is being considered. See issues [#38](https://github.com/mkw-server/mkw-server-client/issues/38) and [mkw-server#40](https://github.com/mkw-server/mkw-server/issues/40).
- **Server-side item decisions**: blocked until replays work. See issue [#27](https://github.com/mkw-server/mkw-server-client/issues/27).
- **Remote mkw-servers**: instances on machines other than wfc-server, so players can use servers near them. See issue [wfc-server#22](https://github.com/mkw-server/wfc-server/issues/22).

## Issues

New issues are opened in [mkw-server-client](https://github.com/mkw-server/mkw-server-client/issues), even when the work is in another repository. Older issues were often opened in every repository they applied to, so some exist as duplicates across repositories. That practice is being phased out.
