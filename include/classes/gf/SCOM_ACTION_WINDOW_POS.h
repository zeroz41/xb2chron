#ifndef CLASSES_GF_SCOM_ACTION_WINDOW_POS_H
#define CLASSES_GF_SCOM_ACTION_WINDOW_POS_H

#include "classes/gf/SCOM.h"

namespace fw { class UpdateInfo; }

namespace gf {
// Switch 2 only: the small command of type 47 (table lbl_7100E453F8, between SCOM_ACCESS_TARGET's 46 and
// SCOM_TARGET_UI's 48). Its exec hands its value to GfGameManager::fn_7100307510, which GfEvent passes to every
// event listener's IGfEvent slot 42; GfMenuManager's override moves GfMenuObjActionWindow by it (a 16-bit
// position). The wave player's access plugin (unit_71005AA300) asks -64 at setup and 0 when it is destroyed. No
// symbol or donor names it (the name is not the original's: it rests on the action window the value reaches).
class SCOM_ACTION_WINDOW_POS : public ::gf::SCOM {
public:
    explicit SCOM_ACTION_WINDOW_POS(SCOM_TYPE type) : SCOM(type) {}
    virtual bool exec(fw::UpdateInfo const&);  // slot 2: fn_7100649B60
    // queues one with pos (fn_7100649B80)
    static GF_SCOM_HANDLE* create(int pos);

    int m_pos;  // 0x1C: create's argument (the name is not the original's)
};
}  // namespace gf

#endif
