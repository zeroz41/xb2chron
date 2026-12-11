#ifndef CLASSES_FW_TUNK_E1D820_H
#define CLASSES_FW_TUNK_E1D820_H

#include "classes/fw/ManagerObject.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "classes/mm/threading/EventWait.h"
#include "nn/hid.h"
#include "nn/nfp.h"
#include "nn/os.h"
#include "nn/result.h"

namespace mm { namespace threading { class Thread; }}

namespace fw {
// table 0x7100E1D820 (unit fw/ManagerObject): a manager Switch 2 adds. Framework::createManager makes it last
// (0x378 bytes, constructor fn_7100154260), destroyManager deletes it first. Like CameraManager, its base at 0x10
// is its singleton (the constructor stores this in lbl_7100F26AE0, PtrSingleton's instance). It reads amiibo
// (nn::nfp) on a thread of its own; its callers (code after GmkElevator, 0x71006602A0 on) look characters up in
// AMB_SpecialAmiibo by the figure's character id. The class name is a placeholder: no donor names it (Switch 1
// and 2.0.0 have no nn::nfp code, no string names it).
class TUnk_E1D820 : public ::fw::ManagerObject, public ::mm::mtl::PtrSingleton< ::fw::TUnk_E1D820> {
public:
    TUnk_E1D820();  // fn_7100154260
    virtual ~TUnk_E1D820();  // slot 0 (fn_7100154300; deleting fn_71001543F0)

    // one step of the reading state machine (m_state), run by the thread
    void fn_7100154460();
    // lists the readers: an activate and a deactivate event per reader, each attached; picks the first
    // controller's reader when there are several
    void fn_71001546C0();
    // clears the events and starts detection on the chosen reader
    void fn_7100154860();
    // the thread's function: steps the state machine until it stops or fails; shows the error of a failure
    static unsigned int fn_7100154950(void* argument);
    // tests of the failed result (nfp module 115, descriptions 176-183, 64-79 and 80)
    bool fn_7100154A30() const;
    bool fn_7100154A50() const;
    bool fn_7100154A70() const;
    // true once it failed (state 23 or the failed flag); false otherwise
    bool fn_7100154A90() const;
    // starts reading: stops a running thread, initializes nn::nfp, makes the availability event, starts the thread
    void fn_7100154B00();
    // stops reading: stops the thread, then finishes nn::nfp
    void fn_7100154C60();
    // reads the tag found: tag, model and common info, then unmounts
    void fn_7100154D70();
    // destroys the reader events and forgets the readers
    void fn_7100154E60();
    // mounts the tag, retrying a busy reader up to five times
    nn::Result fn_7100154F70();
    // the figure's character id (ModelInfo's three id bytes)
    unsigned int fn_71001550D0() const;

    // the names below are not the original's
    nn::nfp::DeviceHandle m_devices[9];                    // 0x18 (ListDevices)
    nn::hid::NpadIdType m_npadIds[9];                      // 0x60 (GetNpadId)
    int m_deviceCount;                                     // 0x84
    int m_deviceIndex;                                     // 0x88 the reader used
    nn::os::SystemEvent* m_activateEvents[9];              // 0x90
    nn::os::SystemEvent* m_deactivateEvents[9];            // 0xD8
    nn::os::SystemEvent* m_availabilityChangeEvent;        // 0x120
    nn::nfp::TagInfo m_tagInfo;                            // 0x128
    nn::nfp::ModelInfo m_modelInfo;                        // 0x180
    nn::nfp::CommonInfo m_commonInfo;                      // 0x1C0
    unsigned char pad_200[0x100];
    nn::nfp::DeviceState m_deviceState;                    // 0x300 (when availability changed)
    nn::Result m_result;                                   // 0x304 the failure
    bool m_failed;                                         // 0x308
    bool m_read;                                           // 0x309 a tag was read
    bool m_stopRequested;                                  // 0x30A
    bool m_errorShown;                                     // 0x30B
    int m_state;                                           // 0x30C
    ::mm::threading::Thread* m_thread;                     // 0x310
    ::mm::threading::EventWait m_event;                    // 0x318

private:
    void listDevices();
    void stopThread();
    void finalizeNfp();
    void setFailed(nn::Result result);
};
}  // namespace fw

#endif
