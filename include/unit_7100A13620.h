#ifndef UNIT_7100A13620_H
#define UNIT_7100A13620_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710097EF80.h"
#include "unit_7100A48490.h"

// Wwise (Audiokinetic) 2024.1 switch watchers, no symbols or RTTI: known by their tables only, the names are not the
// original's.

// table 0x7100E5ACA8: an object that watches switch groups for one key (0x48 bytes; lead, inferred: the SDK's
// CAkSwitchAware). Two slots and no destructor slot: its destructor (fn_7100A16A60) is not virtual. It registers each
// group of m_args with the switch manager (fn_7100A16B00) and unregisters them all (fn_7100A16EE0, and again in the
// destructor, which then frees the array). Its only derived class seen is TUnk_E56D68 (unit_710098CF00).
class TUnk_E5ACA8 {
public:
    TUnk_E5ACA8() {
        m_rtpcKey.m_pGameObj = 0;
        m_rtpcKey.m_playingID = 0;
        m_rtpcKey.m_uTarget = 0;
        m_rtpcKey.m_uChannel = 0xFF;
        m_rtpcKey.m_uNote = 0xFF;
        m_rtpcKey.m_pVoice = 0;
    }
    ~TUnk_E5ACA8();  // fn_7100A16A60: restores its table, unregisters the groups, frees the array

    // slot 0: the key it registers with (the linker kept one copy of this body: TUnk_E5BF98's slot 0, fn_710097BC90)
    virtual TUnk_SwitchRtpcKey* fn_710097BC90() { return &m_rtpcKey; }
    // slot 1 (pure; named after TUnk_E56D68's overrider): a new switch value (*in_pValue) for a watched group, called
    // by the switch manager as TUnk_E55D20's slot 1 (types of the first three arguments unproven).
    virtual void fn_7100990710(TUnk_SwitchRtpcKey* in_pKey, AkUInt32 in_uB, AkUInt32 in_uC,
                               const AkUInt32* in_pValue) = 0;

    void fn_7100A16B00(TUnk_SwitchArg in_arg);  // registers one group (adds it to m_args)
    void fn_7100A16EE0();                       // unregisters every group of m_args and empties it

protected:
    TUnk_SwitchRtpcKey m_rtpcKey;         // +0x8
    AkNodeArray<TUnk_SwitchArg> m_args;  // +0x38: the groups it registered
};

#endif
