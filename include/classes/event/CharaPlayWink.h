#ifndef CLASSES_EVENT_CHARAPLAYWINK_H
#define CLASSES_EVENT_CHARAPLAYWINK_H

#include "classes/event/ICmd.h"
#include "mm/Vec2.h"
#include "mm/Vec3.h"

namespace gf { class GF_OBJ_HANDLE; }
namespace event { class CharaWinkPlayer; class CharaLensPlayer; class ObjectChara; }

namespace event {
// table 0x7100B3E680
class CharaPlayWink : public ::event::ICmd {
public:
#ifdef XC2_SW2
    // SW2 also clears m_lensXY, pad_38 and m_target (CharaObj's constructor, 0x71000D8FA0)
    CharaPlayWink()
        : m_flags(0), m_time(-1.0f), pad_40(0), pad_44(1.0f), pad_48(0.0f), pad_50(mm::Vec3::zero),
          m_lensXY(mm::Vec2::zero), m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), pad_18(), m_wink(nullptr),
          m_lens(nullptr), pad_30(0), pad_38(), m_target(nullptr) {}
#else
    CharaPlayWink()
        : m_flags(0), m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), pad_18(), m_wink(nullptr), m_lens(nullptr),
          pad_30(0), pad_40(0), pad_44(1.0f), pad_48(0.0f), pad_50(mm::Vec3::zero), m_time(-1.0f) {}
#endif
    virtual ~CharaPlayWink() {}  // slot 0 (inline: its D0 is in the unit's inline tail)
    virtual void init();  // slot 2
    virtual int update(event::ICmd::Param const&);  // slot 3
    virtual void term();  // slot 4
    void idle();  // out of line (0x71000ED230); term calls it
    // 3.0.1 symbols (0x71000ED124, 0x71000ECF74)
    void update();
    mm::Vec2 calcLensXYFromTarAxis(const mm::Vec3& tar);
    // the field names are not the original's
    // bit 0: following a target (m_target, the lens), bit 1: eyes driven (idle eases them open); init clears it
#ifdef XC2_SW2
    // SW2 puts the floats first and the pointers after them (idle stores m_time at 0xc, m_lensXY at 0x30 and m_target
    // at 0x70 and reads m_wink at 0x50 and m_lens at 0x58; CharaObj's slot is 0x80 bytes)
    unsigned int m_flags;  // 0x8
    float m_time;  // 0xc: idle sets -1
    int pad_40;  // 0x10
    float pad_44;  // 0x14
    float pad_48;  // 0x18
    unsigned char pad_4c[0x4];
    mm::Vec3 pad_50;  // 0x20
    mm::Vec2 m_lensXY;  // 0x30: idle sets zero (a Vec2 takes 16 bytes)
    gf::GF_OBJ_HANDLE* m_handle;  // 0x40
    unsigned char pad_18[0x8];  // 0x48
    CharaWinkPlayer* m_wink;  // 0x50
    CharaLensPlayer* m_lens;  // 0x58
    unsigned long pad_30;  // 0x60
    unsigned char pad_38[0x8];  // 0x68
    ObjectChara* m_target;  // 0x70: update aims the lens at its character's head
    unsigned char pad_88[0x8];  // 0x78
#else
    unsigned int m_flags;  // 0x8
    unsigned char pad_c[0x4];
    gf::GF_OBJ_HANDLE* m_handle;  // 0x10
    unsigned char pad_18[0x8];
    CharaWinkPlayer* m_wink;  // 0x20
    CharaLensPlayer* m_lens;  // 0x28
    unsigned long pad_30;
    unsigned char pad_38[0x8];
    int pad_40;
    float pad_44;
    float pad_48;
    unsigned char pad_4c[0x4];
    mm::Vec3 pad_50;
    float m_time;  // 0x60: idle sets -1
    unsigned char pad_64[0xc];
    mm::Vec2 m_lensXY;  // 0x70: idle sets zero (a Vec2 takes 16 bytes)
    ObjectChara* m_target;  // 0x80: update aims the lens at its character's head
    unsigned char pad_88[0x8];  // CharaObj holds one at 0xab0, the next table store (a CharaMount) at +0x90
#endif
};
}  // namespace event

#endif
