#ifndef CLASSES_GF_GFQUESTTARGET_H
#define CLASSES_GF_GFQUESTTARGET_H

#include "classes/gf/IQuestEvent.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/mtl/FixedList.h"
#include "mm/mtl/FixedVector.h"
#include "gf/QuestID.h"
#include "classes/gf/GfGameManager.h"

namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfQuestTarget; }
namespace fw { class UpdateInfo; }
namespace gf { class QuestChangeParam; }
namespace gf { class QuestCompleteChildParam; }
namespace gf { class QuestOrderParam; }
namespace gf { class QuestStateParam; }
namespace gf { class QuestTaskParam; }
namespace gf { class MapjumpCallbackInfo; }
namespace gf { enum GEV : int; }

namespace gf {
// what the icon type of a quest target is worked out from (1.0.0's gf::TargetInfo with setupForFieldObj,
// setupForGimmick, setupForCollect out of line; 3.0.1 inlines them all). The field names are not the original's.
class TargetInfo {
public:
    TargetInfo()
        : m_handle(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), m_id(0), m_mapId(0), m_flag(false), m_type(0),
          m_category(0), m_reachCategory(0), pad_24(0), m_gmkValue(0x45) {}
    // the talk targets' setup (getIconTypeTalk's two forms; the name is not the original's). Takes the quest by
    // value and the map already resolved, as 1.0.0's out-of-line setupForCollect(QuestID, COLLECT_CATEGORY, ...) does
    void setupForTalk(QuestID questId, unsigned int npcId, GF_OBJ_HANDLE* handle, unsigned int mapId, bool flag) {
        m_type = 4;
        m_id = npcId;
        m_questId = questId;
        m_mapId = mapId;
        m_handle = handle;
        m_flag = flag;
    }

    // 1.0.0's TargetInfo::COLLECT_CATEGORY (the locators pass 1 for a treasure box, 2 for a precious item)
    enum COLLECT_CATEGORY {};
    // 1.0.0's out-of-line TargetInfo::setupForCollect (3.0.1 inlines it); the map is resolved by the caller
    void setupForCollect(QuestID questId, COLLECT_CATEGORY category, unsigned int id, unsigned int mapId, bool flag) {
        m_type = 1;
        m_id = id;
        m_questId = questId;
        m_mapId = mapId;
        m_category = category;
        m_flag = flag;
    }

    // the reach-place targets' setup (getIconTypeReachPlace; inlined, the name is not the original's)
    void setupForReach(QuestID questId, unsigned int category, unsigned int placeId, unsigned int mapId, bool flag) {
        m_type = 2;
        m_id = placeId;
        m_questId = questId;
        m_mapId = mapId;
        m_reachCategory = category;
        m_flag = flag;
    }

    GF_OBJ_HANDLE* m_handle;  // 0x0: the object, or -1
    unsigned int m_id;        // 0x8: the NPC, item or gimmick id
    QuestID m_questId;        // 0xC
    unsigned int m_mapId;     // 0x10: the map's FLD_maplist id
    bool m_flag;              // 0x14: what the getIconType functions' last argument passes
    unsigned int m_type;      // 0x18: 1 collect or field object, 4 talk, 5 gimmick
    unsigned int m_category;  // 0x1C: setupForCollect's COLLECT_CATEGORY
    unsigned int m_reachCategory;  // 0x20: setupForReach's place category (1-3)
    unsigned int pad_24;           // 0x24: zeroed by the constructor
    unsigned int m_gmkValue;  // 0x28: 0x45 (Switch 1: 0x41), or what setupForGimmick's gimmick's slot 2 returns
};

// table 0x7100B56DF8
class GfQuestTarget : public ::mm::mtl::PtrSingleton< ::gf::GfQuestTarget>, public ::gf::IQuestEvent {
public:
    // an object a quest marks as a target, cached for a while (1.0.0's FixedList<GfQuestTarget::TargetCache, 512>
    // and GfQuestTarget::getTargetCache(GF_OBJ_HANDLE*); the field names are not the original's)
    struct TargetCache {
        // the quest is assigned (QuestID's operator= stores its halves one by one)
        TargetCache(GF_OBJ_HANDLE* handle, QuestID questId) : m_handle(handle), m_value(0) {
            m_questId = questId;
            m_frames = 0;
            m_destroy = false;
            m_flag = false;
        }
        GF_OBJ_HANDLE* m_handle;     // 0x0
        unsigned long m_value;       // 0x8: entryTargetCache zeroes it
        QuestID m_questId;           // 0x10: destroyTargetQuest drops the entries of its quest
        unsigned short m_frames;     // 0x14: update counts it up while the entry lives
        unsigned char m_destroy;     // 0x16 (a byte, not bool: SW2 update tests it with cbnz): set after 300 frames or when its quest changes; update erases one a frame
        bool m_flag;                 // 0x17: entryTargetCache clears it
    };

    GfQuestTarget();
    virtual ~GfQuestTarget();  // slot 0
    void update(const fw::UpdateInfo& info);
    void gevMapjump(GEV gev, const MapjumpCallbackInfo& info);
    // 1.0.0 has it out of line; 3.0.1 inlines every call
    void destroyTargetQuest(QuestID questId);
    void entryTargetCache(GF_OBJ_HANDLE* handle, QuestID questId);
    virtual void qevChangeTaskState(gf::QuestTaskParam const&);  // slot 2
    virtual void qevChangeQuestState(gf::QuestStateParam const&);  // slot 3
    virtual void qevOrderQuest(gf::QuestOrderParam const&);  // slot 4
    virtual void qevCompleteChildQuest(gf::QuestCompleteChildParam const&);  // slot 5
    virtual void qevChangeCurrentQuest(gf::QuestChangeParam const&);  // slot 6
    virtual void qevChangeTaskCondition(gf::QuestTaskParam const&);  // slot 7
    // the field locators pass its result to gmk::getBdatIdOfQuestTargetIcon (LocatorTbox: 1 and the box's id,
    // LocatorPrecious: 2 and the item's id, then the quest, the map's FLD_maplist id, true)
    static unsigned int getIconTypeCollect(unsigned int kind, unsigned int id, QuestID questId, unsigned int mapId,
                                           bool flag);
    // LocatorTalk_NpcID passes the NPC's id, the quest, the map's FLD_maplist id, true
    // LocatorBat_EnemySpeciesID passes 3, the species id, the quest, no object ((GF_OBJ_HANDLE*)-1), true
    static unsigned int getIconTypeBattle(unsigned int kind, unsigned int id, QuestID questId, GF_OBJ_HANDLE* handle,
                                          bool flag);
    // LocatorReach passes its "Category" and "PlaceID", the quest, its map's FLD_maplist id, true
    static unsigned int getIconTypeReachPlace(unsigned int category, unsigned int placeId, QuestID questId,
                                              unsigned int mapId, bool flag);
    static unsigned int getIconTypeTalk(unsigned int npcId, QuestID questId, unsigned int mapId, bool flag);
    static unsigned int getIconTypeTalk(GF_OBJ_HANDLE* handle, QuestID questId, unsigned int mapId, bool flag);
    // GfGameScene::setEraseQuestEnemyForEventStart passes each enemy and the event's quest
    static unsigned int getIconType(GF_OBJ_HANDLE* handle, QuestID questId);
    // the NPCs the quest's tasks name (request-item, collect, talk with its dummy group, condition), for a quest in
    // progress; true when there are any (GfMenuObjHitonowa::hasQuest)
    static bool getNpcList(::mm::mtl::FixedVector<unsigned short, 64>& npcs, QuestID questId);

    ::mm::mtl::FixedList<TargetCache, 512> m_targetCache;  // 0x10
};
}  // namespace gf

#endif
