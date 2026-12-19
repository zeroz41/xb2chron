#include "classes/gf/GfDataManager.h"
#include "gf/SDataOption.h"
#include "gf/GfGameUtilSaveData.h"
#include "gf/GfGameUtilDiff.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataDriver.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/SDataBlade.h"
#include "gf/GfDataParty.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataDriver.h"
#include "gf/SDataBlade.h"
#include "gf/GfDataParty.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/ui/UIObjectDispPlugin.h"
#include "classes/ui/UIObjectDockPlugin.h"
#include "classes/ui/UIObjectScrollBarPlugin.h"
#include "classes/ui/UIObjectSyncPlugin.h"
#include "classes/ui/UIObjectFitPlugin.h"
#include "classes/ui/UIObjectNumberPlugin.h"
#include "fw/PadData.h"
#include "classes/gf/DataParamAcc.h"
#include "gf/SDataEnemy.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/GfObjProperty.h"
#include "classes/gf/GfObjPropertyCharacter.h"
#include "classes/ui/UICtrlManager.h"
#include "classes/fw/SoundManager.h"
#include "ui/UIUtil.h"
#include "classes/gf/GfGameManager.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfMenuObjUtil.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UICtrlManager.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/gf/GfMenuAdapterManager.h"
#include "classes/gf/GfMenuSoundManager.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfGameParty.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/TUnk_E43D70.h"
#include "classes/gf/GfMenuReference.h"
#include "gf/GfReqCommand.h"
#include "gf/GfReqParam.h"
#include "classes/gf/GfGameManager.h"
#include "classes/fw/SoundManager.h"
#include "classes/fw/PadManager.h"
#include "gf/GfMenuBdat.h"
#include "classes/gf/GfGameFlag.h"
#include "gf/GfQuestInfo.h"
#include "gf/QuestID.h"
#include "ui/UIUtil.h"
#include "plugin/Bdat.h"
#include "mm/mtl/FixStr.h"
#include "mm/Pnt.h"
#include "classes/fw/ParamManager.h"
#include "classes/fw/ParamList.h"
#include "classes/ui/UIMotionData.h"
#include "classes/ui/UIMotionLibrary.h"
#include "classes/ui/UIInputManager.h"
#include "classes/ui/UIInputPointer.h"
#include "classes/gf/GfGameCond.h"
#include "classes/gf/GfInfo.h"
#include "classes/ui/UIColorLibrary.h"
#include "mm/Col3.h"
#include "mm/Col4.h"
#include "classes/gf/GfQuestManager.h"
#include "classes/gf/GfWeapon.h"
#include "ui/UIStr.h"
#include "gf/GfDataMercenaries.h"
#include "classes/gf/GfBdatBgm.h"
#include "classes/ui/UISelectObjList.h"
#include "classes/gf/GfAllocator.h"
#include "gf/GfKizunaringBlade.h"
#include "classes/gf/GfGameMercenaries.h"
#include "gf/GfDataUtil.h"
#include "gf/GfDataEvent.h"
#include "gf/GfGameUtil.h"
#include "gf/SDataGame.h"
#include "classes/gf/GfBdatChrDr.h"
#include "classes/gf/GfBdatMP.h"
#include "gf/GfDataDriverArts.h"
#include "btl/Utility.h"
#include "classes/btl/DataManager.h"
#include "classes/gf/GfMenuBladeList.h"
#include "gf/GfDataEnemy.h"
#include "gf/GfDataNpc.h"
#include "fw/LangUtil.h"
#include "mtl/MemManager.h"
#include <string.h>
#include <algorithm>
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {
namespace {
// Proposed name, not the original's: the symbols leave it unnamed (lbl_7100B64EB8). The driver class BDAT's
// (table 0x18) buff columns, in the order the buff types number them.
const char* s_classBuffColumns[5] = {"DamageDown", "DamageUP", "HealUP", "AutoHate", "ArtsHate"};
// Proposed name, not the original's: the symbols leave it unnamed (lbl_7100B64EE0)
const char* s_classBuffNumColumns[5] = {"DamageDownNum", "DamageUPNum", "HealUPNum", "AutoHateNum",
                                        "ArtsHateNum"};

// a driver class's value in a buff column (the two hate columns are signed; the name is not the original's)
inline int getClassBuffValue(unsigned char* fp, const char** columns, unsigned int column, unsigned int driverClass) {
    unsigned long value = Bdat::getVal(fp, columns[column], driverClass);
    return column - 3 < 2 ? static_cast<int>(static_cast<signed char>(value))
                          : static_cast<int>(static_cast<unsigned char>(value));
}
}  // namespace
}  // namespace gf

namespace gf {
namespace {
// a menu sound table row's sound (BDAT 0x187's resource_id), played when the sound manager exists: its handle, 0
// when nothing plays (the name is not the original's)
inline SoundHandle::Id playMenuSe(unsigned int row) {
    if (mm::mtl::PtrSingleton<fw::SoundManager>::get() != nullptr) {
        unsigned short id = static_cast<unsigned short>(
            Bdat::getVal(GfDataBdat::getFP(BDAT_MNU_SoundSe), "resource_id", row));
        if (id != 0) {
            return mm::mtl::PtrSingleton<fw::SoundManager>::get()->playSe(id, nullptr, 1.0f,
                                                                           static_cast<fw::SoundCategory>(0));
        }
    }
    return SoundHandle::kNone;
}
}  // namespace

short GfMenuObjUtil::getBtnIconNumber(unsigned int button) {
    // each button bit's icon number, in the order they are looked for
    static const struct {
        unsigned int button;
        unsigned int icon;
    } s_icons[] = {
        {0x1000, 0x1A}, {0x2000, 0x1D}, {0x4000, 0x1B}, {0x8000, 0x1C}, {0x8, 0xA},   {0x4, 0xC},
        {0x2, 0xD},     {0x1, 0xB},     {0x20, 0x13},   {0x80, 0x19},   {0x800, 0xF}, {0x10, 0x12},
        {0x40, 0x18},   {0x400, 0xE},   {0x200, 0x9},   {0x100, 0x8},
    };
    for (unsigned int i = 0; i < sizeof(s_icons) / sizeof(s_icons[0]); i++) {
        if (button & s_icons[i].button) {
            return s_icons[i].icon;
        }
    }
    return 0xFFFF;
}

short GfMenuObjUtil::getPadSelectIconNumber(unsigned int select) {
    // each pad selection's icon number
    static const struct {
        unsigned int select;
        unsigned int icon;
    } s_icons[] = {
        {1, 0x1E}, {2, 0x1F}, {6, 0x5}, {3, 0x13}, {5, 0x10}, {4, 0x10}, {9, 0x11}, {8, 0x11},
    };
    for (unsigned int i = 0; i < sizeof(s_icons) / sizeof(s_icons[0]); i++) {
        if (select == s_icons[i].select) {
            return s_icons[i].icon;
        }
    }
    return 0xFFFF;
}

short GfMenuObjUtil::getPointerSelectIconNumber() {
    return 17;
}

void GfMenuObjUtil::setChildDisp(unsigned int handle, const char* child, bool disp) {
    ui::UIObjectAcc acc(handle, child);
    if (acc.m_object != nullptr) {
        acc.setDisp(disp);
    }
}

void GfMenuObjUtil::setChildAddColor(unsigned int handle, const char* child, const char* color) {
    ui::UIObjectAcc acc(handle, child);
    if (acc.m_object != nullptr) {
        acc.setAddColor(color);
    }
}

void GfMenuObjUtil::setChildText(unsigned int handle, const char* child, unsigned short text) {
    ui::UIObjectAcc acc(handle, child);
    if (acc.m_object != nullptr) {
        GfMenuObject::setText(acc.m_handle, text);
    }
}

void GfMenuObjUtil::setChildText(unsigned int handle, const char* child, const ui::UIStr& text) {
    ui::UIObjectAcc acc(handle, child);
    if (acc.m_object != nullptr) {
        acc.setText(text);
    }
}

void GfMenuObjUtil::setChildIcon(unsigned int handle, const char* child, unsigned short icon) {
    ui::UIObjectAcc acc(handle, child);
    if (acc.m_object != nullptr) {
        acc.setImageIndex(GfMenuBdat::getIconImageIndex(icon));
    }
}

unsigned int GfMenuObjUtil::playAnime(unsigned int handle, const char* child, const char* anime) {
    ui::UIObjectAcc acc(handle, child);
    if (acc.m_object == nullptr) {
        return 0;
    }
    acc.setDisp(true);
    acc.startAnimation(anime, false);
    return acc.m_handle;
}

unsigned int GfMenuObjUtil::fn_7100528A90(unsigned int weaponType) {
    return weaponType == 37 ? 15 : weaponType;
}

bool GfMenuObjUtil::checkMissionCond(unsigned int mission, const GfMenuBladeList* list) {
    GfRequestBladeData data = {};
    if (GfGameMercenaries::getMissionFlag(mission) != 1) {
        return false;
    }
    for (unsigned int i = 0; i < 3; i++) {
        if (GfDataMercenaries::getRequestCondition(data, mission, i) && list != nullptr) {
            if (getMissionCondBladeCount(data, list) <
                static_cast<unsigned int>(data.m_count == 0 ? 1 : data.m_count)) {
                return false;
            }
        }
    }
    return true;
}

bool GfMenuObjUtil::fn_7100528BC0(unsigned int mission, const GfMenuBladeList* list) {
    return GfGameMercenaries::getMissionFlag(mission) != 0;
}

void GfMenuObjUtil::setDockPos(unsigned int handle, unsigned int target, unsigned char pos, bool outer) {
    ui::UIUtil::setDockPos(handle, target, pos, outer);
}

void GfMenuObjUtil::setDockPosNoScale(unsigned int handle, unsigned int target, unsigned char side, bool outer) {
    ui::UIObjectAcc acc(handle);
    ui::UIObjectAcc targetAcc(target);
    unsigned short mode = outer;
    if (acc.m_object != nullptr && targetAcc.m_object != nullptr) {
        mm::Pnt<short> pos;  // Switch 2's frame keeps pos above width
        short width;
        short height;
        acc.getSize(true, width, height);
        width /= 2;
        height /= 2;
        mm::Rect<short> rect;
        targetAcc.getRect(rect, mode);
        pos.x = rect.x + rect.w / 2;
        pos.y = rect.y + rect.h / 2;
        switch (side) {
        case 0:
            break;
        case 1:
            pos.x -= rect.w / 2 + width;
            break;
        case 2:
            pos.x += rect.w / 2 + width;
            break;
        case 3:
            pos.y = pos.y - height - rect.h / 2;
            break;
        case 4:
            pos.y = height + pos.y + rect.h / 2;
            break;
        default:
            return;
        }
        acc.setPosCenter(pos);
    }
}

void GfMenuObjUtil::addPos(unsigned int handle, short x, short y) {
    ui::UIObjectAcc acc(handle);
    if (acc.m_object != nullptr) {
        mm::Pnt<short> pos;
        acc.getPos(pos);
        pos.x += x;
        pos.y += y;
        acc.setPos(pos);
    }
}

void GfMenuObjUtil::convViewSpace(mm::Vec3& out, const mm::Vec3& in) {
    const mm::Mat44& view = GfInfo::m_viewMat;
    float x = view.m[3][0] + (in.x * view.m[0][0] + in.y * view.m[1][0] + in.z * view.m[2][0]);
    float y = view.m[3][1] + (in.x * view.m[0][1] + in.y * view.m[1][1] + in.z * view.m[2][1]);
    float z = (in.x * view.m[0][2] + in.y * view.m[1][2] + in.z * view.m[2][2]) + view.m[3][2];
    out.x = x;
    out.y = y;
    out.z = z;
}

bool GfMenuObjUtil::isMenuObjectFull() {
    if (ui::UIEventManager::get()->isObjectListenerFull()) {
        return true;
    }
    return GfMenuAdapterManager::isAdapterFull();
}

int GfMenuObjUtil::setCommonFadeIn(unsigned int handle, unsigned int eventId, unsigned char type) {
    if (handle == 0) {
        return -1;
    }
    switch (type) {
    case 0: {
        CtrlParam param;
        param.m_methods = 1;
        param.m_time = getPresetCtrlTime(6);
        param.m_eventId = eventId;
        return startCtrl(handle, param, nullptr);
    }
    case 1: {
        CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_lr";
        param.m_motion = "fade_in_l_early";
        param.m_eventId = eventId;
        param.m_setDefault = true;
        return startCtrl(handle, param, nullptr);
    }
    case 2: {
        CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_lr";
        param.m_motion = "fade_in_r_early";
        param.m_eventId = eventId;
        param.m_setDefault = true;
        return startCtrl(handle, param, nullptr);
    }
    }
    return -1;
}

float GfMenuObjUtil::getPresetCtrlTime(unsigned int preset) {
    float time = 0.5f;
    if (const ParamMenu* param = getParamMenu()) {
        switch (preset) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            time = param->m_presetCtrlTime;
            break;
        case 6:
            time = param->m_infoWait;
            break;
        }
    }
    return time;
}

int GfMenuObjUtil::setCommonFadeOut(unsigned int handle, unsigned int eventId, unsigned char type) {
    if (handle == 0) {
        return -1;
    }
    switch (type) {
    case 0: {
        CtrlParam param;
        param.m_methods = 2;
        param.m_time = getPresetCtrlTime(6);
        param.m_eventId = eventId;
        return startCtrl(handle, param, nullptr);
    }
    case 1: {
        CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_lr";
        param.m_motion = "fade_out_l_early";
        param.m_startFlags = 10;
        param.m_eventId = eventId;
        param.m_setDefault = true;
        return startCtrl(handle, param, nullptr);
    }
    case 2: {
        CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_lr";
        param.m_motion = "fade_out_r_early";
        param.m_startFlags = 10;
        param.m_eventId = eventId;
        param.m_setDefault = true;
        return startCtrl(handle, param, nullptr);
    }
    }
    return -1;
}

const mm::Col3& GfMenuObjUtil::getPresetColor(const char* name) {
    // Proposed name, not the original's: the symbols leave it unnamed (lbl_7100EAB958)
    static mm::Col3 s_presetColor;
    s_presetColor = mm::Col3(0.0f, 0.0f, 0.0f);
    mm::Col4 color;
    if (ui::UIColorLibrary::get()->find(name, color)) {
        s_presetColor.r = color.r;
        s_presetColor.g = color.g;
        s_presetColor.b = color.b;
    }
    return s_presetColor;
}

void GfMenuObjUtil::setColMulandAdd(unsigned int handle, const char* name) {
    ui::UIObjectAcc acc(handle);
    if (acc.m_object != nullptr) {
        mm::mtl::FixStr<64> color;
        color.format("%s_mul", name);
        acc.setMulColor(color.m_str);
        color.format("%s_add", name);
        acc.setAddColor(color.m_str);
    }
}

void GfMenuObjUtil::setColDefault(unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    if (acc.m_object != nullptr) {
        acc.loadDefColor();
    }
}

void GfMenuObjUtil::createDockPlugin(unsigned int handle, unsigned int target, unsigned int side,
                                     const mm::Pnt<short>& offset, unsigned int align) {
    ui::UIObjectDockPlugin* plugin = ui::UIObjectDockPlugin::create(handle, offset.x, offset.y, target);
    if (plugin != nullptr) {
        plugin->m_side = side;
        plugin->m_align = align;
        plugin->release();
    }
}

void GfMenuObjUtil::createDockPluginEx(unsigned int handle, unsigned int target, unsigned int side,
                                       const DockingOption& option) {
    ui::UIObjectDockPlugin* plugin =
        ui::UIObjectDockPlugin::create(handle, option.m_offset.x, option.m_offset.y, target);
    if (plugin != nullptr) {
        plugin->m_side = side;
        plugin->m_align = option.m_align;
        plugin->m_area = option.m_area;
        plugin->release();
    }
}

void GfMenuObjUtil::createFitPlugin(unsigned int handle, unsigned int target, int marginWidth, int marginHeight,
                                    const FitOption& option) {
    ui::UIObjectFitPlugin* plugin = ui::UIObjectFitPlugin::create(handle, target, marginWidth, marginHeight);
    if (plugin != nullptr) {
        plugin->setFlag(ui::UIObjectFitPlugin::FLAG_ADD_HALF_SIZE, option.m_addHalfSize);
        plugin->setFlag(ui::UIObjectFitPlugin::FLAG_KEEP_SCALE_X, option.m_keepScaleX);
        plugin->setFlag(ui::UIObjectFitPlugin::FLAG_KEEP_SCALE_Y, option.m_keepScaleY);
        plugin->setFlag(ui::UIObjectFitPlugin::FLAG_TALL_HEIGHT, option.m_tallHeight);
        plugin->m_offsetWidth = option.m_offsetWidth;
        plugin->m_offsetHeight = option.m_offsetHeight;
        plugin->m_minWidth = option.m_minWidth;
        plugin->m_minHeight = option.m_minHeight;
        plugin->m_marginWidthCut = option.m_marginWidthCut;
        plugin->release();
    }
}

void GfMenuObjUtil::createVScrollBarPlugin(unsigned int handle, ui::UIListInfoBase* list, const char* base,
                                           bool scale) {
    ui::UIObjectScrollBarPlugin* plugin = ui::UIObjectScrollBarPlugin::create(handle, 0, list, base);
    if (plugin != nullptr) {
        plugin->setScaleEnable(scale);
        plugin->release();
    }
}

void GfMenuObjUtil::createFollowDispPlugin(unsigned int handle, unsigned int follow) {
    ui::UIObjectDispPlugin* plugin = ui::UIObjectDispPlugin::create(handle);
    if (plugin != nullptr) {
        plugin->setFollowObjHandle(follow);
        plugin->release();
    }
}

void GfMenuObjUtil::createSyncPlugin(unsigned int handle, unsigned int target, unsigned int flag) {
    ui::UIObjectSyncPlugin* plugin = ui::UIObjectSyncPlugin::create(handle);
    if (plugin != nullptr) {
        plugin->setTargetObject(target);
        plugin->setTargetFlag(flag);
        plugin->release();
    }
}

void GfMenuObjUtil::createNumberPlugin(unsigned int handle, int number) {
    ui::UIObjectNumberPlugin* plugin = ui::UIObjectNumberPlugin::create(handle);
    if (plugin != nullptr) {
        plugin->setMin(number);
        plugin->setMax(number);
        plugin->setNumber(number);
        plugin->release();
    }
}

int GfMenuObjUtil::getCtrlID(unsigned int handle) {
    return ui::UICtrlManager::get()->getCtrlSlot(handle);
}

void GfMenuObjUtil::stopCtrl(int slot) {
    if (slot != -1) {
        ui::UICtrlManager::get()->stopCtrl(slot, true, false);
    }
}

void GfMenuObjUtil::suspendCtrl(int slot) {
    if (slot != -1) {
        ui::UICtrlManager::get()->stopCtrl(slot, false, false);
    }
}

void GfMenuObjUtil::releaseCtrl(int slot) {
    if (slot != -1) {
        ui::UICtrlManager::get()->releaseCtrlSlot(slot);
    }
}

bool GfMenuObjUtil::isBusyCtrl(int slot) {
    if (slot != -1) {
        return ui::UICtrlManager::get()->isBusyCtrl(slot);
    }
    return false;
}

void GfMenuObjUtil::setCtrlDefault(int slot) {
    if (slot != -1) {
        ui::UICtrlManager::get()->setDefault(slot);
    }
}

void GfMenuObjUtil::setCtrlSpeedFactor(int slot, float factor) {
    if (slot != -1) {
        ui::UICtrlManager::get()->setSpeedFactor(slot, factor);
    }
}

const GfMenuObjUtil::ParamMenu* GfMenuObjUtil::getParamMenu() {
    if (fw::ParamManager* manager = fw::ParamManager::get()) {
        return manager->m_paramLists[20]->getAdapter(0).get<ParamMenu>();
    }
    return nullptr;
}

int GfMenuObjUtil::getPresetCtrlCurve(unsigned int preset) {
    return 1;
}

void GfMenuObjUtil::setPresetCtrl_Fadein(unsigned int preset, CtrlParam& param, int slot) {
    param.m_time = getPresetCtrlTime(preset);
    param.m_methods |= 1;
    switch (preset) {
    case 0:
        param.m_methods |= 0x100;
        break;
    case 1:
        param.m_methods |= 0x200;
        break;
    case 2:
        param.m_methods |= 0x400;
        break;
    case 3:
        param.m_methods |= 0x800;
        break;
    case 4:
        break;
    case 5:
        param.m_methods = 0x200000 | 1;
    case 6:
        param.m_methods |= 1;
        break;
    }
    param.m_curve = getPresetCtrlCurve(preset);
    param.m_setDefault = true;
    param.m_slot = slot;
}

void GfMenuObjUtil::setPresetCtrl_Fadeout(unsigned int preset, CtrlParam& param, int slot) {
    param.m_time = getPresetCtrlTime(preset);
    param.m_methods |= 2;
    switch (preset) {
    case 0:
        param.m_methods |= 0x1000;
        break;
    case 1:
        param.m_methods |= 0x2000;
        break;
    case 2:
        param.m_methods |= 0x4000;
        break;
    case 3:
        param.m_methods |= 0x8000;
        break;
    case 4:
        break;
    case 5:
        param.m_methods = 0x400000 | 2;
        break;
    case 6:
        param.m_methods |= 2;
        break;
    }
    param.m_curve = getPresetCtrlCurve(preset);
    param.m_startFlags |= 2;
    param.m_slot = slot;
}

int GfMenuObjUtil::startPresetCtrl(unsigned int handle, const PresetCtrlParam& preset) {
    CtrlParam param;
    switch (preset.m_out) {
    case 0:
        setPresetCtrl_Fadein(preset.m_preset, param, preset.m_slot);
        break;
    case 1:
        setPresetCtrl_Fadeout(preset.m_preset, param, preset.m_slot);
        break;
    default:
        return -1;
    }
    if (preset.m_startFlag4) {
        param.m_startFlags |= 4;
    }
    if (preset.m_startFlag1) {
        param.m_startFlags &= ~4;
        param.m_startFlags |= 1;
    }
    param.m_eventId = preset.m_eventId;
    param.m_delay = preset.m_delay;
    return startCtrl(handle, param, preset.m_child);
}

void GfMenuObjUtil::changeCursorTarget(ui::UICtrlCursorSelect* cursor, unsigned int handle, const char* format) {
    if (cursor == nullptr) {
        return;
    }
    ui::UISelectObjList* list = cursor->m_list;
    if (list == nullptr) {
        return;
    }
    list->clear();
    list->pickupObject(handle, format, 1);
    list->getSize();  // the count is not used (the call is the original's)
}

void GfMenuObjUtil::changeCursorTarget(ui::UICtrlCursorSelect* cursor, unsigned int handle, const char** names,
                                       unsigned short count) {
    if (cursor == nullptr) {
        return;
    }
    ui::UISelectObjList* list = cursor->m_list;
    if (list == nullptr) {
        return;
    }
    list->clear();
    if (names != nullptr) {
        ui::UIObjectAcc acc(handle);
        for (unsigned short i = 0; i < count; i++) {
            unsigned int child = acc.searchChild(names[i]);
            if (child != 0) {
                list->addContents(child);
            }
        }
    }
    list->getSize();  // the count is not used (the call is the original's)
}

float GfMenuObjUtil::getCtrlMotionTime(const char* motionLib, const char* motion) {
    if (motionLib == nullptr || motion == nullptr) {
        return 0.0f;
    }
    ui::UIMotionData* data = ui::UIMotionLibrary::get()->find(motionLib);
    if (data == nullptr) {
        return -1.0f;
    }
    return data->getMotionLength(data->searchMotion(motion));
}

ui::UICtrlCursorSelect* GfMenuObjUtil::createCursor(CursorParam& param) {
    ui::UISelectObjList::CreateParam create;
    create.m_allocator = getAllocator(ALLOCATOR(0));
    ui::UISelectObjList* list = ui::UISelectObjList::create(create);
    if (list == nullptr) {
        return nullptr;
    }
    if (param.m_pickup != nullptr) {
        list->pickupObject(param.m_parent, param.m_pickup, 1);
    } else if (param.m_names != nullptr) {
        ui::UIObjectAcc acc(param.m_parent);
        for (unsigned short i = 0; i < param.m_nameCount; i++) {
            unsigned int child = acc.searchChild(param.m_names[i]);
            if (child != 0) {
                list->addContents(child);
            }
        }
    }
    list->getSize();  // the count is not used (the call is the original's)
    param.m_setting.setType(param.m_type);
    ui::UICtrlCursorSelect* cursor = ui::UICtrlCursorSelect::create(param.m_cursor, param.m_setting, list);
    list->release();
    return cursor;
}

const char* GfMenuObjUtil::getMenuMS(unsigned int id) {
    if (id == 0) {
        return nullptr;
    }
    return Bdat::getMSText(GfDataBdat::getFP(BDAT_menu_ms), id);
}

unsigned int GfMenuObjUtil::getLeaderPartyID() {
    return 0;
}

bool GfMenuObjUtil::isExitDriver(unsigned int index) {
    if (index >= 3) {
        index %= 3;
    }
    return GfGameParty::getHandleDriver(index, static_cast<PTPOS>(0)) != reinterpret_cast<GF_OBJ_HANDLE*>(-1);
}

unsigned int GfMenuObjUtil::setupPartyDriver(const mm::mtl::FixedVector<unsigned short, 32>& drivers) {
    RQ_SETUP_PARTY_DRIVER info = {};
    if (drivers.empty()) {
        return 0;
    }
    GfGameParty::getCurrentPartyInfo(info);
    for (int i = 0; i < 10; i++) {
        info.m_drivers[i] = 0;
    }
    for (unsigned int i = 0; i < drivers.size(); i++) {
        info.m_drivers[i] = drivers[i];
    }
    info.m_leader = info.m_drivers[0];
    return GfReqCommand::reqChangeParty(info);
}

bool GfMenuObjUtil::isIraSinMaskOff() {
    return ui::UIUtil::isEnableExpType(3) && GfGameManager::isGameTypeIra() && !GfGameUtil::isDispSinMask();
}

bool GfMenuObjUtil::isValidExpansion(unsigned int layer) {
    if (ui::UIUtil::isEnableExpType(layer)) {
        if (layer == 1) {
            if (GfGameManager::isInstalledBattleArenaContents()) {
                return true;
            }
        } else if (layer == 2) {
            return true;
        } else if (layer == 3) {
            if (GfGameManager::isGameTypeIra()) {
                return true;
            }
        }
    }
    return false;
}

unsigned int GfMenuObjUtil::getDriverClassBuffType(unsigned int driverClass, unsigned int index) {
    if (driverClass == 0) {
        return 0;
    }
    unsigned char* fp = GfDataBdat::getFP(BDAT_BTL_Class);
    if (fp == nullptr) {
        return 0;
    }
    unsigned int column = 0;
    unsigned int count = 0;
    unsigned int found;
    bool hate;
    int value;
    do {
        do {
            if (column >= 5) {
                return 0;
            }
            found = column;
            hate = column - 3 < 2;
            unsigned long raw = Bdat::getVal(fp, s_classBuffColumns[column], driverClass);
            value = hate ? static_cast<int>(static_cast<signed char>(raw))
                         : static_cast<int>(static_cast<unsigned char>(raw));
            column++;
        } while (value == 0);
    } while (count++ != index);
    return found - 3 < 2 && value < 0 ? found + 3 : found + 1;
}

unsigned int GfMenuObjUtil::getDriverClassBuffRatio(unsigned int driverClass, unsigned int index) {
    if (driverClass == 0) {
        return 0;
    }
    unsigned char* fp = GfDataBdat::getFP(BDAT_BTL_Class);
    if (fp == nullptr) {
        return 0;
    }
    // Switch 2 unrolls the column loop whole
    unsigned int count = 0;
    for (unsigned int column = 0; column < 5; column++) {
        int value = getClassBuffValue(fp, s_classBuffColumns, column, driverClass);
        if (value != 0) {
            if (count == index) {
                return value < 0 ? 0 : value;
            }
            count++;
        }
    }
    return 0;
}

unsigned int GfMenuObjUtil::getDriverClassBuffLv(unsigned int driverClass, unsigned int index) {
    if (driverClass == 0) {
        return 0;
    }
    unsigned char* fp = GfDataBdat::getFP(BDAT_BTL_Class);
    if (fp == nullptr) {
        return 0;
    }
    const char* columns[5] = {"DamageDown", "DamageUP", "HealUP", "AutoHate", "ArtsHate"};
    unsigned int count = 0;
    for (unsigned int column = 0; column < 5; column++) {
        if (static_cast<unsigned char>(Bdat::getVal(fp, columns[column], driverClass)) != 0) {
            if (count == index) {
                return static_cast<unsigned char>(Bdat::getVal(fp, s_classBuffNumColumns[column], driverClass));
            }
            count++;
        }
    }
    return 0;
}

unsigned int GfMenuObjUtil::getDriverPartyID(unsigned int driver) {
    for (unsigned int i = 0; i < 10; i++) {
        if (GfDataParty::getDriver(i, static_cast<PTPOS>(0)) == driver) {
            return i;
        }
    }
    return -1;
}

// Whether Tora's (driver 4) artificial blades may be used: not while he is set aside, always before the game is
// cleared; after that only when none of his equipped ones (1005-1007, inferred: the Poppi forms) is out on a
// mercenary team
bool GfMenuObjUtil::isAvailableTora() {
    if (GfDataDriver::isActivateUnuse(4)) {
        return false;
    }
    if (!GfGameManager::isClearGame()) {
        return true;
    }
    mm::mtl::FixedVector<unsigned short, 422> blades;
    GfDataBlade::getListParty(blades);
    GfDataBlade::getListReserver(blades);
    for (unsigned int team = 0; team < GfDataMercenaries::getTeamNum(); team++) {
        const unsigned short* members = GfDataMercenaries::getTeamMember(team + 1);
        if (members == nullptr) {
            continue;
        }
        for (int i = 0; i < 6; i++) {
            unsigned int blade = members[i];
            if (blade != 0 && std::find(blades.begin(), blades.end(), static_cast<unsigned short>(blade)) == blades.end()) {
                blades.push_back(blade);
            }
        }
    }
    for (mm::mtl::FixedVector<unsigned short, 422>::iterator it = blades.begin(); it != blades.end();) {
        if (*it != 0 && !GfDataBlade::isDummyBlade(*it) && *it >= 1005 && *it <= 1007 &&
            GfGameUtil::isDriverEquipBlade(4, *it)) {
            ++it;
        } else {
            it = blades.erase(it);
        }
    }
    for (mm::mtl::FixedVector<unsigned short, 422>::iterator it = blades.begin(); it != blades.end(); ++it) {
        if (GfDataBlade::isActivateMercenaryTeam(*it)) {
            return false;
        }
    }
    return true;
}

bool GfMenuObjUtil::isValidBlade(unsigned int blade) {
    return blade != 0 && !GfDataBlade::isDummyBlade(blade);
}

bool GfMenuObjUtil::isBladeHana(unsigned int blade) {
    return blade - 1005 < 3;
}

bool GfMenuObjUtil::isBladeHanaInMercenary() {
    if (!GfGameManager::isClearGame()) {
        return false;
    }
    if (GfDataBlade::isActivateMercenaryTeam(1005) || GfDataBlade::isActivateMercenaryTeam(1006)) {
        return true;
    }
    return GfDataBlade::isActivateMercenaryTeam(1007);
}

unsigned int GfMenuObjUtil::getBladeHanaInMercenary() {
    if (!GfGameManager::isClearGame()) {
        return 0;
    }
    if (GfDataBlade::isActivateMercenaryTeam(1005)) {
        return 1005;
    }
    if (GfDataBlade::isActivateMercenaryTeam(1006)) {
        return 1006;
    }
    return GfDataBlade::isActivateMercenaryTeam(1007) ? 1007 : 0;
}

bool GfMenuObjUtil::canBladeHanaInMercenary() {
    if (!GfGameManager::isClearGame() || GfDataDriver::isActivateUnuse(4)) {
        return false;
    }
    if (!GfDataDriver::isActivateParty(4)) {
        return true;
    }
    unsigned int count = 0;
    for (unsigned int slot = 0; slot < 3; slot++) {
        if (GfGameParty::getDriverBdatId(slot, static_cast<PTPOS>(0)) != 0) {
            count++;
        }
    }
    return count >= 2;
}

bool GfMenuObjUtil::isLeaderBladeEnable() {
    if (ui::UIUtil::isEnableExpType(3) && GfGameManager::isGameTypeIra()) {
        return true;
    }
    unsigned int blade = GfDataDriver::getBlade(GfDataParty::getDriver(0, static_cast<PTPOS>(0)), -1);
    return blade != 0 && !GfDataBlade::isDummyBlade(blade);
}

int GfMenuObjUtil::getSetBladeID(unsigned int driver, int slot, bool battle) {
    DataParamAcc acc(3, GfDataParty::getDriver(driver, static_cast<PTPOS>(0)), static_cast<GimmickType>(0));
    int result = 0;
    if (acc.isValid()) {
        if (slot == -1) {
            result = acc.getBladeSet(false);
        } else if (slot < getBladeSlotMax()) {
            int set = acc.getBladeSet(false);
            if (battle && (GfMenuManager::isBattleState(0) || GfMenuManager::isBattleState(1))) {
                set = GfSelectBlade::getStartBattleSetId(driver);
            }
            int top = set;
            if (acc.isValid() && acc.getObjType() == 3) {
                unsigned int id = acc.getBdatId();
                if ((set == 3 || set == 4) && id == 1) {
                    for (int i = 0; i < 3; i++) {
                        if (acc.getBlade(i, false) == 1001) {
                            top = i;
                            break;
                        }
                    }
                }
            }
            int index = top + slot;
            if (index >= getBladeSlotMax()) {
                index -= getBladeSlotMax();
            }
            result = index;
            if (acc.isValid() && acc.getObjType() == 3 && acc.getBdatId() == 1 && acc.getBlade(index, false) == 1001) {
                if (acc.getBladeSet(false) == 4) {
                    result = 4;
                } else if (battle) {
                    if (GfMenuReference::getHomuraModeInBattle() == 1) {
                        result = 3;
                    }
                } else if (GfDataBlade::isHikariCurrent()) {
                    result = 3;
                }
            }
        } else {
            result = -1;
        }
    }
    return result;
}

gf::GF_OBJ_HANDLE* GfMenuObjUtil::getLeaderBladeHandle(bool flag) {
    int set = 0;
    {
        DataParamAcc acc(3, GfDataParty::getDriver(0, static_cast<PTPOS>(0)), static_cast<GimmickType>(0));
        if (acc.isValid()) {
            set = acc.getBladeSet(false);
        }
    }
    if (set == -1) {
        return reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    return GfGameParty::getHandleBlade(0, set);
}

gf::GF_OBJ_HANDLE* GfMenuObjUtil::getBladeHandleFromPartySlot(unsigned int driver, int slot, bool flag) {
    int set = getSetBladeID(driver, slot, flag);
    if (set == -1) {
        return reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    return GfGameParty::getHandleBlade(driver, set);
}

unsigned int GfMenuObjUtil::getBladeIDFromPartySlot(unsigned int driver, int slot, bool flag) {
    if (driver > 9) {
        return 0;
    }
    DataParamAcc acc(3, GfDataParty::getDriver(driver, static_cast<PTPOS>(0)), static_cast<GimmickType>(0));
    int set = getSetBladeID(driver, slot, flag);
    unsigned int blade = 0;
    if (set != -1) {
        blade = acc.getBlade(set, false);
        TUnk_E43D70::s_instance->fn_710062E580(blade, blade);
    }
    return blade;
}

unsigned int GfMenuObjUtil::getBladeIDFromPartyBackSlot(unsigned int driver, int slot, bool flag) {
    if (GfDataParty::getDriver(driver, static_cast<PTPOS>(0)) != 1) {
        return 0;
    }
    int set;
    if (GfDataDriver::getBlade(1, 0) == 1001) {
        set = 0;
    } else if (GfDataDriver::getBlade(1, 1) == 1001) {
        set = 1;
    } else if (GfDataDriver::getBlade(1, 2) == 1001) {
        set = 2;
    } else {
        return 0;
    }
    unsigned int blade = 0;
    int current = getSetBladeID(driver, slot, flag);
    if (current != -1 && current == set) {
        int back = 3;
        {
            DataParamAcc acc(3, 1, static_cast<GimmickType>(0));
            if (static_cast<unsigned int>(acc.getBladeSet(false)) >= 3) {
                acc.getBladeSet(false);
                back = set;
            }
        }
        blade = GfDataDriver::getBlade(1, back);
    }
    return blade;
}

unsigned int GfMenuObjUtil::getBladeIDFromDriverSlot(unsigned int driver, int slot) {
    for (unsigned int i = 0; i < 10; i++) {
        if (GfDataParty::getDriver(i, static_cast<PTPOS>(0)) == driver) {
            return getBladeIDFromPartySlot(i, slot, false);
        }
    }
    return 0;
}

int GfMenuObjUtil::getBladeSlotMax() {
    int max = 1;
    if (GfGameFlag::getLocal(1, 0x89FF) == 1) {
        max = 2;
    }
    if (GfGameFlag::getLocal(1, 0x8A00) == 1) {
        max = 3;
    }
    return max;
}

unsigned int GfMenuObjUtil::getBladeAttributeIconID(unsigned int blade) {
    if (!GfDataBlade::isValid(blade)) {
        return 0x9E;
    }
    return static_cast<unsigned char>(GfDataBlade::getAttribute(blade)) + 0x9E;
}

unsigned short GfMenuObjUtil::getBladeRareIconID(unsigned int blade) {
    unsigned short icon = 0x89;
    if (GfDataBlade::isValid(blade)) {
        icon = GfDataBlade::isRareBlade(blade) ? 0x8A : 0x89;
    }
    return icon;
}

bool GfMenuObjUtil::isIraDummyBlade(unsigned int blade) {
    // Switch 2 tests 1124..1127, 1128..1131 and 1132 apart ((blade & ~3) compares, then 1132)
    return (blade >= 1124 && blade <= 1127) || (blade >= 1128 && blade <= 1131) || blade == 1132;
}

unsigned short GfMenuObjUtil::getBladeAttributeID(unsigned int blade) {
    if (!GfDataBlade::isValid(blade)) {
        return 0;
    }
    return GfDataBlade::getSDataBlade(blade)->m_attribute;
}

unsigned int GfMenuObjUtil::getBladeSlotMax(const SDataGame&) {
    unsigned int max = 1;
    if (GfGameFlag::getLocal(1, 0x89FF) == 1) {
        max = 2;
    }
    if (GfGameFlag::getLocal(1, 0x8A00) == 1) {
        max = 3;
    }
    return max;
}

bool GfMenuObjUtil::isBladeDifferentImage(unsigned int blade, unsigned int other) {
    return convMenuBladeID(blade) != convMenuBladeID(other);
}

unsigned int GfMenuObjUtil::convMenuBladeID(unsigned int blade) {
    unsigned char* fp = GfDataBdat::getFP(BDAT_MNU_BlImageID);
    DataParamAcc acc(4, blade, static_cast<GimmickType>(0));
    unsigned int id = 0;
    if (acc.isValid()) {
        int top = Bdat::getIdTop(fp);
        int face = getFaceIconID(acc);
        for (int i = 0; i < Bdat::getIdCount(fp); i++) {
            if (face == static_cast<unsigned short>(Bdat::getVal(fp, "icon_id", top + i))) {
                id = i + 1;
                // the common blades' menu ids follow by weapon type, four apart
                if (GfDataBlade::isCommonBlade(acc.isValid() ? acc.getBdatId() : 0)) {
                    if (acc.getWeaponType(-1, false) == 10) {
                        id += 0;
                    }
                    if (acc.getWeaponType(-1, false) == 11) {
                        id += 4;
                    }
                    if (acc.getWeaponType(-1, false) == 12) {
                        id += 8;
                    }
                    if (acc.getWeaponType(-1, false) == 13) {
                        id += 12;
                    }
                    if (acc.getWeaponType(-1, false) == 14) {
                        id += 16;
                    }
                    if (acc.getWeaponType(-1, false) == 15) {
                        id += 20;
                    }
                    if (acc.getWeaponType(-1, false) == 16) {
                        id += 24;
                    }
                }
                break;
            }
        }
    }
    return id;
}

unsigned int GfMenuObjUtil::getBladeCorrectiveType(unsigned int blade) {
    if (!GfDataBlade::isValid(blade)) {
        return 0;
    }
    if (GfDataBlade::getHpMaxRev(blade) * 0.01f > 0.0f) {
        return 1;
    }
    if (GfDataBlade::getStrengthRev(blade) * 0.01f > 0.0f) {
        return 2;
    }
    if (GfDataBlade::getPowerEtherRev(blade) * 0.01f > 0.0f) {
        return 3;
    }
    if (GfDataBlade::getDexRev(blade) * 0.01f > 0.0f) {
        return 4;
    }
    if (GfDataBlade::getAgilityRev(blade) != 0) {
        return 5;
    }
    if (GfDataBlade::getLuckRev(blade) != 0) {
        return 6;
    }
    return 0;
}

unsigned int GfMenuObjUtil::getBladeCorrectiveRatio(unsigned int blade) {
    if (!GfDataBlade::isValid(blade)) {
        return 0;
    }
    float ratio;
    if (GfDataBlade::getHpMaxRev(blade) * 0.01f > 0.0f) {
        ratio = GfDataBlade::getHpMaxRev(blade) * 0.01f;
    } else if (GfDataBlade::getStrengthRev(blade) * 0.01f > 0.0f) {
        ratio = GfDataBlade::getStrengthRev(blade) * 0.01f;
    } else if (GfDataBlade::getPowerEtherRev(blade) * 0.01f > 0.0f) {
        ratio = GfDataBlade::getPowerEtherRev(blade) * 0.01f;
    } else if (GfDataBlade::getDexRev(blade) * 0.01f > 0.0f) {
        ratio = GfDataBlade::getDexRev(blade) * 0.01f;
    } else if (GfDataBlade::getAgilityRev(blade) != 0) {
        ratio = GfDataBlade::getAgilityRev(blade) * 0.01f;
    } else if (GfDataBlade::getLuckRev(blade) != 0) {
        ratio = GfDataBlade::getLuckRev(blade) * 0.01f;
    } else {
        return 0;
    }
    float percent = ratio * 100.0f;
    return static_cast<int>(percent + (percent > 0.0f ? 0.5f : -0.5f));
}

bool GfMenuObjUtil::isBladeSelectable(unsigned int blade, const GfMenuBladeList* list) {
    if (blade == 0 || GfDataBlade::isActivateDriver(blade) || GfDataMercenaries::getTeamID(blade) != 0) {
        return false;
    }
    if (list != nullptr) {
        for (unsigned int i = 0; i < static_cast<unsigned int>(list->getSize()); i++) {
            if (list->getContents(i).m_blade == blade) {
                return false;
            }
        }
    }
    if (blade - 1005 < 3) {
        if (list != nullptr) {
            for (unsigned int i = 0; i < static_cast<unsigned int>(list->getSize()); i++) {
                if (list->getContents(i).m_blade - 1005 < 3) {
                    return false;
                }
            }
        }
        if (!isAvailableTora()) {
            return false;
        }
    }
    return true;
}

bool GfMenuObjUtil::isBladeReleasable(unsigned int blade, const GfMenuBladeList* list) {
    if (!isBladeSelectable(blade, list)) {
        return false;
    }
    if (GfDataBlade::isReleaseLock(blade)) {
        return false;
    }
    if (GfDataBlade::isBladeLock(blade)) {
        return false;
    }
    if (GfDataBlade::getStartCommonBlade() == blade) {
        return false;
    }
    if (GfDataBlade::getCreator(blade) == 1 && isBladeLastOne(blade, nullptr)) {
        return false;
    }
    return true;
}

bool GfMenuObjUtil::isBladeLastOne(unsigned int blade, const GfMenuBladeList* list) {
    mm::mtl::FixedVector<unsigned short, 422> blades;
    GfDataBlade::getListParty(blades);
    GfDataBlade::getListReserver(blades);
    int creator = GfDataBlade::getCreator(blade);
    unsigned int count = 0;
    for (unsigned int i = 0; i < blades.size(); i++) {
        unsigned short other = blades[i];
        switch (other) {
        case 1008:
        case 1113: // Switch 2: blades 1113 and 1114 always count, like 1008
        case 1114:
            break;
        default:
            if (GfDataBlade::isReleaseLock(other)) {
                continue;
            }
            break;
        }
        if (list != nullptr) {
            bool found = false;
            for (unsigned int j = 0; j < static_cast<unsigned int>(list->getSize()); j++) {
                bool same = list->getContents(j).m_blade == other;
                found |= same;
                if (same) {
                    break;
                }
            }
            if (found) {
                continue;
            }
        }
        if (GfDataBlade::getCreator(other) == creator) {
            count++;
        }
    }
    return count < 2;
}
bool GfMenuObjUtil::isBladeLastOneInSlot(unsigned int blade, const GfMenuBladeList* list) {
    mm::mtl::FixedVector<unsigned short, 422> blades;
    unsigned int driver = GfDataBlade::getSetDriver(blade);
    if (driver == 0) {
        return false;
    }
    GfMenuBladeList::getBladeFromDriver(driver, blades, false);
    if (list != nullptr && !blades.empty()) {
        for (mm::mtl::FixedVector<unsigned short, 422>::iterator it = blades.begin(); it != blades.end();) {
            unsigned short b = *it;
            bool advance = true;
            for (unsigned int i = 0; i < static_cast<unsigned int>(list->getSize()); i++) {
                if (list->getContents(i).m_blade == b) {
                    it = blades.erase(it);
                    advance = false;
                }
            }
            if (advance) {
                ++it;
            }
        }
    }
    return blades.size() < 2;
}
unsigned int GfMenuObjUtil::getBladeRank(unsigned int blade) {
    if (isScenarioBlade(blade) || GfDataBlade::isRareBlade(blade)) {
        return 5;
    }
    unsigned int max = GfDataBlade::getKizunaringMax(blade);
    if (max >= 38) {
        return 4;
    }
    if (max >= 29) {
        return 3;
    }
    if (max >= 19) {
        return 2;
    }
    return 1;
}

bool GfMenuObjUtil::isScenarioBlade(unsigned int blade) {
    return GfDataBlade::isRegularBlade(blade) || blade == 1014;
}

unsigned int GfMenuObjUtil::getBladeRarity(unsigned int blade) {
    if (isScenarioBlade(blade)) {
        return 2;
    }
    return GfDataBlade::isRareBlade(blade);
}

bool GfMenuObjUtil::isBladeNoBuildWeapon(unsigned int blade) {
    return blade - 1043 < 7;
}

bool GfMenuObjUtil::canRemoveBlade(unsigned int blade, const mm::mtl::FixedVector<unsigned short, 422>* list) {
    return canRemoveBladeEx(blade, 0, list) == 0;
}

bool GfMenuObjUtil::hasHomura(unsigned int driver) {
    DataParamAcc acc(3, driver, static_cast<GimmickType>(0));
    bool has = false;
    if (acc.isValid()) {
        has = GfDataBlade::getCreator(1001) == driver && !GfDataBlade::isActivateUnuse(1001);
    }
    return has;
}

bool GfMenuObjUtil::getBladeTeamName(unsigned int blade, ui::UIStr& name) {
    if (blade == 0) {
        return false;
    }
    if (GfDataBlade::isCommonBlade(blade)) {
        DataParamAcc acc(4, blade, static_cast<GimmickType>(0));
        ui::UIStr bladeName = getName(acc);
        unsigned char* fp = GfDataBdat::getFP(BDAT_MNU_Msg_Mercenaries);
        unsigned short id = fp != nullptr ? Bdat::getVal(fp, "name", 0x14) : 0;
        ui::UIStr team(GfDataBdat::getFP(BDAT_menu_ms), id);
        unsigned int bladeLength = strlen(bladeName.c_str());
        char* text;
        if (fw::LangUtil::getLangType() == 12 || fw::LangUtil::getLangType() == 2 ||
            fw::LangUtil::getLangType() == 4 || fw::LangUtil::getLangType() == 5) {
            unsigned int teamLength = strlen(team.c_str());
            text = static_cast<char*>(getAllocator(ALLOCATOR(0))->allocate(bladeLength + teamLength + 2, 4));
            strcpy(text, team.c_str());
            strcat(text, " ");
            strcat(text, bladeName.c_str());
        } else {
            unsigned int teamLength = strlen(team.c_str());
            text = static_cast<char*>(getAllocator(ALLOCATOR(0))->allocate(bladeLength + teamLength + 1, 4));
            strcpy(text, bladeName.c_str());
            strcat(text, team.c_str());
        }
        name.setupAllocated(text);
        if (text != nullptr) {
            mtl::MemManager::deallocate(text, 0, false);
        }
    } else {
        unsigned char* bdat;
        unsigned int id;
        if (!GfDataBlade::getMercenaryName(bdat, id, blade)) {
            return false;
        }
        name.setupMstxt(bdat, id);
    }
    return true;
}

ui::UIStr GfMenuObjUtil::getName(const DataParamAcc& acc) {
    ui::UIStr name;
    unsigned char* bdat;
    unsigned int id = 0;
    switch (acc.getObjType()) {
    case 3:
        if (GfDataDriver::getName(bdat, id, acc.isValid() && acc.getObjType() == 3 ? acc.getBdatId() : 0)) {
            name.setupMstxt(bdat, id);
        }
        break;
    case 4:
        if (ui::UIUtil::isEnableExpType(3) && GfGameManager::isGameTypeIra() &&
            isIraDummyBlade(acc.isValid() ? acc.getBdatId() : 0)) {
            if (GfDataDriver::getName(bdat, id, GfDataBlade::getIraDriver(acc.isValid() ? acc.getBdatId() : 0))) {
                name.setupMstxt(bdat, id);
            }
        } else if (GfDataBlade::getName(bdat, id, acc.isValid() ? acc.getBdatId() : 0)) {
            name.setupMstxt(bdat, id);
        }
        break;
    case 5:
        if (GfDataEnemy::getName(bdat, id, acc.isValid() ? acc.getBdatId() : 0)) {
            name.setupMstxt(bdat, id);
        }
        break;
    case 6:
        if (GfDataNpc::getName(bdat, id, acc.isValid() ? acc.getBdatId() : 0)) {
            name.setupMstxt(bdat, id);
        }
        break;
    }
    return name;
}

unsigned short GfMenuObjUtil::getMsgIDFromList(unsigned int list, unsigned short index) {
    if (unsigned char* fp = GfDataBdat::getFP(list)) {
        return static_cast<unsigned short>(Bdat::getVal(fp, "name", index));
    }
    return 0;
}

SoundHandle::Id GfMenuObjUtil::playSE(unsigned int se) {
    return playMenuSe(se);
}

SoundHandle::Id GfMenuObjUtil::playSE(const char* se) {
    if (fw::SoundManager* sound = mm::mtl::PtrSingleton<fw::SoundManager>::get()) {
        return sound->playSe(se, nullptr, 1.0f, static_cast<fw::SoundCategory>(3));
    }
    return SoundHandle::kNone;
}

bool GfMenuObjUtil::isBladeAchivementReleased(unsigned int blade) {
    if (blade == 0 || GfDataBlade::isDummyBlade(blade)) {
        return false;
    }
    for (unsigned int level = 0; level < 5; level++) {
        for (unsigned int line = 0; line < 10; line++) {
            if (GfKizunaringBlade::getReleaseAchievement(blade, line, level + 1) == 3) {
                return true;
            }
        }
    }
    return false;
}

void GfMenuObjUtil::setBladeFavorite(unsigned int blade, bool flag) {
    GfDataBlade::setBladeLock(blade, flag);
    if (blade - 1001 < 2) {
        GfDataBlade::setBladeLock(1001, flag);
        GfDataBlade::setBladeLock(1002, flag);
    } else if (blade - 1005 < 3) {
        GfDataBlade::setBladeLock(1005, flag);
        GfDataBlade::setBladeLock(1006, flag);
        GfDataBlade::setBladeLock(1007, flag);
    } else if (blade - 1113 < 2) {
        // Switch 2 only: blades 1113 and 1114 lock together too
        GfDataBlade::setBladeLock(1113, flag);
        GfDataBlade::setBladeLock(1114, flag);
    }
}

bool GfMenuObjUtil::isEnemyNamed(gf::GF_OBJ_HANDLE* handle) {
    DataParamAcc acc(handle);
    const SDataEnemy* enemy = acc.getSDataEnemy();
    return enemy != nullptr && enemy->m_named;
}

bool GfMenuObjUtil::isEnemyBoss(gf::GF_OBJ_HANDLE* handle) {
    DataParamAcc acc(handle);
    const SDataEnemy* enemy = acc.getSDataEnemy();
    return enemy != nullptr && enemy->m_boss;
}

bool GfMenuObjUtil::getArtsIconInfo(unsigned int arts, unsigned int level, ArtsIconInfo& info) {
    if (arts == 0) {
        return false;
    }
    btl::ARTS_DATA data;
    btl::Utility::GetArtsData(static_cast<btl::ARTS_DATA::DATA_TYPE>(0), arts, data);
    info = ArtsIconInfo();
    switch (data.m_kind) {
    case 0xB:
        info.m_type = 0xD;
        return true;
    case 3:
        info.m_type = 0xC;
        if (data.m_subKind == 3) {
            info.m_range = 3;
        }
        return true;
    }
    if (ui::UIUtil::isEnableExpType(3) && GfGameManager::isGameTypeIra() && data.m_kind == 4) {
        info.m_type = 0xE;
        switch (data.m_range) {
        case 0:
            info.m_range = 0;
            break;
        case 2:
        case 3:
        case 4:
            info.m_range = 1;
            break;
        case 1:
        case 5:
        case 6:
            info.m_range = 2;
            break;
        }
        return true;
    }
    info.m_type = 0;
    info.m_enhance = 0;
    if (level - 1 < 5) {
        unsigned short enhance = data.m_levels[level - 1].m_enhance;
        if (enhance != 0) {
            unsigned short effect = Bdat::getVal(GfDataBdat::getFP(BDAT_BTL_Enhance), "EnhanceEffect", enhance);
            if (effect != 0) {
                info.m_enhance = static_cast<unsigned char>(Bdat::getVal(GfDataBdat::getFP(BDAT_BTL_EnhanceEff), "Icon", effect)) + 4;
            }
        }
    }
    info.m_react = 0;
    for (unsigned int i = 0; i < data.m_hitCount; i++) {
        switch (data.m_hits[i].reaction) {
        case 0:
            continue;
        case 1:
            info.m_react = 3;
            break;
        case 2:
            info.m_react = 4;
            break;
        case 3:
            info.m_react = 5;
            break;
        case 4:
            info.m_react = 6;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            info.m_react = 1;
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            info.m_react = 2;
            break;
        }
        break;
    }
    switch (data.m_range) {
    case 0:
        info.m_range = 0;
        break;
    case 2:
    case 3:
    case 4:
        info.m_range = 1;
        break;
    case 1:
    case 5:
        info.m_range = 2;
        break;
    }
    if (ui::UIUtil::isEnableExpType(3) && GfGameManager::isGameTypeIra() && data.m_range == 6) {
        info.m_range = 2;
    }
    if (info.m_react == 0) {
        info.m_type = data.m_iconType + 4;
    }
    return true;
}

bool GfMenuObjUtil::checkCCStart(GfMenuCallContext* context) {
    return context != nullptr && !context->isActive();
}

bool GfMenuObjUtil::checkCCNext(GfMenuCallContext* context, unsigned int id) {
    return context != nullptr && context->m_objectId == id;
}

SoundHandle::Id GfMenuObjUtil::playSECommonDecide() {
    return playMenuSe(1);
}

SoundHandle::Id GfMenuObjUtil::playSECommon(unsigned int se) {
    // the menu SE rows for se 0..2 (Switch 2's lbl_7100C320AC; the name is not the original's)
    static const unsigned short s_rows[] = {1, 2, 7};
    if (se > 2) {
        return SoundHandle::kNone;
    }
    return playMenuSe(s_rows[se]);
}

SoundHandle::Id GfMenuObjUtil::playSECommonCancel() {
    return playMenuSe(2);
}

SoundHandle::Id GfMenuObjUtil::playSECommonCursor() {
    return playMenuSe(6);
}

SoundHandle::Id GfMenuObjUtil::playSECommonTab() {
    return playMenuSe(5);
}

SoundHandle::Id GfMenuObjUtil::playSECommonSort() {
    return playMenuSe(0xB);
}

SoundHandle::Id GfMenuObjUtil::playSECommonOpenSubMenu() {
    return playMenuSe(0xC);
}

SoundHandle::Id GfMenuObjUtil::playSECommonCloseSubMenu() {
    return playMenuSe(0xE);
}

void GfMenuObjUtil::playSECommonFromInput(unsigned int input) {
    if (input == 1) {
        playSECommonDecide();
    } else if (input == 2) {
        playSECommonCancel();
    } else if (input == 3) {
        playSECommonCancel();
    }
}

void GfMenuObjUtil::stopSE(SoundHandle::Id handle, float time) {
    if (fw::SoundManager* sound = mm::mtl::PtrSingleton<fw::SoundManager>::get()) {
        sound->stopSe(handle, time);
    }
}

SoundHandle::Id GfMenuObjUtil::playBGM(unsigned int bgm, bool loop, fw::SoundCategory category) {
    if (mm::mtl::PtrSingleton<fw::SoundManager>::get() != nullptr &&
        mm::mtl::PtrSingleton<GfBdatBgm>::get() != nullptr) {
        unsigned short resource =
            static_cast<unsigned short>(Bdat::getVal(GfDataBdat::getFP(BDAT_MNU_SoundBgm), "resource", bgm));
        if (resource) {
            const char* name = mm::mtl::PtrSingleton<GfBdatBgm>::get()->getBgmListfilename(resource);
            if (name != nullptr && name[0] != '\0') {
                mm::mtl::FixStr<128> path;
                path.format("stream/bgm/%s", name);
                return mm::mtl::PtrSingleton<fw::SoundManager>::get()->playBgm(path.m_str, 1.0f, loop, -1, category);
            }
        }
    }
    return SoundHandle::kNone;
}

void GfMenuObjUtil::stopBGM(SoundHandle::Id handle, float time) {
    if (handle != SoundHandle::kNone) {
        if (fw::SoundManager* sound = mm::mtl::PtrSingleton<fw::SoundManager>::get()) {
            sound->stopBgm(handle, time);
        }
    }
}

SoundHandle GfMenuObjUtil::playJingle(unsigned int jingle) {
    return GfMenuSoundManager::playJingle(jingle);
}

bool GfMenuObjUtil::isVoiceSkip() {
    if ((ui::UIUtil::getPadData()->m_down & 4) != 0) {
        return true;
    }
    return (ui::UIUtil::getPadData()->m_down & 2) != 0;
}

bool GfMenuObjUtil::isInChallengeBattleMap() {
    if (!ui::UIUtil::isEnableExpType(1)) {
        return false;
    }
    if (!GfGameManager::isInstalledBattleArenaContents()) {
        return false;
    }
    return GfGameManager::getMapID() == 0x3A;
}

void GfMenuObjUtil::playVibration(fw::VibrationID id, float scale) {
    ml::PadVibrationInfo info;
    fw::PadManager::fn_710018D460(&info, id);
    info.m_scale0 = scale;
    info.m_scale2 = scale;
    fw::PadManager::playVibration(info);
}

ui::UIStr GfMenuObjUtil::getEnemyArtsName(unsigned int arts) {
    unsigned char* fp = GfDataBdat::getFP(BDAT_BTL_Arts_En);
    unsigned char* ms = GfDataBdat::getFP(BDAT_btl_arts_en_ms);
    if (GfMenuBdat::isValidBdatID(fp, arts)) {
        unsigned short name = static_cast<unsigned short>(Bdat::getVal(fp, "Name", arts));
        if (name != 0) {
            return ui::UIStr(ms, name);
        }
    }
    return ui::UIStr();
}

ui::UIStr GfMenuObjUtil::getElementComboName(unsigned int combo) {
    unsigned char* fp = Bdat::getFP("BTL_ElementalCombo");
    if (!GfMenuBdat::isValidBdatID(fp, combo)) {
        return ui::UIStr();
    }
    unsigned char name = static_cast<unsigned char>(Bdat::getVal(fp, "Name", combo));
    if (name == 0) {
        return ui::UIStr(reinterpret_cast<const char*>(Bdat::getVal(fp, "DebugName", combo)), false);
    }
    return ui::UIStr(Bdat::getFP("btl_elementalcombo_ms"), name);
}

unsigned char GfMenuObjUtil::getElementComboAtr(unsigned int combo) {
    unsigned char* fp = Bdat::getFP("BTL_ElementalCombo");
    if (!GfMenuBdat::isValidBdatID(fp, combo)) {
        return 0;
    }
    return static_cast<unsigned char>(Bdat::getVal(fp, "Atr", combo));
}

ui::UIStr GfMenuObjUtil::getElementComboEffectName(unsigned int combo) {
    unsigned char* fp = Bdat::getFP("BTL_ElementalCombo");
    if (GfMenuBdat::isValidBdatID(fp, combo)) {
        unsigned char atr = static_cast<unsigned char>(Bdat::getVal(fp, "Atr", combo));
        unsigned char name =
            static_cast<unsigned char>(Bdat::getVal(Bdat::getFP("BTL_ElementalEffect"), "Name", atr));
        if (name != 0) {
            return ui::UIStr(Bdat::getFP("btl_elementaleffect_ms"), name);
        }
    }
    return ui::UIStr();
}

unsigned char GfMenuObjUtil::getElementComboEffect(unsigned int combo) {
    return 1;
}

bool GfMenuObjUtil::isInBattle(gf::GF_OBJ_HANDLE* handle) {
    GfObjAcc acc(handle);
    if (acc.getType() == 5) {
        GfObjProperty* property = GfObjUtil::getProperty(handle);
        if (property == nullptr) {
            return false;
        }
        if (property->m_character != nullptr) {
            return property->m_character->m_inBattle;
        }
    }
    return false;
}

QuestID GfMenuObjUtil::getCurrentQuest(unsigned int type) {
    QuestID quest;
    if (type == 0) {
        quest = GfQuestManager::getProgressCurrentQuest(static_cast<QTYPE>(1));
    } else if (type == 1) {
        quest = GfQuestManager::getProgressCurrentQuest(static_cast<QTYPE>(3));
        if (quest.empty()) {
            quest = GfQuestManager::getProgressCurrentQuest(static_cast<QTYPE>(2));
        }
    }
    if (!quest.empty() && GfQuestInfo::isQuestOrder(quest)) {
        return quest;
    }
    return QuestID();
}

bool GfMenuObjUtil::isQuestCompleted(QuestID id) {
    return GfQuestInfo::isQuestFin(id);
}

bool GfMenuObjUtil::getMissionInfo(unsigned int mission, MissionInfo& info) {
    if (mission == 0) {
        return false;
    }
    info.m_category = GfDataMercenaries::getMissionCategory(mission);
    info.m_map = GfDataMercenaries::getMissionMapID(mission);
    info.m_team = GfDataMercenaries::getTeamIDByMissionID(mission);
    info.m_reward = GfDataMercenaries::getMissionRewardID(mission);
    info.m_flags = 0;
    switch (GfDataMercenaries::getMissionFlag(mission)) {
    case 1:
        info.m_flags |= 2;
        break;
    case 2:
        info.m_flags |= 4;
        break;
    case 3:
        info.m_flags |= 8;
        break;
    }
    if (GfDataMercenaries::isNewMission(mission)) {
        info.m_flags |= 1;
    }
    info.m_fieldSkills[0] = GfDataMercenaries::getFieldSkill1(mission);
    info.m_fieldSkills[1] = GfDataMercenaries::getFieldSkill2(mission);
    info.m_fieldSkills[2] = GfDataMercenaries::getFieldSkill3(mission);
    return true;
}

unsigned int GfMenuObjUtil::convMenuDriverID(unsigned int driver) {
    unsigned char* fp = GfDataBdat::getFP(BDAT_MNU_DrImageID);
    DataParamAcc acc(3, driver, static_cast<GimmickType>(0));
    unsigned int id = 0;
    if (acc.isValid()) {
        int top = Bdat::getIdTop(fp);
        int face = getFaceIconID(acc);
        int i = 0;
        while (i < Bdat::getIdCount(fp)) {
            unsigned short icon = Bdat::getVal(fp, "icon_id", top + i);
            i++;
            if (face == icon) {
                id = i;
                break;
            }
        }
    }
    return id;
}

// the common blades' face icons by icon data, both getFaceIconID's (one table: their lookups share one pointer
// table, 0x7100E3C200, into lbl_7100C2EFF8; the names are not the original's)
static const struct {
    int m_icon;
    int m_face;
} s_commonFaces[4] = {{0xF8, 0x10A}, {0xFA, 0x10E}, {0xFC, 0x112}, {0xFD, 0x116}};

int GfMenuObjUtil::getFaceIconID(const DataParamAcc& acc) {
    int icon = acc.getIconData();
    int face = icon;
    if (acc.getObjType() == 3) {
        if ((acc.isValid() && acc.getObjType() == 3 ? acc.getBdatId() : 0) == 1) {
            if (GfDataUtil::getScenarioFlag() >= 7060) {
                face = 0x108;
            } else if (GfDataUtil::getScenarioFlag() > 1029) {
                face = 0x106;
            }
        }
    } else if (acc.getObjType() == 4) {
        if (GfDataBlade::isCommonBlade(acc.isValid() ? acc.getBdatId() : 0)) {
            for (int i = 0; i < 4; i++) {
                if (icon == s_commonFaces[i].m_icon) {
                    face = s_commonFaces[i].m_face;
                    break;
                }
            }
            for (unsigned int part = 0; part < 4; part++) {
                if (acc.isDispInitExtraParts(part)) {
                    if (face == 0x10E) {
                        face += part + 1 > 3 ? 0 : part + 1;
                    } else {
                        face += part;
                    }
                    break;
                }
            }
        } else if ((acc.isValid() ? acc.getBdatId() : 0) == 0x3F2) {
            if (GfDataUtil::getScenarioFlag() > 7024) {
                face = 0x105;
            }
        } else if ((acc.isValid() ? acc.getBdatId() : 0) == 0x3E9) {
            if (GfGameUtilDiff::fn_7100354C60()) {
                face = 0x120;
            }
        } else if ((acc.isValid() ? acc.getBdatId() : 0) == 0x3EA) {
            if (GfGameUtilDiff::fn_7100354C60()) {
                face = 0x121;
                if (ui::UIUtil::isEnableExpType(3) && GfGameManager::isGameTypeIra()) {
                    face = icon;
                }
            }
        }
    }
    if (ui::UIUtil::isEnableExpType(3) && GfGameManager::isGameTypeIra() && face == 0x144) {
        if (isIraSinMaskOff()) {
            face = 0x14A;
        }
    }
    return face;
}

unsigned int GfMenuObjUtil::getEnableArts(mm::mtl::FixedArray<unsigned int, 4>& arts, unsigned int driver,
                                          unsigned int wpnType, PTPOS mode, bool flag) {
    mm::mtl::FixedArray<unsigned int, 3> slotArts;
    GfDataDriverArts::getSlotArts(slotArts, driver, wpnType, mode);
    mm::mtl::FixedArray<unsigned int, 4> enableArts;
    GfDataDriverArts::getEnableArts(enableArts, driver, wpnType, mode);
    if (ui::UIUtil::isEnableExpType(3) && GfGameManager::isGameTypeIra()) {
        mm::mtl::FixedArray<unsigned int, 4> extraArts;
        if (mode == 0 && flag) {
            GfDataDriverArts::getEnableArts(extraArts, driver, wpnType, static_cast<PTPOS>(3));
        } else if (mode == 1) {
            GfDataDriverArts::getEnableArts(extraArts, driver, wpnType, static_cast<PTPOS>(2));
        } else {
            goto copy;
        }
        if (enableArts[3] == 0) {
            enableArts[3] = extraArts[0];
        }
    }
copy:
    for (int i = 0; i < 3; i++) {
        arts[i] = slotArts[i];
    }
    unsigned int count = 0;
    for (int i = 0; i < 3; i++) {
        if (slotArts[i] != 0) {
            count++;
        }
    }
    arts[3] = 0;
    for (int i = 0; i < 4; i++) {
        if (enableArts[i] != 0 && GfDataDriverArts::getArtsLevel(driver, enableArts[i]) != 0) {
            bool found = false;
            for (int j = 0; j < 4; j++) {
                if (enableArts[i] == arts[j]) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                arts[3] = enableArts[i];
                count++;
                break;
            }
        }
    }
    if (ui::UIUtil::isEnableExpType(3) && GfGameManager::isGameTypeIra() && (mode != 0 || flag)) {
        count = 4;
    }
    return count;
}

unsigned int GfMenuObjUtil::getFaceIconID(const SDataGame& game, unsigned int type, unsigned int id) {
    unsigned short scenario = GfGameFlag::getLocal(game.m_gameFlag, 0x10, 1);
    unsigned int face;
    if (type != 4) {
        face = 0;
        if (type == 3) {
            face = GfBdatChrDr::get()->getChrDrStill(id);
            if (id == 1) {
                if (scenario >= 7060) {
                    face = 0x108;
                } else if (scenario > 1029) {
                    face = 0x106;
                }
            }
        }
    } else {
        unsigned int index = GfDataBlade::getBladeRelativeID(id);
        unsigned short iconData = game.m_blades[index].m_iconData;
        face = iconData;
        if (GfDataBlade::isCommonBlade(id)) {
            for (int i = 0; i < 4; i++) {
                if (game.m_blades[index].m_iconData == s_commonFaces[i].m_icon) {
                    face = s_commonFaces[i].m_face;
                    break;
                }
            }
            for (unsigned int part = 0; part < 4; part++) {
                if (game.m_blades[index].m_extraParts[part]) {
                    if (face == 0x10E) {
                        face += part + 1 > 3 ? 0 : part + 1;
                    } else {
                        face += part;
                    }
                    break;
                }
            }
        } else {
            switch (id) {
            case 0x3F2:
                if (scenario > 7024) {
                    face = 0x105;
                }
                break;
            case 0x3E9:
                if (GfGameUtilDiff::fn_7100354C60()) {
                    face = 0x120;
                }
                break;
            case 0x3EA:
                if (GfGameUtilDiff::fn_7100354C60()) {
                    face = 0x121;
                    if (ui::UIUtil::isEnableExpType(3) && GfGameManager::isGameTypeIra()) {
                        face = iconData;
                    }
                }
                break;
            }
        }
    }
    if (ui::UIUtil::isEnableExpType(3) && GfGameManager::isGameTypeIra() && face == 0x144) {
        if (isIraSinMaskOff()) {
            face = 0x14A;
        }
    }
    return face;
}

bool GfMenuObjUtil::getImageParam(unsigned int type, unsigned int id, ImageParam& param, unsigned int index) {
    if (index > 4) {
        return false;
    }
    unsigned char* fp = GfDataBdat::getFP(type != 0 ? BDAT_MNU_BlImageID : BDAT_MNU_DrImageID);
    mm::mtl::FixStr<32> offsX;
    mm::mtl::FixStr<32> offsY;
    mm::mtl::FixStr<32> scale;
    if (index == 0) {
        offsX = "offs_x";
        offsY = "offs_y";
        scale = "scale";
    } else {
        offsX.format("offs_x%1d", index + 1);
        offsY.format("offs_y%1d", index + 1);
        scale.format("scale%1d", index + 1);
    }
    unsigned int row;
    if (type != 0) {
        row = convMenuBladeID(id);
    } else {
        unsigned char* chr = GfDataBdat::getFP(BDAT_CHR_Dr);
        if (id < Bdat::getIdTop(chr) || id > Bdat::getIdEnd(chr)) {
            return false;
        }
        unsigned short still = Bdat::getVal(chr, "Still", id);
        for (row = Bdat::getIdTop(fp);; row++) {
            if (row > Bdat::getIdEnd(fp)) {
                return false;
            }
            if (static_cast<unsigned short>(Bdat::getVal(fp, "icon_id", row)) == still) {
                break;
            }
        }
    }
    param.m_x = Bdat::getVal(fp, offsX.m_str, row);
    param.m_y = Bdat::getVal(fp, offsY.m_str, row);
    Bdat::uVal val;
    val.uint = Bdat::getVal(fp, scale.m_str, row);
    param.m_scale = val.real;
    return true;
}
bool GfMenuObjUtil::getMenuCondition(unsigned int condition) {
    unsigned char* fp = GfDataBdat::getFP(BDAT_MNU_Condition);
    if (condition < Bdat::getIdTop(fp) || condition > Bdat::getIdEnd(fp)) {
        return false;
    }
    return GfGameCond::isGameCond(static_cast<unsigned short>(Bdat::getVal(fp, "cond", condition)));
}

void GfMenuObjUtil::placeObjectH(ui::UISelectObjList* list, const mm::Pnt<short>& center, unsigned int width) {
    int count = list->getSize();
    int offset = count % 2 == 0 ? static_cast<int>(width) / 2 : 0;
    int start = -(count / 2) * static_cast<int>(width) + offset;
    short x = center.x;
    short y = center.y;
    for (int i = 0; i < count; i++) {
        ui::UIObjectAcc acc(list->getContents(i));
        acc.setPosCenter(mm::Pnt<short>(start + i * width + x, y));
    }
}

void GfMenuObjUtil::placeObjectHLeft(unsigned int handle, const char* format, unsigned int count,
                                     const mm::Pnt<short>& left, unsigned int width) {
    mm::mtl::FixStr<32> name;
    short x = left.x;
    short y = left.y;
    int offset = 0;
    for (int i = 0; i < static_cast<int>(count); offset += width) {
        name.format(format, ++i);
        ui::UIObjectAcc acc(handle, name.m_str);
        acc.setPosCenter(mm::Pnt<short>(x + offset, y));
    }
}

void GfMenuObjUtil::placeObjectHRatio(unsigned int base, unsigned int point, float ratio, short offset) {
    mm::Rect<short> baseRect;
    ui::UIObjectAcc baseAcc(base);
    ui::UIObjectAcc pointAcc(point);
    mm::Rect<short> pointRect;
    mm::Pnt<short> pos;
    baseAcc.getRect(baseRect, 2);
    pointAcc.getRect(pointRect, 2);
    pointRect.w += offset;
    pointAcc.getPosCenter(pos);
    if (baseRect.w < pointRect.w) {
        pos.x = baseRect.x + baseRect.w / 2;
    } else {
        pos.x = baseRect.x + pointRect.w / 2 + static_cast<int>((baseRect.w - pointRect.w) * ratio);
    }
    pointAcc.setPosCenter(pos);
}

void GfMenuObjUtil::placeObjectV(ui::UISelectObjList* list, const mm::Pnt<short>& center, unsigned int spacing) {
    int count = list->getSize();
    int offset = count % 2 == 0 ? static_cast<int>(spacing) / 2 : 0;
    short x = center.x;
    int start = -(count / 2) * static_cast<int>(spacing) + offset;
    short y = center.y;
    for (int i = 0; i < count; i++) {
        ui::UIObjectAcc acc(list->getContents(i));
        acc.setPosCenter(mm::Pnt<short>(x, start + i * spacing + y));
    }
}

unsigned int GfMenuObjUtil::getFavoriteStat(unsigned int type, unsigned int id, FAVORITE favorite) {
    switch (type) {
    case 3:
        if (GfDataDriver::getFavorite(id, favorite) == 0) {
            return 2;
        }
        return !GfDataDriver::isUsedFavorite(id, favorite);
    case 4:
        if (GfDataBlade::getFavorite(id, favorite) == 0) {
            return 2;
        }
        return !GfDataBlade::isUsedFavorite(id, favorite);
    }
    return 2;
}

bool GfMenuObjUtil::fn_710052F7D0() {
    SDataOption* option = GfGameUtilSaveData::getValidOptionData();
    if (option == nullptr) {
        return false;
    }
    return option->m_soundUi.m_byte39 != 0;
}

bool GfMenuObjUtil::s_titleWaveFlag;

void GfMenuObjUtil::fn_710052F880() {
    s_titleWaveFlag = true;
}

bool GfMenuObjUtil::fn_710052F8A0() {
    return s_titleWaveFlag;
}

void GfMenuObjUtil::fn_710052F8B0() {
    if (s_titleWaveFlag == true) {
        GfDataManager::getDataGame()->m_waveBattleState[0x360] = 1;
    }
}

unsigned int GfMenuObjUtil::fn_710052F800(unsigned int mission) {
    GfBdatMP* bdat = GfBdatMP::sys();
    unsigned int row = bdat->fn_71002389B0();
    unsigned int end = bdat->fn_71002389C0();
    for (; row < end; row++) {
        unsigned int id = bdat->fn_7100238A00(row);
        if (id == mission) {
            return row;
        }
    }
    return 1;
}

bool GfMenuObjUtil::setPointSpeedRate(ui::UIObjectAcc acc, float rate) {
    unsigned int input = ui::UIInputManager::get()->searchInputHandle(acc.m_handle);
    if (input == 0) {
        return false;
    }
    ui::UIInputLayer* layer = ui::UIInputManager::get()->getInputLayer(input);
    if (layer == nullptr) {
        return false;
    }
    ui::UIInputPointer* pointer = layer->castUIInputPointer();
    if (pointer == nullptr) {
        return false;
    }
    pointer->m_speedScale = rate;
    return true;
}

bool GfMenuObjUtil::isCustomEnableDriver(unsigned int driver) {
    if (GfDataDriver::isDriver(driver) && driver - 7 < 3) {
        return false;
    }
    if (GfDataUtil::getScenarioFlag() > 2000) {
        return true;
    }
    if (driver == 1) {
        return true;
    }
    return false;
}

bool GfMenuObjUtil::isCustomEnableBlade(unsigned int blade) {
    if (blade == 0x412) {
        return false;
    }
    if (GfGameManager::isClearGame()) {
        return true;
    }
    return GfDataUtil::getScenarioFlag() > 2000;
}

bool isUnuseBlade(unsigned int blade) {
    if (!GfMenuObjUtil::isValidBlade(blade)) {
        return true;
    }
    if (GfDataBlade::isRegularBlade(blade)) {
        if (GfGameManager::isClearGame() && blade != 1007) {
            return false;
        }
        switch (blade) {
        case 1001:
            return GfDataUtil::getScenarioFlag() < 1031;
        case 1002:
            return GfDataUtil::getScenarioFlag() < 3048;
        case 1004:
            return GfDataUtil::getScenarioFlag() < 2010;
        case 1005:
            return GfDataUtil::getScenarioFlag() < 2033;
        case 1006:
            return GfDataUtil::getScenarioFlag() < 4054;
        case 1007:
            return GfGameFlag::getLocal(1, 0x8A03) == 0;
        case 1008:
            return GfDataUtil::getScenarioFlag() < 3013;
        case 1009:
            return GfDataUtil::getScenarioFlag() < 5004;
        case 1010:
            return GfDataUtil::getScenarioFlag() < 5042;
        case 1011:
            return GfDataUtil::getScenarioFlag() < 7040;
        default:
            return true;
        }
    }
    if (!GfDataBlade::isRareBlade(blade)) {
        return true;
    }
    switch (blade) {
    case 1045:
        return GfGameFlag::getLocal(1, 0x8A02) == 0;
    case 1105:
        return GfGameFlag::getLocal(1, 0x8A08) == 0;
    case 1106:
        return GfGameFlag::getLocal(1, 0x8A09) == 0;
    case 1107:
        return GfGameFlag::getLocal(1, 0x8A0A) == 0;
    case 1111:
        return GfGameFlag::getLocal(1, 0x8A10) == 0;
    default:
        break;
    }
    // Switch 2: blade 1114 shares 1113's create event and unuse flag
    if (blade == 1114) {
        blade = 1113;
    }
    unsigned int event = GfDataBlade::getCreateEvent(blade);
    if (event != 0 && GfDataEvent::isWatchedEventFlag(event)) {
        return false;
    }
    return GfDataBlade::isActivateUnuse(blade);
}

}  // namespace gf
