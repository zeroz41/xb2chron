#ifndef CLASSES_EVENT_EFFECTCTRL_H
#define CLASSES_EVENT_EFFECTCTRL_H

#include "classes/event/IAttachActor.h"
#include "mm/Col4.h"
#include "mm/Vec3.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"

enum EVT_attachtype : int;

namespace event {
// table 0x7100B3CE50
class EffectCtrl {
public:
    // out of line on Switch 2 (0x71000F64E0; EffectObj's constructor calls it)
    EffectCtrl();
    // inline: ~EffectObj inlines it, its D2 follows ~EffectObj and its D0 (only the delete) sits in CharaObj's tail
    virtual ~EffectCtrl() {}  // slot 0
    void create(const char* name, unsigned int param);
    void genelate();
    void kill();
    // 2.0.0's EffectCtrl::destroy (0x7100105EDC; Switch 2 inlines it into ~EffectObj): the handles taken back from
    // the caster and the mount actor, both dropped and the handles cleared
    void destroy() {
        if (m_caster != nullptr) {
            for (unsigned long i = 0; i < m_handles.size(); i++) {
                m_caster->setEffectCaster(false, m_handles[i]);
            }
        }
        if (m_mount != nullptr) {
            for (unsigned long i = 0; i < m_handles.size(); i++) {
                m_mount->setEffectMount(false, m_handles[i], "", mm::Vec3::zero, false, static_cast<EVT_attachtype>(0));
            }
        }
        m_caster = nullptr;
        m_mount = nullptr;
        m_handles.clear();
    }
    // 1.0.0's EffectCtrl::dead (0x71000DA5F0; 3.0.1 inlines it: EffectPlayEff::update): ends the effect and every
    // handle through fw::EffectManager::dead (kill's stream-mode counterpart)
    void dead();
    void update();
    void setCaster(IAttachActor* caster);
    void setMount(IAttachActor* actor, const char* name, const mm::Vec3& pos, bool flag, EVT_attachtype type);

    // the effect genelate creates (kill removes it); the name is not the original's
    unsigned int m_effect;  // 0x8
    // the effect handles kill removes and setCaster/setMount hand to the actors; not empty while the effect is
    // alive (1.0.0's ObjectList::isUsingEffect tests it, EffectCtrl::dead reads it); the name is not the original's
    mm::mtl::FixedVector<unsigned int, 64> m_handles;  // 0x10 (count at 0x110)
    // create's arguments: the effect name genelate creates and the second argument; the names are not the original's
    mm::mtl::FixStr<64> m_name;  // 0x118
    unsigned int m_param;  // 0x15c
    // the transform and colour EffectObj's linear commands write (EffectObj::play hands them &EffectObj::m_ctrl);
    // ScriptEffectScale and ScriptEffectColor save and restore m_scale and m_color; the names are not the original's
    mm::Vec3 m_pos;  // 0x160
    mm::Vec3 m_rot;  // 0x170
    mm::Vec3 m_scale;  // 0x180
    mm::Col4 m_color;  // 0x190
    // zeroed by the constructor and create, set by EffectPlayEff::update from its command values 2..4; update hands
    // m_rangeA to the handles' SendParam::m_rangeA, m_valueA to the live effect's m_valueA and m_flagA to both
    // m_flagA (named after those SendParam fields; the names are not the original's)
    float m_rangeA;  // 0x1a0
    float m_valueA;  // 0x1a4
    int m_flagA;  // 0x1a8
    unsigned char pad_1ac[0x4];
    // the actor setCaster stores and the one setMount stores, with setMount's other arguments (the names are not
    // the original's)
    IAttachActor* m_caster;  // 0x1b0
    unsigned char pad_1b8[0x8];
    IAttachActor* m_mount;  // 0x1c0
    mm::mtl::FixStr<32> m_mountName;  // 0x1c8
    mm::Vec3 m_mountPos;  // 0x1f0
    bool m_mountFlag;  // 0x200
    EVT_attachtype m_mountType;  // 0x204
    unsigned char pad_208[0x8];
};
}  // namespace event

#endif
