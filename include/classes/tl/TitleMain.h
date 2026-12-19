#ifndef CLASSES_TL_TITLEMAIN_H
#define CLASSES_TL_TITLEMAIN_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "ai/Fsm.h"
#include "fw/UpdateInfo.h"
#include "gf/SoundHandle.h"
#include "classes/tl/TitleMenu.h"
#include "mm/mtl/FixStr.h"

namespace gf { class SDataOption; }
namespace gf { class SDataSaveIra; }
namespace gf { class GF_SE_CATEGORY_HANDLE; }
namespace gf { enum SAVESLOT : int; }

template <typename T> class MicroUpdater;

namespace tl {
// table 0x7100B40138; the title screen: its state machine (12 state IDs) stepped on a micro thread of its own
// (0x220 bytes, TitleMain::create)
class TitleMain : public ::mm::mtl::PtrSingleton< ::tl::TitleMain> {
public:
    TitleMain();
    virtual ~TitleMain();  // slot 0
    static TitleMain* create();
    void initialize();
    // finalizes the title and deletes it
    static void destroy();
    // steps the title's instance, if there is one, with the frame's update info (tl::TitleApplet::update calls it)
    static void update(const fw::UpdateInfo& info);
    void finalize();
    void createSaveBuffer();
    // the micro thread's function: steps the state machine until it reaches state 9 (TitleStateDestroy)
    static void fnUpdate(TitleMain* self);
    static void sleep(unsigned int frames);
    // whether the title's state is TitleStateToTitle (8); false while there is no title
    static bool isReturnTitle();
    static void returnTitle(gf::SAVESLOT slot);  // GfPlayComReturnTitle passes -1
    bool isStateReturnTitle() const;
    // 2.0.0's symbols name both, by their callers (1.0.0's single getSaveBuffer was carried on the second before).
    // In 3.0.1 both return the save buffer (createSaveBuffer's).
    gf::SDataSaveIra* getSaveBuffer();
    gf::SDataSaveIra* getIraSaveBuffer();
    // returns a reference: GfGameUtilSaveData::getValidOptionData calls it without a tail call, which a pointer
    // return would give (the callee's nonnull/dereferenceable return attributes stop clang's tail call)
    gf::SDataOption& getOptionBuffer();
    void setupTitleOptionToGameOption();
    // the chapter of the save buffer's game: 0 for no save (wrong version) or no scenario, else the scenario
    // flag / 1000, 1 to 10
    unsigned int getChapterIdFromSaveData();
    // stops the title BGM (fading over the given time) when one plays
    void stopTitleBGM(float time);
    void playTitleBGM();
    void playTitleEvent(unsigned int eventID);
    unsigned int getPlayTitleEvent();
    // 2.0.0's symbols name it. What it does: makes the title's SE category handle (this+0x210) with
    // gf::GfSound::createCategoryHandle when it has none, then sets that category's volume
    // (gf::GfSound::setCategoryVolume) to the float for the sound categories 0xD, 0xE and 0.
    void setMaskVolumeGameSe(float volume);
    // 2.0.0's symbols name it. What it does: makes the title's sound category handle (this+0x208) with
    // gf::GfSound::createCategoryHandle when it has none, then gf::GfSound::setCategoryVolume(handle, category, volume,
    // time) for the categories 1, 0xD, 0xE, 5, 7, 6 and 8. gevPlayEvent passes (1.0, 0.0).
    void setMaskVolumeFade(float volume, float time);
    // 2.0.0's symbols name it. What it does: clears m_newGameAdv; when the save buffer's version is 0x3A15B and
    // GfDataUtil::isClearGameCheck holds for its game, makes the game's clear count at least 1 and sets m_newGameAdv when
    // GfDataUtil::getScenarioFlag (local flag 1, type 16) is 10032 or more; then sets m_isClear when the clear count is
    // not 0 and clears m_newGameAdv again when GfDataUtil::isAdvanceSaved holds.
    void getGameClearFlagFromSaveData();
    // 2.0.0's symbols name it. A member because
    // TitleStateMainScreen::playTitleEvent calls it with the title and it reads the title's save buffer and
    // m_newGameAdv. What it does: true when the save buffer's version is 0x3A15B, GfDataUtil::isClearGameCheck holds
    // for its game and m_newGameAdv is set.
    bool isTitleEventClearGame() const;
    // 2.0.0's symbols name it. A member because fn_7100400410 calls it
    // on TitleMain's instance and it reads the title's save buffer. What it does: the weather of the save buffer's
    // saved event row whose event is the given one (0 without a save buffer or such a row).
    unsigned short getEventTheaterWeather(unsigned int event) const;
    // 2.0.0's symbols name it. A member for the same reason as
    // TitleMain::getEventTheaterWeather. What it does: the hour of the save buffer's saved event row whose event is the given one (12
    // without a save buffer or such a row).
    unsigned int getEventTheaterTime(unsigned int event) const;
    // 2.0.0's symbols name it. A member because
    // GfMenuObjTitle::ListListener::reciveEvent calls it with TitleMain's instance and it reads the title's save
    // buffer. What it does: true when the save buffer's version is not 0x3A15B, else whether
    // GfDataUtil::isInvalidVersionAoc does not hold for its game.
    bool isValidAocVersion() const;
    // 2.0.0's symbols name it. What it does: passes the bool to GfManager::resetGameType, then clears m_isClear and
    // m_newGameAdv.
    void resetGameType(bool flag);

    // an event to play from the title: 0x54 bytes (the constructor's stores; eventMenuResult copies the first 16 bytes
    // as two words and the string with FixStr's assignment). The type and member names are not the original's.
    struct EventRequest {
        unsigned short m_event;  // TitleStatePlayEvent::enter passes it to GfDataEvent::isBladeCreateEvent
        // two zeroed halfwords as made (the constructor's zero stores merge with the previous member's; one zeroed
        // 4-byte block does not): what they hold is not known
        unsigned short pad_2;
        // GfMenuObjEvTheater::MainListener fills the bytes below from the event theater's settings when an event is
        // decided (what each holds is inferred from its source, not named by the original)
        unsigned char m_hour;  // an hour: 0xC or 5 by event, the timezone's (0xC, 0x12, 0x16) or the timezone set
        unsigned char pad_5;  // the third setting's value (title 1, 2)
        unsigned char m_weather = 0x15;  // 0x15 as made; the second setting's weather (title 1, 2)
        unsigned char m_element;  // the first setting's element (1-6, 8) (title 3)
        unsigned char pad_8;  // the second setting's value (title 3)
        unsigned char pad_9;  // the third setting's value (title 3)
        unsigned short pad_A[2];  // up to two of 5, 6, 3 by the owner's flag bits 0-2 (title 1, 2)
        unsigned char pad_E;  // the owner's flag at 0x194 (title 1, 2)
        unsigned char pad_F;
        mm::mtl::FixStr<64> m_text;  // a 64-character string, empty as made; what it holds is not known
        EventRequest() : m_event(0), pad_2(0), m_hour(0), pad_5(0), m_element(0), pad_8(0), pad_9(0), pad_A(), pad_E(0), pad_F(0) {}
    };

    ai::Fsm m_fsm;
    MicroUpdater<TitleMain>* m_updater;  // initialize's; runs fnUpdate (the name is not the original's)
    fw::UpdateInfo m_updateInfo;  // what fnUpdate steps the states with (the name is not the original's)
    // set to have TitleStatePlayGame change to TitleStateDestroy (9) (the name is not the original's)
    bool m_reqDestroy;
    // set by returnTitle to have TitleStatePlayGame change to TitleStateToTitle (8) (the name is not the original's)
    bool m_reqReturnTitle;
    // Switch 2: TitleStateSelectOption's fn_71001504C0 sets it when the option menu left m_byte39 of the option
    // buffer unchanged; TitleStateMainScreen::update then plays the title BGM without the title event and clears it
    // (the name is not the original's)
    bool m_skipTitleEvent;
    unsigned char pad_8F;
    gf::SoundHandle m_titleBgm;  // the title BGM; stopTitleBGM stops and clears it (the name is not the original's)
    bool m_isTitleBgm;  // stopTitleBGM clears it (the name is not the original's)
    unsigned char pad_A1[0x3];
    // the slot returnTitle was given; TitleMain(), TitleStateLoad::update and TitleStateWarning's step set -1 (the name
    // is not the original's)
    gf::SAVESLOT m_returnSlot;
    // a 128-character string the constructor empties; nothing in this unit reads it (the type is the constructor's
    // stores: the first char and the length at 0x128; the name stays a placeholder)
    mm::mtl::FixStr<128> pad_A8;
    unsigned char pad_12C[0x4];
    // createSaveBuffer's (getSaveBuffer, getIraSaveBuffer; the name is not the original's)
    gf::SDataSaveIra* m_saveBuffer;
    gf::SDataOption* m_optionBuffer;  // createSaveBuffer's (getOptionBuffer; the name is not the original's)
    // the event TitleStatePlayEvent::enter plays (it copies it and reads the event id): TitleStateMainScreen::update
    // changes to state 4 when it holds one, TitleStateSelectEvent::eventMenuResult fills it from m_eventTemplate with
    // the event theater's choice (the name is not the original's)
    EventRequest m_eventRequest;
    unsigned char pad_194[0x4];
    // the title's menus (TitleStateMainScreen::dispTitleMenu calls them on this+0x198; the name is not the original's)
    TitleMenu m_menu;
    // what eventMenuResult copies into m_eventRequest (all but the event id; the name is not the original's)
    EventRequest m_eventTemplate;
    unsigned char pad_1FC[0x4];
    unsigned int m_playTitleEvent;  // playTitleEvent's (the name is not the original's)
    unsigned char pad_204[0x4];
    // setMaskVolumeFade's sound category handle, made on first use; the constructor sets -1 (the name is not the original's)
    gf::GF_SE_CATEGORY_HANDLE* m_seCategory;
    // setMaskVolumeGameSe's sound category handle, made on first use (the name is not the original's)
    gf::GF_SE_CATEGORY_HANDLE* m_seCategorySub;
    bool m_isClear;  // GfMenuManager::isClearCheck returns it (the name is not the original's)
    // GfMenuObjTitle::isEnableNewGameAdv answers it when there is save data (the name is not the original's)
    bool m_newGameAdv;
    // TitleStateMainScreen::checkMenuResult takes and clears it as the title menu's result 6 (TitleStateChangeGameType)
    // (the name is not the original's)
    bool m_reqChangeGameType;
    bool m_flag21B;  // GfGameManager::isCompleteBothGame answers it (the name is not the original's)
    // Switch 2: the constructor sets -1; fn_7100149A50 stores and fn_7100149A30 returns it (-1 without a title) for
    // GfMenuObjTitle::ListListener::reciveEvent (the name is not the original's)
    int m_titleListValue;

    // Switch 2 only (0x7100149A50, this class's unit): stores value in m_titleListValue when there is a title;
    // GfMenuObjTitle::ListListener::reciveEvent stores the decided title item there (-1 for the game type change)
    static void fn_7100149A50(int value);
    // Switch 2 only (0x7100149A30, this class's unit): m_titleListValue, -1 without a title; ListListener reopens
    // the title list on that item while it is not negative
    static int fn_7100149A30();
};
}  // namespace tl

#endif
