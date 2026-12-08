#ifndef CLASSES_ML_IFORWARDEDEVENT_H
#define CLASSES_ML_IFORWARDEDEVENT_H

namespace ml {
// a one-slot event interface new in 3.0.1 (2.0.0's tables have no such base): apps::LauncherApp's base at 0x1F0 and
// fw::Applet's at 0x8 (tl::TitleApplet's tables 0x7100E1CD28 and apps::LauncherApp's 0x7100E172F0 hold the
// destructor's thunks and this slot's). The launcher passes both arguments on to the running applet's and returns its
// answer, false when there is none; fw::Applet's answers false. The binary holds no table of its own (every virtual
// inline or pure). The class and slot names are not the original's; the argument types are unknown (two 64-bit values)
class IForwardedEvent {
public:
    virtual ~IForwardedEvent() {}  // slot 0
    // apps::LauncherApp's override is 0x71000022E0, fw::Applet's 0x7100149310
    virtual bool fn_71000022E0(unsigned long, unsigned long) = 0;  // slot 2
};
}  // namespace ml

#endif
