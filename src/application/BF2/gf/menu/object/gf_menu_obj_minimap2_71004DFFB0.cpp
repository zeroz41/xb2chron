#include "classes/gf/GfMenuObjMiniGame.h"
#include "classes/gf/GfMenuObjMinimap2.h"
#include "classes/gf/GfMenuObjMinimap2/MainListener.h"
#include "classes/gf/GfMenuObjMinimap2/MapListener.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfMenuMapInfo.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/minigame/tora/MinigameUpdatableObject.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UIStreamManager.h"
#include "gf/GfMenuFlag.h"
#include "gf/GfMenuObjUtil.h"
#include "mm/Pnt.h"
#include "mm/Vec2.h"
#include "mm/mtl/FixStr.h"
#include "mtl/MemManager.h"
#include "ui/EventData.h"
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

namespace gf {

GfMenuObjMiniGame::GfMenuObjMiniGame(unsigned int handle) : GfMenuObject(handle) {}

GfMenuObjMiniGame::~GfMenuObjMiniGame() {
    ;  // the original body has a statement the build compiles away; an empty one would drop the table store
}

void GfMenuObjMiniGame::initialize() {
    ui::UIObjectAcc* acc =
        new (getAllocator(ALLOCATOR(0))->getMemHandle(), nullptr, 0) ui::UIObjectAcc(m_handle, "SCR_minigame");
    m_minigame = minigame::tora::factory::create(acc);
    GfMenuObject::initialize();
}

void GfMenuObjMiniGame::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMiniGame::update(GF_MENU_UPDATE_INFO) {
    if (m_minigame != nullptr && m_minigame->isTerminate()) {
        GfMenuObject::closeFSLayer(m_handle, true, true);
        m_minigame = nullptr;
    }
    GfMenuObject::update(GF_MENU_UPDATE_ARG);
}

}
