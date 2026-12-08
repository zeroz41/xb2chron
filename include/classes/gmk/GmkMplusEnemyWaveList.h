#ifndef CLASSES_GMK_GMKMPLUSENEMYWAVELIST_H
#define CLASSES_GMK_GMKMPLUSENEMYWAVELIST_H

#include "classes/gmk/TGmkList.h"
#include "classes/gmk/GmkMplusEnemyWave.h"
#include "classes/gmk/GmkMplus.h"

namespace gmk {
// Switch 2 only (table lbl_7100E47768; its base TGmkList<GmkMplusEnemyWave, ...> has table lbl_7100E49370): the
// gimmicks of kind 0x42 from the resource's 'MPEW' section, and a second list of kind 0x43 ('MPLS') whose BDAT table
// createGmk takes from the gimmick set's "mplus_bdat" column. Built like GmkEnemyWaveList (the same overrides, the
// sub-list at 0x220); the class name is inferred, not the original's.
class GmkMplusEnemyWaveList : public ::gmk::TGmkList< ::gmk::GmkMplusEnemyWave, ::gmk::GmkMplusEnemyWave::BdatInfo, 1464160333u, 2u, ::gmk::GmkMplusEnemyWaveGob> {
public:
    // the list of kind 0x43: table lbl_7100E492C8 (the name is not the original's)
    typedef TGmkList< ::gmk::GmkMplus, ::gmk::GmkMplus::BdatInfo, 1397510221u, 2u, ::gmk::GmkMplusGob> SubList;
    explicit GmkMplusEnemyWaveList(unsigned int updateGmkNumPerFrame);
    virtual ~GmkMplusEnemyWaveList();  // slot 0
    virtual void create(gmk::IGmkList::CreateInfo const& info);  // slot 9
    virtual void dispose();  // slot 10
    virtual void update(float dt);  // slot 11
    virtual bool updateImmediate();  // slot 12
    virtual void debugUpdateMmf();  // slot 13
    virtual void debugDraw() const;  // slot 14
    virtual void createGmk(void* data);  // slot 16
    SubList m_subList;  // 0x220 (the name is not the original's)
};

// Switch 2 only: what GmkEnemyList holds at 0x8a0, as it holds GmkEnemyListWaveExtension at 0x450 (its constructor,
// destructor and create are out of line; GmkEnemyList::createGmk calls create). The name is inferred, not the
// original's.
class GmkEnemyListMplusExtension {
public:
    GmkEnemyListMplusExtension();
    ~GmkEnemyListMplusExtension();
    // when fn_7100305E50 holds: creates the list from the gimmick set row's "mplusEnemyWave_bdat" table
    void create(IGmkList::CreateInfo& info);
    GmkMplusEnemyWaveList m_list;  // 0x0 (the name is not the original's)
};
}  // namespace gmk

#endif
