#ifndef CLASSES_GF_GFMENUWAVEENEMYADAPTER_H
#define CLASSES_GF_GFMENUWAVEENEMYADAPTER_H

#include "classes/gf/GfMenuAdapter.h"
#include "classes/gf/GfMenuGfObjAdapter.h"
#include "mm/mtl/Delegate.h"

namespace fw { class UpdateInfo; }
namespace ui { class UIObjectPlugin; }
namespace gf { class GF_OBJ_HANDLE; }

namespace gf {
// Switch 2 only (Mercenaries Plus): table lbl_7100E319D0 (no RTTI), 0x60 bytes. GfMenuGfObjAdapter's form cut down to
// one object handle and its changeGfObj interface (the same slot at 0x30): it shows a wave-battle enemy
// (GfComPropertyWaveEnemy) to the target info (fn_7100521530 creates it): its hit points, level, icons and whether it
// is the menu's target, one per type (table lbl_7100E318F0). No symbol, RTTI or donor names it (the class name is not
// the original's; the members keep their addresses).
class GfMenuWaveEnemyAdapter : public ::gf::GfMenuAdapter, public TUnk_B5C118 {
public:
    // per type create is given: what update shows, and the plugin it makes
    struct TypeSetup {
        bool (GfMenuWaveEnemyAdapter::*func)(GF_OBJ_HANDLE*);
        GfMenuAdapter::PluginSetup plugin;
    };
    // out of line (create calls it)
    GfMenuWaveEnemyAdapter(ui::UIObjectPlugin* plugin, bool changed, GF_OBJ_HANDLE* handle,
                           bool (GfMenuWaveEnemyAdapter::*func)(GF_OBJ_HANDLE*));
    virtual ~GfMenuWaveEnemyAdapter();  // slot 0
    virtual void update(fw::UpdateInfo const&);  // slot 2
    virtual void changeGfObj(gf::GF_OBJ_HANDLE*);  // slot 3
    // makes its type's plugin on handle's object and an adapter over it showing obj (the
    // GfMenuWaveBattleAdapter::create form); none when the object or plugin is missing
    static GfMenuWaveEnemyAdapter* create(unsigned int handle, unsigned int type, GF_OBJ_HANDLE* obj, bool changed);
    // type 0: the hit points over their maximum
    bool fn_71003B7650(GF_OBJ_HANDLE* handle);
    // type 1: shown while it is the menu's target, alive and its property's flag 0x4000 is set
    bool fn_71003B76E0(GF_OBJ_HANDLE* handle);
    // type 2: never shown
    bool fn_71003B7770(GF_OBJ_HANDLE* handle);
    // type 3: shown while it is the menu's target
    bool fn_71003B7780(GF_OBJ_HANDLE* handle);
    // type 4: the level
    bool fn_71003B77B0(GF_OBJ_HANDLE* handle);
    // type 5: the chara data's icon
    bool fn_71003B7830(GF_OBJ_HANDLE* handle);
    // type 6: never shown
    bool fn_71003B78D0(GF_OBJ_HANDLE* handle);

    GF_OBJ_HANDLE* m_handle;  // 0x38: the object shown (-1: none); changeGfObj sets it
    mm::mtl::Delegate<bool(GF_OBJ_HANDLE*)> m_update;  // 0x40: its type's update member, called with m_handle
};
}  // namespace gf

#endif
