#ifndef CLASSES_EVENT_MANAGER_H
#define CLASSES_EVENT_MANAGER_H

#include "classes/ml/IWorkBackground.h"
#include "classes/ml/IWorkEvent.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"
#include "mm/mtl/Bitflag.h"
#include "mm/Vec3.h"
#include "classes/event/IManager.h"

namespace event { class Manager; }
namespace ml { class EventView; class Scn; }
namespace gf { class GF_OBJ_HANDLE; }
namespace mm { class Vec3; }

namespace event {
// table 0x7100B3E2F8
class Manager : public ::mm::mtl::PtrSingleton< ::event::Manager>, public ::ml::IWorkEvent, public ::ml::IWorkBackground {
public:
    explicit Manager(ml::Scn* scn);  // 0x7100145A44 (create's)
    virtual ~Manager();  // slot 0
    virtual bool OnKeyDown(ml::EventView*);  // slot 2 (returns false)
    virtual void bkgHomeMenu(bool);  // slot 3
    // the language a scene's text follows (the evt plugin's beginJP/beginUS pass 1/2, endJP/endUS 0); the
    // enumerator names are not the original's
    enum LANGUAGE_MODE : int {
        LANGUAGE_MODE_NONE = 0,
        LANGUAGE_MODE_JP = 1,
        LANGUAGE_MODE_US = 2,
    };
    // the evt script plugin's commands: each returns true when done, false when the script must wait
    bool init(const char* name);
    bool setupScene(const char* name);
    bool setupSceneEnd();
    bool startScene(const char* name, int no);
    bool startPage(const char* name, int no, float frame);
    bool endScene();
    void setLanguageMode(bool enable, LANGUAGE_MODE mode);
    // 0x7100149334; evt_obj.select only queues its command when it returns true
    bool checkLanguageMode() const;
    // GfGameEvent and GfGameTalk::play ask it: DebugManager's play-once debug flag
    bool isDebugPlayOnetime() const;
    // plays the event sequence name (SeqManager::play) unless one is playing, keeping handle and the four words
    // (+0x280..+0x294) and, when GfGameManager::isGameTypeIra allows it, pos and the float; GfGameTalk::play and
    // GfGameEvent::play call it
    void play(const char* name, gf::GF_OBJ_HANDLE* handle, unsigned int, unsigned int, unsigned int, unsigned int,
              const mm::Vec3& pos, float);
    bool end();  // returns whether an event was playing
    // GfGameEvent's: initialize creates it on its scene when there is none, finalize destroys it
    static Manager* create(ml::Scn* scn);  // returns the new manager (its callers ignore it)
    static void destroy();
    // GfGameEvent::update runs these three in turn, postUpdate runs post
    void update();
    void tail();
    void render();
    void post();
    void stop();  // GfGameEvent::stop's
    void finishNewGameWait();  // GfGameEvent::finishNewGameWait's
    // MstxtRes::OnResEvent calls it when its text fails to load (3.0.1 symbol)
    void failureSkip();
    bool isPlaying() const { return m_state.test(0); }
    // forgets play's handle, words and language mode and the command flags (update's; the name is not the original's)
    void clearPlay() {
        m_playHandle = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
        m_languageMode = LANGUAGE_MODE_NONE;
        m_flags = 0;
        pad_290 = 0;
        m_playUiLayer = 0;
        pad_288 = 0;
        m_playScheType = 0;
    }
    // sends msg to every manager in turn; the name is not the original's (no symbol: inline everywhere)
    void sendMessage(event::MSG_TYPE msg) {
        for (unsigned int i = 0; i < m_managers.size(); i++) {
            m_managers[i]->OnEventProc(msg);
        }
    }

    // bit 0: playing (end and stop act only while it is set; GfGameTalk::isPlaying returns it). A 4-aligned word
    // read through its own methods: end's byte test of 0x18 is not merged with the 0x1c load (the name is not the
    // original's)
    mm::mtl::Bitflag<32> m_state;  // 0x18
    // bit 0: tail sends messages 18 and 19 (else only 19); bit 1: setupSceneEnd sent message 6 and waits for the
    // SeqManager; bit 5: end sent message 11 (the name is not the original's)
    unsigned int m_flags;  // 0x1c
    // the managers each message goes to, in order (the name is not the original's)
    mm::mtl::FixedVector<IManager*, 64> m_managers;  // 0x20
    ml::Scn* m_scn;  // 0x228 the constructor's argument; BouManager::clear reaches the view through it (the name is not the original's)
    // the event name init copies its argument into (failureSkip's message shows it; the name is not the original's)
    mm::mtl::FixStr<32> m_eventName;  // 0x230
    // the scene name setupScene/startScene copy their name argument into (evt_setup's setSeamlessReadPos/Axis pass
    // it to SeamlessManager::addFirstSeamPoint); the name is not the original's
    mm::mtl::FixStr<32> m_sceneName;  // 0x254
    // startScene's number; FrameManager's page setup (startPage) compares its page number with it (the name is not
    // the original's)
    int m_sceneNo;  // 0x278
    unsigned char pad_27c[0x280 - 0x27C];
    // the gf object play keeps (+0x280); ObjectManager::createGfObjTalk builds the talk character from it when
    // GfObjUtil::getObj finds it (the name is not the original's)
    gf::GF_OBJ_HANDLE* m_playHandle;  // 0x280
    // the first word play keeps; createGfObjTalk's character id when no gf object exists (below 2001: 2004)
    unsigned int pad_288;  // 0x288
    // 0x28c: play's second word; ScheManager::OnEventProc's message 1 starts the play handle's scheduler with it as
    // the Scheduler type (the name is not the original's)
    unsigned int m_playScheType;
    unsigned int pad_290;  // 0x290: play's third word
    // play's fourth word; in theater mode, nonzero puts the event models on the UI layer (GfEvtModelDriver's and
    // GfEvtModelWeapon's constructors; the name is not the original's)
    unsigned int m_playUiLayer;
    unsigned char pad_298[0x2A0 - 0x298];
    // play's position: zero, or its pos argument when GfGameManager::isGameTypeIra (the name is not the original's)
    mm::Vec3 m_playPos;  // 0x2a0
    float pad_2b0;  // 0x2b0: play's float argument when isGameTypeIra, else 0
    // set by setLanguageMode (NONE when disabled), tested by checkLanguageMode; the name is not the original's
    LANGUAGE_MODE m_languageMode;  // 0x2b4
    // Switch 2's constructor zeroes 8 bytes at 0x2b8 and 4 at 0x2c0 (what they hold is not known); create allocates
    // 0x2D0 bytes
    unsigned char pad_2b8[0x4];
    // the frame's seconds: FrameManager::OnEventProc's message 14 passes it to FrameManager::update (the name is not
    // the original's)
    float m_frameSec;  // 0x2bc
    unsigned char pad_2c0[0x2D0 - 0x2C0];
};
}  // namespace event

#endif
