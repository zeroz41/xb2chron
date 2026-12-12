#ifndef CLASSES_ML_THREADVAL_H
#define CLASSES_ML_THREADVAL_H

#include <string.h>

#include "classes/ml/DevGraph.h"
#include "classes/ml/WorkCpu.h"

namespace ml {
// what WorkCpu swaps every frame (WorkCpu::removeSwap takes one); its table has no copy of its own in the module
class IThreadValue {
public:
    virtual ~IThreadValue() {}  // slots 0 and 1
    // slot 2: WorkCpu::entrySwap passes the work's banks (its 0x1a8 and 0x1a9 bytes)
    virtual void tvSwap(unsigned char renderBank, unsigned char cpuBank) = 0;
    // slot 3 (SW2): blends the calculation copies into a render copy (threadval's; 0x71007B1E50 for
    // ScnObjLight::RENDER_INFO, 0x71008AFAB0 for effect::SystemManager's queue; the parameter names are not the
    // original's)
    virtual void fn_71007B1E50(float time, unsigned char renderBank, unsigned char nextBank, unsigned char cpuBank) = 0;
    virtual unsigned char getCpuBank() const = 0;  // slot 4 (WorkCpu::removeSwap)
    virtual void setCpuBank(unsigned char) = 0;  // slot 5 (WorkCpu::entrySwap)
    // slot 6 (SW2): WorkCpu::entrySwap inserts a value before the first of its bank's list whose result is not lower
    // (threadval's returns m_order: 0x71007B1F40, 0x71008AFBC0)
    // signed: entrySwap orders each bank's list by it with a signed compare (b.lt)
    virtual int fn_71007B1F40() const = 0;
};

// the type of threadval<T0>'s copies: its VALUE (V), unless the element is a polymorphic value with VALUE's three
// slots itself (SW2's DrMdoMat node pose, MdoNodeWork: a table of its own, fields from 0x8; the name is not the
// original's)
template <typename T0, typename V>
struct threadval_copy {
    typedef V type;
};

// a template: 6 instances in the module. A value kept twice: tvSwap copies the calculation thread's copy over
// the render thread's and swaps the two buffers (threadval<ScnObjCam::RENDER_INFO>::tvSwap)
// SW2 rebuilt it: every copy is a VALUE (the value behind a table that copies and blends it) and each side keeps three
// copies, m_cpu and m_render pointing at the one WorkCpu's banks pick (threadval<ScnObjLight::RENDER_INFO>'s
// constructor, 0x7100BBD1B0, and its 0x830-byte sized delete). Beyond the layout it is not modelled yet: the table
// gains two slots (3 and 6) that IThreadValue does not declare here, and tvSwap takes the two banks.
template <typename T0>
class threadval : public IThreadValue {
public:
    // one copy: the value after a table (copies at 0x20, 0x170, ... with T0 at 0x10 of each for the 16-aligned
    // ScnObjLight::RENDER_INFO; the struct and its names are not the original's)
    struct VALUE {
        // declared so an instance can define it out of line (DrPixlPostParm::stOverrideParm's, fn_710086F2D0)
        VALUE() {}
        // slot 0: a byte copy of the value into dst (0x7100BBFCE0 for ScnObjLight::RENDER_INFO)
        virtual void fn_7100BBFCE0(VALUE* dst) const { memcpy(&dst->m_value, &m_value, sizeof(T0)); }
        // slot 1: dst takes this at a ratio of 1, else next (0x7100BBF1B0); threadval's slot 3 passes whether it
        // blends (64-bit: slot 3 passes it as 1 or `mov x3, xzr`; the parameter names are not the original's)
        virtual void fn_7100BBF1B0(float ratio, VALUE* dst, const VALUE* next, unsigned long blend) const {
            (ratio == 1.0f ? this : next)->fn_7100BBFCE0(dst);
        }
        virtual void fn_7100147910() {}  // slot 2: empty for ScnObjLight::RENDER_INFO

        T0 m_value;
    };
    typedef typename threadval_copy<T0, VALUE>::type COPY;  // VALUE unless the element brings its own

    // mask 4 (DrMan's, ScnObjLight's): Scn's out-of-line copies (0x7100BBD1B0, 0x7100BBD7A0) take no argument and
    // store the 4 themselves
    threadval() { initialize(4); }
    // mask: m_mask (1 in CharaObj's, stored before entrySwap so the owner cannot set it later; the mangled names show
    // one template argument, so it is taken as an argument)
    explicit threadval(unsigned int mask) { initialize(mask); }
    // the constructors' body (the name is not the original's)
    void initialize(unsigned int mask) {
        // the clears in ScnObjLight's constructor's order (0x7100BBD1B0: 0x810, 0x814 as a halfword, ..., 0x800)
        m_entered = false;
        m_toPending = 0;
        m_setBits = 0;
        m_delay = 0;
        m_bits = 0;
        m_state.m_flags = 0;
        m_state.m_pendingFlags = 0;
        m_cpuBank = 0;
        // the copies the banks of the work's singleton pick (the first of each side without one)
        WorkCpu* cpu = WorkCpu::sys();
        m_render = &m_buf[1][cpu != nullptr ? cpu->pad_1aa : 0];
        m_cpu = &m_buf[0][cpu != nullptr ? cpu->m_cpuBank : 0];
        m_ratio = 0.0f;
        m_order = 1;
        m_mask = mask;
        WorkCpu::entrySwap(this);
        m_entered = true;
    }
    virtual ~threadval() {  // slot 0
        WorkCpu::removeSwap(this);
        m_entered = false;
    }
    // slot 2: brings m_bits into the state once m_delay has counted down (m_toPending == 1: into m_pendingFlags; on
    // with m_setBits, else off), copies the calculation copy everywhere while DevGraph::fn_7100B872E0 is set, then
    // moves m_cpu to the work's calculation bank; at 30 fps the render side reads the calculation copies (m_render
    // to the render bank's), else a copying value (state bit 0) carries over into the new calculation copy
    virtual void tvSwap(unsigned char renderBank, unsigned char cpuBank) {
        if (m_delay == 0) {
            unsigned char toPending = m_toPending;
            unsigned short bits = m_bits;
            if (toPending == 1) {
                if (m_setBits) {
                    m_state.m_pendingFlags |= bits;
                } else {
                    m_state.m_pendingFlags &= ~bits;
                }
            } else {
                if (m_setBits) {
                    m_state.m_flags |= bits;
                } else {
                    m_state.m_flags &= ~bits;
                }
            }
            m_bits = 0;
        } else if (m_delay > 0) {
            m_delay--;
        }
        if (DevGraph::fn_7100B872E0()) {
            copyCpu();
        }
        int fps = DevGraph::fn_7100B871A0();
        bool copy = (m_state.m_flags & 1) || (m_state.m_pendingFlags & 1);
        if (fps == 30) {
            if (copy) {
                m_cpu->fn_7100BBFCE0(m_render);
            }
            m_render = &m_buf[0][renderBank];
        } else if (copy) {
            m_cpu->fn_7100BBFCE0(&m_buf[0][cpuBank]);
        }
        m_cpu = &m_buf[0][cpuBank];
        m_cpu->fn_7100147910();
        m_ratio = 0.0f;
    }
    // slot 3: the time's share of a 30 fps frame left, and the render copy the work's banks pick takes it (0 and no
    // blend while _mlwcpu::s_bNoBlend is set, the global mask lacks m_mask or bit 1 of the state is set)
    virtual void fn_71007B1E50(float time, unsigned char renderBank, unsigned char nextBank, unsigned char cpuBank) {
        m_ratio = (1.0f / 30.0f - time) / (1.0f / 30.0f);
        COPY* cpu = &m_buf[0][cpuBank];
        const COPY* next = &m_buf[0][nextBank];
        if (!_mlwcpu::s_bNoBlend && (m_mask & _mlwcpu::s_blendMask) != 0 && m_state.canBlend()) {
            cpu->fn_7100BBF1B0(m_ratio, &m_buf[1][renderBank], next, true);
        } else {
            cpu->fn_7100BBF1B0(0.0f, &m_buf[1][renderBank], next, false);
        }
        m_render = &m_buf[1][renderBank];
    }
    virtual unsigned char getCpuBank() const { return m_cpuBank; }  // slot 4 (SW2)
    virtual void setCpuBank(unsigned char bank) { m_cpuBank = bank; }  // slot 5 (SW2)
    virtual int fn_71007B1F40() const { return m_order; }  // slot 6 (SW2)
    // copies the calculation thread's value over every other copy now and at every swap from then on (the owners'
    // constructors end with it; the name is not the original's)
    void setCopy() {
        for (int i = 0; i < 3; i++) {
            COPY* cpu = m_cpu;
            cpu->fn_7100BBFCE0(&m_buf[1][i]);
            if (&m_buf[0][i] != m_cpu) {
                cpu->fn_7100BBFCE0(&m_buf[0][i]);
            }
        }
        m_state.m_flags |= 1;
    }
    // copies the other value's calculation copy into this one's (DrPixlPostParm's operator=, 0x710085EE20: one call
    // through the other's m_cpu table after the parameters' memcpy)
    threadval& operator=(const threadval& other) {
        other.m_cpu->fn_7100BBFCE0(m_cpu);
        return *this;
    }
    // setCopy's copies without marking (DrResMdoInstPartsAnm's constructor, 0x710087B830; the name is not the
    // original's)
    void copyCpu() {
        for (int i = 0; i < 3; i++) {
            COPY* cpu = m_cpu;
            cpu->fn_7100BBFCE0(&m_buf[1][i]);
            if (&m_buf[0][i] != m_cpu) {
                cpu->fn_7100BBFCE0(&m_buf[0][i]);
            }
        }
    }

    COPY* m_render;  // 0x8 one of m_buf[1] (the name is not the original's)
    COPY* m_cpu;     // 0x10 one of m_buf[0] (the name is not the original's)
    COPY m_buf[2][3];  // the calculation side's three copies, then the render side's (the name is not the original's)
    unsigned char m_cpuBank;  // getCpuBank/setCpuBank (the name is not the original's)
    float m_ratio;            // slot 3 stores the time's share of a 30 fps frame left; the swap clears it (name not the original's)
    int m_order;              // the constructor sets 1; slot 6 returns it (the name is not the original's)
    unsigned int m_mask;     // the constructor's mask (4 unless given); slot 3 tests it against _mlwcpu::s_blendMask (name not the original's)
    bool m_entered;           // set after entrySwap, cleared by the destructor (the name is not the original's)
    unsigned char pad_811[0x3];
    // what the swap does with m_bits once m_delay is 0: 1 moves them into m_state.m_pendingFlags, else m_flags;
    // m_setBits turns them on, else off; the constructors clear both (one halfword store; names not the original's)
    unsigned char m_toPending;
    unsigned char m_setBits;
    int m_delay;              // the swaps left before m_bits move (the swap counts it down; name not the original's)
    unsigned short m_bits;    // bits the swap moves into m_state.m_flags or m_pendingFlags (name not the original's)
    // at 0x820: the constructor clears it with one 32-bit store after m_bits' 16-bit one
    struct alignas(4) STATE {
        bool isCopy() const { return m_flags & 1; }
        // slot 3 blends only while bit 1 is clear in both words (an accessor: written in place, the two tests become
        // two branches or the or's operands swap; the name is not the original's)
        bool canBlend() const { return !(m_flags & 2) && !(m_pendingFlags & 2); }
        unsigned short m_flags;  // bit 0: setCopy's (the name is not the original's)
        unsigned short m_pendingFlags;  // bits the swap moves in from m_bits; slot 3 tests bit 1 of both (name not the original's)
    } m_state;
};
}  // namespace ml

#endif
