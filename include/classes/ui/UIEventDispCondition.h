#ifndef CLASSES_UI_UIEVENTDISPCONDITION_H
#define CLASSES_UI_UIEVENTDISPCONDITION_H

#include "classes/ui/UIEventCondition.h"
#include "classes/ui/UIObjectDispPlugin.h"

namespace ui {
// table 0x7100B74638
class UIEventDispCondition : public ::ui::UIEventCondition {
public:
    // out of line (0x710076EB90): no plugin yet, create sets it up
    UIEventDispCondition(unsigned int userValue0, unsigned int userValue1);
    virtual ~UIEventDispCondition();  // slot 0
    virtual int update();  // slot 2
    static UIEventDispCondition* create(unsigned int userValue0, unsigned int userValue1,
                                        const UIObjectDispPlugin* plugin);
    const UIObjectDispPlugin* m_plugin;
    bool m_disp;  // the plugin's m_disp as the last update saw it
};
}  // namespace ui

#endif
