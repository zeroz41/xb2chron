#include "unit_7100979E10.h"

#include <new>

TUnk_E551D8::TUnk_E551D8() : m_count(0) {}

TUnk_E551D8::~TUnk_E551D8() {
    m_items.term();
}

TUnk_E551D8* TUnk_E551D8::fn_710097C3A0() {
    void* block = fn_710096C370(2, sizeof(TUnk_E551D8));
    if (!block) {
        return 0;
    }
    return new (block) TUnk_E551D8;
}

AkUInt32 TUnk_E551D8::fn_710097AF50() const {
    return 3;
}

AkUInt32 TUnk_E551D8::fn_710097AF60() const {
    return 10;
}

TUnk_E55600::TUnk_E55600() : m_block(0), m_blockCount(0), m_flag(true) {}

TUnk_E55600::~TUnk_E55600() {
    if (m_block) {
        fn_710096C3B0(2, m_block);
        m_block = 0;
        m_blockCount = 0;
    }
    m_ids.term();
}

TUnk_E55600* TUnk_E55600::fn_710097DB10() {
    void* block = fn_710096C370(2, sizeof(TUnk_E55600));
    if (!block) {
        return 0;
    }
    return new (block) TUnk_E55600;
}

// Slot 58: forwards to the base slot unchanged.
void TUnk_E55600::fn_7100975680() {
    TUnk_E56158::fn_7100975680();
}

void TUnk_E55600::fn_7100975860(AkUInt32 in_id, AkUInt8 in_value) {
    if (in_id == 0x3D) {
        m_aux.m_value = in_value;
        return;
    }
    TUnk_E56158::fn_7100975860(in_id, in_value);
}

AkUInt32 TUnk_E55600::fn_710097AF50() const {
    return 3;
}

AkUInt32 TUnk_E55600::fn_710097AF60() const {
    return 12;
}

AkUInt32 TUnk_E54EB8::fn_710097AFB0() {
    return 1;
}

TUnk_E55A28::~TUnk_E55A28() {}

void* TUnk_E55A28::fn_710097EED0() {
    return 0;
}
