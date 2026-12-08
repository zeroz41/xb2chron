#ifndef CLASSES_ML_IDRDRAWCALLBACK_H
#define CLASSES_ML_IDRDRAWCALLBACK_H

namespace ml { class IDrDrawWorkInfo; }

namespace ml {
// table 0x7100B7F968
class IDrDrawCallback {
public:
    virtual ~IDrDrawCallback() {}  // slot 0
    virtual void begin() {}  // slot 2
    virtual void end() {}  // slot 3
    virtual void apply(ml::IDrDrawWorkInfo const*) {}  // slot 4
    // slot 5, new on Switch 2: DrMan::applyView calls it on every callback after the apply loop, before
    // DrMdlMan::apply (the later slots moved up one: blurCallBackRender calls slot 9, renderView 7, 8 and 10).
    // fw::EffectManager's override (0x7100174870, the name is its address) waits for the work its apply started
    virtual void fn_7100174870(ml::IDrDrawWorkInfo const*) {}
    virtual void opacityRender(ml::IDrDrawWorkInfo const*) {}  // slot 6
    virtual void alphaRender(ml::IDrDrawWorkInfo const*) {}  // slot 7
    virtual void lastRender(ml::IDrDrawWorkInfo const*) {}  // slot 8
    virtual void blurRender(ml::IDrDrawWorkInfo const*) {}  // slot 9
    virtual void finalRender(ml::IDrDrawWorkInfo const*) {}  // slot 10
};
}  // namespace ml

#endif
