#ifndef CLASSES_GF_GFMENUMANAGER_H
#define CLASSES_GF_GFMENUMANAGER_H

#include "classes/gf/IGfEvent.h"
#include "classes/gf/IQuestEvent.h"
#include "mm/mtl/Bitflag.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "classes/ml/fixed_size_alloc_inside.h"
#include "classes/ui/UIUpdateCallback.h"
#include "classes/gf/GfGmkLocatorAtlas.h"
#include "mm/mtl/FixedVector.h"
#include "mm/mtl/IntrusiveList.h"

namespace mm { struct Col4; }
namespace gf { class GfSetupParam; }
namespace gf { class MenuCommonWindowParam; }
namespace fw { class UpdateInfo; }
namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfMenuManager; }
namespace gf { class GfMenuCallContext; class SDataOption; }
namespace gf { enum GEV : int; class MapjumpCallbackInfo; class QuestCompleteParam; class QuestCompleteChildParam; }
namespace gf { class QuestChangeParam; }
namespace gf { class QuestCompleteChildParam; }
namespace gf { class QuestCompleteParam; }
namespace gf { class QuestOrderParam; }
namespace gf { class QuestStateParam; }
namespace gf { class QuestTaskParam; }
namespace gf { enum GEV : int; }
namespace ui { class EventData; }

namespace gf {
// a base of gf::GfMenuManager no evidence names yet
// a base of gf::GfMenuManager no evidence names yet
class TUnk_B5ECD0 {
public:
    virtual void reciveEvent(ui::EventData const&, unsigned int) = 0;
};
// table 0x7100B5E990; base at 0x8 gf::IGfEvent, base at 0x18 unknown (TUnk_B5ECD0)
class GfMenuManager : public ::mm::mtl::PtrSingleton< ::gf::GfMenuManager>, public ::gf::IGfEvent, public ::gf::IQuestEvent, public TUnk_B5ECD0, public ::ui::UIUpdateCallback {
public:
    GfMenuManager(const GfSetupParam& param);
    static void build(const GfSetupParam& param);
    // the constructor's tail call (named by the symbols)
    void initialize(const GfSetupParam& param);
    // the constructor's language choice, retried until it answers true (named by the symbols)
    bool selectLanguage();
    static void destroy();
    // GfGameManager::setupGame calls it without an object (it loads the singleton itself)
    static void setupGame();
    void finalize();
    // the gamma of both the layer and the scene renderer: value * 2 + 1.2 (applyOptionData passes the option's
    // 0..255 setting / 255)
    static void applyGammaCorrectValue(float value);
    static bool isInitialized();
    static bool isFading();  // a fade of layer 0, 1 or 2 runs
    static bool isFading(unsigned int layer);  // the fade of that layer runs
    static void update(const fw::UpdateInfo& info);
    void postUpdate(const fw::UpdateInfo& info);
    // the symbols name them (postUpdate's callees): changeBattleState applies a battle state change to m_dispHud's
    // flags; updateHudState opens or closes the HUD objects m_dispHud asks for
    void changeBattleState(unsigned int state, bool on);
    void updateHudState();
    // 2.0.0's symbols name it. What it does: with a target (getTargetObjHandle) that is an enemy (GfObjAcc type 5),
    // opens or closes GfMenuObjComboRoute when whether the enemy has an elemental combo
    // (GfObjPropertyEnemy::m_elementComboId) differs from m_comboRouteOpen and records it; without a target, closes it
    // when GfMenuObjUtil::isValidExpansion(1) and GfGameManager::isBattleArenaActive() hold, it is open and battle
    // state 0 is off.
    void checkElementCombo();
    // the elements of the manager's fixed_size_alloc_inside<OBJ, 512>: the constructor places 512 of 0x20 bytes
    // (0x4000) before the in-use bits
    struct OBJ {
        unsigned char pad_0[0x20];
    };
    virtual ~GfMenuManager();  // slot 0
    virtual void reciveEvent(ui::EventData const&, unsigned int);  // slot 2
    virtual void gevMapjump(gf::GEV, gf::MapjumpCallbackInfo const&);  // slot 3 (1.0.0 slot 3)
    virtual void gevAccessTarget(gf::GF_OBJ_HANDLE*);  // slot 4
#ifdef XC2_SW2
    // Switch 2 only: overrides IGfEvent's new slot 42 (primary slot 5, 0x71003D2420; thunk 0x71003D2430): hands its
    // argument to GfMenuObjActionWindow::fn_71003FF560 (`mov w0, w1; b`). Every later primary slot is one higher
    void fn_7100010320(unsigned int value) override;
#endif
    virtual void gevChangeTarget(gf::GF_OBJ_HANDLE*);  // slot 5
    virtual void gevCameraControl(unsigned int);  // slot 6
    virtual void gevBattleStart();  // slot 7
    virtual void gevBattleEnd();  // slot 8 (1.0.0 slot 8)
    virtual void gevPlayEvent(gf::GEV, unsigned int);  // slot 9
    virtual void gevSalvageStateChange(unsigned int);  // slot 10
    virtual void gevPlayerControl(gf::GEV);  // slot 11 (IGfEvent slot 10)
    virtual void gevItemAdd(unsigned int, int);  // slot 12 (IGfEvent slot 20)
    virtual void gevChangeParty();  // slot 13 (IGfEvent slot 34)
    virtual void gevChangeScenarioFlag(unsigned int, unsigned int);  // slot 14 (IGfEvent slot 45)
    virtual void qevOrderQuest(gf::QuestOrderParam const&);  // slot 15
    virtual void qevCompleteQuest(gf::QuestCompleteParam const&);  // slot 16
    virtual void qevChangeTaskState(gf::QuestTaskParam const&);  // slot 17
    virtual void qevLoadTaskState(unsigned int);  // slot 18
    virtual void qevCompleteChildQuest(gf::QuestCompleteChildParam const&);  // slot 19
    virtual void qevChangeQuestState(gf::QuestStateParam const&);  // slot 20
    virtual void qevChangeCurrentQuest(gf::QuestChangeParam const&);  // slot 21
    virtual void beginUpdate(fw::UpdateInfo const&);  // slot 22
    // 2.0.0's symbols name them. Static members: each reads or writes the manager's own singleton
    // (GfMenuManager::get()) and lives in its unit.
    static bool isEnableVoiceChange();  // m_optionFlag, false without a manager (GfMenuObjOption's listeners, GfGameUtilSaveData::flushOptionSaveData)
    static void resetLatestCommonWinID();  // clears m_latestCommonWinID while m_initialized
    // 2.0.0's symbols name it. What it does: when the manager exists, GfMenuObjUtil::isValidExpansion(3) answers true,
    // its 256-entry ushort list at 0x41A8 (count 0x43A8) is not full, GfDataNpc::getHitonowaMeetsFlag1Index(id) is nonzero and
    // GfDataNpc::isHitonowaMeetsFlag(id) answers true, appends the id to that list. Caller: the fld plugin's setNpcMeet
    // when the id's flag changed.
    static void requestNpcEntry(unsigned int id);
    // 1.0.0's startTutorial (0x71003C2F50: same caller btl::UIManager::UpdateTutorial, flag 0xC710 + id - the
    // table's first id, createStartTutorial); 3.0.1 also reads the tutorial table 0x100 when
    // GfMenuObjUtil::isValidExpansion(3) holds and keeps its start_id in m_titleValue
    static bool startTutorial(unsigned int id);
    static int getTutotialStartID();  // m_titleValue, 0 without a manager (one caller, fn_710066AA7C)
    // 2.0.0's symbols name it. What it does: false without a manager; else opens the given menu id
    // (GfMenuObjTips::start / registStartTutorialID when GfMenuObjUtil::isValidExpansion(3) holds, else
    // GfMenuObjBtlchTutorial::start / registStartTutorialID, creating UI layers 0x12E or 0x67/0x66 when
    // m_titleCount is 0), stores the id in m_titleCount and returns true. Caller: tl::TitleStateWarning::enter (id 10).
    static bool startBtlchTutorial(unsigned int menuId);
    static bool isOpenBtlchTutorial();  // m_titleCount != 0 (tl::TitleStateWarning::update, seqWaitTutorial)
    // 2.0.0's symbols name it. What it does: m_bladeBookFlag's bit for index 0, else false
    // (GfMenuBladeList::setupFromBook)
    static bool isResExist(unsigned int index);
    static bool hasGift();  // returns true (GfMenuObjMainMenu2's setupMainMenu and listener)
    static bool canPlayerControl();  // m_battleStateEnable (GfGamePad::eventInGameOpenSkipTravelMenu)
    static bool isEnableMinimap();  // GfMenuFlag::get1(31) == 0 (GfGamePad::eventInGameOpenSkipTravelMenu)
    static void setTheaterNonTelop(bool flag);  // stores m_evTheaterFlag (GfMenuObjEvTheater::finalize)
    static bool hasNpcEntry();  // calls GfMenuObjUtil::isValidExpansion(3), then whether m_npcMeetIds has elements
    static bool isHideAll();  // m_hideAll, false without a manager or while m_locked
    static bool isEnableExpBlade3();  // m_baseGameFlag, false without a manager or when GfGameManager::isGameTypeIra()
    static void openBtlchOrder();  // with GfMenuObjUtil::isValidExpansion(1): creates ui layer 101, sets m_layer101Open
    static bool isOpenBtlchOrder();  // m_layer101Open, false without a manager
    static void openNamedList();  // with GfGameManager::isEnableNamedRecord(): creates ui layer 72, sets m_layer72Open
    static bool isOpenNamedList();  // m_layer72Open, false without a manager
    // 2.0.0's symbols name them. What they do: with a manager and GfMenuObjUtil::isValidExpansion(1), loadBchUI creates
    // ui layer 102; unloadBchUI terminates it (terminateLayer(102, true)) and calls GfMenuObjPartyGauge::enableOpen().
    static void loadBchUI();
    static void unloadBchUI();
    // 2.0.0's symbols name it. What it does: returns gf::GfDataAoc::getContentVersion(4) (gf_data_aoc); callers are menu objects at
    // 0x710040BF88..0x710040E1E0.
    static int getGiftNumber();
    // with GfMenuObjUtil::isValidExpansion(3): when m_layer300Open already holds calls
    // GfMenuObjCampMenu::returnFromEvent, else creates ui layer 300 and sets m_layer300Open
    static void openCampMenu();
    static bool isOpenCampMenu();  // m_layer300Open, false without a manager
    static bool isCampSelectTalk();  // GfMenuObjCampMenu::getSelectResult() == 1
    static void setMainmenuOpenPtForm();  // with GfMenuObjUtil::isValidExpansion(3): GfMenuObjMainMenu2::registOpenParam({0})
    static void setMainmenuOpenHitonowa();  // with GfMenuObjUtil::isValidExpansion(3): GfMenuObjMainMenu2::registOpenParam({3})
    static void setMainmenuOpenMap();
    static void setMainmenuOpenSystem();
    static bool isBattleState(unsigned int);
    static void setBattleState(unsigned int state, bool on);
    static void applyOptionData(const SDataOption& option);
    static bool isClearCheck();  // tl::TitleMain's clear flag, false without a TitleMain
    static bool isDispHud(int hud);  // m_dispHud bit hud; false without a manager or while m_locked
    // the object the menu targets, -1 without a manager or a target
    static GF_OBJ_HANDLE* getTargetObjHandle();
    static bool isOpenFullScreen();
    static bool isEnableQuestOpen();
    static void openFullScreen(unsigned int screen, bool flag0, bool flag1);
    static void closeFullScreen(bool flag0, bool flag1);
    static void openMenu(unsigned int menu);
    static void openChapterTelop(unsigned char chapter);
    static void openChapterEndTelop(unsigned char chapter);
    static bool isOpenChapterTelop();  // the chapter end telop waits on it too
    static void openZoneTelop(unsigned short zone);
    static bool isOpenZoneTelop();
    static void openDummyTutorial(unsigned char tutorial);
    static bool isOpenDummyTutorial();
    static bool isOpenPreciousWindow();
    static void openPreciousWindow(unsigned short id);
    static void openSave();
    // the common (message) window: open by message id or from a full parameter set; its result once closed
    static void openCommonWindow(unsigned short id);
    static void openCommonWindow(const MenuCommonWindowParam& param);
    // 2.0.0's symbols name it (1.0.0's GfFieldGrave::create calls openCommonWindow(unsigned short) in its place, with
    // one argument). What it does: when the manager exists, its byte at 0x4090 is set and m_callContext is there, it
    // resets the call context, passes it id and arg (GfMenuObjCommonText::openWithNamed) and keeps id at 0x4164.
    // gf::GfFieldGrave::create passes 51 and the grave row's GmkGrave::BdatInfo::m_windowArg.
    static void openCommonWindowWithNamed(unsigned short id, unsigned int arg);
    static bool isOpenCommonWindow();
    static void closeCommonWindow();
    static int getCommonWindowResult();
    static bool isSwitchingFullScreen();  // the full screen is switching its layers
    // the object the player can access now, (GF_OBJ_HANDLE*)-1 for none
    static gf::GF_OBJ_HANDLE* getAccessObjHandle();
    static bool isFieldHudInputEnable();  // not while GfMenuObjTutorial waits
    // the battle model view (GfChainAttack's setup opens it and waits for it, destroy closes it)
    static void openBtlModelView();
    static void closeBtlModelView();
    static bool isOpenBtlModelView();
    // 2.0.0's symbols name it. What it does: the byte at 0x4102 of the manager as a bool, false without a manager;
    // GfMenuObjOpeningTelop's open/close calls send nothing while it holds, and GfMenuObjStaffroll::update tests it.
    static bool isTheaterNonTelop();
    // 2.0.0's symbols name it. What it does: "2.0.1" when GfGameManager::isGameTypeIra() answers true and the manager
    // is missing or not m_onlyIra, else the application's display version (nn::oe::GetDisplayVersion into a file
    // static). Caller: GfMenuObjTitle::initialize.
    static const char* getGameVersionString();
    // 2.0.0's symbols name it. What it does: when GfMenuObjUtil::isValidExpansion(3) answers true and the manager's
    // m_optionFlag holds, sets the option's m_soundUi.m_byte1E to whether fw::LangUtil::getLangType() is 0, 6 or 11.
    // Caller: tl::TitleStateMainScreen::loadSaveDataForTitle, on the title's option buffer after
    // GfGameUtilSaveData::setupOptionSaveData.
    static void initOptionDataForIra(SDataOption& option);
    // 2.0.0's symbols name it. What it does: with a manager and GfMenuObjUtil::isValidExpansion(1) true, creates ui
    // layer 103, then runs loadBchUI (layer 102), sets m_titleCount to 1 and answers true; false otherwise. Caller:
    // GfMenuObjBtlchOrder::ListListener::reciveEvent.
    static bool openBtlchTutorialList();
    // 2.0.0's symbols name it. What it does: during a map jump (GfGameManager::isMapjump) copies the atlas setup into
    // m_mapjumpAtlasInfo. Caller: GfMenuMapInfo::postUpdate, in place of GfGmkLocatorAtlas::create.
    static void updateLocatorAtlasCinfo(const GfGmkLocatorAtlas::CreateInfo& info);
    static void getFadeColor(unsigned int layer, mm::Col4& color);
    static void initOptionData(SDataOption& option);
    // 2.0.0's symbols name it. The constructor sets it when menu_ira/font/bf2.wisty exists
    static bool isOnlyIra();
    static unsigned int getRegion();
    static bool isRegionUS();  // getRegion() is 1
    static void setEnableQuestOpen(bool enable);
    static float getUpdateDT();
    static unsigned int getCurCameraType();  // the type gevCameraControl last passed
    static unsigned int getLatestCommonWinID();  // the id openCommonWindow last opened
    static void openNameSelect();
    static bool isOpenNameSelect();
    static void openOpeningTelop();
    static void closeOpeningTelop();
    static void openStaffroll();
    static void closeStaffroll();
    static void acceptAccess(GF_OBJ_HANDLE* handle);
    static void setDispAll(bool disp);
    // (field names follow the 1.0.0 accessors that read them; where marked, the name is not the original's)
    ::ml::fixed_size_alloc_inside<OBJ, 512> m_objs;  // 0x28 (the name is not the original's)
#ifdef XC2_SW2
    // Switch 2 declares the members in another order: the pointers and words first, the flags after them (offsets
    // from the Switch 2 accessors and the constructor at 0x71003CE9A0; operator new asks for 0x43B0). The comments
    // of the Switch 1 branch below tell what each member is.
    ::mm::mtl::IntrusiveListBase m_list;  // 0x4090 (the constructor builds it; postUpdate walks it)
    GF_OBJ_HANDLE* m_targetObjHandle;     // 0x40A8 getTargetObjHandle
    GF_OBJ_HANDLE* m_accessObjHandle;     // 0x40B0 getAccessObjHandle
    GfMenuCallContext* m_callContext;     // 0x40B8 openCommonWindow, the telops
    int m_commonWindowResult;             // 0x40C0 getCommonWindowResult
    unsigned int m_curCameraType;         // 0x40C4 getCurCameraType, gevCameraControl
    mm::mtl::Bitflag<32> m_battleState;   // 0x40C8 isBattleState, setBattleState
    unsigned char pad_40E0[0x4];          // 0x40CC updateBattleState stores it
    mm::mtl::Bitflag<32> m_dispHud;       // 0x40D0 isDispHud
    mm::mtl::Bitflag<32> m_dispHudPrev;   // 0x40D4 updateHudState copies m_dispHud here
    unsigned long pad_40F0;               // 0x40D8 the constructor clears it; initialize stores into it, finalize clears it
    bool m_initialized;                   // 0x40E0 every accessor tests it
    bool m_locked;                        // 0x40E1 getFadeColor, setDispAll, isDispHud
    unsigned char pad_4092;               // 0x40E2 the constructor clears it (one store from 0x40E0 to 0x40E7)
    bool pad_40B0;  // 0x40E3 isInitialized tests its bit 0 (tbnz: a bool on Switch 2), postUpdate clears it
    bool m_targetChanged;                 // 0x40E4 gevChangeTarget (fn_71003D2440) sets it
    bool m_accessChanged;                 // 0x40E5 gevAccessTarget (fn_71003D22E0) sets it
    bool m_battleStateEnable;             // 0x40E6 setBattleState, canPlayerControl, gevPlayEvent
    bool m_comboRouteOpen;                // 0x40E7 checkElementCombo
    bool m_openBtlModelView;              // 0x40E8 closeBtlModelView
    bool m_openNameSelect;                // 0x40E9 isOpenNameSelect, openNameSelect
    bool m_openOpeningTelop;              // 0x40EA openOpeningTelop
    bool m_hideAll;                       // 0x40EB setDispAll, isHideAll
    // 0x40EC, 0x40ED: Switch 2 only. postUpdate (fn_71003D1840) passes !m_hideAll to ui::UIManager::setDisp for
    // layers 1..4 unless m_dispSynced holds and m_dispShown already equals it, then stores it in m_dispShown and sets
    // m_dispSynced; the constructor clears m_dispSynced and sets m_dispShown (the names are not the original's)
    bool m_dispSynced;
    bool m_dispShown;
    bool m_enableQuestOpen;               // 0x40EE isEnableQuestOpen, setEnableQuestOpen
    bool m_evTheaterFlag;                 // 0x40EF setTheaterNonTelop, isTheaterNonTelop
    bool m_layer101Open;                  // 0x40F0 openBtlchOrder, isOpenBtlchOrder
    bool m_layer72Open;                   // 0x40F1 openNamedList, isOpenNamedList
    bool m_layer300Open;                  // 0x40F2 isOpenCampMenu
    bool m_npcEntryCreated;               // 0x40F3 gevPlayerControl sets it, updateHudState clears it
    // 0x40F4: no Switch 2 reader found (the unit has no getUpdateDT); the constructor zeroes 0x40EE..0x40FD and this
    // is the one word left in it, so the Switch 1 member is kept here (inferred)
    float m_updateDT;
    unsigned int m_region;                // 0x40F8 getRegion
    bool m_optionFlag;                    // 0x40FC isEnableVoiceChange
    bool m_onlyIra;                       // 0x40FD getGameVersionString
    bool m_baseGameFlag;                  // 0x40FE isEnableExpBlade3
    unsigned char pad_4113;               // 0x40FF the constructor makes it 1, 0 when GfGameManager::isGameTypeIra()
    mm::mtl::Bitflag<32> m_bladeBookFlag; // 0x4100 the constructor sets flag 0 from menu/image/fim_bl_142.wilay
    unsigned int pad_4118;                // 0x4104 the constructor clears it
    unsigned char pad_4120[0x44];         // 0x4108 the constructor clears it
    unsigned int m_latestCommonWinID;     // 0x414C getLatestCommonWinID, openCommonWindow
    int m_titleValue;                     // 0x4150 getTutotialStartID, startTutorial
    int m_titleCount;                     // 0x4154 isOpenBtlchTutorial, startBtlchTutorial
    unsigned int pad_4158;                // 0x4158 Switch 2 only: the constructor clears it, no other reader in the unit
    unsigned char pad_415C[0x4];
    GfGmkLocatorAtlas::CreateInfo m_mapjumpAtlasInfo;  // 0x4160 updateLocatorAtlasCinfo, gevMapjump
    mm::mtl::FixedVector<unsigned short, 256> m_npcMeetIds;  // 0x4190 requestNpcEntry, hasNpcEntry
    // 0x4398 Switch 2 only: six ushorts; fn_71003D1760 clears them, fn_71003D1790 reads each, fn_71003D1810 reads the
    // first; the constructor zeroes them
    unsigned short pad_4398[6];
    unsigned char pad_43A4[0xC];
#else
    bool m_initialized;     // 0x4090: every accessor tests it (the name is not the original's)
    bool m_locked;  // 0x4091: getFadeColor, setDispAll and isDispHud do nothing while it holds (the name is not the original's)
    unsigned char pad_4092;  // the constructor clears it
    unsigned char pad_4093[0x5];
    // 0x4098: the constructor builds it (IntrusiveListBase's constructor, out of line); the element type and the name
    // are not known (the name is not the original's)
    ::mm::mtl::IntrusiveListBase m_list;
    unsigned char pad_40B0;  // the constructor clears it
    unsigned char pad_40B1[0x7];
    GF_OBJ_HANDLE* m_targetObjHandle;  // 0x40B8 getTargetObjHandle
    GF_OBJ_HANDLE* m_accessObjHandle;  // 0x40C0 getAccessObjHandle
    bool m_targetChanged;  // 0x40C8 gevChangeTarget sets it when the target changes (the name is not the original's)
    bool m_accessChanged;  // 0x40C9 gevAccessTarget sets it when the access object changes (the name is not the original's)
    // 0x40CA setBattleState and gevBattleStart change m_battleState only while it holds; gevPlayEvent(12) clears it
    // (the name is not the original's)
    bool m_battleStateEnable;
    unsigned char pad_40CB[0x1];
    unsigned int m_curCameraType;  // 0x40CC getCurCameraType, gevCameraControl
    GfMenuCallContext* m_callContext;  // 0x40D0 the common window's and telops' (the name is not the original's)
    int m_commonWindowResult;  // 0x40D8 getCommonWindowResult
    mm::mtl::Bitflag<32> m_battleState;  // 0x40DC isBattleState, setBattleState (the name is not the original's)
    unsigned char pad_40E0[0x4];
    mm::mtl::Bitflag<32> m_dispHud;  // 0x40E4 isDispHud (the name is not the original's)
    // 0x40E8 the m_dispHud flags updateHudState last applied (it opens or closes the HUD objects of the flags that
    // differ, then copies m_dispHud here; the name is not the original's)
    mm::mtl::Bitflag<32> m_dispHudPrev;
    unsigned char pad_40EC[0x4];
    unsigned long pad_40F0;  // the constructor clears it
    float m_updateDT;  // 0x40F8 getUpdateDT
    // 0x40FC whether checkElementCombo opened GfMenuObjComboRoute for the target's elemental combo (the name is not
    // the original's)
    bool m_comboRouteOpen;
    bool m_openBtlModelView;  // 0x40FD isOpenBtlModelView
    bool m_openNameSelect;  // 0x40FE isOpenNameSelect, openNameSelect sets it
    bool m_openOpeningTelop;  // 0x40FF openOpeningTelop sets it (the name is not the original's)
    bool m_hideAll;  // 0x4100 setDispAll stores !disp (the name is not the original's)
    bool m_enableQuestOpen;  // 0x4101 isEnableQuestOpen, setEnableQuestOpen
    // 0x4102 setTheaterNonTelop stores it (GfMenuObjEvTheater::finalize), isTheaterNonTelop reads it (the name is not
    // the original's)
    bool m_evTheaterFlag;
    bool m_layer101Open;  // 0x4103 openBtlchOrder sets it after creating ui layer 101 (the name is not the original's)
    bool m_layer72Open;  // 0x4104 openNamedList sets it after creating ui layer 72 (the name is not the original's)
    bool m_layer300Open;  // 0x4105 openCampMenu sets it after creating ui layer 300 (the name is not the original's)
    unsigned char pad_4106[0x6];
    unsigned int m_region;  // 0x410C getRegion; the constructor sets 1 without bdat/jp.bin (the name is not the original's)
    bool m_optionFlag;  // 0x4110 isEnableVoiceChange reads it (GfMenuObjOption, flushOptionSaveData) (the name is not the original's)
    bool m_onlyIra;  // 0x4111 isOnlyIra
    // 0x4112 isEnableExpBlade3 returns it unless GfGameManager::isGameTypeIra() answers true (the name is not the
    // original's)
    bool m_baseGameFlag;
    unsigned char pad_4113;  // the constructor makes it 1 and clears it when GfGameManager::isGameTypeIra() holds
    // 0x4114 isResExist reads its flag 0 (GfMenuBladeList::setupFromBook); the constructor clears the word and sets
    // flag 0 when menu/image/fim_bl_142.wilay exists (the name is not the original's)
    mm::mtl::Bitflag<32> m_bladeBookFlag;
    unsigned int pad_4118;  // the constructor clears it
    unsigned char pad_411C[0x4];
    unsigned char pad_4120[0x44];  // the constructor clears it
    unsigned int m_latestCommonWinID;  // 0x4164 getLatestCommonWinID, openCommonWindow
    unsigned char pad_4168[0x8];
    // 0x4170 updateLocatorAtlasCinfo copies GfMenuMapInfo::postUpdate's atlas setup here during a map jump (the name is
    // not the original's)
    GfGmkLocatorAtlas::CreateInfo m_mapjumpAtlasInfo;
    int m_titleValue;  // 0x41A0 getTutotialStartID returns it (the name is not the original's)
    int m_titleCount;  // 0x41A4 isOpenBtlchTutorial tests it against 0 (TitleStateWarning) (the name is not the original's)
    // 0x41A8 requestNpcEntry appends the ids the fld plugin's setNpcMeet reports (fixed_vector.h's push_back asserts);
    // hasNpcEntry tests it for elements, the destructor clears it (the name is not the original's)
    mm::mtl::FixedVector<unsigned short, 256> m_npcMeetIds;
    // 0x43B0 gevPlayerControl sets it after GfPlayFactory::createNpcEntry; updateHudState clears it (in place of
    // GfMenuObjPopup::continuePickup) when the quest log opens (the name is not the original's)
    bool m_npcEntryCreated;
    unsigned char pad_43B1[0xF];
#endif
};
}  // namespace gf

#endif
