#ifndef CLASSES_EVENT_CHARAPLAYTALK_H
#define CLASSES_EVENT_CHARAPLAYTALK_H

#include "classes/event/ICmd.h"

namespace gf { class GF_OBJ_HANDLE; }

namespace event {
// table 0x7100B3E648
class CharaPlayTalk : public ::event::ICmd {
public:
    CharaPlayTalk()
        : m_flags(0), m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), pad_18(0), pad_20(0), pad_28(-1.0f),
          pad_2c(0), pad_30(0) {}
    virtual ~CharaPlayTalk() {}  // slot 0 (inline: its D0 is in the unit's inline tail)
    virtual void init();  // slot 2
    virtual int update(event::ICmd::Param const&);  // slot 3
    virtual void term();  // slot 4
    void idle();  // out of line (0x71000EC400); term calls it
    // bit 3: playTalk with its first argument false does not requeue a running talk; the name is not the original's
    unsigned int m_flags;  // 0x8 (init zeroes it)
#ifdef XC2_SW2
    // SW2 packs the -1.0f into the hole after m_flags (CharaObj's constructor: 0xc of the command at 0x988) and
    // init's floats move to 0x60; the command stays 0x78 bytes (the next one at +0x78)
    float pad_28;
#else
    unsigned char pad_c[0x4];
#endif
    // the constructor stores -1 here, as in the other commands' handles; the name is not the original's
    gf::GF_OBJ_HANDLE* m_handle;  // 0x10
    unsigned long pad_18;
    unsigned long pad_20;
#ifndef XC2_SW2
    float pad_28;
#endif
    int pad_2c;
    int pad_30;
#ifdef XC2_SW2
    unsigned char pad_30_sw2[0x30];  // zeroed by CharaObj's constructor up to 0x6b (SW2)
#else
    unsigned char pad_34[0x34];  // CharaObj holds one at 0xa38, the next command at +0x78
#endif
    float pad_68;  // init: 1
    float pad_6c;  // init: 1
    float pad_70;  // init: 0
    float pad_74;  // init: 0
#ifdef XC2_SW2
    unsigned char pad_70_sw2[0x8];
#endif
};
}  // namespace event

#endif
