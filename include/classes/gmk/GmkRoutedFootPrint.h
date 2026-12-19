#ifndef CLASSES_GMK_GMKROUTEDFOOTPRINT_H
#define CLASSES_GMK_GMKROUTEDFOOTPRINT_H

#include "classes/gmk/AGmkBase.h"
#include "mm/Col4.h"
#include "plugin/Bdat.h"
#include "classes/gmk/QuestFlagCond.h"
#include "classes/gmk/ScenarioFlagCond.h"
namespace gmk { class GmkRoutedFootPrintGobCustom; }

namespace gmk {
// table 0x7100B6D238
class GmkRoutedFootPrint : public ::gmk::AGmkBase {
public:
    // its size: the element size of its Vector<BdatInfo>::resize; the fields are not read yet
    class BdatInfo {
    public:
        // user-provided: Vector<BdatInfo>::resize/extend store each field (no zero fill of the padding)
        BdatInfo() : m_footEffect(nullptr), m_condition(0) {}
        // inline: initGmkBdatInfo inlines it (no symbol); the column names are the original's, the field names not
        void create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
            m_footEffect = reinterpret_cast<const char*>(Bdat::getValCheck(bdat.m_fp, "FootEffect", row, 7));
            m_scenarioFlag = ScenarioFlagCond(bdat, row, gmk);
            m_questFlag = QuestFlagCond(bdat, row, gmk);
            m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
        }
        const char* m_footEffect;  // 0x0: "FootEffect"
        unsigned short m_condition;  // 0x8: "Condition"
        ScenarioFlagCond m_scenarioFlag;  // 0xa
        QuestFlagCond m_questFlag;  // 0xe
        // (0x12..0x18: tail padding, neither stored by resize nor copied)
    };
    // user-provided (the defaults are stored, no zero fill); out of line on Switch 2: its list's
    // vector<GmkRoutedFootPrint>::__append calls it
    GmkRoutedFootPrint();
    // inline: its deleting destructor inlines it (an out-of-line one is called through its D1 alias)
    virtual ~GmkRoutedFootPrint() { dispose(); }  // slot 0
    virtual gmk::GmkType getGmkType() const;  // slot 2
    virtual void create(gmk::AGmkBase::CreateInfo const&);  // slot 4
    virtual void dispose();  // slot 5
    virtual void update(float);  // slot 6
    virtual void debugDraw() const;  // slot 7
    // draws the route (debugDraw passes mm::Col4::yellow while the gimmick is valid)
    void debugDrawRoute(const mm::Col4& color) const;
    // its kind (TGmkList::getGmkType returns it; the name is not the original's)
    static const gmk::GmkType TYPE = gmk::GmkType(54);
    // its data (debugDrawRoute reads the range of its points in the footprint point list; the names follow
    // GmkRoute::Data's and are not the original's)
    struct Data {
        unsigned char pad_0[0xc];
        unsigned int m_pointBegin;  // 0xC: its first point's index in the footprint point list
        unsigned int m_pointEnd;    // 0x10: one past its last point
    };
    const Data* getData() const { return reinterpret_cast<const Data*>(m_createInfo.m_data); }
    void* pad_48 = nullptr;
    // the row's footEffect resource and the one named with its last character stepped by one (create looks both up in
    // the field's effect pack, dispose clears them; the names are not the original's); size from TGmkList::getInst's
    // stride
    void* m_footEffectRes = nullptr;
    void* m_footEffectRes2 = nullptr;
};
}  // namespace gmk

#endif
