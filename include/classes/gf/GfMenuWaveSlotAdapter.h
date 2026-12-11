#ifndef CLASSES_GF_GFMENUWAVESLOTADAPTER_H
#define CLASSES_GF_GFMENUWAVESLOTADAPTER_H

#include "classes/gf/GfMenuAdapter.h"
#include "classes/gf/GfMenuGfObjAdapter.h"
#include "mm/mtl/Delegate.h"

namespace fw { class UpdateInfo; }
namespace ui { class UIObjectPlugin; }
namespace gf { class GF_OBJ_HANDLE; }

namespace gf {
// Switch 2 only (Mercenaries Plus): table lbl_7100E31A18 (no RTTI), 0x70 bytes. GfMenuGfObjAdapter's form over a slot
// of the wave battle's object watcher (GfWaveBattleObjWatcher::Slot): each update takes the slot's object (changeGfObj
// through the TUnk_B5C118 interface at 0x30) and shows, per type (table lbl_7100E31A60), the enemy's or party member's
// hit points, level, gauges, element and icons. Mnu304's and Mnu305's initialize create it. No symbol, RTTI or donor
// names it (the class name and the field names are not the original's; the members keep their addresses).
class GfMenuWaveSlotAdapter : public ::gf::GfMenuAdapter, public TUnk_B5C118 {
public:
    // per type create is given: what update shows, and the plugin it makes
    struct TypeSetup {
        bool (GfMenuWaveSlotAdapter::*func)(int);
        GfMenuAdapter::PluginSetup plugin;
    };
    // out of line (create calls it)
    GfMenuWaveSlotAdapter(ui::UIObjectPlugin* plugin, bool changed);
    virtual ~GfMenuWaveSlotAdapter() {}  // slot 0 (the table holds GfMenuAdapter's: it destroys nothing more)
    virtual void update(fw::UpdateInfo const&);  // slot 2
    virtual void changeGfObj(gf::GF_OBJ_HANDLE*);  // slot 3
    // makes its type's plugin on handle's object and an adapter over it for the watcher's slot (a negative slot:
    // the one changeGfObj finds for the object); none when the object or plugin is missing
    static GfMenuWaveSlotAdapter* create(unsigned int handle, unsigned int type, int slot, bool changed);
    bool fn_71003B7C10(int slot);  // type 0: a message text (fn_7100546F10)
    bool fn_71003B7C90(int slot);  // type 1: the hit points (fn_71003B84E0)
    bool fn_71003B7CD0(int slot);  // type 2: the hit points in percent (fn_71003B85C0)
    bool fn_71003B7D10(int slot);  // type 3: the enemy's level
    bool fn_71003B7D90(int slot);  // type 4: never shown
    bool fn_71003B7DA0(int slot);  // type 5: the enemy's gauge kind (1-3)
    bool fn_71003B7E30(int slot);  // type 6: never shown
    bool fn_71003B7E40(int slot);  // type 7: the enemy's gauge in percent
    bool fn_71003B7EC0(int slot);  // type 8: never shown
    bool fn_71003B7ED0(int slot);  // type 9: never shown
    bool fn_71003B7EE0(int slot);  // type 10: the enemy's combo balls in percent
    bool fn_71003B7F60(int slot);  // type 11: whether the enemy has an element (1-8)
    bool fn_71003B7FE0(int slot);  // type 12: the enemy's element
    bool fn_71003B8080(int slot);  // type 13: the colour "elemental%02d" of the enemy's element
    bool fn_71003B8130(int slot);  // type 14: never shown
    bool fn_71003B8140(int slot);  // type 15: the enemy's attribute (fn_71005B8790, 1-8)
    bool fn_71003B81E0(int slot);  // type 16: an enemy property flag of m_index's entry
    bool fn_71003B8290(int slot);  // type 17: an enemy property number of m_index's entry
    bool fn_71003B8350(int slot);  // type 18: the chara data's icon
    bool fn_71003B83F0(int slot);  // type 19: the attribute-change work's flag (0x14)
    bool fn_71003B8460(int slot);  // type 20: the enemy's trunk in percent
    // the hit points of the slot's enemy (type 5 object) or party member (type 4); 0 without one
    int fn_71003B84E0(int slot);
    // the same in percent
    int fn_71003B85C0(int slot);

    mm::mtl::Delegate<bool(int)> m_update;  // 0x38: its type's update member, called with m_slot
    GF_OBJ_HANDLE* m_handle;  // 0x58: the slot's object (-1: none); changeGfObj sets it
    int m_slot;               // 0x60: the watcher's slot (-1: none)
    bool m_fixed;             // 0x64: create's slot was given (not negative): changeGfObj keeps it
    unsigned int m_reserved;  // 0x68: the constructor clears it; nothing in this unit reads it
    unsigned int m_index;     // 0x6C: the enemy property entry fn_71003B81E0/fn_71003B8290 read (callers set it)
};
}  // namespace gf

#endif
