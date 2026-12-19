#ifndef CLASSES_ML_DEVPADNX_H
#define CLASSES_ML_DEVPADNX_H

#include <stddef.h>
#include <string.h>

#include "classes/ml/DevPad.h"
#include "ml/WorkUtil.h"
#include "mm/mtl/Delegate.h"
#include "mm/mtl/FixedArray.h"
#include "mm/mtl/UniquePtr.h"
#include "nn/hid.h"

#include "ml/PadVibrationInfo.h"

namespace ml {
// table 0x7100B76678
class DevPadNx : public ::ml::DevPad {
public:
    // the Nx pad state the getters read (named by the symbols; layout from DevPadNx's getters, field names are not
    // the original's)
    class Impl {
    public:
        // 0x7100B91D00 (DevPadNx's constructor calls it)
        Impl();
        // one vibration device of a pad (initializeVibration fills it; the names are not the original's): the SDK's
        // handle and info, a value reset to 0, the resting vibration value
        struct VibDevice {
            nn::hid::VibrationDeviceHandle m_handle;  // 0x00
            nn::hid::VibrationDeviceInfo m_info;      // 0x04
            int pad_c;                                // 0x0C (initializeVibration clears it)
            nn::hid::VibrationValue m_value;          // 0x10
        };
        // a vibration player that runs its file at a rate (no symbol names it, so the name is not the original's; vtable
        // lbl_7100E63740, which its inline constructor installs; slots: the SDK player's destructor,
        // fn_7100BA2340 (deleting destructor), fn_7100BA2380 (OnNextSampleRequired); the fields' names are not the
        // original's)
        class RatePlayer : public nn::hid::VibrationPlayer {
        public:
            RatePlayer() : m_rate(1.0f), m_time(0.0f) {}
            // fn_7100BA2380: steps the SDK player once per whole sample the rate has accumulated
            virtual void OnNextSampleRequired(
                nn::hid::VibrationValue* pValue,
                nn::util::IntrusiveList<nn::hid::VibrationNodeConnection,
                                        nn::util::IntrusiveListBaseNodeTraits<nn::hid::VibrationNodeConnection,
                                                                              nn::hid::VibrationNodeConnection> >*
                    pInputConnections) {
                m_time += m_rate;
                while (m_time >= 1.0f) {
                    VibrationPlayer::OnNextSampleRequired(pValue, pInputConnections);
                    m_time -= 1.0f;
                }
            }

            float m_rate;  // 0xD0 (playVibration sets the info's rate, at least 0)
            float m_time;  // 0xD4
        };
        // one vibration of a pad: a player per vibration id and the connection that scales it (the names are not the
        // original's)
        struct VibEntry {
            // inline: PadData's constructor (fn_7100BA2260) builds the 256 entries in a loop
            VibEntry() : m_loop(false) {}

            bool m_loop;                                  // 0x00 (playVibration's loop for an info without interval)
            RatePlayer m_player;                          // 0x08
            nn::hid::VibrationNodeConnection m_connect;   // 0xE0
        };
        // one pad's state (0x119E0 bytes: FixedArray<PadData, 5> steps by it; fn_7100BA2260 is its constructor)
        struct PadData {
            // fn_7100BA2260 (out of line: DevPadNx::Impl's constructor calls it per pad): the input and the wired
            // state cleared, the vibration reset to PadVibrationInfo(0), the vibration nodes and entries built
            PadData()
                : m_btn(0), m_alx(0.0f), m_aly(0.0f), m_arx(0.0f), m_ary(0.0f), m_connect(false), m_wired(0),
                  m_style(0), m_vibDeviceCount(0), m_vibValue(0), m_vibOn(false), m_vibInit(false) {}

            unsigned int m_btn;        // 0x0 (getLocalBtn)
            float m_alx;               // 0x4 (getLocalALX)
            float m_aly;               // 0x8 (getLocalALY)
            float m_arx;               // 0xC (getLocalARX)
            float m_ary;               // 0x10 (getLocalARY)
            bool m_connect;            // 0x14 (isLocalConnect)
            // the wired bits of the npad attributes updateTpad last saw (IsWired, or IsLeftWired | IsRightWired << 1
            // for a dual pair); a change on a connected pad stops and resets it (role unproven; Switch 2 only)
            unsigned char m_wired;     // 0x15
            unsigned char pad_16[2];
            int m_style;               // 0x18 (getLocalStyle)
            // the vibration devices initializeVibration found (GetVibrationDeviceHandles' count; the names are not
            // the original's)
            int m_vibDeviceCount;      // 0x1C
            VibDevice m_vibDevices[2];  // 0x20
            // the vibration playVibration last started (stopVibration resets it to PadVibrationInfo(0)), a value
            // both set to 0, two flags (playing, devices set up: initializeVibration sets it once) (the names are not
            // the original's)
            PadVibrationInfo m_vibInfo;  // 0x60
            int m_vibValue;              // 0x80
            bool m_vibOn;                // 0x84
            bool m_vibInit;              // 0x85
            unsigned char pad_86[2];
            // the vibration nodes (the constructor builds them in this order; the names are not the original's): the
            // two targets initializeVibration gives the left and right device, a mixer, the two connections
            // playVibration scales per side, one entry per vibration id
            nn::hid::VibrationTarget m_vibTarget0;  // 0x88
            nn::hid::VibrationTarget m_vibTarget1;  // 0xD8
            nn::hid::VibrationMixer m_vibMixer;     // 0x128
            nn::hid::VibrationNodeConnection m_vibConnect0;  // 0x170
            nn::hid::VibrationNodeConnection m_vibConnect1;  // 0x1A8
            mm::mtl::FixedArray<VibEntry, 256> m_vibEntries;  // 0x1E0
        };
        // a loaded vibration file (loadLocalVibration copies the file into m_data; the names are not the original's)
        struct VibFile {
            // inline: DevPadNx::Impl's constructor builds the 256 files in a loop (stateFinalize resets them alike)
            VibFile() : m_data(nullptr), m_size(0), m_id(-1) {}

            void* m_data;               // 0x00
            unsigned long m_size;       // 0x08
            unsigned int m_id;          // 0x10
        };

        // the state a getter reads for a pad: the user-selected pad's own entry for its id, pad 4 the selected
        // entry, an unknown pad the empty one (the name is not the original's)
        const PadData& getPadData(int pad) const {
            if (m_selectPadId == pad) {
                return m_selectPad;
            }
            if (pad == 4) {
                return getUserSelectPad();
            }
            return getPad(pad, pad < 5);
        }
        PadData& getPadData(int pad) {
            if (m_selectPadId == pad) {
                return m_selectPad;
            }
            if (pad == 4) {
                return getUserSelectPad();
            }
            return getPad(pad, pad < 5);
        }
        // the pad the user selected, the empty one without (the name is not the original's)
        const PadData& getUserSelectPad() const {
            if (m_userSelect >= 0) {
                return m_pads[m_userSelect];
            }
            return m_emptyPad;
        }
        PadData& getUserSelectPad() {
            if (m_userSelect >= 0) {
                return m_pads[m_userSelect];
            }
            return m_emptyPad;
        }
        PadData& getPad(int index, bool valid) {
            return valid ? m_pads[index] : m_emptyPad;
        }
        // the entry at index when valid, else the empty one (the original computes both before choosing; the name
        // is not the original's)
        const PadData& getPad(int index, bool valid) const {
            return valid ? m_pads[index] : m_emptyPad;
        }
        // getLocalUserSelectPadID's value: 4 when the selected controller is the selected entry (the name is not
        // the original's)
        int getUserSelectPadID() const {
            int id = m_userSelectController;
            return id == m_userSelect ? 4 : id;
        }
        // setUserSelectControllerID's work: the index of the controller with this id, -1 for none (the name is not
        // the original's)
        void setUserSelectController(unsigned int id) {
            m_userSelectController = -1;
            for (int i = 0; i < 4; ++i) {
                if (m_npadId[i] == id) {
                    m_userSelectController = i;
                    break;
                }
            }
        }

        // named by the symbols: the pad setup stateInitialize runs first
        void initPad();
        // named by the symbols: the state functions m_state runs (stateInitialize stores stateUpdate), the npad update
        // stateUpdate runs, the release releaseDevice forwards to
        void stateInitialize(float);
        void stateUpdate(float);
        void stateFinalize(float);
        void updateNpad();
        void release();
        // named by the symbols: starts a vibration on a pad's state (playLocalVibration forwards to it)
        void playVibration(PadData&, const PadVibrationInfo&);
        // named by the symbols: stops a connected, vibrating pad's players and silences its connections
        // (stateFinalize and updateNpad call it)
        void stopVibration(PadData& pad);
        // stops the vibration id's playing players on every pad (stopLocalVibration forwards to it; no symbol
        // names it)
        void fn_7100B91940(int id);
        // whether any pad plays the vibration id (false for an id past 255; DevPadNx's slot fn_7100BA0C20
        // forwards to it; no symbol names it)
        bool fn_7100B91A50(unsigned int id);
        // rebuilds a pad's vibration connections from the loaded files (DevPadNx's slot fn_7100BA0C50 passes
        // getPadData's pad; no symbol names it)
        void fn_7100B91B80(PadData& pad);
        // a connected pad whose style changed or that went away, once stopVibration ran: resets the vibration and
        // clears the input up to the connect flag (updateNpad's inline work; the name is not the original's)
        void resetPad(PadData& pad) {
            pad.m_vibInfo = PadVibrationInfo(0);
            pad.m_vibValue = 0;
            pad.m_vibOn = false;
            pad.m_vibInit = false;
            pad.m_style = 0;
            memset(&pad, 0, offsetof(PadData, m_connect) + sizeof(pad.m_connect));
        }

        // the constructor's and release's reset of every pad state of both sets (the wired state and the vibration
        // nodes kept): the input up to the connect flag, the style and the vibration devices cleared, the vibration
        // reset to PadVibrationInfo(0) (the name is not the original's)
        static void clearPad(PadData& pad) {
            memset(&pad, 0, offsetof(PadData, m_connect) + sizeof(pad.m_connect));
            pad.m_style = 0;
            pad.m_vibDeviceCount = 0;
            memset(pad.m_vibDevices, 0, sizeof(pad.m_vibDevices));
            pad.m_vibInfo = PadVibrationInfo(0);
            pad.m_vibValue = 0;
            pad.m_vibOn = false;
            pad.m_vibInit = false;
        }

        // the pad styles initializeVibration sets up (named by its instantiations; their members are not the
        // original's): how many vibration devices it asks for, and the style it asks them for
        struct PadFullKeyState {
            static const int VibrationDeviceCount = 2;
            typedef nn::hid::NpadStyleFullKey Style;
        };
        struct PadHandheldState {
            static const int VibrationDeviceCount = 2;
            typedef nn::hid::NpadStyleHandheld Style;
        };
        struct PadJoyDualState {
            static const int VibrationDeviceCount = 1;
            typedef nn::hid::NpadStyleJoyDual Style;
        };
        // named by the symbols: sets up a pad's vibration devices once (updateNpad calls it for a new or changed pad)
        template <typename T>
        void initializeVibration(unsigned int id, PadData& pad);
        // named by the symbols: reads a pad's input from its npad state (0x71006AC804, 0x71006ACB08, 0x71006ACE0C)
        template <typename T>
        void updateTpad(PadData& pad, const T& state);

        mm::mtl::Delegate<void(float)> m_state;   // 0x0 (updateDevice calls it; the name is not the original's)
        int m_stateId;                              // 0x20 (stateUpdate updates the npads in state 2)
        unsigned int m_npadId[5];                   // 0x24 (updateNpad reads pad i's id at 0x24 + 4i)
        mm::mtl::FixedArray<VibFile, 256> m_players;  // 0x38 (the name is not the original's)
        mm::mtl::FixedArray<PadData, 5> m_pads;     // 0x1838
        // a second set of pad states (the constructor and release reset it like m_pads, the destructor destroys it
        // with the same FixedArray<PadData, 5> destructor fn_7100BA3980; its use is not known)
        mm::mtl::FixedArray<PadData, 5> pad_59998;  // 0x59998
        PadData m_selectPad;                        // 0xB1AF8
        PadData m_emptyPad;                         // 0xC34D8
        int pad_d4eb8;                              // 0xD4EB8 (the constructor clears it)
        int m_padCount;                             // 0xD4EBC (stateFinalize stops the first m_padCount pads; the name is not the original's)
        int m_userSelect;                           // 0xD4EC0
        int m_userSelectController;                 // 0xD4EC4 (setUserSelectControllerID stores the matching index)
        int m_selectPadId;                          // 0xD4EC8
        int m_connectPadCount;                      // 0xD4ECC (getLocalConnectPadCount returns it; the name is not the original's)
        // the gain playVibration gives a handheld pad (style 5) (the constructor sets 1.0; the name is not the
        // original's); DevPadNx's constructor allocates 0xD4ED8 bytes
        float m_handheldGain;                       // 0xD4ED0
    };

    // the key function: its body is empty, the Impl (m_impl) and the bases are destroyed inline
    // ml::DeviceNx::createDevice builds it (Switch 2 keeps it out of line, th_dev_file_nx.cpp)
    DevPadNx(const char* name, WorkObj* parent);
    virtual ~DevPadNx();  // slot 0
    virtual int fn_7100B92430() const;
    virtual bool isLocalConnect(int) const;  // slot 17
    virtual int getLocalStyle(int) const;  // slot 18
    virtual int getLocalUserSelectPadID() const;  // slot 19
    virtual unsigned int getLocalBtn(int) const;  // slot 20
    virtual float getLocalALX(int) const;  // slot 21
    virtual float getLocalALY(int) const;  // slot 22
    virtual float getLocalARX(int) const;  // slot 23
    virtual float getLocalARY(int) const;  // slot 24
    virtual void updateDevice(float);  // slot 25
    virtual bool createDevice();  // slot 26
    virtual void releaseDevice();  // slot 27
    virtual void playLocalVibration(int, ml::PadVibrationInfo const&);  // slot 31
    virtual void stopLocalVibration(int);  // slot 32
    virtual void fn_7100BA0C10(int pad);
    virtual bool fn_7100BA0C20(unsigned int id);
    virtual void loadLocalVibration(unsigned int, void*, unsigned long);  // slot 33
    virtual void fn_7100BA0C50(int pad);
    virtual void fn_7100BA0C60(float gain);

    // named by the symbols: makes the controller with this id the user-selected one (index into Impl's ids)
    static void setUserSelectControllerID(unsigned int);
    // named by the symbols: the number of connected local pads (0 without the device)
    static int getLocalConnectPadCount();

    unsigned char pad_544[4];
    mm::mtl::UniquePtr<Impl> m_impl;  // 0x548 (the name is not the original's)
};

// the vibration node thread (named by the symbols): DevPadNx::Impl::stateInitialize starts it and the periodic timer
// event it waits on, stateFinalize sets the quit flag and waits for it
namespace pad_detail {
extern bool g_IsQuitRequired;
extern nn::os::ThreadType g_thread;
extern nn::os::TimerEventType g_TimerEvent;
extern unsigned char g_ThreadStack1[0x2000];
void VibrationNodeThreadFunction(void*);
}  // namespace pad_detail
}  // namespace ml

#endif
