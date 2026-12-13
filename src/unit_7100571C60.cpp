// Switch 2 only (Mercenaries Plus): GfWaveBattleGroupTable's code (see classes/gf/unit_710054C580.h); the destroy and
// end-battle states' members follow in unit_7100575EA0.
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfGameVoice.h"
#include "classes/gf/unit_71005BA290.h"
#include "ml/MTRand.h"
#include "plugin/Bdat.h"

namespace gf {

GfWaveBattleGroupTable::~GfWaveBattleGroupTable() {
    for (GroupVoices::value_type& group : m_groupVoices) {
        for (KindVoices::value_type& kind : *group.second) {
            kind.second->clear();
            if (kind.second != nullptr) {
                delete kind.second;
                kind.second = nullptr;
            }
        }
        group.second->clear();
        if (group.second != nullptr) {
            delete group.second;
            group.second = nullptr;
        }
    }
    m_groupVoices.clear();
    fn_7100572180();
}

// every timer of timers deleted, then the map emptied
static void deleteTimers(GfWaveBattleGroupTable::TimerMap& timers) {
    for (GfWaveBattleGroupTable::TimerMap::value_type& entry : timers) {
        if (entry.second != nullptr) {
            delete entry.second;
            entry.second = nullptr;
        }
    }
    timers.clear();
}

void GfWaveBattleGroupTable::fn_7100572180() {
    deleteTimers(m_kind0Timers);
    deleteTimers(m_kind1Timers);
    deleteTimers(m_kind2Timers);
    deleteTimers(m_kind16Timers);
    deleteTimers(m_kind4Timers);
    deleteTimers(m_kind11Timers);
    deleteTimers(m_kind5Timers);
}

// each running wait of timers counted down by dt
static void stepTimers(GfWaveBattleGroupTable::TimerMap& timers, float dt) {
    for (GfWaveBattleGroupTable::TimerMap::value_type& entry : timers) {
        if (entry.second->m_wait > 0.0f) {
            entry.second->m_wait -= dt;
        }
    }
}

void GfWaveBattleGroupTable::fn_7100573C00(const ::fw::UpdateInfo& info) {
    stepTimers(m_kind0Timers, info.m_deltaTime);
    stepTimers(m_kind1Timers, info.m_deltaTime);
    stepTimers(m_kind2Timers, info.m_deltaTime);
    stepTimers(m_kind16Timers, info.m_deltaTime);
    stepTimers(m_kind4Timers, info.m_deltaTime);
    stepTimers(m_kind11Timers, info.m_deltaTime);
    stepTimers(m_kind5Timers, info.m_deltaTime);
    m_voices.fn_71005719D0(info.m_deltaTime);
}

void GfWaveBattleGroupTable::fn_7100573E20() {
    int count = m_voices.m_properties.size();
    if (count > 0) {
        for (int i = 0; i < count - 1; ++i) {
            int other = ml::mtRand(i, count);
            TUnk_E3FD40* property = m_voices.m_properties[i];
            m_voices.m_properties[i] = m_voices.m_properties[other];
            m_voices.m_properties[other] = property;
        }
        while (m_voices.m_properties.size() > 3) {
            m_voices.m_properties.erase(m_voices.m_properties.begin());
        }
        m_voices.m_countdown.fn_710055F310(ml::mtRandf1(2.0f, 3.0f));
    }
}

int GfWaveBattleGroupTable::fn_7100574560(unsigned char kind, unsigned int group) {
    GroupVoices::iterator groupIt = m_groupVoices.find(group);
    if (groupIt == m_groupVoices.end()) {
        return 0;
    }
    KindVoices::iterator kindIt = groupIt->second->find(kind);
    if (kindIt == groupIt->second->end()) {
        return 0;
    }
    if (kindIt->second->size() > 1) {
        int index = ml::mtRand(kindIt->second->size());
        return (*kindIt->second)[index];
    }
    return kindIt->second->front();
}

void GfWaveBattleGroupTable::fn_71005735A0(const CBdatWrapper& bdat, const char* column, int count, int id,
                                           VoiceList* list) {
    if (count > 1) {
        for (int i = 0; i < count; ++i) {
            mm::mtl::FixStr<32> name;
            name.format("%s%d", column, i + 1);
            int voice = Bdat::getValCheck(bdat.m_fp, name.m_str, id, 3);
            if (voice != 0) {
                list->push_back(voice);
            }
        }
    } else {
        int voice = Bdat::getValCheck(bdat.m_fp, column, id, 3);
        if (voice != 0) {
            list->push_back(voice);
        }
    }
}

void GfWaveBattleGroupTable::fn_7100573DF0(TUnk_E3FD40* property) {
    m_voices.m_properties.push_back(property);
}

void GfWaveBattleGroupTable::fn_7100573F20() {
    m_voices.m_properties.clear();
    for (GAME_VOICE_HANDLE* handle : m_voices.m_handles) {
        GfGameVoice::playStop(handle);
    }
    m_voices.m_handles.clear();
    m_voices.m_countdown.fn_710055F360();
}

}  // namespace gf
