#ifndef ANM_STATEMACHINE_H
#define ANM_STATEMACHINE_H

#include <string.h>
#include "anm/AsmBlender.h"
#include "anm/StringPtr.h"
#include "mm/mtl/Map.h"
#include "mm/mtl/Vector.h"
#include "classes/mm/mtl/IAllocator.h"
#include "mm/mtl/MTRand.h"
#include "nn/os.h"

namespace anm { class ResASM; struct ResStateData; struct TransInfo; struct InterpolateInfo; class AsmListener; class Variable; }
namespace mm { namespace mtl { class IAllocator; } }

namespace anm {

// Switch 2: an allocator over one block (table 0x7100E4FB18): allocate hands out from m_cur on up to m_end, else
// from m_parent; deallocate gives back to m_parent what is not in the block (StateMachine keeps one over setup's
// block; the type and names are not the original's)
class TUnk_E4FB18 : public mm::mtl::IAllocator {
public:
    TUnk_E4FB18();  // out of line (0x71007A6E90: the StateMachine constructor calls it)
    virtual void* allocate(unsigned long size, unsigned long alignment);  // slot 2
    virtual void deallocate(void* memory);  // slot 3
    mm::mtl::IAllocator* m_parent;  // what does not fit (or lies outside the block) goes to it
    unsigned long m_begin;  // the block
    unsigned long m_end;
    unsigned long m_cur;  // the next free byte
    unsigned long m_start;  // setup sets it with m_cur (what reads it is not known)
};

// where setState starts the new state (no value has a name yet; gf::GfComAsm passes 0 and its setup info's byte)
enum StartFrameType : int {};

// one layer of an animation state machine: anm::ASMControl keeps seven, 0x70 apart (0xE0 on Switch 2; the field
// names are not the original's)
class StateMachine {
public:
    typedef mm::mtl::Map<StringPtr, AdditiveInfo> AdditiveMap;
    typedef mm::mtl::Map<StringPtr, mm::mtl::IntrusivePtr<AsmState> > StateMap;

    StateMachine();
    ~StateMachine();
    void setup(const ResASM& res, unsigned int count, mm::mtl::IAllocator& allocator);
    AsmState* createState(const ResStateData& res);
    // detach: the states detach from the blender first (Switch 2: ASMControl's destructor passes false)
    void cleanup(bool detach);
    void update(float dt);
    // Switch 2: drops the state's reference, first keeping it in m_stateList when m_states does not hold it under its
    // name (update, doTrans and setState call it for the state blended out)
    void fn_71007A53E0(mm::mtl::IntrusivePtr<AsmState>& state);
    void updateFrame(float dt);
    bool doTrans(const char* state, const TransInfo& trans, const InterpolateInfo& interpolate, float time, float frame);
    void clearState();
    bool executeCmd(const char* cmd);
    const char* getStateName() const;
    bool setState(const char* state, StartFrameType type);
    bool doEaseInAdditive(const char* state, float time, float weight, InterpolateType type, InterpolateCurve curve);
    bool doEaseOutAdditive(const char* state, float time, InterpolateType type, InterpolateCurve curve);
    bool setAdditiveStateWeight(const char* state, float weight);
    bool setAdditiveStateSpeed(const char* state, float speed);
    bool isEnd() const;
    bool isLoop() const;
    void setLocalTime(float time);
    float getLocalTime() const;
    void setSpeed(float speed);
    float getSpeed() const;
    unsigned long getAttribute(unsigned int category) const;
    // whether an additive state of the name plays (inline: gf::GfComAsm::isActiveAdditiveState; the name is not the
    // original's)
    bool isActiveAdditiveState(const char* state) const { return m_additives.find(state) != m_additives.end(); }
    // whether a state is being blended in (inline: gf::GfComAsm::isInterpolate; the name is not the original's)
    bool isInterpolate() const { return m_interpolate != nullptr; }

    mm::mtl::IntrusivePtr<AsmState> m_pState;  // the state playing (the names of the fields are not the original's)
    mm::mtl::IntrusivePtr<AsmState> m_pPrevState;  // the state blended out
    AdditiveMap m_additives;  // by state name
    const InterpolateInfo* m_interpolate;  // doTrans's while m_pPrevState blends out, none when there is none
    float m_elapsed;  // doTrans resets it
    StateMap m_states;  // by name
    // Switch 2: the layer's states in setup's order as well (setup 0x71007A4620 reserves one per resource state,
    // fn_71007A4B20; the name is not the original's)
    mm::mtl::Vector<mm::mtl::IntrusivePtr<AsmState> > m_stateList;
    AsmListener* m_pListener;
    AsmBlender* m_pBlender;
    mm::mtl::Vector<Variable>* m_pVariables;  // the blend trees read them
    mm::mtl::IAllocator* m_pAllocator;  // setup's: the states come from it
    // Switch 2: 0xA0 the block setup sizes for the layer's states (from m_pAllocator) and cleanup frees again, and
    // an allocator over it; the machine is 0xE0 (ASMControl's constructor 0x71007A3A40 keeps seven from 0x68, 0xE0
    // apart)
    void* m_block;
    unsigned long m_blockSize;
    TUnk_E4FB18 m_blockAllocator;
};
// a random number in [0, 1) from the state machines' own Mersenne Twister, seeded by the system tick. Inline: its
// static is reached through the GOT, anm_state_machine.cpp emits it after clearState (its first user's callee) and
// AsmState::initLoopCount (SimplexState.cpp) inlines it
inline float rand() {
    static mm::mtl::MTRand sRand(nn::os::GetSystemTick().GetInt64Value());
    if (--sRand.m_left <= 0) {
        sRand.nextMt();
    }
    unsigned int y = *sRand.m_next++;
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return y * (1.0 / 4294967296.0);
}
}  // namespace anm

#endif
