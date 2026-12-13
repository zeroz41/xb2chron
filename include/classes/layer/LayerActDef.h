#ifndef CLASSES_LAYER_LAYERACTDEF_H
#define CLASSES_LAYER_LAYERACTDEF_H

#include "classes/layer/LayerObjWork.h"

namespace layer { class LyrActionData; }

namespace layer {
// its fields are LayerObjWork's (2.0.0's LayerActDef() 0x7100A1F724 only calls LayerObjWork's constructor and sets
// its table)
// table none in 3.0.1 (its derived classes'). 1.0.0's LayerActDef() calls LayerObjWork's C2 constructor and its
// table (0x71011B7980) is LayerObjWork's but for slot 1 (its own destructor) and slot 10 (updatePartsAction).
class LayerActDef : public ::layer::LayerObjWork {
public:
    virtual ~LayerActDef() {}  // slot 0: inline (no table in 3.0.1; ~LayerObjTopDef inlines it)
    virtual void updatePartsAction(layer::LyrActionData const*);  // slot 10
    // the action commands s_pCallActCmd adds to LayerActBase's (each reads its command at cmd, steps cmd past it
    // and returns whether the action waits)
    bool actcmd_iconnum(const unsigned char*& cmd);
    bool actcmd_animicon(const unsigned char*& cmd);
    bool actcmd_animfrm(const unsigned char*& cmd);
    bool actcmd_animdef(const unsigned char*& cmd);
    // updatePartsAction runs each command through it (by the command's first u16)
    static bool (LayerActDef::*s_pCallActCmd[14])(const unsigned char*& cmd);
};
}  // namespace layer

#endif
