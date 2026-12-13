#include "KartDynamics.hh"

namespace Kart {

const Vec3 *KartDynamics::pos() const {
    return &m_pos;
}

const Vec3 *KartDynamics::externalVel() const {
    return &m_externalVel;
}

const Vec3 *KartDynamics::internalVel() const {
    return &m_internalVel;
}

const Vec3 *KartDynamics::movingRoadVel() const {
    return &m_movingRoadVel;
}

const Vec3 *KartDynamics::movingWaterVel() const {
    return &m_movingWaterVel;
}

} // namespace Kart
