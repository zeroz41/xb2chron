#ifndef CLASSES_EVENT_CHARAPLAYFACIAL_H
#define CLASSES_EVENT_CHARAPLAYFACIAL_H

#include "classes/event/ICmd.h"

#include "mm/Vec3.h"

namespace gf { class GF_OBJ_HANDLE; }

namespace event {
class CharaWeightPlayer;

// table 0x7100B3E610
class CharaPlayFacial : public ::event::ICmd {
public:
    CharaPlayFacial()
        : m_flags(0), m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_weightPlayer(nullptr), m_id(0),
          m_time(-1.0f) {}
    virtual ~CharaPlayFacial() {}  // slot 0 (inline: its D0 is in the unit's inline tail)
    virtual void init();  // slot 2
    virtual int update(event::ICmd::Param const&);  // slot 3
    virtual void term();  // slot 4
    // out of line (0x71000EB640); update passes the command's values 1 to 10
    void play(int, float, int, float, int, float, int, float, float, float);
    void idle();  // out of line (0x71000EBAB8); term calls it
    // debug box beside the character's head: CharaObj draws it at its position, height above it
    void render(const mm::Vec3& pos, float height);
    // set to 0 by init; bit 0: playing (render draws only then), bit 1: no time limit; the name is not the original's
    unsigned int m_flags;  // 0x8
    // SW2 puts m_time in the hole after m_flags and the pointers before the 4-byte fields (render's reads; sized
    // delete 0x60). m_id takes the one slot render does not read (0x48).
    float m_time;  // 0xc
    gf::GF_OBJ_HANDLE* m_handle;  // 0x10
    CharaWeightPlayer* m_weightPlayer;  // 0x18
    const char* m_seat;  // 0x20
    const char* m_preset;  // 0x28
    const char* m_brow;  // 0x30
    const char* m_eye;  // 0x38
    const char* m_lip;  // 0x40
    int m_id;  // 0x48
    float m_browValue;  // 0x4c
    float m_eyeValue;  // 0x50
    float m_lipValue;  // 0x54
    float m_blendIn;  // 0x58
    float m_blendOut;  // 0x5c
};
}  // namespace event

#endif
