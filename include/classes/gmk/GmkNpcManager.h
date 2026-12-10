#ifndef CLASSES_GMK_GMKNPCMANAGER_H
#define CLASSES_GMK_GMKNPCMANAGER_H

#include "mm/mtl/Vector.h"
#include "mm/mtl/IntrusiveList.h"
#include "plugin/Bdat.h"

namespace gf { class GF_OBJ_HANDLE; }
namespace gmk { class AGmkNpc; }

namespace gmk {
// what the manager keeps per NPC id: an element of its vector (Switch 2: 0x70 bytes; getNpcIdInfoByNpcId indexes it by
// getNpcIdInfoIdxFromNpcId(npcId)). The class name is the symbols' (gmk::GmkNpcIdInfo::dispose)
class GmkNpcIdInfo {
public:
    // what create copies in: the NPC id and its gimmick's table (2.0.0's symbols: GmkNpcIdInfo(const CreateInfo*),
    // create(const CreateInfo&)); the default is what dispose resets the entry to (the field names are not the
    // original's)
    struct CreateInfo {
        CreateInfo() : m_npcId(0), m_bdat(nullptr) {}
        unsigned short m_npcId;  // the row's NpcID (addGmkNpc)
        CBdatWrapper m_bdat;  // 0x8: the first gimmick's BDAT table (addGmkNpc)
    };
    // the NPC row's quest, shop and mount columns (2.0.0's symbols: BdatInfo(), create(CBdatWrapper, int), whose
    // column names give the field names; Switch 2 keeps only the constructor out of line, 0x710067CC80)
    struct BdatInfo {
        BdatInfo();
        unsigned short m_questId;  // "QuestID"
        unsigned short m_reserved2;  // 2.0.0's create stores 0 (the name is not the original's)
        unsigned short m_shopId;  // "ShopID"
        unsigned short m_mountPoint;  // "MountPoint"
        unsigned short m_mountObject;  // "MountObject"
        unsigned short m_mountPoint2;  // "MountPoint2"
        unsigned short m_mountObject2;  // "MountObject2"
    };
    // the vector's resize constructs each entry with no info (0x710067CC90); create is inline on Switch 2
    explicit GmkNpcIdInfo(const CreateInfo* info = nullptr);
    // inline: ~GmkNpcManager's vector destructor calls dispose() per element in place
    ~GmkNpcIdInfo() { dispose(); }
    void create(const CreateInfo& info);
    void dispose();
    void update(float dt, bool flag);
    // out of line: GmkNpcManager::removeGmkNpc tail-calls it
    void removeGmkNpc(AGmkNpc* npc);
    void setActiveGmkNpc(AGmkNpc* npc);
    void createGobInst();
    // inline: unbinds and destroys its game object, then activates the first gimmick whose pop conditions hold
    // (dispose, removeGmkNpc and the NPC gimmicks' onGobEvent; the name is not the original's)
    void disposeGobInst();
    // an NPC id, its table and its gimmick list set (GmkNpcManager::update and addGmkNpc test these three; the name is
    // not the original's)
    bool isValid() const {
        // the three tests as one: Switch 2 tests them with one branch (cmp, ccmp, ccmp), which `&&` does not give
        return (m_createInfo.m_npcId != 0) & (m_createInfo.m_bdat.m_fp != nullptr) & (m_gmks != nullptr);
    }
    CreateInfo m_createInfo;  // 0x0 (the name is not the original's)
    // 0x48: the gimmicks of this NPC id, by BDAT row (create allocates it; the name is not the original's)
    ::mm::mtl::IntrusiveList<AGmkNpc>* m_gmks;
    AGmkNpc* m_gmk;  // 0x50: the NPC's gimmick (LocatorTalk_NpcID::update asks it for its pop position)
    BdatInfo m_bdatInfo;  // 0x58 (the name is not the original's)
    gf::GF_OBJ_HANDLE* m_handle;  // 0x68: the NPC's game object (LocatorTalk_NpcID::update reads its position)
};

// table 0x7100B6C210
class GmkNpcManager {
public:
    // Switch 2: out of line (0x710067D9A0, GmkSet's constructor passes -1); takes memory 5's allocator for its
    // entries, then runs create
    explicit GmkNpcManager(unsigned int updateNumPerFrame);
    // inline on Switch 2: its deleting destructor (slot 1) inlines this one and GmkSet's destructor inlines both calls
    virtual ~GmkNpcManager() { dispose(); }  // slot 0
    void dispose();
    // one entry per row of BDAT tables 0xA8, 0x88 and 0x8A
    void create();
    // GmkSet::update runs it each frame after its BDAT step
    void update(float dt);
    const GmkNpcIdInfo* getNpcIdInfoByNpcId(int npcId) const;
    static int getNpcIdInfoIdxFromNpcId(int npcId);
    // an NPC gimmick entered into / taken out of its NPC id's entry (GmkNpcList's and GmkRoutedNpcList's createGmk
    // and disposeGmk pass each gimmick's AGmkNpc base)
    void addGmkNpc(AGmkNpc* npc);
    void removeGmkNpc(AGmkNpc* npc);
    // FLD_NpcGroupId row's scenario, quest, time range and game conditions (GmkNpc's and GmkMobInsts'
    // BdatInfo::isPopCommonCondMatched call it)
    bool isGroupCondMatched(unsigned short groupId) const;
    // 0x8: its NPC ids' entries (the destructor destroys them; the name is not the original's)
    ::mm::mtl::Vector<GmkNpcIdInfo> m_npcIdInfos;
    int m_npcIdTop;  // 0x30: table 0xA8's first id (create; dispose clears it; the name is not the original's)
    // 0x34: how many entries update runs per frame outside a fade-out (min with the entry count; GmkSet::createGmkLists
    // sets 0x20; the name is not the original's)
    unsigned int m_updateNumPerFrame;
    unsigned int m_updateIdx;  // 0x38: the first entry update runs next (the name is not the original's)
    // 0x3c: passed to each entry's update (GmkSet::create stores the negation of its CreateInfo's m_flag; the name is
    // not the original's)
    bool m_flag;
};
}  // namespace gmk

#endif
