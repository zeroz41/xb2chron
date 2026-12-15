#ifndef CLASSES_GF_GFFOBJDROPITEM_H
#define CLASSES_GF_GFFOBJDROPITEM_H

#include "mm/Vec3.h"
#include "mm/mtl/Vector.h"
#include "classes/fw/FrameworkMemory.h"

namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; struct GfDropitemParam; }

namespace gf {
// one entry of GfFobjDropitem::EmitInfo's drop list (0x14 bytes by its Vector's indexing). emitDropitems sums the
// entries: an item id above 0 drops items, else a gold amount drops gold, else an ether cube amount drops ether
// cubes (emitDropgold/emitDropEtherCube); the field names are not the original's
struct GfDropitemInfo {
    // btl::ChallengeBattleManager::DropLoseEtherCube's one entry: 0, 10, 100, 0, 10, 0;
    // GfArenaReward::dropClearReward's: BTL_ChBtlClearReward's item, 1, 100, 0, 0, 0
    int m_itemId;  // GfArenaReward::dropClearReward stores BTL_ChBtlClearReward's item; 0 for gold or ether cubes
    unsigned char m_count;  // how many drops the entry makes (emitDropitems adds them up)
    // the entry's weight in the random pick of EmitInfo::m_extraDropCount's drops (emitDropitems compares a random
    // share of the weights' sum with it)
    unsigned char m_weight;
    unsigned int m_gold;       // the gold amount, when m_itemId is 0 (emitDropgold)
    unsigned int m_etherCube;  // the ether cube amount, when m_itemId and m_gold are 0 (emitDropEtherCube)
    // the float emitDropitems hands to emitDropitem, which stores it in the item's setup (GfObjSetupFieldObj 0x8c)
    float m_setupValue;
};

// table 0x7100B52910
class GfFobjDropitem {
public:
    // what emitDropitems drops and where (GfDropitemEmitter::seqWaitBeginDrop builds one from its CreateInfo; the
    // field names are not the original's)
    struct EmitInfo {
        // Switch 2 fetches the drop list's allocator (kind 5) before anything is stored, even before mm::Vec3::zero
        // is read (seqWaitBeginDrop, DropLoseEtherCube): an argument, not a member initializer
        EmitInfo(mm::mtl::IAllocator* allocator = fw::FrameworkMemory::getAllocator(5))
            : m_pos(mm::Vec3::zero), m_angle(0.0f), m_angleRange(3.14159265f), m_dropDistance(0.0f),
              m_appearDelay(0.0f), m_appearDelayRange(0.0f), m_items(allocator),
              m_extraDropCount(0), m_paramId(0), m_limitUniqueItem(false), m_isIra(0), m_reserved4f(0) {}
        // fills m_items from count rows of items (the item and gold tables)
        void createDropitemInfos(unsigned char* items, int count);
        // 2.0.0's symbols name it. What it does: fills m_items (Vector<GfDropitemInfo>::expand) from count random rows
        // of a BDAT table (FixStr formats, ml::mtRand), checking GfItemUtil::getItemBoxCount; fn_71002862F8 is its
        // helper.
        void createDropitemInfosBattleChallenge(int count);

        mm::Vec3 m_pos;  // where the items drop from
        float m_angle;  // emitDropitems spreads the drops from m_angle - m_angleRange
        float m_angleRange;
        float m_dropDistance;  // copied into each item's setup (GfObjSetupFieldObj::m_dropDistance)
        // each item's setup gets m_appearDelay + m_appearDelayRange * a random [0, 1)
        // (GfObjSetupFieldObj::m_appearDelay)
        float m_appearDelay;
        float m_appearDelayRange;
        mm::mtl::Vector<GfDropitemInfo> m_items;  // the items to drop
        // emitDropitems makes this many more drops after m_items', picking entries by m_weight
        unsigned int m_extraDropCount;
        unsigned char m_paramId;  // emitDropitem/emitDropgold's paramId
        // emitDropitems drops item 0x61C3 only while local flag 0xC4D5 is clear, and sets it, when this is set
        bool m_limitUniqueItem;
        // GfDropitemEmitter's m_isIra (seqWaitBeginDrop); copied into each item's setup (0x90)
        unsigned char m_isIra;
        // the name is not the original's: only the constructor writes it (Switch 2 clears 0x48..0x4F with one
        // 8-byte store in seqWaitBeginDrop and DropLoseEtherCube)
        unsigned char m_reserved4f;
    };

    GfFobjDropitem(GF_OBJ_HANDLE* handle);
    virtual ~GfFobjDropitem() {}  // slot 0
    void initialize();
    void destroy();
    void update(const fw::UpdateInfo& info);
    void setEventDisp(bool disp);
    // whether getter is near enough to take the item (radius widens the item_get param's reach; the argument names
    // are not the original's)
    bool canGetItem(GF_OBJ_HANDLE* getter, float radius) const;
    void applyGetItem(GF_OBJ_HANDLE* getter) const;  // void: no path of the original sets w0
    // gives the item whose object is item (its user data 2 holds the GfFobjDropitem) to getter when getter's object
    // exists; false when item has no GfFobjDropitem (the argument names are not the original's)
    static bool applyGetItem(GF_OBJ_HANDLE* item, GF_OBJ_HANDLE* getter);
    // the drop resource row of an item id: which of the item tables holds it decides, three of them read it from the
    // row's "Category" or "DropRsc"; -1 when no table holds it
    // makes the field object of an item id (its row from getResBdatIdFromItemId; paramId picks its "paramid<n>"
    // column) and gives its setup the item's table and id and the float emitDropitems takes from its drop list
    // (setup 0x8c); an item of tables 0x9C/0x9D goes to the item box at once (createMenuPrecious) and returns -1
    // (the argument names are not the original's)
    static GF_OBJ_HANDLE* emitDropitem(unsigned char paramId, int itemId, float value);
    // makes a field object dropping gold (row 10 to 14 of the field object table by the amount against the
    // thresholds of table 0x7B rows 8 to 11) and gives its setup the amount; the object's handle
    static GF_OBJ_HANDLE* emitDropgold(unsigned char paramId, unsigned int gold);
    // 2.0.0's symbols name it. What it does: makes the field object of row 30 (paramId picks its "paramid<n>" column,
    // as emitDropgold's) and gives its setup the amount (m_amount, which applyGetItem hands to
    // btl::Utility::PickupEtherCube); returns the object's handle.
    static GF_OBJ_HANDLE* emitDropEtherCube(unsigned char paramId, unsigned int amount);
    static int getResBdatIdFromItemId(int itemId);
    // drops info's items around info.m_pos; returns the longest appear delay it gave a drop (-1 when there is
    // nothing to drop)
    static float emitDropitems(const EmitInfo& info);

    // Switch 2 layout (the constructor, initialize, update; GfObjFactory::createFieldObj allocates 0x60)
    // the item's row of the field object table (fn_71002DEA60, called by initialize on 0x8, reads them by name;
    // the names are not the original's): [0] "dropSE" (update plays it at the first bounce), [1] "getdropSE"
    // (played when the item is taken), [2] "dropSEPack", [3] "getdropSEPack"; the constructor zeroes them as one
    // block
    unsigned short m_se[4];
    unsigned char m_limitType;  // "limitType"
    unsigned char pad_11[0x1];
    unsigned char m_rarity;  // the item's "Rarity" (initialize reads it when the item table has the member)
    // update sets it when it sends SCOM_DESTROY_GAME_OBJ for the item, once (the name is not the original's)
    bool m_destroyRequested;
    // initialize copies a byte of the setup (0x90) into it (the name is not the original's)
    unsigned char m_reserved14;
    unsigned int m_effect;  // the item's effect handle (destroy kills it, setEventDisp shows it; the name is not the original's)
    int m_bounceCount;  // update counts the bounces up to the param's limit (the name is not the original's)
    float m_time;  // update adds each frame's time step; negative while waiting (the name is not the original's)
    // update adds each frame's time step and toggles the object's display 8 when it reaches the param's blink
    // interval, then resets it (the name is not the original's)
    float m_blinkTime;
    // update adds each frame's time step once the bounces reach the param's limit (the name is not the original's)
    float m_restTime;
    unsigned char pad_2c[0x4];
    // the item's object: GfFobjManager finds an item by it (listenerGfObj, leaveGameField) and destroys it
    // (GfObjUtil::destroy) (the name is not the original's)
    GF_OBJ_HANDLE* m_handle;
    unsigned char pad_38[0x8];
    // initialize sets it from the drop angles and the param's speeds; update moves the item by it, damps it each
    // bounce (the name is not the original's)
    float m_velocity[3];
    unsigned char pad_4c[0x4];
    // the item's row of GfFobjManager's GfDropitemParams (initialize picks it; the name is not the original's)
    const GfDropitemParam* m_param;
    // initialize: the param's base plus a random part of its range (0x0/0x4); the jump's initial vertical speed
    // follows from it (the name is not the original's)
    float m_jumpHeight;
    // initialize: the setup's value plus the param's base and random range (0x8/0xc); the horizontal speed follows
    // from it (the name is not the original's)
    float m_jumpDistance;
};
}  // namespace gf

#endif
