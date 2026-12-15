#ifndef UNIT_71009E50F0_H
#define UNIT_71009E50F0_H

#include "unit_71009CF7B0.h"  // TUnk_E58508
#include "unit_7100A48490.h"  // TUnk_A4BE10 / TUnk_E54428 (the node an action plays)
#include "unit_7100A90F00.h"  // g_pTransitionManager
#include "unit_71009CCCF0.h"  // TUnk_9CD6A0 (a note), TUnk_MidiEvent
#include "unit_7100A35800.h"  // TUnk_A38D40

// Wwise (Audiokinetic) 2024.1 play actions, no symbols or RTTI: known by their tables only (lbl_7100E58490,
// lbl_7100E58418); the names are not the original's.

// A container path a play keeps (0x44 bytes: a level count, then one 16-bit position per level, up to 32 levels;
// lead, inferred: the SDK's AkCntrHistArray). Role names, not the original's.
struct TUnk_HistArray {
    AkUInt32 m_uArraySize;    // +0x0
    AkUInt16 m_aCntrHist[32]; // +0x4
};

// What the play-and-continue action is given by the playing instance it continues (0x48 bytes: the path, then one bit
// per level telling whether that level continues; lead, inferred: the SDK's PlayHistory). Role names, not the
// original's.
struct TUnk_PlayHistory {
    TUnk_HistArray m_histArray;      // +0x0
    AkUInt32 m_uArrayIsContinuous;   // +0x44: bit n for level n
};

// The fade-back record a continuous play may hand over (lead, inferred: the SDK's continue-list item); only compared
// and stored here. The name is not the original's.
class TUnk_ContinueItem;

// The MIDI event a play-and-continue action is given with its note (12 bytes: the event, then a word; lead, inferred:
// the SDK's AkMidiEventEx). Role names, not the original's.
struct TUnk_PlayMidiEvent {
    TUnk_MidiEvent m_event;  // +0x0
    AkUInt32 m_uExtra;       // +0x8 (role unknown)
};

// table lbl_7100E58490 (0x40 bytes; lead, inferred: CAkActionPlay, type 0x403): plays its target node. Constructor
// fn_71009E5610, destructor fn_71009E5650 (D0 fn_71009E56B0), factory fn_71009E5920 (the action factory
// fn_71009E5A10 calls it).
class TUnk_E58490 : public TUnk_E58508 {
public:
    TUnk_E58490(AkUInt16 in_eActionType);
    virtual ~TUnk_E58490();
    static TUnk_E58490* fn_71009E5920(AkUInt16 in_eActionType);

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;                    // fn_71009E56E0
    // Slot 10 (fn_71009E5970): the fade curve, the two ids below, then marks them read (bit 5 of +0x36).
    AKRESULT fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;
    // Slot 12 (new here): the path the play continues; none for a plain play (fn_71009E5960). The play-and-continue
    // action (fn_71009E50B0) copies its own.
    virtual void fn_71009E5960(TUnk_HistArray& out_rHistArray);

    AkUInt32 m_fileID;  // +0x38 (lead, inferred: the SDK's file id; the name is not the original's)
    AkUInt32 m_bankID;  // +0x3C (lead, inferred: the bank id; the name is not the original's)
};

// table lbl_7100E58418 (0x130 bytes; lead, inferred: CAkActionPlayAndContinue, type 0x503): the play a continuous
// container posts for its next item. Constructor fn_71009E4790, destructor fn_71009E4840 (D0 fn_71009E4A40), its
// factory fn_71009E4A70 and slots 9 / 12 (fn_71009E4AC0, fn_71009E50B0) sit in unit_71009DB180; the setters below in
// this unit. Role names, not the original's.
class TUnk_E58418 : public TUnk_E58490 {
public:
    // fn_71009E4840 (D0 fn_71009E4A40): gives the transitions back, drops the references it holds (not written).
    virtual ~TUnk_E58418();
    // Slot 12 (fn_71009E50B0): its own path (m_playHistory's array).
    void fn_71009E5960(TUnk_HistArray& out_rHistArray) override;
    // Takes a copy of the instance's path (fn_71009E50F0; lead: SetHistory).
    void fn_71009E50F0(const TUnk_PlayHistory& in_rHistory);
    void fn_71009E5130(AkUInt32 in_ePlaybackState);
    // Holds the node that started the play (a reference) and counts the play on it (node slot 39), unless the node's
    // type is 13 (fn_71009E5140; lead: SetInstigator).
    void fn_71009E5140(TUnk_E54428* in_pInstigator);
    void fn_71009E51A0(AkUInt32 in_uSeqID);
    // Keeps the MIDI event and the note; the note gets a reference and lists the action with in_uKind
    // (fn_71009E51B0).
    void fn_71009E51B0(AkUInt32 in_uKind, TUnk_9CD6A0* in_pNote, const TUnk_PlayMidiEvent& in_rEvent);
    // Copies in_rData into the +0x120 array (fn_71009E5280).
    void fn_71009E5280(const TUnk_A38D40& in_rData);
    // True when in_pItem is in the +0x120 array (fn_71009E5290).
    bool fn_71009E5290(TUnk_A38D40Item* in_pItem);
    AkUInt8 fn_71009E52A0();
    void fn_71009E52B0(bool in_bIsFirstPlay);
    // Keeps a fade-back record and its pause count; the delay notice is then not needed (fn_71009E52C0).
    void fn_71009E52C0(TUnk_ContinueItem* in_pFadeBack, AkUInt32 in_uPauseCount);
    void fn_71009E52D0(AkUInt32 in_playTargetID);
    // Forgets the fade-back record if it is in_pFadeBack (fn_71009E52E0; the audio manager runs it on its 0x503
    // actions).
    void fn_71009E52E0(TUnk_ContinueItem* in_pFadeBack);
    // Whether the pending action in_pPending of this play-and-continue action is to break on in_pNode for
    // in_pGameObj (walks the +0x60 context stack; the audio manager's fn_71009E1BE0 and fn_71009E24C0 filter their
    // 0x503 actions by it; role inferred, not written).
    bool fn_71009E5380(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj, AkActionPending* in_pPending);
    void fn_71009E5300();  // the playback state becomes 1
    // Gives the running transition back to the transition manager once it has reached its target (fn_71009E5310).
    void fn_71009E5310();
    // Gives the held pause transition back (when there is a user) and takes in_pTransition in its place, adding
    // in_pUser to its users; in_pUser is kept at m_pTransitionUser (fn_71009E4DF0; lead: SetPauseResumeTransition).
    AKRESULT fn_71009E4DF0(TUnk_A90F80* in_pTransition, TUnk_E5C0D8* in_pUser);
    // The same for the play/stop transition at m_pTransition (fn_71009E4E70; lead: SetPlayStopTransition).
    AKRESULT fn_71009E4E70(TUnk_A90F80* in_pTransition, TUnk_E5C0D8* in_pUser);

    TUnk_A90F80* m_pPauseTransition;  // +0x40: given back by the destructor (role unproven)
    TUnk_A90F80* m_pTransition;       // +0x48 (role unproven)
    AkUInt8 pad_50[0x18];
    TUnk_PlayHistory m_playHistory;   // +0x68
    AkUInt32 m_uSeqID;                // +0xB0 (role unproven)
    AkUInt8 pad_B4[0x4];
    TUnk_ContinueItem* m_pFadeBack;   // +0xB8 (role unproven)
    AkUInt32 m_uPauseCount;           // +0xC0 (role unproven)
    AkUInt32 m_ePlaybackState;        // +0xC4: 1 once fn_71009E5300 ran (role unproven)
    AkUInt32 m_playTargetID;          // +0xC8 (role unproven)
    AkUInt8 m_bNeedNotifyDelay;       // +0xCC: 1 from the constructor (role unproven)
    bool m_bIsFirstPlay;              // +0xCD (role unproven)
    // +0xCE: set once the play no longer counts on the instigator (the destructor skips node slot 40 then); role
    // unproven.
    bool m_bInstigatorUncounted;
    AkUInt8 pad_CF[0x11];
    TUnk_E5C0D8* m_pTransitionUser;   // +0xE0: passed with the transitions given back (role unproven)
    TUnk_E54428* m_pInstigator;       // +0xE8: a reference is held
    // +0xF0: pauses counted on the action itself; the audio manager's fn_71009E3D80 hands them to the pending action
    // it pauses (all but one while it waits, all of them once paused) and clears them on the way (role unproven)
    AkUInt32 m_uActionPauseCount;
    AkUInt8 pad_F4[0x14];
    TUnk_PlayMidiEvent m_midiEvent;   // +0x108: 0xFF channel from the constructor (role unproven)
    AkUInt8 pad_114[0x4];
    TUnk_9CD6A0* m_pMidiNote;         // +0x118: a reference is held (role unproven)
    TUnk_A38D40 m_modData;            // +0x120 (role unproven)
};

#endif
