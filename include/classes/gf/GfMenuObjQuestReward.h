#ifndef CLASSES_GF_GFMENUOBJQUESTREWARD_H
#define CLASSES_GF_GFMENUOBJQUESTREWARD_H

#include "classes/gf/GfMenuObject.h"
#include "classes/mm/mtl/ReferenceObject.h"
#include "mm/mtl/IntrusivePtr.h"
#include "classes/ui/UIObjectListener.h"
#include "classes/gf/GfMenuReferenceNumber.h"
#include "gf/GfMenuSequence.h"

namespace gf { class GfMenuItemList; }
namespace ui { struct EventData; }

namespace gf {
// table 0x7100B64588
class GfMenuObjQuestReward : public ::gf::GfMenuObject {
public:
    class RewardListener;
    // what create shows (create's symbol names the type; the field names
    // are not the original's): create copies it into the window's listener data with operator= on each reference
    struct OpenParam {
        OpenParam() : m_handle(0), m_kind(0) {}
        mm::mtl::IntrusivePtr<mm::mtl::ReferenceObject> m_quest;  // GfMenuObjQuestLog passes its quest reference
        unsigned int m_handle;  // the UI object the window duplicates its LAY_reward under (create's duplicate)
        // the reward's kind, copied with m_handle as one 8-byte word: 1 a mercenary mission's (the listener shows
        // m_number's mission points), else a quest's; the listener keeps it as its m_kind (the name is not the
        // original's)
        unsigned int m_kind;
        // GfMenuObjMercenaryReport's number reference, for the mission reward (the name is not the original's)
        mm::mtl::IntrusivePtr<GfMenuReferenceNumber> m_number;
    };
    // creates the window for the context (once GfMenuObjUtil::checkCCStart allows it) and, with the flag, opens it
    static void create(GfMenuCallContext* context, const OpenParam& param, bool);
    GfMenuObjQuestReward(unsigned int handle);
    virtual ~GfMenuObjQuestReward();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    // sends the open event (0x21) to the reward window the context runs on, with the flag as its first parameter
    static void open(GfMenuCallContext* context, bool);
};

// table 0x7100B645D0 (_ZTVN2gf20GfMenuObjQuestReward14RewardListenerE): the reward window's listener; create makes
// one per window and sends it the OpenParam (event 0x101)
class GfMenuObjQuestReward::RewardListener : public ::ui::UIObjectListener {
public:
    // the constructor only makes both references empty; create clears 0xC-0x1B and 0x20 itself after it (the
    // original's references are merged into one 16-byte clear before those stores, which only happens when the
    // other clears are not in the constructor)
    RewardListener() : m_quest(), m_number() {}
    virtual ~RewardListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const&, unsigned int);  // slot 2
    unsigned char pad_0C[0x10];
    unsigned char pad_1C[4];
    unsigned char pad_20[8];
    GfMenuItemList* m_items;  // reciveEvent creates it (GfMenuItemList::create) and releases it (the name is not the original's)
    mm::mtl::IntrusivePtr<mm::mtl::ReferenceObject> m_quest;  // OpenParam::m_quest, from the open event (0x101)
    mm::mtl::IntrusivePtr<GfMenuReferenceNumber> m_number;   // OpenParam::m_number, from the same event
    // OpenParam::m_kind, from the open event: 1 lists the number reference's mission reward, 0 the quest's reward
    // (the name is not the original's)
    unsigned int m_kind;
    // the open event's (0x21) first parameter == 1: the window fades in (and out on 0x22) with a control instead of
    // showing at once (the name is not the original's)
    bool m_fade;
    unsigned char pad_45[3];
};
// table lbl_7100E3B8E0, 0x2B0 bytes (GfMenuManager's creator fn_71003D9740 news that much), attached object 0x9B. Switch 2
// only; it sits in this unit between GfMenuObjQuestReward's code and its tables. The name is not the original's: what
// opens it (fn_71004003D0, fn_71004C4480) first gives item 0x6273 when the amiibo read is AMB_SpecialAmiibo's 2 or 3
// (fn_7100660380) and the option's m_soundUi.m_byte39 is still clear (fn_710052F7D0); its jobs then show common
// windows 0x13F and 0x140 and store the answer in m_byte39 (1, or 2 for the first choice).
class GfMenuObjSpecialAmiibo : public ::gf::GfMenuObject {
public:
    class MainListener;
    GfMenuObjSpecialAmiibo(unsigned int handle);
    virtual ~GfMenuObjSpecialAmiibo();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    // starts the context on it and sends it the open event (0x21) when it is attached and not terminating (the
    // callers above)
    static void fn_710050B540(GfMenuCallContext* context);
    // the jobs, in the order they queue each other: the listener's end of the fade in queues the first
    bool fn_710050B4E0(float deltaTime);  // opens common window 0x13F
    bool fn_710050B5F0(float deltaTime);  // waits for it to close
    bool fn_710050B650(float deltaTime);  // opens common window 0x140
    bool fn_710050B6B0(float deltaTime);  // waits for it, stores the answer in the option
    bool fn_710050B750(float deltaTime);  // the first choice: GfEvent::callOrbParam(1001, 0) and (1002, 0)
    bool fn_710050B7C0(float deltaTime);  // sends the close event (0x22)
    GfMenuSequence<GfMenuObjSpecialAmiibo, 8> m_seq;
};

// table lbl_7100E3B928: LAY_main's listener (initialize registers it)
class GfMenuObjSpecialAmiibo::MainListener : public ::ui::UIObjectListener {
public:
    MainListener(GfMenuObjSpecialAmiibo* owner) : m_fadeState(0), m_reserved10(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    // 1 while the open event's fade in runs, 2 while the close event's fade out runs; the animation's end event (0xC)
    // reads and clears it (the name is not the original's)
    int m_fadeState;
    unsigned char m_reserved10[0xC];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjSpecialAmiibo* m_owner;
};
}  // namespace gf

#endif
