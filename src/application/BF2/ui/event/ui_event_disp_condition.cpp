#include "classes/mm/mtl/IAllocator.h"
#include "classes/ui/UIEventDispCondition.h"
#include "ui/UIUtil.h"

namespace ui {

UIEventDispCondition::UIEventDispCondition(unsigned int userValue0, unsigned int userValue1)
    : UIEventCondition(userValue0, userValue1), m_plugin(nullptr), m_disp(false) {}

UIEventDispCondition::~UIEventDispCondition() {
    ;  // the original body has a statement the build compiles away; an empty one would drop the table store
}

UIEventDispCondition* UIEventDispCondition::create(unsigned int userValue0, unsigned int userValue1,
                                                   const UIObjectDispPlugin* plugin) {
    if (plugin == nullptr) {
        return nullptr;
    }
#line 43
    UIEventDispCondition* condition = new (UIUtil::getProgAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UIEventDispCondition(userValue0, userValue1);
    condition->addRef();  // the creator holds the first reference
    condition->m_plugin = plugin;
    condition->m_disp = !plugin->m_disp;  // so the first update reports the plugin's state
    return condition;
}

int UIEventDispCondition::update() {
    bool disp = m_plugin->m_disp;
    int event = 0;
    if (m_disp != disp) {
        event = disp ? 5 : 6;
    }
    m_disp = disp;
    return event;
}

}  // namespace ui
