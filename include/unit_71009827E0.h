#ifndef UNIT_71009827E0_H
#define UNIT_71009827E0_H

#include "unit_7100979E10.h"
#include "unit_7100A6DF60.h"
#include "unit_7100A6FA10.h"
#include "unit_71009CF7B0.h"
#include "AkAudiolib/Common/AkKeyArray.h"  // AkStateMap

// Wwise (Audiokinetic) 2024.1 node classes of unit_71009827E0 with no symbols or RTTI: known by their tables only
// (TUnk_<table>); the field names are roles, none is the original's.

// A source description of TUnk_E55D50 (0x28 bytes from pool 2, made by fn_71009832C0 / fn_7100983440): the
// description and a value the track hands it (its m_uPrevious, unless the source's key has 0x10 in its upper half).
// The name is not the original's.
struct TUnk_9832C0Source : TUnk_A6F9E0 {
    TUnk_9832C0Source() : m_uTrackValue(0) {}

    AkUInt32 m_uTrackValue;  // +0x20 (role unproven)
};

// An item of TUnk_E55D50's list at +0xF0 (32 bytes): a curve of one kind for one of the track's items (inferred: the
// SDK's AkClipAutomation; TUnk_E56BF8::fn_710098EEE0 looks entries up by id and kind, fn_710098F600 hands the curve's
// value to the voice with the kind). Role names, not the original's.
struct TUnk_E55D50Entry {
    AkUInt32 m_uId;    // +0x0
    AkUInt32 m_eKind;  // +0x4 (0, 1, 2, 3 and 4 seen)
    TUnk_9DA4A0::Curve m_curve;  // +0x8

    // Gives the points back and resets the curve (the destructor).
    void reset() { m_curve.Unset(); }
};

// What TUnk_E55D50 keeps at +0x128: an id and a list (0x20 bytes from pool 2).
// In switch mode (3) the group at +4/+8 is the one the track follows and m_uId its default value (fn_7100990620
// registers with the group and falls back to fn_7100984450's id). Role names, not the original's.
struct TUnk_E55D50Info {
    AkUInt32 m_uId;
    AkUInt32 m_groupID;    // +0x4
    AkUInt8 m_eGroupType;  // +0x8
    AkUInt8 pad_9[0x7];
    // The group as one argument (built from the two fields: the original masks the 8-byte load to 5 bytes).
    TUnk_SwitchArg groupArg() const {
        TUnk_SwitchArg arg;
        arg.m_groupID = m_groupID;
        arg.m_eGroupType = m_eGroupType;
        return arg;
    }
    AkNodeArray<AkUInt32> m_list;
};

// table 0x7100E55D50 (constructor fn_71009828E0, created by fn_7100982BC0 from pool 2, destructor fn_7100982960);
// 0x140 bytes; type id 9 (slot 91; lead, inferred: the layer container's bank type).
class TUnk_E55D50 : public TUnk_E5DA90 {
public:
    TUnk_E55D50();
    ~TUnk_E55D50() override;
    static TUnk_E55D50* fn_7100982BC0();

    void fn_7100A4CC40(TUnk_A4C490Change* io_pChange) override;  // slot 44: fn_7100983B20 (empty)
    void fn_7100A4CC50(TUnk_A4C490Change* io_pChange) override;  // slot 45: fn_7100983B30 (empty)
    AKRESULT fn_71009F7400(TUnk_97A5F0Params& in_rParams) override;  // slot 87: fn_7100983EB0 (0)
    AkUInt32 fn_7100A083C0() override;  // slot 90 (the +0x10 base's slot): 0
    AkUInt32 fn_7100A083D0() override;  // slot 91 (the +0x10 base's slot): 9

    // Adds a source for in_srcID described by in_media with key in_uKey (AK_Success when it has one already);
    // AK_InsufficientMemory when it cannot (inferred: the SDK's CAkMusicTrack::AddSource; called by fn_7100982C00).
    AKRESULT fn_71009832C0(AkUInt32 in_srcID, AkUInt32 in_uKey, TUnk_A6FDB0 in_media);
    // Adds a source for in_srcID cleared to that id (TUnk_A6F9E0::fn_7100A6FE30); AK_InsufficientMemory when it
    // cannot (inferred: the SDK's CAkMusicTrack::AddPluginSource; called by fn_7100982C00).
    AKRESULT fn_7100983440(AkUInt32 in_srcID);
    // The source of a key, null when none has it.
    TUnk_A6F9E0* fn_7100984180(AkUInt32 in_uKey);
    // The next index below m_uCount: random (mode 1) or the one after m_uIndex (mode 2); 0 otherwise.
    AkUInt16 fn_71009841E0();
    // Whether property 0x49 is the node's own, its value (0 without one) and the flag given after it, as
    // TUnk_E54108::fn_7100975AE0 (twin)
    void fn_7100984340(bool& out_bOwn, AkInt32& out_value, bool& out_bExtra);
    // Whether property 0x48 is the node's own and its value (0 without one), as TUnk_E54108::fn_7100975B80 (twin)
    void fn_71009843E0(bool& out_bOwn, AkInt32& out_value);
    // The id of m_pInfo, 0 without one.
    AkUInt32 fn_7100984450();
    TUnk_E55D50Info* info() const { return m_pInfo; }  // inline accessor (role name)
    AkUInt32 mode() const { return m_eMode; }          // inline accessor (role name)
    // A position for in_iPosition over the track's sources (unit_71009827E0, not written; TUnk_E56738's
    // fn_710098BF20 keeps the largest over its tracks and fn_710098C400 calls it; role unproven).
    AkInt32 fn_7100984820(AkInt32 in_iPosition);

private:
    AkStateMap<AkUInt32, TUnk_9832C0Source*> m_sources;  // +0xE0: sources by key
    AkNodeArray<TUnk_E55D50Entry> m_entries;   // +0xF0
    AkUInt32 m_uCount;                         // +0x100
    AkNodeArray<AkUInt32> m_ids;               // +0x108
    AkUInt32 m_uPrevious;                      // +0x118
    AkUInt32 m_eMode;                          // +0x11C: 1 random, 2 in order (fn_71009841E0)
    AkUInt16 m_uIndex;                         // +0x120: 0xFFFF when none
    TUnk_E55D50Info* m_pInfo;                  // +0x128
    // +0x130: flags as TUnk_E54108's at +0x10C (role names, not the original's; the constructor clears bits 0 and 1)
    AkUInt8 m_bOwnProp49 : 1;    // given with property 0x49 (fn_7100984340)
    AkUInt8 m_bOwnProp48 : 1;    // given with property 0x48 (fn_71009843E0)
    AkUInt8 m_bProp49Extra : 1;  // given after property 0x49 (fn_7100984340)
    TUnk_E55D50* m_pChained;                   // +0x138
};

#endif
