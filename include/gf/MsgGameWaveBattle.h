#ifndef GF_MSGGAMEWAVEBATTLE_H
#define GF_MSGGAMEWAVEBATTLE_H

#include "fw/Message.h"

namespace gf {

// Switch 2 only: message 0x1000035 (0x14 bytes, one of the three ids Switch 2 inserts), the wave battle's
// counterpart of MsgGameBtlArena. The Mercenaries Plus mapjump commands send it to GfGameWaveBattle with type 2/3
// (GfPlayComMapjumpForLeaveMercenariesPlus start/end), 1 (GfPlayComMapjumpForBattleMapFromMercenariesPlus::end) and 4
// (GfPlayComStartMercenariesPlus::start, with its value at 0xC).
// The class and field names are not the original's.
class MsgGameWaveBattle : public ::fw::Message {
public:
    static const unsigned int ID = 0x1000035, CATEGORY = 0;
    explicit MsgGameWaveBattle(unsigned int type) : fw::Message(ID, CATEGORY), m_type(type), m_value(0), m_reserved10(0) {}

    unsigned int m_type;
    unsigned int m_value;  // GfPlayComStartMercenariesPlus's value for type 4, else 0 (the name is not the original's)
    unsigned int m_reserved10;  // zeroed by every sender seen (the name is not the original's)
};

}  // namespace gf

#endif
