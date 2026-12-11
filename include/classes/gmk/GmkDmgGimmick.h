#ifndef CLASSES_GMK_GMKDMGGIMMICK_H
#define CLASSES_GMK_GMKDMGGIMMICK_H

#include "mm/mtl/RTTI.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/gmk/BootedGmkCond.h"
#include "plugin/Bdat.h"
namespace fw { class SoundPack; }
namespace gmk { class GmkDmgGimmickGobCustom; }

namespace gmk {
// a base of gmk::GmkDmgGimmick no evidence names yet
class TUnk_B6CF80 {
public:
    virtual const mm::mtl::RTTI* getRTTI() const = 0;
};
// table 0x7100B6CF10; base at 0x48 unknown (TUnk_B6CF80)
class GmkDmgGimmick : public ::gmk::AGmkBase, public TUnk_B6CF80 {
public:
    // its size: the element size of its Vector<BdatInfo>::resize; the fields are not read yet
    class BdatInfo {
    public:
        // out of line: initGmkBdatInfo calls it (symbol 0x71005AFF0C)
        void create(CBdatWrapper bdat, int row, const AGmkBase& gmk);
        BdatInfo() {}  // user-provided: Vector<BdatInfo>::resize stores only the defaults (pads left)
        // the fields its create stores (names from the columns it reads, not the original's)
        unsigned short m_condition = 0;       // 0x0: "Condition" (a GfGameCond id; 0: none)
        unsigned short m_depopCondition = 0;  // 0x2: "DEPOP_Condition"
        float m_dmgInterval = 0.0f;           // 0x4: "DMG_interval"
        unsigned char m_pcDmg = 0;            // 0x8: "Pc_dmg"
        unsigned char m_enDmg = 0;            // 0x9: "EN_dmg"
        const char* m_effectName = nullptr;   // 0x10: "effect_name"
        unsigned char m_seName = 0;           // 0x18: "SE_name"
        unsigned char m_volumeMax = 0;        // 0x19: "volumeMAX"
        unsigned char m_volumeMin = 0;        // 0x1A: "volumeMIN"
        BootedGmkCond m_bootedGmk;            // 0x1C: <prefix>gimmickType/ID
        float m_effectDispRSq = 0.0f;         // 0x20: "effect_disp_r" squared
        float m_effectReleaseRSq = 0.0f;      // 0x24: from "effect_release_r"
    };
    // inline: its deleting destructor inlines it (an out-of-line one is called through its D1 alias)
    virtual ~GmkDmgGimmick() { dispose(); }  // slot 0
    virtual gmk::GmkType getGmkType() const;  // slot 2
    virtual void create(gmk::AGmkBase::CreateInfo const&);  // slot 4
    virtual void dispose();  // slot 5
    virtual void update(float);  // slot 6
    virtual void debugDraw() const;  // slot 7
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 11
    static mm::mtl::RTTI m_rtti;
    // its kind (TGmkList::getGmkType returns it; the name is not the original's)
    static const gmk::GmkType TYPE = gmk::GmkType(48);
    // the steps update runs through m_seq (symbols name them)
    void seqWaitToCreateChild(float dt);
    void seqUpdatePopDepop(float dt);
    // the defaults below are Vector<GmkDmgGimmick>::resize's stores (no zero fill: a user-provided constructor)
    GmkDmgGimmick();  // out of line: Switch 2's vector __append calls it per element
    unsigned char pad_50 = 0;
    // the effect create finds by its BDAT effect name (dispose clears it; the name is not the original's)
    void* m_effect;
    // the field's map sound pack, taken at create (the name is not the original's)
    fw::SoundPack* m_soundPack;
    // the step update calls while the gimmick is valid (seqWaitToCreateChild installs seqUpdatePopDepop; dispose
    // clears it; the name is not the original's)
    void (GmkDmgGimmick::*m_seq)(float dt);
    // the element's own address (resize stores it; the name is not the original's)
    void* m_self;
    unsigned char pad_80 = 1;
    // 0x81..0x87: alignment padding to the 0x88 stride (TGmkList::getInst); vector<GmkDmgGimmick>::__append's copy
    // stops at 0x81
};
}  // namespace gmk

#endif
