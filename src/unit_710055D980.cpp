// Switch 2 only: GfGameWaveBattle's sound category and owner data (Switch 1's GfArenaJingle, in GfAppendWire, has
// the sound category's constructor, update and stop code).
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfSound.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfGameParty.h"
#include "fw/UpdateInfo.h"
#include "gf/GfPlayFactory.h"
#include "gf/MapJumpForBattleStart.h"

namespace gf {

GfWaveBattleSoundCategory::GfWaveBattleSoundCategory()
    : m_category(reinterpret_cast<GF_SE_CATEGORY_HANDLE*>(-1)), m_delay(0.0f), m_fadeTime(0.0f), m_bgm(0) {
    if (GfSound* sound = GfSound::get()) {
        m_category = sound->createCategoryHandle();
    }
}

GfWaveBattleSoundCategory::~GfWaveBattleSoundCategory() {
    if (GfSound* sound = GfSound::get()) {
        sound->releaseCategoryHandle(m_category);
    }
}

void GfWaveBattleSoundCategory::fn_710055D9F0(const fw::UpdateInfo& info) {
    GfSound* sound = GfSound::get();
    if (sound == nullptr) {
        return;
    }
    if (m_delay > 0.0f) {
        m_delay -= info.m_deltaTime;
        if (m_delay <= 0.0f) {
            m_delay = 0.0f;
            m_handle = sound->playBgm(m_bgm, m_fadeTime, false, 0, static_cast<fw::SoundCategory>(3));
            m_fadeTime = 0.0f;
            m_bgm = 0;
        }
    }
    if (m_handle.isValid() && !sound->isPlaying(m_handle)) {
        fn_710055DAE0();
    }
}

void GfWaveBattleSoundCategory::fn_710055DAE0() {
    if (GfSound* sound = GfSound::get()) {
        m_delay = 0.0f;
        m_bgm = 0;
        sound->setCategoryVolume(m_category, static_cast<fw::SoundCategory>(1), 1.0f, 1.0f);
        sound->stopBgm(m_handle, 1.0f);
        m_handle.clear();
    }
}

GfWaveBattleOwnerData::ReturnPoint::ReturnPoint() : m_mapJump(0) {}

GfWaveBattleOwnerData::GfWaveBattleOwnerData(GfGameWaveBattle* owner) : m_owner(owner), m_busy(false), m_playArg(0) {}

GfWaveBattleOwnerData::~GfWaveBattleOwnerData() {}

void GfWaveBattleOwnerData::fn_710055DC40(unsigned int arg) {
    m_playArg = arg;
}

void GfWaveBattleOwnerData::fn_710055DC50() {
    if (m_owner->fn_710054D310()) {
        return;
    }
    m_returnPoint.m_mapJump = GfGameManager::getMapJumpID();
    GfGameParty::getPartyPosition(m_returnPoint.m_posInfo);
}

void GfWaveBattleOwnerData::fn_710055DCA0() {
    MapJumpForBattleStart param = {m_playArg, 1, 0};
    GfPlayFactory::fn_710038DBF0(param);
    m_busy = true;
}

void GfWaveBattleOwnerData::fn_710055DEA0() {
    if (m_busy == true) {
        do {
            m_owner->fn_710054CBE0(0);
        } while (m_busy);
    }
}

void GfWaveBattleOwnerData::fn_710055DEF0() {
    m_busy = false;
}

}  // namespace gf
