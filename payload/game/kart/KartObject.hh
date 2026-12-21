#pragma once

#include "game/kart/KartObjectProxy.hh"
#include "game/kart/KartSub.hh"

extern "C" void PlayerModel_update(void*);

namespace Kart {

class KartObject : public KartObjectProxy {
public:
    void REPLACED(init)();
    REPLACE void init();
    REPLACE void calcEarly();
    void REPLACED(calcLate)();
    REPLACE void calcLate();

    void REPLACED(calc)();
    REPLACE void calc();

private:
    u8 _0x0c[0x10 - 0x0c];
    KartSub *m_sub;
    KartSettings *m_settings;
    void* m_model;

public:
    KartAccessor m_accessor;
};
static_assert(sizeof(KartObject) == 0x80);

} // namespace Kart
