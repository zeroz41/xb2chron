#ifndef CLASSES_EVENT_CHARAPLAYEVA_H
#define CLASSES_EVENT_CHARAPLAYEVA_H

#include "classes/event/ICmd.h"
#include "classes/event/CharaEvaPlayer.h"

namespace event {
// table 0x7100B3E6B8; CharaObj holds one at 0x750
class CharaPlayEva : public ::event::ICmd {
public:
    CharaPlayEva() : m_flags(0), pad_10(), m_data0(nullptr), m_data1(nullptr) {}
    virtual ~CharaPlayEva() {}  // slot 0
    virtual int update(event::ICmd::Param const&);  // slot 3
    virtual void term();  // slot 4
    // bit 2: eva data held; term frees m_data0/m_data1 and clears it (the names are not the original's)
    unsigned int m_flags;
    unsigned char pad_c[0x4];
    unsigned long pad_10[2];
    void* m_data0;
    void* m_data1;
    // the destructor runs its destructor (the name is not the original's)
    CharaEvaPlayer m_player;  // 0x40 (SW2 0x30)
};
}  // namespace event

#endif
