#ifndef CLASSES_ANM_ANIMATION_H
#define CLASSES_ANM_ANIMATION_H

#include "anm/AnimationObject.h"
#include "anm/Array.h"
#include "anm/Locomotion.h"

namespace anm { class Binding; }
namespace anm { class Locomotion; }
namespace anm { class QsTransform; }

namespace anm {
// table none (its derived classes')
class Animation : public ::anm::AnimationObject {
public:
    // trivial and inline: a derived class's slot holds AnimationObject's
    Animation() = default;
    // the derived animations' constructor (MirrorAnimation's shows it inline): clears all but the events
    explicit Animation(mm::mtl::IAllocator* pAllocator)
        : AnimationObject(pAllocator), m_name(nullptr), m_kind(0), m_noMirror(0), m_clampTime(false), m_blendHint(0),
          m_frameRate(0.0f), m_interval(0.0f), m_frameCount(0), m_pLocomotion(nullptr) {}
    virtual ~Animation() {}  // slot 0
    virtual int getImplType() const = 0;  // slot 2: which kind (the type is not the original's)
    virtual void sampleTrucks(float, anm::Binding const&, anm::QsTransform*) const = 0;  // slot 3
    // inline: Animation has no table of its own, and the copy the linker kept lies in anm_cubic_animation.cpp's
    // range. True with the locomotion's reference at time, false with no locomotion
    virtual bool getExtractMotion(float time, anm::QsTransform* pOut) const {  // slot 4
        if (m_pLocomotion != nullptr) {
            m_pLocomotion->getReference(time, pOut);
            return true;
        }
        return false;
    }
    // the locomotion's motion from time to time + delta over the whole animation, wrapping around when loop
    virtual bool getDeltaExtractMotion(float time, float delta, bool loop, anm::QsTransform* pOut) const {  // slot 5
        if (m_pLocomotion != nullptr) {
            m_pLocomotion->getDeltaReference(time, delta, 0.0f, m_interval * (m_frameCount - 1), loop, pOut);
            return true;
        }
        return false;
    }

    const char* m_name;  // 1.0.0's Control::getName returns it
    // what kind of derived animation it is: 0xFF a MirrorAnimation, 0xFD a SimpleRetargetAnimation, whose original
    // binding's locomotion Util::calcDeltaExtractMotion follows (the name is not the original's)
    unsigned char m_kind;
    // Factory::createMirrorAnimation mirrors no animation where it is 1; Util::samplePoseSmartFromControl samples a
    // 0 animation as local-space and a 1 animation as model-space bones (the name is not the original's)
    unsigned char m_noMirror;
    bool m_clampTime;  // anm::Control clamps its local time to the length while set, wraps it when not (the name
                       // is not the original's)
    char m_blendHint;  // Util::getBlendHint's (the name is not the original's)
    float m_frameRate;  // frames per second: a time's frame is it times the time (UncompressAnimation::sampleTrucks; the
                        // name is not the original's)
    float m_interval;           // the time between two frames (1.0.0's getDeltaExtractMotion; the name is not the
                                // original's)
    unsigned int m_frameCount;  // the length is m_interval times one less than it
    // an event at a frame of the animation, 0x18 bytes (ResClipData::setup makes each a frame annotation of kind 0
    // with type 1; the names are not the original's)
    struct Event {
        float m_frame;
        const char* m_name;
        const void* m_data;
    };
    Array<Event> m_events;  // the name is not the original's
    const Locomotion* m_pLocomotion;  // 1.0.0's getDeltaExtractMotion reads it when set
};
}  // namespace anm

#endif
