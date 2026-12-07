#ifndef CLASSES_GF_GFMENUOBJACTIONWINDOW_H
#define CLASSES_GF_GFMENUOBJACTIONWINDOW_H

#include "classes/gf/GfMenuObject.h"

namespace gf { class GF_OBJ_HANDLE; }

namespace gf {
// table 0x7100B5F978
class GfMenuObjActionWindow : public ::gf::GfMenuObject {
public:
    class MainListener;
    struct OpenParam {
        GF_OBJ_HANDLE* m_obj;    // whose action text open shows (-1 for none)
        unsigned int m_button;   // the button whose icon it shows
    };
    GfMenuObjActionWindow(unsigned int handle);
    virtual ~GfMenuObjActionWindow();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(GF_MENU_UPDATE_INFO);  // slot 4
    virtual void eventHudSceneChange(unsigned int);  // slot 6
    static void open(const OpenParam& param);
    static void close();
    static void disp(bool disp);
    static void openBattle(const OpenParam& param);
    static void closeBattle();
#ifdef XC2_SW2
    // Switch 2 only (the unit's last function): moves the attached action window's (getAttachedObject(10))
    // LAY_main panes "bg" (IMG_bg), "content" (TXT_content) and "btn" (IMG_btn) by the argument in y
    // (GfMenuObjUtil::addPos(pane, 0, y)). Caller: GfMenuManager's IGfEvent slot 42 override
    static void fn_71003FF560(unsigned int y);
#endif
};
}  // namespace gf

#endif
