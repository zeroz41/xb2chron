#ifndef CLASSES_GF_GFMENUHUD_H
#define CLASSES_GF_GFMENUHUD_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/mtl/Delegate.h"
#include "mm/mtl/FixedVector.h"

namespace fw { class UpdateInfo; }
namespace gf { class GfMenuHUD; }
namespace gf { class GfSetupParam; }
namespace ui { struct EventData; }

namespace gf {
// table 0x7100B5E890
class GfMenuHUD : public ::mm::mtl::PtrSingleton< ::gf::GfMenuHUD> {
public:
    // a UI object the HUD waits for (systemSwitchExpLayer asks UIManager::searchObject for each): a layer's
    // "sheetNN" object and the layer's "group" (switchExpansionLayer fills them); the names are not the original's
    struct WaitObject {
        const char* m_name;
        unsigned int m_group;
    };
    // the symbols' GfMenuHUD(GfSetupParam const&) (0x71003C9650): build's object initialized with the parameter
    GfMenuHUD(const GfSetupParam& param);
    virtual ~GfMenuHUD();  // slot 0
    // starts the system sequence and creates the menu layers of m_layerType (and type 1's expansion layers)
    void initialize(const GfSetupParam& param);
    static void build(const GfSetupParam& param);
    static void destroy();
    static bool isInitialized();
    static void postUpdate(const fw::UpdateInfo& info);
    static void reciveUIEvent(const ui::EventData& event, unsigned int handle);
    // 1.0.0's: the scenes back to 0 (3.0.1 has no copy: destroy inlines it)
    void finalize() {
        m_sceneId = 0;
        m_nextSceneId = 0;
    }
    // the system sequence postUpdate runs: start, wait, update
    void systemStart();
    void systemWait();
    void systemUpdate();
    // 2.0.0's symbols name it. What it does: cleans up the adapters, then creates (UIManager::createLayerEx) each layer
    // of the type's layer table (ui::UIUtil::getLayerBdat) whose "group" is 0-2 or 4
    static void addExpansionLayer(unsigned int type);
    // 2.0.0's symbols name it. A system step: once no m_waitObjects entry is found (UIManager::searchObject), clears
    // them, adds m_layerType's expansion layers and goes on to systemUpdate
    void systemSwitchExpLayer();
    // 2.0.0's symbols name it (GfMenuManager::setupGame calls it). What it does: from m_layerType's layers to type's:
    // terminates the old layers' objects (those type's layers share stay when the UI can replace them), then adds
    // type's layers at once, or after systemSwitchExpLayer has waited for the terminated objects
    static void switchExpansionLayer(unsigned int type);
    bool m_initialized;
    unsigned int m_sceneId;      // 1.0.0's getSceneID reads it (the name is not the original's)
    unsigned int m_nextSceneId;  // 1.0.0's changeScene sets it (the name is not the original's)
    unsigned char pad_14[4];
    // cleared by the destructor; what it holds is not known yet (0x20 bytes of room, the element type is a guess)
    mm::mtl::FixedVector<unsigned long, 4> m_list18;
    mm::mtl::Delegate<void()> m_system;  // the system sequence's step (systemStart, systemWait, systemUpdate)
    mm::mtl::Delegate<void()> m_scene;   // the scene sequence's step (1.0.0's sceneChangeStart and the rest)
    unsigned int m_layerType;  // the menu layers initialize creates (3 for one game mode); the name is not the original's
    unsigned char pad_84[4];
    // 128: Switch 2's destructor and systemSwitchExpLayer find the count at 0x888, 0x10-byte entries from 0x88 (the
    // name is not the original's)
    mm::mtl::FixedVector<WaitObject, 128> m_waitObjects;
};
}  // namespace gf

#endif
