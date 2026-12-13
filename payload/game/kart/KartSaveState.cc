#include "KartSaveState.hh"

#include "game/kart/KartBullet.hh"

#include <cstring>

namespace Kart {

KartSaveState::KartSaveState(KartAccessor accessor, KartDynamics *dynamics, KartItem *item) {
    save(accessor, dynamics, item);
}

void KartSaveState::save(KartAccessor accessor, KartDynamics *dynamics, KartItem *item) {
    m_externalVel = dynamics->m_externalVel;
    m_internalVel = dynamics->m_internalVel;
    m_inBullet = dynamics->m_inBullet;
    m_mainRot = dynamics->m_mainRot;
    m_pos = dynamics->m_pos;

    m_internalSpeed = accessor.move->m_internalSpeed;
    m_boostState.m_types = accessor.move->m_boost.m_types;
    m_boostState.m_boostMultipler = accessor.move->m_boost.m_boostMultipler;
    m_boostState.m_boostAcceleration = accessor.move->m_boost.m_boostAcceleration;
    m_boostState.m_1c = accessor.move->m_boost.m_1c;
    m_boostState.m_boostSpeedLimit = accessor.move->m_boost.m_boostSpeedLimit;
    m_up = accessor.move->m_up;
    m_dir = accessor.move->m_dir;

    m_airtime = accessor.state->m_airtime;

    m_item = *item;

    for (u8 i = 0; i < accessor.settings->tireCount; i++) {
        m_wheelPhysics[i].m_realPos = accessor.tire[i]->m_wheelPhysics->m_realPos;
        m_wheelPhysics[i].m_lastPos = accessor.tire[i]->m_wheelPhysics->m_lastPos;
        m_wheelPhysics[i].m_lastPosDiff = accessor.tire[i]->m_wheelPhysics->m_lastPosDiff;
    }
}

void KartSaveState::reload(KartAccessor accessor, KartDynamics *dynamics, KartItem *item) {
    dynamics->m_externalVel = m_externalVel;
    dynamics->m_internalVel = m_internalVel;
    dynamics->m_mainRot = m_mainRot;
    dynamics->m_pos = m_pos;

    accessor.move->m_internalSpeed = m_internalSpeed;
    accessor.move->m_boost.m_types = m_boostState.m_types;
    accessor.move->m_boost.m_boostMultipler = m_boostState.m_boostMultipler;
    accessor.move->m_boost.m_boostAcceleration = m_boostState.m_boostAcceleration;
    accessor.move->m_boost.m_1c = m_boostState.m_1c;
    accessor.move->m_boost.m_boostSpeedLimit = m_boostState.m_boostSpeedLimit;
    accessor.move->m_up = m_up;
    accessor.move->m_dir = m_dir;

    accessor.state->m_airtime = m_airtime;

    *item = m_item;

    for (u8 i = 0; i < accessor.settings->tireCount; i++) {
        accessor.tire[i]->m_wheelPhysics->m_realPos = m_wheelPhysics[i].m_realPos;
        accessor.tire[i]->m_wheelPhysics->m_lastPos = m_wheelPhysics[i].m_lastPos;
        accessor.tire[i]->m_wheelPhysics->m_lastPosDiff = m_wheelPhysics[i].m_lastPosDiff;
    }

    if (dynamics->m_inBullet && !m_inBullet) {
        accessor.bullet->cancelBullet();
    } else if (!dynamics->m_inBullet && m_inBullet) {
        accessor.bullet->activateBullet(0xFF);
    }
}

} // namespace Kart
