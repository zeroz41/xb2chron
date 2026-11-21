#ifndef CLASSES_EVENT_TEXTMANAGER_H
#define CLASSES_EVENT_TEXTMANAGER_H

#include <string.h>
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"
#include "classes/event/TextCaption.h"
#include "classes/event/TextWindow.h"

namespace event { enum MSG_TYPE : int; class CharaObj; }

namespace event {
// table 0x7100B3D650; base at 0x0 event::IManager, base at 0x8 mm::mtl::Singleton<event::TextManager>
class TextManager : public IManager, public mm::mtl::Singleton<TextManager> {
public:
    // inlined into every Singleton<TextManager>::getPtr (no out-of-line copy)
#ifdef XC2_SW2
    TextManager()
        : m_flags(0), pad_14(0), pad_3c4(0), pad_3c8(0), pad_5c8(0), pad_5e0(0), pad_600(0), pad_5d0(0) {}
#else
    TextManager()
        : m_flags(0), pad_14(0), pad_3c4(0), pad_3c8(0), pad_5c8(0), pad_5d0(0), pad_5e0(0), pad_600(0) {}
#endif
    virtual ~TextManager() {}  // slot 0
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2
    void clear();
    void update();
    void render();
    void write(const char*, unsigned char*, unsigned int, const char*, gf::GF_OBJ_HANDLE*);
    // the symbol _ZN5event11TextManager5replyEPKciPNS_8CharaObjE (RandPlayer::Reply::update calls it)
    void reply(const char* msb, int id, CharaObj* chara);
    // the symbol _ZN5event11TextManager4playEPKcPNS_8CharaObjEfffi (ScriptPlayText::doit tail-calls it)
    void play(const char*, CharaObj*, float, float, float, int);
    // 1.0.0's TextManager::init (0x71000F3B6C); 3.0.1 inlines it into OnEventProc
    void init() {
        m_flags = 0;
        pad_3c4 = 0;
        pad_5c8 = 0;
        pad_3c8 = 0;
        pad_600 = 0;
#ifdef XC2_SW2
        memset(&m_lifeMax, 0, 0x2d);
        pad_5d0 = nullptr;
        memset(pad_5d8, 0, 0x8);
        pad_5e0 = 0;
#else
        memset(&m_window.m_lifeMax, 0, 0x2d);
        memset(&pad_5d0, 0, 0x11);
#endif
    }

    // bit 5 is cleared by message 18; init() zeroes the word; the name is not the original's
    unsigned int m_flags;  // 0x10
    unsigned int pad_14;
    // the names are not the original's
    TextCaption m_caption;  // 0x18
    TextWindow m_window;    // 0x128
#ifdef XC2_SW2
    // Switch 2 keeps the window's timers here, after its 0x240-byte window (TextManager::update and render read
    // them 0x10 bytes past Switch 1's: m_life at 0x374, DofManager::calcDist reads pad_5d0 at 0x600; the D0 deletes
    // 0x610 bytes). Switch 1's offsets in the names, as the window's; the names are not the original's
    float m_lifeMax;
    float m_delayMax;
    unsigned char pad_238[0x4];
    float m_life;
    float m_delay;
    float m_delayBack;
    unsigned int pad_248;
    unsigned char pad_24c[0x4];
    unsigned long pad_250;
    unsigned char pad_258[0x4];
    unsigned char pad_25c;
    unsigned char pad_25d[0x3b];
#endif
    // the fields below are zeroed by init(); no reader seen yet
    unsigned int pad_3c0;
    unsigned int pad_3c4;
    unsigned char pad_3c8;
    unsigned char pad_3c9[0x1ff];
    unsigned int pad_5c8;
#ifdef XC2_SW2
    // Switch 2 keeps the byte run and its word before the character (OnEventProc's init stores 0x5dc and 0x5fc;
    // DofManager::calcDist, 0x71000F57E0, reads the character at 0x600)
    unsigned char pad_5e0;
    unsigned char pad_5e1[0x1f];
    unsigned int pad_600;
    // DofManager::calcDist's type 2 measures to this character when it is set
    CharaObj* pad_5d0;
    unsigned char pad_5d8[0x8];
#else
    unsigned char pad_5cc[0x4];
    // DofManager::calcDist's type 2 measures to this character when it is set
    CharaObj* pad_5d0;
    unsigned char pad_5d8[0x8];
    unsigned char pad_5e0;
    unsigned char pad_5e1[0x1f];
    unsigned int pad_600;
#endif
};
}  // namespace event

#endif
