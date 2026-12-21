#include "KartObject.hh"

#include "game/system/RaceManager.hh"

namespace Kart {

int dumb_counter = 0;
void KartObject::calc() {
    auto state = System::RaceManager::Instance()->raceState();
    if(state != System::RaceManager::RaceState::IntroCamera || dumb_counter++ <= 142) {
        REPLACED(calc)();
    } else if (state == System::RaceManager::RaceState::IntroCamera) {
        PlayerModel_update(this->m_model);
    }
}

} // namespace Kart
