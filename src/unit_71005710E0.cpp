// Switch 2 only (Mercenaries Plus): GfWaveBattleSePlayer, the wave battle's sound effect player (its own pack
// se_btl_mer.xsp, the battle SE rows, a list of the keyed sounds played lately). No symbol, RTTI or donor names the
// class or this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfComSound.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/fw/FrameworkMemory.h"
#include "classes/fw/SoundManager.h"
#include "classes/fw/SoundPack.h"
#include "classes/fw/SoundResource.h"
#include "classes/fw/unit_710072AC40.h"
#include "fw/UpdateInfo.h"
#include "mm/mtl/FixStr.h"
#include "plugin/Bdat.h"
#include "unit_710055FFC0.h"

namespace gf {

GfWaveBattleSePlayer::GfWaveBattleSePlayer(GfGameWaveBattle* owner)
    : m_owner(owner), m_interval(0.0f), m_played(getAllocator(static_cast<ALLOCATOR>(0))), m_resource(nullptr) {
    fn_7100571130();
}

void GfWaveBattleSePlayer::fn_7100571130() {
    m_interval = Bdat::getValCheckU16(GfDataBdat::getFP(500), "Value", 55) * 0.01f;
    ::fw::SoundResource::SetupInfo info;
    info.category = 4;
    info.priority = 0;
    info.maxSound = 8;
    m_resource = ::fw::SoundResource::request(::fw::FrameworkMemory::getAllocator(8), "/sound/se/se_btl_mer.xsp", info,
                                              static_cast< ::fw::LOAD_PRIO>(10));
    if (m_resource != nullptr) {
        mm::mtl::FixStr<128> bank(m_resource->m_path.m_str);
        ::fw::SoundManager::get()->fn_7100197380(bank);
        bank += ".bnk";
        ::fw::SoundManager::get()->fn_71001987C0(bank.m_str, 0);
    }
}

GfWaveBattleSePlayer::~GfWaveBattleSePlayer() {
    fn_71005712C0();
}

void GfWaveBattleSePlayer::fn_71005712C0() {
    m_played.clear();
    if (m_resource != nullptr) {
        mm::mtl::FixStr<128> bank(m_resource->m_path.m_str);
        ::fw::SoundManager::get()->fn_7100197380(bank);
        bank += ".bnk";
        ::fw::fn_710072CEC0(bank.m_str);
        if (m_resource != nullptr) {
            m_resource->release();
            m_resource = nullptr;
        }
    }
}

// fn_71005713E0 and fn_7100571600 are not identical yet (their keyed-sound search loop): see the lane's wip

bool GfWaveBattleSePlayer::fn_71005717E0(int id) {
    ::fw::SoundManager* manager = ::fw::SoundManager::get();
    ::fw::SoundPack* pack = m_resource != nullptr ? m_resource->getSoundPack() : nullptr;
    union { unsigned int bits; float value; } volume;
    volume.bits = Bdat::getValCheck(GfDataBdat::getFP(516), "volume", id, 8);
    return manager->playSe(id, pack, volume.value, static_cast< ::fw::SoundCategory>(0)) != 0;
}

void GfWaveBattleSePlayer::fn_7100571880(const ::fw::UpdateInfo& info) {
    if (m_played.empty()) {
        return;
    }
    for (mm::mtl::List<PlayedSe>::iterator it = m_played.begin(); it != m_played.end();) {
        it->m_time += info.m_deltaTime;
        if (it->m_time >= m_interval) {
            it = m_played.erase(it);
        } else {
            ++it;
        }
    }
}

void GfWaveBattleSePlayer::fn_7100571920() {
    while (m_resource != nullptr && !m_resource->valid()) {
        m_owner->fn_710054CBE0(0);
    }
}

}  // namespace gf
