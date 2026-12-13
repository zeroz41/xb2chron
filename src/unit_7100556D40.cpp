#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/unit_71005B9C90.h"
#include "classes/gf/unit_71005BF9A0.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObjSetupEnemy.h"
#include "classes/gf/GfObjSetupBlade.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/fw/PadManager.h"
#include "ml/PadVibrationInfo.h"

#include <cstring>

// The wave battle's object watcher (Switch 2 only, Mercenaries Plus): 87 slots for the objects it follows, the first
// six for the party. No symbol, RTTI or donor names its members.

namespace gf {

GfWaveBattleObjWatcher::GfWaveBattleObjWatcher() {
    std::memset(m_slots, 0, sizeof(m_slots));
    for (int i = 0; i < 87; i++) {
        m_slots[i].m_handle = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
        m_slots[i].m_property = nullptr;
        m_slots[i].m_id = -1;
    }
    m_target = nullptr;
    m_active = false;
    m_idle = true;
    GfObjManager::addListener(this, static_cast<OBJEVT>(0));
}

GfWaveBattleObjWatcher::~GfWaveBattleObjWatcher() {
    GfObjManager::removeListener(this);
}

int GfWaveBattleObjWatcher::fn_7100556E20(GF_OBJ_HANDLE* handle) {
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return -1;
    }
    int index = 0;
    for (Slot& slot : m_slots) {
        if (slot.m_handle == handle) {
            return index;
        }
        index++;
    }
    return -1;
}

int GfWaveBattleObjWatcher::fn_7100556E90() {
    int count = 0;
    for (int i = 0; i < 6; i++) {
        if (m_slots[i].m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            count++;
        }
    }
    return count;
}

GfWaveBattleObjWatcher::Slot* GfWaveBattleObjWatcher::fn_7100556EE0(GF_OBJ_HANDLE* handle) {
    // the handle test inside the loop (unswitched out of it) gives the original's byte-count loop
    for (Slot& slot : m_slots) {
        if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_handle == handle) {
            return &slot;
        }
    }
    return nullptr;
}

GfWaveBattleObjWatcher::Slot* GfWaveBattleObjWatcher::fn_7100556F50(unsigned int index) {
    if (index < 87) {
        return &m_slots[index];
    }
    return nullptr;
}

GfWaveBattleObjWatcher::Slot* GfWaveBattleObjWatcher::fn_7100556F70() {
    for (int i = 0; i < 6; i++) {
        Slot& slot = m_slots[i];
        if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
            TUnk_E3FD40* property = static_cast<TUnk_E3FD40*>(slot.m_property);
            if (property->fn_71005BC0F0() && property->fn_71005BB7B0() && property->fn_71005BB7A0() == 0) {
                return &slot;
            }
        }
    }
    return nullptr;
}

unsigned int GfWaveBattleObjWatcher::fn_7100557540() {
    unsigned int elements = 0;
    if (m_active == true) {
        for (int i = 0; i < 6; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                TUnk_E3FD40* member = static_cast<TUnk_E3FD40*>(slot.m_property);
                if (member->fn_71005BC0F0() && member->m_soundTriggers[1].m_ready) {
                    elements |= 1 << (member->fn_71005BBFA0() - 1);
                }
            }
        }
    }
    return elements;
}

bool GfWaveBattleObjWatcher::fn_7100557770() {
    if (m_active == true) {
        for (int i = 0; i < 6; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                TUnk_E3FD40* property = static_cast<TUnk_E3FD40*>(slot.m_property);
                if (property->fn_71005BC0F0() && property->m_soundTriggers[0].m_ready) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool GfWaveBattleObjWatcher::fn_7100557900() {
    if (m_active == true) {
        for (int i = 6; i < 36; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(slot.m_property);
                if (enemy->fn_71005B8800() && enemy->fn_71005B8F30()) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool GfWaveBattleObjWatcher::fn_71005579A0() {
    if (m_active == true) {
        for (int i = 6; i < 36; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(slot.m_property);
                if (enemy->fn_71005B8800() && (enemy->m_reservedA & 0xFE) == 2) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool GfWaveBattleObjWatcher::fn_7100557A40(float radius, const ::mm::Vec3& pos) {
    if (m_active == true) {
        // the flattened offset lives across the loop: its fourth lane is kept in a stack slot (ldr q / str q)
        ::mm::Vec3 flat;
        for (int i = 6; i < 36; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(slot.m_property);
                if (enemy->fn_71005B8800()) {
                    ::mm::Vec3 d = enemy->fn_71005B7DE0() - pos;
                    flat = ::mm::Vec3(d.x, 0.0f, d.z);
                    if (flat.dot(flat) <= radius * radius) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

void GfWaveBattleObjWatcher::fn_7100557120(std::vector<Slot*, ::mm::mtl::StlAllocator<Slot*> >& out) {
    for (int i = 0; i < 6; i++) {
        Slot& slot = m_slots[i];
        if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            out.push_back(&slot);
        }
    }
}

void GfWaveBattleObjWatcher::fn_7100557260(std::vector<Slot*, ::mm::mtl::StlAllocator<Slot*> >& out) {
    for (int i = 6; i < 36; i++) {
        Slot& slot = m_slots[i];
        if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            out.push_back(&slot);
        }
    }
}

void GfWaveBattleObjWatcher::fn_7100557390(std::vector<Slot*, ::mm::mtl::StlAllocator<Slot*> >& out) {
    Slot& slot = m_slots[66];
    if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        out.push_back(&slot);
    }
}

unsigned int GfWaveBattleObjWatcher::fn_71005574A0() {
    unsigned int elements = 0;
    if (m_active == true) {
        for (int i = 6; i < 36; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(slot.m_property);
                if (enemy->fn_71005B8800()) {
                    elements |= enemy->fn_71005B88B0();
                }
            }
        }
    }
    return elements;
}

bool GfWaveBattleObjWatcher::fn_7100557B20(unsigned char attr) {
    if (m_active == true) {
        for (int i = 0; i < 6; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                TUnk_E3FD40* member = static_cast<TUnk_E3FD40*>(slot.m_property);
                if (member->fn_71005BC0F0() && member->fn_71005BBFA0() == attr) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool GfWaveBattleObjWatcher::fn_7100557D20() {
    if (m_active == true) {
        for (int i = 0; i < 6; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                if (static_cast<TUnk_E3FD40*>(slot.m_property)->fn_71005BC0F0()) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool GfWaveBattleObjWatcher::fn_7100557E60() {
    if (m_active == true) {
        for (int i = 6; i < 36; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                if (static_cast<GfComPropertyWaveEnemy*>(slot.m_property)->fn_71005B8800()) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool GfWaveBattleObjWatcher::fn_7100557EE0() {
    Slot& slot = m_slots[66];
    if (m_active == true && slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
        TUnk_E3FD08* gimmick = static_cast<TUnk_E3FD08*>(slot.m_property);
        TUnk_E3FF08* counter = gimmick->m_counter;
        if (gimmick->fn_71005BA1C0() && static_cast<int>(counter->m_restNum) > 0) {
            return false;
        }
        // its own return: the two outcomes stay branches (one shared return folds them into a cset)
        return true;
    }
    return true;
}

bool GfWaveBattleObjWatcher::fn_7100557F50() {
    for (int i = 0; i < 6; i++) {
        if (m_slots[i].m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            return false;
        }
    }
    return true;
}

void GfWaveBattleObjWatcher::fn_7100557F90() {
    if (m_active == true) {
        for (int i = 0; i < 6; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                TUnk_E3FD40* member = static_cast<TUnk_E3FD40*>(slot.m_property);
                member->fn_71005BCCF0();
                member->fn_71005BCD30();
            }
        }
    }
}

void GfWaveBattleObjWatcher::fn_71005580A0(int vibration) {
    if (m_active == true) {
        for (int i = 0; i < 6; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                TUnk_E3FD40* member = static_cast<TUnk_E3FD40*>(slot.m_property);
                if (member->fn_71005BC0F0() && member->fn_71005BB7B0()) {
                    int pad = member->fn_71005BB7A0();
                    ml::PadVibrationInfo info;
                    fw::PadManager::fn_710018D460(&info, static_cast<fw::VibrationID>(vibration));
                    fw::PadManager::fn_710018D640(pad, info);
                }
            }
        }
    }
}

void GfWaveBattleObjWatcher::fn_7100558440(bool on) {
    if (m_active == true) {
        for (int i = 0; i < 6; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                static_cast<TUnk_E3FD40*>(slot.m_property)->fn_71005BCD80(on);
            }
        }
    }
}

void GfWaveBattleObjWatcher::fn_7100558530(int mode) {
    if (m_active == true) {
        unsigned int padEnable = mode == 1 ? 0x3FFF : mode == 2 ? 0x3F00 : 0;
        for (int i = 0; i < 6; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                static_cast<TUnk_E3FD40*>(slot.m_property)->m_padEnable = padEnable;
            }
        }
    }
}

void GfWaveBattleObjWatcher::fn_71005585F0(bool on) {
    if (m_active == true) {
        for (int i = 0; i < 6; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                TUnk_E3FD40* member = static_cast<TUnk_E3FD40*>(slot.m_property);
                member->m_state = (member->m_state & ~0x400u) | (on ? 0 : 0x400);
                member->fn_71005BCBC0(on);
            }
        }
    }
}

void GfWaveBattleObjWatcher::fn_71005583A0(bool on) {
    if (m_active == true) {
        for (int i = 6; i < 36; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(slot.m_property);
                enemy->fn_71005B9590(on);
                enemy->fn_71005B95A0(on);
                enemy->fn_71005B95D0(on);
            }
        }
    }
}

void GfWaveBattleObjWatcher::fn_7100558760(bool on) {
    if (m_active == true) {
        m_idle = on;
        for (int i = 6; i < 36; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(slot.m_property);
                enemy->m_flags = (enemy->m_flags & ~0x2000u) | (on ? 0 : 0x2000);
                enemy->fn_71005B7C70(on);
            }
        }
    }
}

void GfWaveBattleObjWatcher::fn_71005587F0(bool on) {
    if (m_active == true) {
        Slot& slot = m_slots[66];
        if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
            static_cast<TUnk_E3FD08*>(slot.m_property)->fn_71005BA170(on);
        }
    }
}

void GfWaveBattleObjWatcher::fn_7100558820(bool on) {
    if (m_active == true) {
        for (int i = 67; i < 77; i++) {
            if (m_slots[i].m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
                GfObjAcc acc(m_slots[i].m_handle);
                acc.setDisp(OBJDISP(0x10), on);
            }
        }
    }
}

void GfWaveBattleObjWatcher::fn_71005589D0(bool on) {
    if (m_active == true) {
        for (int i = 77; i < 87; i++) {
            if (m_slots[i].m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
                GfObjAcc acc(m_slots[i].m_handle);
                acc.setDisp(OBJDISP(0x10), on);
            }
        }
    }
}

void GfWaveBattleObjWatcher::fn_7100558B80(GF_OBJ_HANDLE* handle, bool on) {
    if (m_active) {
        Slot* slot = fn_7100556EE0(handle);
        if (slot != nullptr && slot->m_property != nullptr) {
            TUnk_E3FD40* member = static_cast<TUnk_E3FD40*>(slot->m_property);
            member->m_state = (member->m_state & ~0x400u) | (on ? 0 : 0x400);
            member->fn_71005BCBC0(on);
        }
    }
}

GfWaveBattleObjWatcher::Slot* GfWaveBattleObjWatcher::fn_7100558C10() {
    return m_target;
}

void GfWaveBattleObjWatcher::fn_7100558C20(GF_OBJ_HANDLE* target) {
    m_target = nullptr;
    if (Slot* slot = fn_7100556EE0(target)) {
        m_target = slot;
    }
}

void GfWaveBattleObjWatcher::fn_7100558C90() {
    for (int i = 0; i < 6; i++) {
        Slot& slot = m_slots[i];
        if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
            static_cast<TUnk_E3FD40*>(slot.m_property)->fn_71005BBD80();
        }
    }
}

void GfWaveBattleObjWatcher::fn_7100558D50(GF_OBJ_HANDLE* handle) {
    GfObjSetup* setup = GfObjManager::getObjInfo(handle)->m_setup;
    GfObjSetupEnemy* enemy =
        setup->getRTTI()->isKindOf(&GfObjSetupEnemy::m_rtti) ? static_cast<GfObjSetupEnemy*>(setup) : nullptr;
    if (enemy->m_createType == 7 || enemy->m_createType == 8) {
        fn_7100559470(handle);
        GfObjAcc acc(handle);
        if (!acc.isEnemyBlade()) {
            for (int i = 6; i < 36; i++) {
                Slot& slot = m_slots[i];
                if (slot.m_handle == handle) {
                    break;
                }
                if (slot.m_handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
                    slot.m_handle = handle;
                    return;
                }
            }
        } else {
            for (int i = 36; i < 66; i++) {
                Slot& slot = m_slots[i];
                if (slot.m_handle == handle) {
                    break;
                }
                if (slot.m_handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
                    slot.m_handle = handle;
                    return;
                }
            }
        }
    }
}

void GfWaveBattleObjWatcher::fn_7100559470(GF_OBJ_HANDLE* handle) {
    GfObjSetup* setup = GfObjManager::getObjInfo(handle)->m_setup;
    GfObjSetupEnemy* enemy =
        setup->getRTTI()->isKindOf(&GfObjSetupEnemy::m_rtti) ? static_cast<GfObjSetupEnemy*>(setup) : nullptr;
    if (enemy->m_partyVoice != 1) {
        return;
    }
    for (int i = 0; i < 6; i++) {
        Slot& slot = m_slots[i];
        if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
            static_cast<TUnk_E3FD40*>(slot.m_property)->fn_71005BC700();
        }
    }
}

void GfWaveBattleObjWatcher::fn_7100559570(GF_OBJ_HANDLE* handle) {
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(handle);
    if (gmk == nullptr || gmk->getGmkType() != gmk::GmkType(3)) {
        return;
    }
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    GfComProperty* property = obj->getComponent<GfComProperty>(GFCOM_SLOT_PROPERTY);
    if (property == nullptr) {
        return;
    }
    for (int i = 67; i < 77; i++) {
        Slot& slot = m_slots[i];
        if (slot.m_handle == handle) {
            return;
        }
        if (slot.m_handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            slot.m_handle = handle;
            slot.m_property = property;
            slot.m_id = i;
            return;
        }
    }
}

void GfWaveBattleObjWatcher::fn_7100559740(GF_OBJ_HANDLE* handle) {
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(handle);
    if (gmk == nullptr || gmk->getGmkType() != gmk::GmkType(0x12)) {
        return;
    }
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    GfComProperty* property = obj->getComponent<GfComProperty>(GFCOM_SLOT_PROPERTY);
    if (property == nullptr) {
        return;
    }
    for (int i = 77; i < 87; i++) {
        Slot& slot = m_slots[i];
        if (slot.m_handle == handle) {
            return;
        }
        if (slot.m_handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            slot.m_handle = handle;
            slot.m_property = property;
            slot.m_id = i;
            return;
        }
    }
}

void GfWaveBattleObjWatcher::listenerGfObj(OBJEVT evt, GF_OBJ_HANDLE* handle, unsigned int arg) {
    switch (evt) {
    case 1:
        switch (static_cast<int>(arg)) {
        case 4: {
            GfObjSetup* setup = GfObjManager::getObjInfo(handle)->m_setup;
            GfObjSetupBlade* blade =
                setup->getRTTI()->isKindOf(&GfObjSetupBlade::m_rtti) ? static_cast<GfObjSetupBlade*>(setup) : nullptr;
            if (blade->m_createType == 3) {
                Slot& slot = m_slots[blade->m_bladeSet];
                if (slot.m_handle != handle && slot.m_handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
                    slot.m_handle = handle;
                }
            }
            break;
        }
        case 5:
            fn_7100558D50(handle);
            break;
        }
        break;
    case 2:
        switch (static_cast<int>(arg)) {
        case 4: {
            int index = fn_7100556E20(handle);
            if (index >= 0) {
                GfObj* obj = GfObjUtil::getObj(handle);
                if (obj == nullptr) {
                    return;
                }
                TUnk_E3FD40* property = obj->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
                if (property == nullptr) {
                    return;
                }
                m_slots[index].m_property = property;
                m_slots[index].m_id = index;
            }
            break;
        }
        case 5: {
            int index = fn_7100556E20(handle);
            if (index >= 0) {
                GfObj* obj = GfObjUtil::getObj(handle);
                if (obj == nullptr) {
                    return;
                }
                GfComPropertyWaveEnemy* property = obj->getComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
                if (property == nullptr) {
                    return;
                }
                m_slots[index].m_property = property;
                m_slots[index].m_id = index;
            }
            break;
        }
        case 6:
            fn_7100559570(handle);
            break;
        case 7:
            fn_7100559740(handle);
            break;
        case 8: {
            gmk::AGmkBase* gmk = gmk::getBindedGmkInst(handle);
            if (gmk == nullptr || gmk->getGmkType() != gmk::GmkType(0x41)) {
                return;
            }
            GfObj* obj = GfObjUtil::getObj(handle);
            if (obj == nullptr) {
                return;
            }
            TUnk_E3FD08* property = obj->getComponent<TUnk_E3FD08>(GFCOM_SLOT_PROPERTY);
            if (property == nullptr) {
                return;
            }
            Slot& slot = m_slots[66];
            if (slot.m_handle == handle) {
                return;
            }
            if (slot.m_handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
                slot.m_handle = handle;
                slot.m_property = property;
                slot.m_id = 66;
            }
            break;
        }
        }
        break;
    case 4:
        if (arg - 4 <= 4) {
            for (Slot& slot : m_slots) {
                if (slot.m_handle == handle) {
                    slot.m_handle = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
                    slot.m_property = nullptr;
                    slot.m_id = -1;
                }
            }
        }
        break;
    }
}

}  // namespace gf
