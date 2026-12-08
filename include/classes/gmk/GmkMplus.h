#ifndef CLASSES_GMK_GMKMPLUS_H
#define CLASSES_GMK_GMKMPLUS_H

#include "classes/gmk/AGmkBase.h"
#include "classes/gmk/GmkPhantom.h"
#include "classes/gmk/QuestFlagCond.h"
#include "classes/gmk/ScenarioFlagCond.h"
#include "plugin/Bdat.h"

namespace gmk {
// Switch 2 only: the gimmick of kind 0x43 (getGmkType), table lbl_7100E47698, element (0x100 bytes) of the list
// TGmkList<GmkMplus, ..., 'MPLS', 2, ...> (table lbl_7100E492C8) at 0x220 of GmkMplusEnemyWaveList. Named after the
// kind name its list's BDAT column is read with ("mplus" + "_bdat"; the class name is inferred, not the original's).
// It is laid out and read like GmkBattleChallenge (the same row reader, phantom and step fields).
class GmkMplusGob;

class alignas(16) GmkMplus : public ::gmk::AGmkBase {
public:
    // out of line (Vector<GmkMplus>::resize calls it)
    GmkMplus();
    // weak (tail of the unit): emitted with the table, whose key function is create
    virtual ~GmkMplus() { dispose(); }  // slot 0
    virtual gmk::GmkType getGmkType() const { return TYPE; }  // slot 2
    virtual bool isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }  // slot 3
    virtual void create(gmk::AGmkBase::CreateInfo const&);  // slot 4
    virtual void dispose();  // slot 5
    virtual void update(float);  // slot 6
    virtual void debugDraw() const;  // slot 7
    // its bdat row (0xA bytes; read by initGmkBdatInfo, which inlines create; the column names are the original's,
    // the field names not)
    class BdatInfo {
    public:
        void create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
            m_scenarioFlag = ScenarioFlagCond(bdat, row, gmk);
            m_questFlag = QuestFlagCond(bdat, row, gmk);
            m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
        }
        ScenarioFlagCond m_scenarioFlag;  // 0x0
        QuestFlagCond m_questFlag;  // 0x4
        unsigned short m_condition;  // 0x8: "Condition"
    };
    static const gmk::GmkType TYPE = gmk::GmkType(0x43);
    // (0x48..0x4f: a hole)
    GmkPhantom m_phantom;  // 0x50 (the name is not the original's)
    void (GmkMplus::*m_seq)(float dt);  // 0xE0 (the name is not the original's)
    unsigned short m_reserved_f0;  // 0xF0: the constructor leaves it (the name is not the original's)
    unsigned char m_reserved_f2[0x2];
    float m_timer;  // 0xF4 (the name is not the original's)
    bool m_isAccCounted;  // 0xF8 (the name is not the original's)
    bool m_isPaused;  // 0xF9 (the name is not the original's)
    unsigned char m_reserved_fa[0x2];
    int m_result;  // 0xFC (the name is not the original's)
};
}  // namespace gmk

#endif
