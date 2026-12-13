#include "SaveStateManager.hh"

extern "C" {
#include "revolution.h"
}
#include <tuple>

#include "game/item/ItemDirector.hh"

namespace SP {

SaveStateManager *SaveStateManager::s_instance = nullptr;

void SaveStateManager::CreateInstance() {
    if (s_instance) {
        return;
    }

    s_instance = new SaveStateManager;
}

void SaveStateManager::DestroyInstance() {
    if (!s_instance) {
        return;
    }

    delete s_instance;
    s_instance = nullptr;
}

auto SaveStateManager::GetKartState() {
    auto kartObjectManager = Kart::KartObjectManager::Instance();
    auto kartObject = kartObjectManager->object(0);
    auto dynamics = kartObject->getKartDynamics();

    auto item = Item::ItemDirector::Instance()->getKartItem();

    return std::make_tuple(kartObject->m_accessor, dynamics, item);
}

void SaveStateManager::save() {
    auto [accessor, dynamics, item] = GetKartState();
    m_kartSaveState.emplace(accessor, dynamics, item);
}

void SaveStateManager::reload() {
    if (m_kartSaveState.has_value()) {
        auto [accessor, dynamics, item] = GetKartState();
        (*m_kartSaveState).reload(accessor, dynamics, item);
    } else {
        SP_LOG("SaveStateManager: Reload requested without save!");
    }
}

void SaveStateManager::processInput(bool isPressed) {
    if (!isPressed) {
        if (m_framesHeld == 0) {
            return;
        }

        if (m_framesHeld <= 30 && m_kartSaveState.has_value()) {
            SP_LOG("Reloading!");
            reload();
        } else {
            SP_LOG("Saving!");
            save();
        }

        m_framesHeld = 0;
    } else if (m_framesHeld != 255) {
        m_framesHeld++;
    }
}

} // namespace SP
