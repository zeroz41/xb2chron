#ifndef CLASSES_GF_UNIT_71005AC750_H
#define CLASSES_GF_UNIT_71005AC750_H

#include "mm/mtl/FixStr.h"
#include "mm/mtl/Vector.h"

namespace mm { namespace mtl { class IAllocator; } }

namespace gf {
class WaveAttackSe;

// Switch 2 only (Mercenaries Plus): who plays an attack's timed battle sounds (the attack state: PlayerStateAttack's
// and PlayerStateSpecialArtsAttack's base at 0x20; a WaveAttackSe keeps it at 0x38). No symbol, RTTI or donor names
// it; its slot is named after PlayerStateAttack's override (the name is not the original's).
class IWaveAttackSePlayer {
public:
    virtual ~IWaveAttackSePlayer() {}  // slots 0/1
    // slot 2: plays name at volume
    virtual void fn_71005B13E0(const char* name, float volume) = 0;
};

// Switch 2 only (Mercenaries Plus): an attack's timed battle sounds (0x30 bytes), each a WaveAttackSe made from the
// attack's bdat row ("btl_%s_%03d", fn_71005AC600). The wave player's attack states (PlayerStateAttack at 0x88,
// PlayerStateSpecialArtsAttack at 0x78) embed one. No symbol, RTTI or donor names it (the class, member and field
// names are not the original's).
class WaveAttackSeList {
public:
    WaveAttackSeList(mm::mtl::IAllocator* allocator);  // fn_71005AC750
    ~WaveAttackSeList();                                // fn_71005AC800
    // deletes every sound
    void fn_71005AC8C0();
    // adds the sounds of the MP bdat row id for the attack's index-th part, played through player
    void fn_71005AC950(unsigned int id, unsigned int index, IWaveAttackSePlayer* player);
    // steps the sounds to the attack's time (nothing when it stood still): plays each one not yet done whose m_start
    // the step from m_time to time crossed (through its m_player at its m_rate) and moves its m_start on by m_volume,
    // marks it done (m_disabled) once m_end is reached (the attack states' steps call it with their m_time)
    void fn_71005ACA80(float time);

    mm::mtl::IAllocator* m_allocator;         // 0x0: the sounds' memory
    mm::mtl::Vector<WaveAttackSe*> m_ses;     // 0x8
    float m_time;                             // 0x28: the last step's animation time (zeroed by the constructor)
};

// Switch 2 only (Mercenaries Plus): one timed battle sound of an attack (0x40 bytes; its constructor fn_71005AC600 and
// empty destructor fn_71005AC740 are out of line in unit_71005AC450). Fields as fn_71005AC600 fills them (the class
// and field names are not the original's).
class WaveAttackSe {
public:
    // the sound of MP_Bl_Skill row id ("SePack"'s BDAT 0x3B tag and "SeSlot"; m_disabled without a slot), played
    // through player; index (the attack's part) is unused (fn_71005AC600)
    WaveAttackSe(unsigned int id, unsigned int index, IWaveAttackSePlayer* player);
    ~WaveAttackSe();  // fn_71005AC740

    mm::mtl::FixStr<32> m_name;     // 0x0: the sound's name ("btl_%s_%03d")
    float m_start;                  // 0x24
    float m_end;                    // 0x28
    float m_volume;                 // 0x2C
    float m_rate;                   // 0x30: the row's value 29 * 0.01
    bool m_disabled;                // 0x34
    IWaveAttackSePlayer* m_player;  // 0x38
};
}  // namespace gf

#endif
