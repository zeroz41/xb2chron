#ifndef UNIT_7100A13620_H
#define UNIT_7100A13620_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100A48490.h"

// Wwise (Audiokinetic) 2024.1 switch watchers, no symbols or RTTI: known by their tables only, the names are not the
// original's.

class TUnk_A70410;
class SpatialComponentBase;  // unit_7100A70AE0.h

// Deletes the component in a game object's slot (pool 4) and empties the slot (fn_7100A13660; the spatial-audio code
// calls it with the slots at +0x40 / +0x48 of TUnk_A70410; role inferred).
void fn_7100A13660(SpatialComponentBase*& io_pComponent);
// One switch argument of TUnk_E55600 (8 bytes): a group id and its kind (8 when the node has none at that depth).
// Role names, not the original's (lead: the SDK's AkSwitchGroupKey / AkGroupType pair). Defined here (not with
// TUnk_E55600 in unit_7100979E10.h) because TUnk_E5BF98's entries hold one by value.
struct TUnk_SwitchArg {
    AkUInt32 m_groupID;
    AkUInt8 m_eGroupType;
};

// One level of a nested key (lead, inferred: the SDK's nested AkRTPCKey levels): a field on its own 8 bytes, then the
// rest of the key. A level is "any" at its wildcard, 0, or 0xFF for the 8-bit levels (the channel and note levels of
// TUnk_E5B5A0's tree: fn_7100A2F5C0 retries a missed note with 0xFF, the object level with 0). Each level of that tree
// is given the rest of the key (fn_7100A2C100 passes key+8 to fn_7100A2F220, and so on). Role names, not the original's.
template <typename T>
inline T TUnk_E5B5A0WildcardKey() {
    return 0;
}
template <>
inline AkUInt8 TUnk_E5B5A0WildcardKey<AkUInt8>() {
    return 0xFF;
}

template <typename T, typename TNext>
struct TUnk_E5B5A0Key {
    // Whether this level and every one after it is at its wildcard.
    bool IsAny() const { return m_key == TUnk_E5B5A0WildcardKey<T>() && m_next.IsAny(); }
    // Puts this level and every one after it at its wildcard.
    void SetAny() {
        m_key = TUnk_E5B5A0WildcardKey<T>();
        m_next.SetAny();
    }

    T m_key = TUnk_E5B5A0WildcardKey<T>();
    TNext m_next;
};

// The last level of a nested key.
template <typename T>
struct TUnk_E5B5A0LeafKey {
    bool IsAny() const { return m_key == TUnk_E5B5A0WildcardKey<T>(); }
    void SetAny() { m_key = TUnk_E5B5A0WildcardKey<T>(); }

    T m_key = TUnk_E5B5A0WildcardKey<T>();
};

// The game-object key a monitor registers with (0x30 bytes: object, playing id, MIDI target id, channel and note, then
// a voice; lead: the SDK's AkRTPCKey, whose accessors read the nested levels). Each field sits on its own 8 bytes (the
// monitor's deleting destructor frees 0x50 bytes; fn_710097F5A0 writes +0x18/+0x20/+0x28/+0x30/+0x38/+0x40 of the
// monitor). The defaults (0, 0, 0, 0xFF, 0xFF, null) are the levels' wildcards: TUnk_E5ACA8's implicit constructor
// sets them. Role names, not the original's.
struct TUnk_SwitchRtpcKey
    : TUnk_E5B5A0Key<TUnk_A70410*,                         // the game object
                     TUnk_E5B5A0Key<AkUInt32,              // the playing id
                                    TUnk_E5B5A0Key<AkUInt32,  // the MIDI target id
                                                   TUnk_E5B5A0Key<AkUInt8,  // the channel
                                                                  TUnk_E5B5A0Key<AkUInt8,  // the note
                                                                                 TUnk_E5B5A0LeafKey<void*> > > > > > {  // the voice
    // the game object, reference counted by the switch watchers
    TUnk_A70410*& GameObj() { return m_key; }
    TUnk_A70410* GameObj() const { return m_key; }
    AkUInt32& PlayingID() { return m_next.m_key; }
    AkUInt32& Target() { return m_next.m_next.m_key; }
    AkUInt8& Channel() { return m_next.m_next.m_next.m_key; }
    AkUInt8& Note() { return m_next.m_next.m_next.m_next.m_key; }
    void*& Voice() { return m_next.m_next.m_next.m_next.m_next.m_key; }
};

// table 0x7100E5ACA8: an object that watches switch groups for one key (0x48 bytes; lead, inferred: the SDK's
// CAkSwitchAware). Two slots and no destructor slot: its destructor (fn_7100A16A60) is not virtual. It registers each
// group of m_args with the switch manager (fn_7100A16B00) and unregisters them all (fn_7100A16EE0, and again in the
// destructor, which then frees the array). Its only derived class seen is TUnk_E56D68 (unit_710098CF00).
class TUnk_E5ACA8 {
public:
    // The constructor is the implicit one (the key's defaults, the empty array): TUnk_E5BF98's constructor
    // value-initializes this base, which zeroes +0x8..+0x48 before those stores (fn_7100A47060); TUnk_E56D68's
    // default-initializes it (the field stores only).
    TUnk_E5ACA8() = default;
    ~TUnk_E5ACA8();  // fn_7100A16A60: restores its table, unregisters the groups, frees the array

    // slot 0: the key it registers with (the linker kept one copy of this body: TUnk_E5BF98's slot 0, fn_710097BC90)
    virtual TUnk_SwitchRtpcKey* fn_710097BC90() { return &m_rtpcKey; }
    // slot 1 (pure; named after TUnk_E56D68's overrider): a new switch value (*in_pValue) for a watched group, called
    // by the switch manager as TUnk_E55D20's slot 1 (types of the first three arguments unproven).
    virtual void fn_7100990710(TUnk_SwitchRtpcKey* in_pKey, AkUInt32 in_uB, AkUInt32 in_uC,
                               const AkUInt32* in_pValue) = 0;

    void fn_7100A16B00(TUnk_SwitchArg in_arg);  // registers one group (adds it to m_args)
    void fn_7100A16EE0();                       // unregisters every group of m_args and empties it
    // Unregisters one group (TUnk_SwitchMgr::fn_7100A14860) when m_args has it, and takes it out of m_args (binary
    // search on the 40-bit group; unit_7100A13620). Its callers drop the last entry that used the group first.
    void fn_7100A16DE0(TUnk_SwitchArg in_arg);

public:  // the node root and the voice code read the key of a listed context (unit_7100A4D340, unit_7100ACD620)
    TUnk_SwitchRtpcKey m_rtpcKey;         // +0x8
    AkNodeArray<TUnk_SwitchArg> m_args;  // +0x38: the groups it registered
};

#endif
