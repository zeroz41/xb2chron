#ifndef CLASSES_ANM_CONTROL_H
#define CLASSES_ANM_CONTROL_H

#include "classes/anm/ReferenceObject.h"
#ifdef XC2_SW2
#include "anm/Array.h"
#else
#include "mm/mtl/Vector.h"
#endif

namespace anm { class Binding; }
namespace anm { class QsTransform; }

namespace anm {
// table 0x7100B81138; plays a binding's animation: its local time, advanced by update
class Control : public ::anm::ReferenceObject {
public:
#ifdef XC2_SW2
    // Switch 2: the track weights follow the control in its allocation (Factory::createControl asks for 0x50 plus
    // four bytes per entry of the binding's index table and passes the address past the control and the count)
    Control(const Binding* pBinding, mm::mtl::IAllocator* pAllocator, float* pTrackWeights, unsigned int count);
#else
    Control(const Binding* pBinding, mm::mtl::IAllocator* pAllocator);
#endif
    virtual ~Control();  // slot 0
    // advances the local time by dt at the speed, wrapped (or clamped) to the animation's length
    void update(float dt);
    float calcLocalTimeInternal(float time);
    // the local time set to time, wrapped (or clamped) like update's, and flagged (inline: AsmClip::setLocalTime and
    // AsmClip::update; the name is not the original's)
    void setLocalTime(float time) {
        m_localTime = calcLocalTimeInternal(time);
        m_flags |= 1;
    }
    // the binding's animation sampled at the local time: one transform per entry of its index table
    void sampleTrucks(unsigned int count, QsTransform* pOut) const;
    // the extra-track slot's values at the local time: false when it has none, or not count of them
    bool sampleExtraTrucks(unsigned short slot, unsigned int count, float* pOut);

    const Binding* m_pBinding;  // anm_control.cpp asserts `pBinding` and `m_pBinding`
    // per entry of the binding's index table, 1 (0 for an entry without a track); the names of these fields are
    // not the original's
#ifdef XC2_SW2
    // Switch 2: a view of the weights past the control (the constructor stores the pointer at 0x20 and the count at
    // 0x28; the local time is at 0x30 and the deleting destructor frees 0x50 bytes)
    Array<float> m_trackWeights;
#else
    mm::mtl::Vector<float> m_trackWeights;
#endif
    float m_localTime;  // update advances it; the samplers sample at it
    float m_weight;     // the constructor's 1
    float m_speed;      // update scales its time step by it; the constructor's 1
    float m_length;     // the animation's: its frame interval times its frame count less one
    unsigned int m_flags;  // bit 0: the local time was set (setLocalTime); the constructor's 0. The name is not the original's
    void* pad_60;
};
}  // namespace anm

#endif
