#ifndef CLASSES_EVENT_CHARAWALKPOS_H
#define CLASSES_EVENT_CHARAWALKPOS_H

#include "classes/event/ICmd.h"
#include "mm/Vec3.h"

namespace gf { class GF_OBJ_HANDLE; }
namespace event { class CharaIKUpdater; class CharaDysUpdater; }

namespace event {
// table 0x7100B3E418
class CharaWalkPos : public ::event::ICmd {
public:
    CharaWalkPos()
        : m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_ik(nullptr), m_dys(nullptr), m_gravity(0), pad_24(0),
          m_state(0), pad_30(0), pad_38(0), pad_40(0), pad_48(0), pad_50(0), pad_58(0), pad_60(0), pad_68(0), pad_70(0),
          pad_78(0), pad_80(0), pad_84(0), pad_88(30.0f), pad_8c(0), pad_90(0), pad_94(0), pad_a0(mm::Vec3::zero) {}
    virtual ~CharaWalkPos();  // slot 0
    virtual int update(event::ICmd::Param const&);  // slot 3
    virtual void term();  // slot 4
    // the character's gf object and its IK and dynamics updaters (term resets them); the names are not the original's
    gf::GF_OBJ_HANDLE* m_handle;  // 0x8
    CharaIKUpdater* m_ik;  // 0x10
    CharaDysUpdater* m_dys;  // 0x18
    int m_gravity;  // 0x20 term turns the gravity back on when it is 0 (the name is not the original's)
    unsigned int pad_24;
    // the walk's state: term resets the walk when it is 2 or 4 (2: the turn too) and clears it; the name is not the
    // original's
    int m_state;  // 0x28
    unsigned int pad_2c;
    // SW2 packs the walk's work into 0x30..0xa0 (five 16-byte slots, then the 30 at 0x88; CharaObj's constructor
    // builds it out of line, fn_71000E8580) and ends with a vector it clears at 0xa0 (CharaLinerPos follows at +0xb0)
    unsigned long pad_30;
    int pad_38;
    unsigned long pad_40;
    int pad_48;
    unsigned long pad_50;
    int pad_58;
    unsigned long pad_60;
    int pad_68;
    unsigned long pad_70;
    int pad_78;
    int pad_80;
    int pad_84;
    float pad_88;  // the constructor stores 30
    int pad_8c;
    int pad_90;
    int pad_94;
    mm::Vec3 pad_a0;
};
}  // namespace event

#endif
