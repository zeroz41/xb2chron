#ifndef CLASSES_EVENT_ALPHAOBJ_H
#define CLASSES_EVENT_ALPHAOBJ_H

#include "classes/event/AlphaManager.h"

namespace gf { class GF_OBJ_HANDLE; }

namespace event {
// table 0x7100B3C100; one object's alphas, made by AlphaManager::setAlpha (0x48 bytes)
class AlphaObj {
public:
    // out of line on Switch 2 (0x71000C0E40; AlphaManager::setAlpha calls it; 2.0.0's AlphaObj::AlphaObj)
    AlphaObj(gf::GF_OBJ_HANDLE* handle);
    virtual ~AlphaObj() {}  // slot 0
    // the debug line render draws for it
    void draw(int x, int y);
    // stores the attribute's two values and, when either product changes, applies them to the object
    void setAlpha(ALPHA_ATTR attr, float alpha, float time);

    // the names are not the original's
    unsigned int m_flags;  // 0x8 bit 0: still applied (AlphaManager::update clears it once the object is gone or opaque)
    // Switch 2 counts time here instead of the updates at 0x40 Switch 1 kept: the constructor and setAlpha zero it,
    // AlphaManager::update adds frameSec * 30 and drops the object past 4 (0x40 stays unused)
    float m_time;  // 0xc
    gf::GF_OBJ_HANDLE* m_handle;  // 0x10
    float m_alphas[4];  // 0x18: per attribute
    float m_alphas2[4];  // 0x28: the second value per attribute
    float m_alpha;  // 0x38: the product of m_alphas
    float m_alpha2;  // 0x3c: the product of m_alphas2
};
}  // namespace event

#endif
