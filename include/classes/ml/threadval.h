#ifndef CLASSES_ML_THREADVAL_H
#define CLASSES_ML_THREADVAL_H

#include <string.h>

#include "classes/ml/WorkCpu.h"

namespace ml {
// what WorkCpu swaps every frame (WorkCpu::removeSwap takes one); its table has no copy of its own in the module
class IThreadValue {
public:
    virtual ~IThreadValue() {}  // slot 0
    virtual void tvSwap() = 0;  // slot 2
    virtual unsigned char getCpuBank() const = 0;  // slot 3
    virtual void setCpuBank(unsigned char) = 0;  // slot 4
};

// a template: 6 instances in the module. A value kept twice: tvSwap copies the calculation thread's copy over
// the render thread's and swaps the two buffers (threadval<ScnObjCam::RENDER_INFO>::tvSwap)
#ifdef XC2_SW2
// SW2 rebuilt it: every copy is a VALUE (the value behind a table that copies and blends it) and each side keeps three
// copies, m_cpu and m_render pointing at the one WorkCpu's banks pick (threadval<ScnObjLight::RENDER_INFO>'s
// constructor, 0x7100BBD1B0, and its 0x830-byte sized delete). Beyond the layout it is not modelled yet: the table
// gains two slots (3 and 6) that IThreadValue does not declare here, and tvSwap takes the two banks.
template <typename T0>
class threadval : public IThreadValue {
public:
    // one copy: the value after a table (copies at 0x20, 0x170, ... with T0 at 0x10 of each for the 16-aligned
    // ScnObjLight::RENDER_INFO; the struct and its names are not the original's)
    struct VALUE : public T0 {
        // slot 0: a byte copy of the value into dst (0x7100BBFCE0 for ScnObjLight::RENDER_INFO)
        virtual void fn_7100BBFCE0(VALUE* dst) const { memcpy(static_cast<T0*>(dst), static_cast<const T0*>(this), sizeof(T0)); }
        // slot 1: dst takes this at a ratio of 1, else next (0x7100BBF1B0)
        virtual void fn_7100BBF1B0(float ratio, VALUE* dst, const VALUE* next) const {
            (ratio == 1.0f ? this : next)->fn_7100BBFCE0(dst);
        }
        virtual void fn_7100147910() {}  // slot 2: empty for ScnObjLight::RENDER_INFO
    };

    threadval() {
        m_cpuBank = 0;
        pad_814 = 0;
        pad_818 = 0;
        pad_81c = 0;
        m_state.m_flags = 0;
        m_state.pad_2 = 0;
        // the copies the banks of the work's singleton pick (the first of each side without one)
        WorkCpu* cpu = WorkCpu::sys();
        if (cpu != nullptr) {
            m_render = &m_buf[1][cpu->pad_1aa];
            m_cpu = &m_buf[0][cpu->pad_1a9];
        } else {
            m_render = &m_buf[1][0];
            m_cpu = &m_buf[0][0];
        }
        pad_804 = 0.0f;
        pad_808 = 1;
        pad_80c = 4;
        WorkCpu::entrySwap(this);
        m_entered = true;
    }
    virtual ~threadval() {  // slot 0
        WorkCpu::removeSwap(this);
        m_entered = false;
    }
    virtual void tvSwap() {}  // slot 2 (SW2's takes the two banks: not modelled yet)
    virtual unsigned char getCpuBank() const { return m_cpuBank; }  // slot 4 (SW2)
    virtual void setCpuBank(unsigned char bank) { m_cpuBank = bank; }  // slot 5 (SW2)
    // copies the calculation thread's value over every other copy now and at every swap from then on (the owners'
    // constructors end with it; the name is not the original's)
    void setCopy() {
        for (int i = 0; i < 3; i++) {
            m_cpu->fn_7100BBFCE0(&m_buf[1][i]);
            if (&m_buf[0][i] != m_cpu) {
                m_cpu->fn_7100BBFCE0(&m_buf[0][i]);
            }
        }
        m_state.m_flags |= 1;
    }

    VALUE* m_render;  // 0x8 one of m_buf[1] (the name is not the original's)
    VALUE* m_cpu;     // 0x10 one of m_buf[0] (the name is not the original's)
    VALUE m_buf[2][3];  // the calculation side's three copies, then the render side's (the name is not the original's)
    unsigned char m_cpuBank;  // getCpuBank/setCpuBank (the name is not the original's)
    float pad_804;            // slot 3 stores a ratio of 1/30 s; the swap clears it
    unsigned int pad_808;     // the constructor sets 1; slot 6 returns it
    unsigned int pad_80c;     // the constructor sets 4; slot 3 tests it against a global mask
    bool m_entered;           // set after entrySwap, cleared by the destructor (the name is not the original's)
    unsigned char pad_811[0x3];
    unsigned char pad_814;
    unsigned char pad_815;
    int pad_818;              // the swap counts it down
    unsigned short pad_81c;   // bits the swap moves into m_state.m_flags or pad_2
    // at 0x820: the constructor clears it with one 32-bit store after pad_81c's 16-bit one
    struct alignas(4) STATE {
        bool isCopy() const { return m_flags & 1; }
        unsigned short m_flags;  // bit 0: setCopy's (the name is not the original's)
        unsigned short pad_2;
    } m_state;
};
#else
template <typename T0>
class threadval : public IThreadValue {
public:
    // the two copies start empty with m_buf[0] the render thread's; WorkCpu swaps them from now on
    threadval() {
        m_state.m_flags = 0;
        m_state.m_bank = 0;
        m_state.m_cpuBank = 0;
        m_render = &m_buf[m_state.m_bank];
        m_cpu = &m_buf[1 - m_state.m_bank];
        WorkCpu::entrySwap(this);
    }
    virtual ~threadval() { WorkCpu::removeSwap(this); }  // slot 0
    virtual void tvSwap() {  // slot 2
        if (m_state.isCopy()) {
            // a byte copy (threadval<ScnObjCam::RENDER_INFO> copies its 0x380 bytes with memcpy although the
            // camera's information holds mm::Vec3s, whose own copies skip their padding)
            memcpy(m_render, m_cpu, sizeof(T0));
        }
        m_state.m_bank = 1 - m_state.m_bank;
        m_render = &m_buf[m_state.m_bank];
        m_cpu = &m_buf[1 - m_state.m_bank];
    }
    virtual unsigned char getCpuBank() const { return m_state.m_cpuBank; }  // slot 3
    virtual void setCpuBank(unsigned char bank) { m_state.m_cpuBank = bank; }  // slot 4
    // copies the calculation thread's value over the render thread's now and at every swap from then on (the
    // owners' constructors end with it; the name is not the original's)
    void setCopy() {
        const T0* cpu = m_cpu;
        memcpy(m_render, cpu, sizeof(T0));
        m_state.m_flags |= 1;
    }

    T0* m_render;  // what tvSwap copies m_cpu into (the name is not the original's)
    T0* m_cpu;     // what ScnObjCam::setLookAt writes (the name is not the original's)
    // the two copies m_render and m_cpu point into, at 0x18, or 0x20 when T0 is 16-aligned (WinView's 8-aligned
    // RENDER_INFO's are at 0x18) (the name is not the original's)
    T0 m_buf[2];
    // the four bytes after the buffers: a 16-bit flags word (bit 0: tvSwap copies m_cpu over m_render first; the
    // constructors set it with a 16-bit read-modify-write, tvSwap tests it with a byte read through the 2-aligned
    // struct's own accessor, which keeps it from being widened into the bank's read) and the two banks (the
    // struct and its names are not the original's)
    struct STATE {
        bool isCopy() const { return m_flags & 1; }
        unsigned short m_flags;
        unsigned char m_bank;     // which of m_buf m_render points at (the name is not the original's)
        unsigned char m_cpuBank;  // getCpuBank/setCpuBank (the name is not the original's)
    } m_state;
};
#endif
}  // namespace ml

#endif
