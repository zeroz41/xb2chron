#ifndef GF_MSGPCFIELDNOTIFYWALLJUMP_H
#define GF_MSGPCFIELDNOTIFYWALLJUMP_H

#include "fw/Message.h"
#include "mm/Vec3.h"

namespace gf {

// message 0x1000010 (MsgPcFieldNotifyWallJump: GfPropertyField::setWallJump's parameter in 3.0.1's symbols, 1.0.0's
// StateFieldWallPrepareJump::procMsgPcFieldNotifyWallJump; 1.0.0's same function sends it too):
// GfFieldJump::onFsSucceeded sends it to the player's object (from the gimmick's object) for a jump
// gimmick whose row's type is 0, with the gimmick's landing point
class MsgPcFieldNotifyWallJump : public ::fw::Message {
public:
    static const unsigned int ID = 0x1000010;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    MsgPcFieldNotifyWallJump() : fw::Message(ID, CATEGORY), m_pos(mm::Vec3::zero), m_bdat(nullptr), m_bdatId(0), m_gmkId(0) {}

    // (8 bytes of alignment padding before m_pos: the copies GfPropertyField keeps skip them)
    mm::Vec3 m_pos;  // where to go (the name is not the original's)
    unsigned char* m_bdat;  // the gimmick's BDAT table (AGmkBase::getBindedBdatFp; the name is not the original's)
    unsigned int m_bdatId;  // the gimmick's row in it (AGmkBase::m_bdatId; the name is not the original's)
    unsigned int m_gmkId;   // the same value again (meaning not known; the name is not the original's)
};

}  // namespace gf

#endif
