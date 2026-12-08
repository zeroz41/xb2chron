#ifndef CLASSES_ML_DEVPAD_H
#define CLASSES_ML_DEVPAD_H

#include "classes/ml/DevGraphCB.h"
#include "classes/ml/WorkObj.h"
#include "classes/mm/mtl/PtrSingleton.h"

namespace ml { class PadVibrationInfo; }

namespace ml {
// table 0x7100B75E48; its base at 0x1A8 is its singleton (the inline destructor stores PtrSingleton<ml::DevPad>'s
// table there and clears its instance)
class DevPad : public ::ml::WorkObj, public ::mm::mtl::PtrSingleton<DevPad>, public ::ml::DevGraphCB {
public:
    // a button's auto-repeat timer: the seconds since it went down or last repeated, the repeat interval (the first
    // repeat waits five intervals) and whether it repeats (updateLocal; the name and the field names are not the
    // original's)
    struct Repeat {
        float m_time;
        float m_interval;
        int m_repeating;
    };

    // DeviceNx::createDevice builds a DevPadNx so (WorkObj with no room for children)
    DevPad(const char* name, WorkObj* parent);
    // inline: the original keeps its copies in the weak tail with the inline slots (wkUpdate is the key function)
    virtual ~DevPad() {}  // slot 0
    virtual void wkUpdate();  // slot 9
    virtual bool wkStandbyLogin();  // slot 14
    virtual bool wkStandbyLogout();  // slot 15
    // SW2 adds a slot before isLocalConnect (DevPadNx's returns its Impl's int at 0xD4ECC: likely the
    // m_userSelectController that getLocalUserSelectPadID compares, without the compare)
    virtual int fn_7100B92430() const = 0;
    virtual bool isLocalConnect(int pad) const = 0;  // slot 17
    virtual int getLocalStyle(int pad) const = 0;  // slot 18
    virtual int getLocalUserSelectPadID() const = 0;  // slot 19
    virtual unsigned int getLocalBtn(int pad) const = 0;  // slot 20
    virtual float getLocalALX(int pad) const = 0;  // slot 21
    virtual float getLocalALY(int pad) const = 0;  // slot 22
    virtual float getLocalARX(int pad) const = 0;  // slot 23
    virtual float getLocalARY(int pad) const = 0;  // slot 24
    virtual void updateDevice(float) = 0;  // slot 25
    virtual bool createDevice() = 0;  // slot 26
    virtual void releaseDevice() = 0;  // slot 27
    virtual void setCaptureName(char const*) {}  // slot 28
    virtual void setCapture(bool) {}  // slot 29
    virtual bool isCapture() const { return false; }  // slot 30
    virtual void playLocalVibration(int, ml::PadVibrationInfo const&) {}  // slot 31
    virtual void stopLocalVibration(int) {}  // slot 32
    // SW2's DevPad table (0x7100E62010) has four more slots here (+0x108..+0x120) and three after
    // loadLocalVibration (+0x130..+0x140); DevPadNx overrides them. Parameters unknown; the base bodies
    // are these. The parameters are DevPadNx's overrides' (they read a pad and a vibration id, a gain).
    virtual void fn_7100BA0C00(int pad, unsigned int id) {}  // DevPadNx's stops the id's player on the pad
    virtual void fn_7100BA0C10(int pad) {}  // DevPad::fn_7100B88210 passes its pad
    virtual bool fn_7100BA0C20(unsigned int id) { return false; }  // DevPadNx's: any pad plays the id
    virtual bool fn_7100BA0C30(int pad, unsigned int id) { return false; }  // DevPadNx's: the pad plays the id
    virtual void loadLocalVibration(unsigned int, void*, unsigned long) {}  // slot 33
    virtual void fn_7100BA0C50(int pad) {}  // DevPad::fn_7100B88270 passes its pad
    virtual void fn_7100BA0C60(float gain) {}  // DevPadNx's sets its handheld gain
    // takes an int: the Switch 2 wrapper fn_7100B882C0 passes its argument on, DevPadNx's (0x7100B92CC0) tests it
    virtual int fn_7100BA0C70(int) { return -1; }
    virtual void viBeginFrame();  // slot 34

    // reads the pads into the button words (viBeginFrame runs it each frame)
    void updateLocal();

    // whether the pad device is set up (fw::PadManager::isInitialized requires it)
    static bool isInitialized();
    static int getPadMax();
    static bool isConnectPad(int pad);
    static int getStylePad(int pad);
    static int getUserSelectPadID();
    static unsigned int getBtn(int pad);
    static unsigned int getDown(int pad);
    static unsigned int getUp(int pad);
    static unsigned int getDbl(int pad);
    static float getALX(int pad, bool deadZone);
    static float getALY(int pad, bool deadZone);
    static float getARX(int pad, bool deadZone);
    static float getARY(int pad, bool deadZone);
    static void playVibration(int pad, const PadVibrationInfo& info);
    static void stopVibration(int pad);
    // Switch 2 only (no symbol names it): the device's slot at +0x110 (fn_7100BA0C10) for pad when there is a device,
    // as stopVibration does with stopLocalVibration; fw::PadManager::finalize calls it for the first control pad
    static void fn_7100B88210(int pad);
    static void loadVibration(unsigned int id, void* data, unsigned long size);
    // Switch 2 only (no symbol names it): the device's slot at +0x130 (fn_7100BA0C50) for pad when there is a device,
    // as stopVibration does with stopLocalVibration; fw::PadManager::fn_710018CF40 calls it per control pad
    static void fn_7100B88270(int pad);
    // Switch 2 only (no symbol names it; the 1.0.0 name isCaprurePad does not fit): the device's slot at +0x138
    // (fn_7100BA0C60) with gain when there is a device; fw::PadManager::initialize passes 0.65
    static void fn_7100B882A0(float gain);
    // Switch 2 only (no symbol names it): the device's slot at +0x140 (fn_7100BA0C70) with the argument when there is
    // a device, else -1; fw::PadManager::updateControlPadNo calls it
    static int fn_7100B882C0(int arg);

    unsigned char pad_1b8[0x8];
    // the per-pad button words getDown/getUp/getBtn/getDbl return, one per pad of getPadMax(), and the buttons of
    // the frame before (updateLocal derives down/up from them) (the names are not the original's)
    unsigned int m_old[11];   // 0x1C0
    unsigned int m_down[11];  // 0x1EC
    unsigned int m_up[11];    // 0x218
    unsigned int m_btn[11];   // 0x244
    unsigned int m_dbl[11];   // 0x270
    // down plus the auto-repeats of held buttons (updateLocal; the name is not the original's)
    unsigned int m_repeat[11];  // 0x29C
    // the down words of the last 11 frames, a ring at m_downLogIndex: m_dbl is down again within them (updateLocal;
    // the names are not the original's)
    unsigned int m_downLog[11][11];  // 0x2C8
    Repeat m_repeatTime[11];         // 0x4AC (the name is not the original's)
    int m_downLogIndex;              // 0x530
    // DevClock::getClockNow's clock of the last update (updateLocal times the frame from it; the name is not the
    // original's)
    long m_clock;  // 0x538
    // getALX..getARY return 0 for a stick value inside (-m_deadZone, m_deadZone) when asked to
    // (the name is not the original's)
    float m_deadZone;  // 0x540
};
}  // namespace ml

#endif
