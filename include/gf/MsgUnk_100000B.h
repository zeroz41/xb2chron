#ifndef GF_MSGUNK_100000B_H
#define GF_MSGUNK_100000B_H

#include "fw/Message.h"

namespace gf {

// message 0x100000B (no name for it survives): the PC's battle action states (StateBattleBase_71004E6174's
// recieveMessage) call their battle character's SetExitBattle(true, false) on it. The same id on Switch 2
// (fw/Message.h).
class MsgUnk_100000B : public ::fw::Message {
public:
    static const unsigned int ID = 0x100000B;
};

}  // namespace gf

#endif
