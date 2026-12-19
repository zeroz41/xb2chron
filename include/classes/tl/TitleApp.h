#ifndef CLASSES_TL_TITLEAPP_H
#define CLASSES_TL_TITLEAPP_H

#include "classes/apps/LauncherApp.h"
#include "classes/mm/mtl/PtrSingleton.h"

namespace layer { class LayerBase; }

namespace tl {
// table 0x7100B3FE90; base at 0x760 mm::mtl::PtrSingleton<tl::TitleApp> (WorkUtil::createWork<TitleApp> stores its
// table there and asserts get()==0)
class TitleApp : public ::apps::LauncherApp, public ::mm::mtl::PtrSingleton<TitleApp> {
public:
    TitleApp(const char* name, ml::WorkObj* parent)
        : LauncherApp(name, parent, 10), m_language(0), m_loadLayer(nullptr), m_loadBuffer(nullptr) {}
    virtual ~TitleApp() {}  // slot 0
    virtual bool wkStandbyLogin();  // slot 14
    virtual bool wkStandbyLogout();  // slot 15
    void now_loading(bool);
    // makes the title application under the desktop unless one exists
    static void execute();

    int m_language;  // 0x768 execute sets the device's language (Switch 1: the regional execute()s, EN 12, CN 6, TW 11, Korean 7); wkStandbyLogin passes it to the applet (the name is not the original's)
    unsigned char pad_76C[0x4];
    layer::LayerBase* m_loadLayer;  // 0x770 now_loading's memory layer, 1280x720 (the name is not the original's)
    // m_loadBuffer's size: now_loading allocates, clears and fades this many bytes (the name is not the original's)
    static const int LOAD_BUFFER_SIZE = 0x1000;
    void* m_loadBuffer;  // 0x778 now_loading's buffer from allocator 5 (the name is not the original's)
};

// main's icon table's Ira entry (slot 3): makes the title application like TitleApp::execute and sets
// TitleApplet::s_bGameTypeIra. 2.0.0's symbols name it. Switch 2 has no regional TitleAppEN/CN/TW entries
// (TitleApp::execute takes the device's language instead)
class TitleAppIra {
public:
    static void execute();
};
}  // namespace tl

#endif
