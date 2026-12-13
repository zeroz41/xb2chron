// Switch 2 only (Mercenaries Plus): GfWaveBattleSoundCtrl (the mercenary voices) and its element voice. No symbol,
// RTTI or donor names either class or this unit.
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfSound.h"
#include "fw/UpdateInfo.h"

namespace gf {

namespace {

// lbl_7100E3CE38 (proposed name s_voices)
const GfWaveBattleSoundCtrl::VoiceInfo s_voices[34] = {
    {"", false, 0, 0},
    {"mercenary0100", true, 6, 0},
    {"mercenary0200", true, 6, 0},
    {"mercenary0700", true, 6, 0},
    {"mercenary0800", true, 6, 0},
    {"mercenary0900", true, 6, 0},
    {"mercenary1400", false, 2, 1},
    {"mercenary1500", false, 2, 2},
    {"mercenary1600", false, 2, 3},
    {"mercenary1900", false, 2, 4},
    {"mercenary1800", false, 2, 5},
    {"mercenary1700", false, 2, 6},
    {"mercenary2000", false, 2, 7},
    {"mercenary2100", false, 2, 8},
    {"mercenary2200", false, 3, 9},
    {"mercenary2300", false, 3, 9},
    {"mercenary2400", false, 3, 9},
    {"mercenary2700", false, 3, 9},
    {"mercenary2600", false, 3, 9},
    {"mercenary2500", false, 3, 9},
    {"mercenary2800", false, 3, 9},
    {"mercenary2900", false, 3, 9},
    {"mercenary3000", false, 4, 0},
    {"mercenary3100", false, 4, 0},
    {"mercenary3200", false, 4, 0},
    {"mercenary3300", false, 0, 10},
    {"mercenary3400", false, 1, 11},
    {"mercenary3500", true, 5, 0},
    {"mercenary3600", true, 5, 0},
    {"mercenary3700", true, 5, 0},
    {"mercenary1100", true, 6, 0},
    {"mercenary1000", true, 6, 0},
    {"mercenary0600", true, 6, 0},
    {"mercenary1200", true, 6, 0},
};

// lbl_7100C32218 (proposed name s_counterElements): by enemy element, the party elements (bit element-1) that
// counter it
const unsigned int s_counterElements[9] = {0, 0x2, 0x1, 0x20, 0x10, 0x8, 0x4, 0x80, 0x40};
// lbl_7100C3223C (proposed name s_elementVoices): by enemy element, the voice calling out its counter
const unsigned char s_elementVoices[9] = {0, 6, 7, 8, 9, 10, 11, 12, 13};
// lbl_7100C3224C (proposed name s_groupIntervals): the waits of the voice groups 1-11
const float s_groupIntervals[11] = {20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f, 30.0f, 20.0f};

}  // namespace

GfWaveBattleElementVoice::Element::Element(unsigned char element) : m_element(element), m_time(0.0f) {}

GfWaveBattleElementVoice::GfWaveBattleElementVoice(GfAllocator* allocator, GfWaveBattleObjWatcher* watcher,
                                                   GfWaveBattleSoundCtrl* owner)
    : m_watcher(watcher), m_owner(owner), m_elements(allocator) {}

void GfWaveBattleElementVoice::fn_710056EE00(float deltaTime) {
    for (auto& element : m_elements) {
        element.second.m_time += deltaTime;
    }
    unsigned int party = m_watcher->fn_7100557540();
    for (int i = 1; i < 9; i++) {
        auto it = m_elements.find(i);
        if (it != m_elements.end() && it->second.m_time >= 4.0f && (s_counterElements[i] & party)) {
            m_owner->fn_710056F260(s_elementVoices[i]);
        }
    }
    unsigned int enemies = m_watcher->fn_71005574A0();
    for (int i = 1; i < 9; i++) {
        unsigned char element = i;
        if (enemies >> (i - 1) & 1) {
            if (m_elements.find(element) == m_elements.end()) {
                m_elements.emplace(element, element);
            }
        } else {
            auto it = m_elements.find(element);
            if (it != m_elements.end()) {
                m_elements.erase(it);
            }
        }
    }
}

// fn_710056F260 (the voice request) is not identical yet: wip/unit_710056EE00_full.cpp has its body (register
// allocation: the original re-indexes the table for the group's lookup)

GfWaveBattleSoundCtrl::Interval::Interval(float interval) : m_time(interval), m_interval(interval) {}

GfWaveBattleSoundCtrl::GfWaveBattleSoundCtrl(GfAllocator* allocator, GfWaveBattleObjWatcher* watcher)
    : m_playingId(0), m_elementVoice(allocator, watcher, this), m_played(allocator), m_intervals(allocator) {
    m_played.rehash(34);
    for (int i = 0; i < 11; i++) {
        unsigned char group = i + 1;
        m_intervals.emplace(group, s_groupIntervals[i]);
    }
}

GfWaveBattleSoundCtrl::~GfWaveBattleSoundCtrl() {}

void GfWaveBattleSoundCtrl::fn_710056F860() {
    m_played.clear();
    for (auto& group : m_intervals) {
        group.second.m_time = 0.0f;
    }
}

void GfWaveBattleSoundCtrl::fn_710056F980(const fw::UpdateInfo& info) {
    m_elementVoice.fn_710056EE00(info.m_deltaTime);
    for (auto& group : m_intervals) {
        if (group.second.m_time < group.second.m_interval) {
            group.second.m_time += info.m_deltaTime;
        }
    }
}

bool GfWaveBattleSoundCtrl::fn_710056FA00(unsigned char id) {
    const VoiceInfo& voice = s_voices[id];
    if (voice.m_once && m_played.find(id) != m_played.end()) {
        return false;
    }
    auto it = m_intervals.find(voice.m_group);
    if (it != m_intervals.end()) {
        return it->second.m_interval <= it->second.m_time;
    }
    return true;
}

}  // namespace gf
