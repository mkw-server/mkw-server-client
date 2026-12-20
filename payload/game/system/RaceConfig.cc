#include "RaceConfig.hh"

#include "game/net/NetManager.hh"

#include <sp/net/mkw_server/race_verification/ReplayFile.hh>

namespace System {

bool RaceConfig::Scenario::isOnline() const {
    return gameMode >= Registry::GameMode::OnlinePrivateVS &&
            gameMode <= Registry::GameMode::OnlinePrivateBT;
}

bool RaceConfig::Scenario::isOnlineVS() const {
    return gameMode >= Registry::GameMode::OnlinePrivateVS &&
            gameMode <= Registry::GameMode::OnlinePublicVS;
}

bool RaceConfig::Scenario::isOnlineBattle() const {
    return gameMode >= Registry::GameMode::OnlinePrivateBT &&
            gameMode <= Registry::GameMode::OnlinePublicBT;
}

RaceConfig::Scenario &RaceConfig::raceScenario() {
    return m_raceScenario;
}

void RaceConfig::initRace() {
    if (g_isInReplayMode) {
        initReplay();
    }

    REPLACED(initRace)();
}

void RaceConfig::initReplay() {
    auto *replayFile = MKWServer::ReplayFile::Instance();
    if (!replayFile) {
        SP_LOG("replayFile is nullptr!");
        return;
    }

    auto &aidRecord = replayFile->aidRecord(g_aidToReplay);
    if (aidRecord.aid == 0xff) {
        SP_LOG("aid %d isn't in the replay file", g_aidToReplay);
        return;
    }

    auto &header = replayFile->header();
    m_menuScenario.playerCount = header.playerCount;
    m_menuScenario.course = header.course;
    m_menuScenario.engineClass = header.engineClass;
    m_menuScenario.gameMode = header.gameMode;
    m_menuScenario.battleType = header.battleType;
    m_menuScenario.modeFlags = header.modeFlags;
    m_menuScenario.seed1 = header.seed1;

    m_menuScenario.localPlayerCount = aidRecord.localPlayerCount;
    m_menuScenario.hudCount = aidRecord.localPlayerCount;
    m_menuScenario.seed2 = aidRecord.aidConfig.seed2;

    auto *inputManager = System::InputManager::Instance();
    for (u8 i = 0; i < aidRecord.localPlayerCount; i++) {
        s8 localPlayersPlayerId = replayFile->localPlayersPlayerId(g_aidToReplay, i);
        auto &localPlayerRecord = replayFile->playerRecord(localPlayersPlayerId);
        inputManager->playerProxy(i)->setDriftType(localPlayerRecord.driftType);
    }

    for (u8 playerId = 0; playerId < 12; playerId++) {
        auto &playerRecord = replayFile->playerRecord(playerId);
        auto &player = m_menuScenario.players.at(playerId);
        if (playerRecord.playerId == 0xff) {
            player.type = Registry::PlayerType::None;
            continue;
        }

        player.type = playerRecord.aid == g_aidToReplay ? Registry::PlayerType::Local :
                                                          Registry::PlayerType::Online;
        player.character = playerRecord.character;
        player.vehicle = playerRecord.vehicle;
        player.startingSpot = playerRecord.startingSpot;
        player.team = playerRecord.team;
        player.rankIconId = playerRecord.rankIconId;
        player.points = playerRecord.points;
        player.rating = playerRecord.rating;
    }

    Net::NetManager::Instance()->initReplayMMInfo(g_aidToReplay);
}

RaceConfig *RaceConfig::Instance() {
    return s_instance;
}

} // namespace System
