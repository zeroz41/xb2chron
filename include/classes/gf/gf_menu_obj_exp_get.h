#ifndef CLASSES_GF_GF_MENU_OBJ_EXP_GET_H
#define CLASSES_GF_GF_MENU_OBJ_EXP_GET_H

namespace gf { class GfMenuCallContext; }

namespace gf {
// Switch 2 only: an unnamed GfMenuObject class of gf_menu_obj_exp_get (vtable lbl_7100E38850, destructor
// fn_7100482980, setup fn_7100482AD0; attached object 0x9A, layouts LAY_title/LAY_title_index/LAY_body/LAY_top/LAY_page,
// a top list of bdat table 0x208). No symbol, RTTI or donor names it, so its functions stay free placeholders.
// The title's ExTips and Information states open it as full-screen menu 8 (TitleMenu::fn_710014E600/fn_710014E720).

// Like GfMenuObjOption::attach for object 0x86: starts `context` on attached object 0x9A; true when the object is there.
bool fn_7100482A60(GfMenuCallContext* context);

// The class's mode byte (lbl_71011B1390): TitleMenu::fn_710014E600 sets it before opening the menu for ExTips,
// fn_710014E720 clears it for Information, the destructor clears it; with it set the setup shows LAY_title and
// LAY_title_index (the name is not the original's).
extern bool g_menuExTipsMode;
}  // namespace gf

#endif
