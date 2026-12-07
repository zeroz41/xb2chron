#include "ui/UIUtil.h"
#include "classes/ui/UIObjectPlugin.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UIObjectFitPlugin.h"
#include "mm/Pnt.h"
#include "mm/Rect.h"
#include "mm/Vec2.h"
#include "classes/mm/mtl/IAllocator.h"
#include "ui/UIObjectPluginUtil.h"

namespace ui {

UIObjectFitPlugin::UIObjectFitPlugin()
    : m_marginWidth(0), m_marginHeight(0), m_offsetWidth(0), m_offsetHeight(0), m_minWidth(0), m_minHeight(0),
      m_marginWidthCut(0), m_flags(), m_target(0) {}

UIObjectFitPlugin::~UIObjectFitPlugin() {
    ;  // the original stores the table and returns; clang drops the store for an empty body
}

UIObjectFitPlugin* UIObjectFitPlugin::create(unsigned int handle, unsigned int target, unsigned short marginWidth,
                                             unsigned short marginHeight) {
#line 52
    UIObjectFitPlugin* plugin = new (UIUtil::getProgAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UIObjectFitPlugin();
    plugin->addRef();
    if (UIUtil::isValid(handle) && UIObjectPluginUtil::attachPlugin(handle, plugin)) {
        plugin->m_marginWidth = marginWidth;
        plugin->m_marginHeight = marginHeight;
        plugin->m_target = target;
    } else if (plugin != nullptr) {
        plugin->release();
        plugin = nullptr;
    }
    return plugin;
}

void UIObjectFitPlugin::execute(UIObjectAcc& acc) {
    UIObjectAcc target(m_target);
    mm::Rect<short> rect;
    short width;
    short height;
    acc.getSize(false, width, height);
    target.getRect(rect, 2);
    unsigned short marginWidth = m_marginWidth;
    unsigned short marginHeight = m_marginHeight;
    if (isFlag(FLAG_ADD_HALF_SIZE)) {
        marginWidth += width / 2;
        marginHeight += height / 2;
        if (m_marginWidthCut != 0) {
            marginWidth = marginWidth >= m_marginWidthCut ? marginWidth - m_marginWidthCut : 0;
        }
    }
    rect.x -= marginWidth;
    rect.y -= marginHeight;
    rect.w += marginWidth * 2;
    rect.h += marginHeight * 2;
    if (isFlag(FLAG_TALL_HEIGHT)) {
        height = height * 1.5f;
    }
    if (rect.w < m_minWidth) {
        rect.x -= (m_minWidth - rect.w) / 2;
        rect.w = m_minWidth;
    }
    if (rect.h < m_minHeight) {
        rect.y -= (m_minHeight - rect.h) / 2;
        rect.h = m_minHeight;
    }
    {
        mm::Vec2 scale;
        acc.getScale(scale);
        float x = isFlag(FLAG_KEEP_SCALE_X) ? scale.x : (float)(rect.w + m_offsetWidth) / (float)width;
        float y = isFlag(FLAG_KEEP_SCALE_Y) ? scale.y : (float)(rect.h + m_offsetHeight) / (float)height;
        scale = mm::Vec2(x, y);
        acc.setScale(scale);
    }
    rect.x += rect.w / 2 + m_offsetWidth / 2;
    rect.y += rect.h / 2 + m_offsetHeight / 2;
    mm::Pnt<short> pos(rect.x, rect.y);
    acc.setPosCenter(pos);
    UIObjectPlugin::execute(acc);
}

bool UIObjectFitPlugin::isNeedUpdate(UIObjectAcc& acc) {
    return acc.isDisp();
}

mm::mtl::RTTI UIObjectFitPlugin::m_rtti("UIObjectFitPlugin", &UIObjectPlugin::m_rtti, nullptr);

}  // namespace ui
