#ifndef FW_MESSAGE_H
#define FW_MESSAGE_H

namespace fw {

// what a MessageObject receives (built on the stack, no table): which message it is, and a second word whose
// meaning is not known yet (0x20 in MsgObjectDamage and 0x1000046, 0x40 in MsgObjectNotifyDead); each message
// adds its contents after them
//
// Each message class keeps its id and second word as ID and CATEGORY, which differ on Switch 2: its ids insert
// three messages, so Switch 1's 0x1000000-0x1000034 stay, 0x1000035-0x100004C are one higher, 0x100004D-0x100005A
// two higher and 0x100005B three higher (inserted: 0x1000035, 0x100004E, 0x100005D), and every second word is
// doubled (0x20, 0x40, 0x80 and 0x400 become 0x40, 0x80, 0x100 and 0x800; 0 stays). Evidence: the jump tables of
// gf::GfComEffectCaster::recieveMessage (0x71004ACB7C, 0x100003A-0x100005B; Switch 2 0x7100583220,
// 0x100003B-0x100005E, two new cases), GfGameArena::recieveMessage (0x1000034 on both),
// GfComBehaviorPc::procMsgObjectNotifyDead (0x1000035 -> 0x1000036) and GfComBehaviorPc::onWarpNormal
// (0x100004B/0x400 -> 0x100004C/0x800)
class Message {
public:
    Message(unsigned int id, unsigned int category) : m_id(id), m_category(category) {}

    unsigned int m_id;
    unsigned int m_category;
};

}  // namespace fw

#endif
