#include "classes/mm/mtl/IAllocator.h"
#include "classes/ui/UIEventPosCondition.h"
#include "ui/UIUtil.h"

namespace ui {

UIEventPosCondition::UIEventPosCondition(unsigned int userValue0, unsigned int userValue1)
    : UIEventCondition(userValue0, userValue1), m_plugin(nullptr), m_screenAdjusting(false) {}

UIEventPosCondition::~UIEventPosCondition() {
    ;  // the original body has a statement the build compiles away; an empty one would drop the table store
}

UIEventPosCondition* UIEventPosCondition::create(unsigned int userValue0, unsigned int userValue1,
                                                 const UIObjectPosPlugin* plugin) {
    if (plugin == nullptr) {
        return nullptr;
    }
#line 43
    UIEventPosCondition* condition = new (UIUtil::getProgAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UIEventPosCondition(userValue0, userValue1);
    condition->addRef();  // the creator holds the first reference
    condition->m_plugin = plugin;
    condition->m_screenAdjusting = !plugin->m_screenAdjusting;  // so the first update reports the plugin's state
    return condition;
}

int UIEventPosCondition::update() {
    bool adjusting = m_plugin->m_screenAdjusting;
    int event = 0;
    if (m_screenAdjusting != adjusting) {
        event = adjusting ? 7 : 8;
    }
    m_screenAdjusting = adjusting;
    return event;
}

}  // namespace ui
