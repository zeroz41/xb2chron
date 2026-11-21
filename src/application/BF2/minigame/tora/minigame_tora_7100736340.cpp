#include "classes/minigame/tora/minigame.h"
#include "classes/minigame/tora/mytask.h"
#include "classes/fw/PadManager.h"
#include "classes/gf/GfGamePad.h"
#include "classes/fw/SoundManager.h"
#include "classes/gf/GfDataManager.h"
#include "classes/gf/GfAllocator.h"
#include "csvb/CsvbData.h"
#include <string.h>
#include <math.h>

namespace minigame {
namespace tora {

void minigame::finalize() {
    fw::SoundManager::sys()->stopBgmAll();
    fw::SoundManager::sys()->stopSeAll();
    gf::SDataGame* game = gf::GfDataManager::getDataGame();
    memset(game->m_toraSave, 0, 0x100);
    memcpy(game->m_toraSave, &m_save, sizeof(m_save));
    if (m_task != nullptr) {
        delete m_task;
        m_task = nullptr;
    }
    if (m_screen != nullptr) {
        gf::getAllocator(gf::ALLOCATOR(0))->deallocate(m_screen);
        m_screen = nullptr;
    }
}

}}
