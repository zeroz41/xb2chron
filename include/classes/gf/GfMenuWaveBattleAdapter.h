#ifndef CLASSES_GF_GFMENUWAVEBATTLEADAPTER_H
#define CLASSES_GF_GFMENUWAVEBATTLEADAPTER_H

#include <functional>

#include "classes/gf/GfMenuAdapter.h"
#include "mm/mtl/Delegate.h"
#include "mm/mtl/FixStr.h"

namespace fw { class UpdateInfo; }
namespace ui { class UIObjectPlugin; }

namespace gf {
// Switch 2 only (Mercenaries Plus): table lbl_7100E318C8 (no RTTI), 0xB0 bytes. What the wave battle's HUD menus
// (Mnu300 bonus, Mnu302 time, Mnu303 fever, Mnu306) show of the battle: the party's bonus values and gauges, the fever
// gauge, the wave objective and the battle clock, one per type (table lbl_7100E88C30). Its listener hears the
// gauges' levels and edges. Its code sits between gf_menu_mercenaries_adapter and gf_menu_mission_adapter and has the
// form of their adapters (a type table of update members and plugin setups, create, update); no symbol, RTTI or donor
// names it (the class name is not the original's; the members keep their addresses).
class GfMenuWaveBattleAdapter : public ::gf::GfMenuAdapter {
public:
    // per type create is given: what update shows, and the plugin it makes
    struct TypeSetup {
        bool (GfMenuWaveBattleAdapter::*func)();
        GfMenuAdapter::PluginSetup plugin;
    };
    // out of line (before create, which calls it); it keeps its own copy of listener
    GfMenuWaveBattleAdapter(ui::UIObjectPlugin* plugin, bool changed, std::function<void(int)> listener);
    virtual ~GfMenuWaveBattleAdapter() {}  // slot 0
    virtual void update(fw::UpdateInfo const&);  // slot 2
    // makes its type's plugin on handle's object and an adapter over it (the GfMenuMercenariesAdapter::create form);
    // none when the object or plugin is missing. listener may be empty.
    static GfMenuWaveBattleAdapter* create(unsigned int handle, unsigned int type, bool changed,
                                           std::function<void(int)> listener);
    // types 0-2: the party's three bonus values
    bool fn_71003B6600();
    bool fn_71003B6660();
    bool fn_71003B66C0();
    // types 3-5: the same as gauges; the listener hears the level (the value over the gauge's maximum)
    bool fn_71003B6720();
    bool fn_71003B6810();
    bool fn_71003B6900();
    // types 6-8: the three values again; the listener hears 0 when one grows
    bool fn_71003B69F0();
    bool fn_71003B6A90();
    bool fn_71003B6B30();
    // type 9: the fever gauge in percent; the listener hears 1 when it fills, 0 when a full gauge runs
    bool fn_71003B6BD0();
    // type 10: the fever gauge; the listener hears 0 when it drops to its minimum
    bool fn_71003B6CE0();
    // types 11-14: the objective's marks (open, cleared; the count reached, not yet)
    bool fn_71003B6DA0();
    bool fn_71003B6E00();
    bool fn_71003B6E60();
    bool fn_71003B6E90();
    // types 15-17: the objective's texts (its message, its first condition's text, the count "%02d/%02d")
    bool fn_71003B6EC0();
    bool fn_71003B6F80();
    bool fn_71003B70A0();
    // type 18: the battle clock (minutes up to 99, seconds)
    bool fn_71003B7130();
    // the count of the objective's first condition's enemy so far, and the count it asks for (0 without one)
    static int fn_71003B7230();
    static int fn_71003B7330();

    mm::mtl::Delegate<bool()> m_update;  // its type's update member; update shows what it returns
    std::function<void(int)> m_listener;  // the constructor's copy; may be empty
    // fn_71003B6F80's: the hash of the text it set last (the name is not the original's)
    unsigned int m_textHash;
    // fn_71003B70A0's: the count it formats (the name is not the original's)
    mm::mtl::FixStr<32> m_countText;
};
}  // namespace gf

#endif
