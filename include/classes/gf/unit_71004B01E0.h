#ifndef CLASSES_GF_UNIT_71004B01E0_H
#define CLASSES_GF_UNIT_71004B01E0_H

#include "classes/gf/GfMenuObject.h"
#include "classes/gf/GfMenuGfObjAdapter.h"
#include "gf/GfMenuSequence.h"
#include "mm/Pnt.h"
#include "mm/mtl/FixedVector.h"

namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; class GfMenuCallContext; }

namespace gf {
// Switch 2 menu objects of unit_71004B01E0 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names; only the constructor and size are known here.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E39AC0, 0x8F8 bytes, layout "mnu300_bonus", constructor fn_71004B01E0
class GfMenuObjMnu300Bonus : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu300Bonus(unsigned int handle);
    virtual ~GfMenuObjMnu300Bonus();  // slot 0
    virtual void finalize();  // slot 3
    // static calls on the menu attached under 0x87, the id its initialize (fn_71004B0370) attaches it under:
    // GfWaveBattleMenuContexts calls them (the names are placeholders)
    static void fn_71004B16D0(GfMenuCallContext* context);
    static void fn_71004B1760();
    static void fn_71004B17E0();
    unsigned char pad_28[0x8D0];  // its fields are not written yet
};

// table lbl_7100E39CE0, 0x2B8 bytes, layout "mnu305_enemystatus", constructor fn_71004B25B0
// It is GfMenuObjEnemyStatus's Switch 2 sibling: the same target, adapter list and LAY_main events, with a row of
// status elements and an indicator of its own.
class GfMenuObjMnu305EnemyStatus : public ::gf::GfMenuObject {
public:
    // the adapters initialize creates, that update hands each new target (as GfMenuObjEnemyStatus's; the name is not
    // the original's): an aggregate the constructor value-initializes
    struct AdapterList {
        mm::mtl::FixedVector<TUnk_B5C118*, 27> m_list;
    };
    // a UI object update shows, animates and hides through a sequence of its own (the name is not the original's):
    // the sequence's jobs are its members, and update queues them by the enemy's state
    struct Indicator {
        Indicator() : m_handle(0), m_state(0), m_seq(this) {}
        // Placeholder names: jobs update queues (no symbol). fn_71004B4550 shows it and loops "down_loop";
        // fn_71004B45B0 shows it and plays "recover"; fn_71004B4610 waits while it plays; fn_71004B4670 hides it.
        bool fn_71004B4550(float deltaTime);
        bool fn_71004B45B0(float deltaTime);
        bool fn_71004B4610(float deltaTime);
        bool fn_71004B4670(float deltaTime);

        unsigned int m_handle;  // 0x0: the UI object
        int m_state;            // 0x4: the job set update queued last (0: none, hidden)
        GfMenuSequence<Indicator, 4> m_seq;  // 0x8
    };
    GfMenuObjMnu305EnemyStatus(unsigned int handle);
    virtual ~GfMenuObjMnu305EnemyStatus();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4

    // Placeholder names (no symbol): they request an event of LAY_main (attached call 0x8C) when it exists and is
    // not terminated, as GfMenuObjEnemyStatus's open and close do for theirs. fn_71004B2670 sends 0x102 (called by
    // GfMenuManager::gevChangeTarget for an enemy target), fn_71004B2710 0x103 (for any other), fn_71004B2820 0x105
    // with its argument as the first parameter.
    static void fn_71004B2670();
    static void fn_71004B2710();
    static void fn_71004B2820(unsigned int value);
    // Placeholder name: shows or hides the object attached as 0x8D (initialize attaches its root), as
    // GfMenuObjEnemyStatus::disp does.
    static void fn_71004B27B0(bool disp);

    GF_OBJ_HANDLE* m_target;      // 0x28: the target update last handed the adapters (-1: none)
    AdapterList m_adapters;       // 0x30
    bool m_active;                // 0x110: update does its work only while set
    int m_ctrl;                   // 0x114: (-1: none)
    int m_elemCount;              // 0x118: the enemy property's element count update laid the row out for
    int m_elemSlot[3];            // 0x11C: per element, the offset row update used
    // the element offsets for a row of one, two and three (update reads m_elemOffsets[slot][element])
    mm::Pnt<short> m_elemOffsets1[1];  // 0x128
    mm::Pnt<short> m_elemOffsets2[2];  // 0x12C
    mm::Pnt<short> m_elemOffsets3[3];  // 0x134
    mm::Pnt<short>* m_elemOffsets[3];  // 0x140
    Indicator m_indicator;        // 0x158
};
}  // namespace gf

#endif
