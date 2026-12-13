// Switch 2 only (Mercenaries Plus): an attack's timed events (WaveAttackTimeline; see its header) and the two kinds
// of event it makes
#include "classes/gf/unit_71005AB9F0.h"
#include "classes/gf/WaveAttackTimelineEvents.h"

namespace gf {
WaveAttackTimeline::WaveAttackTimeline(mm::mtl::IAllocator* allocator)
    : m_allocator(allocator), m_entries(allocator), m_time(0.0f), m_restart(true) {
    m_entries.reserve(4);
}

WaveAttackTimeline::~WaveAttackTimeline() {
    fn_71005ABB60();
}

void WaveAttackTimeline::fn_71005ABB60() {
    for (Entry*& entry : m_entries) {
        if (entry != nullptr) {
            delete entry;
            entry = nullptr;
        }
    }
    m_entries.clear();
}

void WaveAttackTimeline::fn_71005ABC00(float time) {
    if (m_entries.size() == 0) {
        return;
    }
    WaveAttackTimeRange range;
    range.m_prev = m_time;
    range.m_now = time;
    range.m_delta = time - m_time;
    range.m_looped = range.m_delta < 1e-6f;
    if (m_restart && !range.m_looped) {
        // the first step: the events start from 0
        m_restart = false;
        range.m_prev = -1.0f;
        range.m_now = 0.0f;
        range.m_delta = 0.0f;
        range.m_looped = false;
        time = 0.0f;
    }
    m_time = time;
    for (Entry* entry : m_entries) {
        entry->m_event->update(range);
    }
}

void WaveAttackTimeline::fn_71005ABCC0(float start, float end, unsigned int a, unsigned int b, unsigned int c,
                                       unsigned int d, IWaveAttackHitListener* listener) {
    Entry* entry = new (m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE) Entry;
    entry->m_event = new (m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE)
        WaveAttackBulletEvent(a, b, c, d, start, end, listener);
    m_entries.push_back(entry);
}

void WaveAttackTimeline::fn_71005ABE40(float start, float end, unsigned int a, unsigned int b, unsigned int c,
                                       IWaveAttackHitListener* listener) {
    Entry* entry = new (m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE) Entry;
    entry->m_event = new (m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE)
        WaveAttackHitEvent(a, b, c, start, end, listener);
    m_entries.push_back(entry);
}

}  // namespace gf
