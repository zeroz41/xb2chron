#ifndef CLASSES_FW_EFFECTCASTERSEND_H
#define CLASSES_FW_EFFECTCASTERSEND_H

#include "mm/mtl/IntrusiveList.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/Vector.h"
#include "mm/Mat44.h"
#include "classes/effect/IEffectCallBack.h"
#include "classes/ml/threadval.h"

namespace mm { class Mat44; }
namespace fw { class EffectCasterBase; }
namespace fw { class EffectPoint; }
namespace mm { namespace mtl { class IAllocator; } }

namespace fw {
// table 0x7100E1E1C0
// linked into one of EffectManager's caster groups (EffectManager::CasterGroup) through its node base
class EffectCasterSend : public ::effect::IEffectCallBack, public ::mm::mtl::IntrusiveListNodeBase {
public:
    virtual ~EffectCasterSend();  // slot 0
    virtual void* getMdl();  // slot 2
    // the state name of the render copy of m_values (what effect::SystemManager reads)
    virtual const char* getStateName();  // slot 3
    // the caster's bind data and its size
    virtual void* getBindData(unsigned int& size);  // slot 4
    virtual float getMdlFrame();  // slot 5
    virtual float getMdlScl();  // slot 6
    // the "root" matrix of the render copy (true also when there is no system)
    virtual bool getMdlMat(mm::Mat44&);  // slot 7
    // the named point's matrix of the render copy; getMdlMat's and false when there is none
    virtual bool getEfpMat(mm::Mat44&, char const*);  // slot 8
    // SW2: out of line (0x710016A8B0, create calls it): the list node, the thread value (the effect one's swap mask,
    // its vectors from the product memory) marked with bit 0, and allocator (the parameter name is not the original's)
    explicit EffectCasterSend(mm::mtl::IAllocator* allocator);
    // EffectManager::sendCaster and sendCasterStateName hand a caster's values on to these
    // a send for caster with count matrices per thread-value copy, from allocator (EffectManager::addCaster passes the caster's own;
    // the names of the parameters are not the original's)
    static EffectCasterSend* create(EffectCasterBase* caster, mm::mtl::IAllocator* allocator, unsigned int count);
    void sendData(mm::Mat44& mtx, const char* name, int index);
    void sendDataStateName(const char* name);

    // a matrix sent for a point name: the name's hash, the name ("root" for none) and the matrix (sendData fills one;
    // the names are not the original's)
    struct MtxAndName {
        unsigned int m_hash;
        char m_name[0x1C];
        mm::Mat44 m_mtx;
    };
    // SW2: what one copy of the thread value keeps (SW1's two halves of each field, picked by
    // effect::SystemManager::m_secondBuffer, became one copy per bank: the slots read the render copy, the
    // EffectManager senders write the calculation copy; its table copies a value element by element, 0x71001754E0.
    // The struct and the names are not the original's)
    struct SendValue {
        mm::mtl::Vector<MtxAndName> m_mtxAndNames;  // one per point (create fills every copy with the caster's count)
        float m_scl;    // EffectCasterBase::setScl's
        float m_frame;  // EffectCasterBase::setMotionFrame's
        mm::mtl::FixStr<32> m_stateName;  // sendDataStateName's
    };
    // 0x710016A780: reserves count matrices in one copy of the thread value and fills them with entry (create calls it
    // on each of the six copies: an out-of-line helper taking the copy itself, whose name and form are not known)
    static void fn_710016A780(ml::threadval<SendValue>::VALUE& value, unsigned int count, const MtxAndName& entry);
    ml::threadval<SendValue> m_values;  // 0x18 (the name is not the original's)
    EffectCasterBase* m_caster;  // 0x268 the caster it sends for (EffectManager finds a caster's by it)
    // 0x270 the caster's point (EffectManager::updateLayer updates it before the caster and marks its points dirty; the
    // name is not the original's)
    EffectPoint* m_point;
    mm::mtl::IAllocator* m_allocator;  // 0x278 create's allocator (the name is not the original's)
    void* m_mdl;  // 0x280 getMdl's last model (the name is not the original's)
};
}  // namespace fw

namespace ml {
// mask 0x10: the out-of-line constructor (0x710016A910; EffectCasterSend's constructor passes no mask) stores it itself
template <>
inline threadval<fw::EffectCasterSend::SendValue>::threadval() {
    initialize(0x10);
}
// the copy (VALUE table slot 0, 0x71001754E0) copies only as many points as dst holds, then the rest of the value
template <>
void threadval<fw::EffectCasterSend::SendValue>::VALUE::fn_7100BBFCE0(VALUE* dst) const;
}  // namespace ml

#endif
