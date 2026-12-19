#ifndef UNIT_71009CCCF0_H
#define UNIT_71009CCCF0_H

#include "unit_71009CB3F0.h"
#include "unit_7100979E10.h"
#include "unit_7100A89490.h"  // AkStatePoolList
#include "unit_7100A02D00.h"  // fn_7100A0E900
#include <math.h>

// A MIDI event (8 bytes; inferred the SDK's AkMidiEvent: a type byte, a channel byte, then a 4-aligned union whose
// note view holds the note and the velocity at +4/+5). The names are not the original's.
struct TUnk_MidiEvent {
    AkUInt8 m_byType;      // +0x0: 0x80 note off, 0x90 note on
    AkUInt8 m_byChan;      // +0x1: 0xFF for none
    AkUInt8 pad_2[0x2];
    AkUInt8 m_byNote;      // +0x4
    AkUInt8 m_byVelocity;  // +0x5
    AkUInt8 pad_6[0x2];
};

// A link of TUnk_9CD6A0's voice list. The names are not the original's.
struct TUnk_9CD6A0Voice {
    TUnk_9CD6A0Voice* m_pNext;  // +0x0
    AkUInt8 pad_8[0x8];
    TUnk_E5BE80* m_pVoice;      // +0x10
};

class TUnk_E58418;

// A play-and-continue action a note holds, with the kind it was given (TUnk_E58418::fn_71009E51B0 adds them). Role
// names, not the original's.
struct TUnk_9CD6A0PlayAction {
    AkUInt32 m_uKind;           // +0x0
    TUnk_E58418* m_pAction;     // +0x8
};

// The voices a note plays (counted, pool 0; destructor fn_71009CD6A0, fn_71009CD910 adds a reference,
// fn_71009CD930 drops one). A manager that drops the note clears m_pNoteLink. The names are not the original's.
class TUnk_9CD6A0 {
public:
    ~TUnk_9CD6A0();
    AkUInt32 fn_71009CD910();
    AkUInt32 fn_71009CD930();

    AkInt32 m_iRef;                // +0x0
    AkUInt8 pad_4[0x14];
    TUnk_9CD990* m_pNoteLink;      // +0x18 (role unproven)
    AkUInt8 pad_20[0x28];
    TUnk_9CD6A0Voice* m_pVoices;   // +0x48
    AkUInt8 pad_50[0x20];
    // +0x70: the play-and-continue actions holding the note (the destructor empties it; 0x18-byte items).
    AkStatePoolList<TUnk_9CD6A0PlayAction> m_actions;
    // +0x98: the MIDI target a play keys on (TUnk_97A5F0Params::fn_7100A45D40 returns it for a MIDI play; inferred
    // the SDK's AkPBIParams::GetMidiTargetID reading the note's target id; role unproven)
    AkUInt32 m_uMidiTargetID;
};

// A note a MIDI manager plays (no table; counted, pool 0; constructor fn_71009CD990, destructor fn_71009CDA00,
// fn_71009CDA90 drops a reference). Inferred the SDK's MIDI note state. The names are not the original's.
class TUnk_9CD990 {
public:
    TUnk_9CD990(TUnk_E57C70* in_pCtx, TUnk_A4BE10* in_pNode);
    ~TUnk_9CD990();
    AkUInt32 fn_71009CDA90();
    // A playing note-on turns into its note-off (state 1 -> 2); true when it did.
    bool fn_71009CE600();
    // Stops every voice of the note (TUnk_E5BE80::fn_7100A42E70 with kind 4, after clearing its pending offset).
    void fn_71009CE900();
    // For each voice of the note (TUnk_9CD6A0 +0x48 list): TUnk_E5BE80::fn_7100A42F80 with kind 4; then each item of
    // the +0x70 list to the audio manager's fn_71009E2200 (pause role, inferred from TUnk_E57CC8::fn_71009CC8C0).
    // in_uOffset is unused here; the callers pass 0 (w1 = 0 at both call sites, as for fn_71009CEA00).
    void fn_71009CE960(AkUInt32 in_uOffset);
    // The same walk with TUnk_E5BE80::fn_7100A43020 (in_uOffset stored in the voice's m_uSeekPosition first) and
    // fn_71009E30C0 (resume role, inferred).
    void fn_71009CEA00(AkUInt32 in_uOffset);

    TUnk_9CD990* m_pNext;     // +0x0: TUnk_E57CC8's note list
    AkInt32 m_iRef;           // +0x8
    TUnk_9CD6A0* m_pVoices;   // +0x10
    TUnk_E57C70* m_pCtx;      // +0x18: a reference is held
    TUnk_A4BE10* m_pNode;     // +0x20: a reference is held
    TUnk_MidiEvent m_event;   // +0x28
    AkUInt8 pad_30[0x8];
    AkUInt8 m_bNoteOnPending : 1;  // +0x38 bit 0: cleared when the note-on turns into its note-off (role unproven)
    AkUInt8 m_eState : 2;     // +0x38 bits 1-2: 1 playing, 2 released (role unproven)
    AkUInt8 m_bHeld : 1;      // +0x38 bit 3: cleared by the constructor (role unproven)
};

struct TUnk_97A5F0Params;  // unit_71009743E0.h
// Plays in_pNode for in_rParams (0xD8 bytes between TUnk_9CD990's members, not written; free: its first argument is
// the node, not a note): a note-on with a velocity first goes to the node's fn_7100A49B60, then fn_7100A4B0A0 and,
// when that answers AK_Success, the node's slot 87 (3 counts as AK_Success). The layer context's fn_7100A237C0 ends in
// it. Role unproven.
AKRESULT fn_71009CE810(TUnk_A4BE10* in_pNode, TUnk_97A5F0Params& in_rParams);

// The play position of a TUnk_E57D08 (fn_71009CF380 reads it, fn_71009CF3C0 seeks back to it). The names are not the
// original's.
struct TUnk_E57D08Position {
    AkUInt32 m_uEventIndex;  // +0x0: events read since the start of the track
    AkUInt32 m_uNextTick;    // +0x4
    AkUInt32 m_uTick;        // +0x8
    float m_fTickFrac;       // +0xC
};

// The track a TUnk_E57D08 reads (0x30 bytes: the reader's tempo follows at +0x50). The names are not the original's.
struct TUnk_E57D08Track {
    TUnk_E57D08Track() : m_byRunningStatus(0), m_pStart(NULL), m_pEnd(NULL), m_pCursor(NULL), m_uDelta(0) {}

    // Back to the first event (inlined in fn_71009CECB0 and fn_71009CF020); false when it is unreadable.
    bool Rewind() {
        m_byRunningStatus = 0;
        m_uDelta = 0xFFFFFFFF;
        m_pCursor = m_pStart;
        if (!m_pCursor)
            return true;
        if (!ReadDelta())
            return false;
        if (m_pCursor >= m_pEnd)
            return false;
        ReadEvent();
        return true;
    }
    // Reads a MIDI variable-length delta time (at most 4 bytes) at the cursor; false when it is longer.
    bool ReadDelta() {
        m_uDelta = 0;
        for (AkUInt32 i = 0; i < 4; ++i) {
            AkUInt8 byte = *m_pCursor++;
            m_uDelta |= byte & 0x7F;
            if (!(byte & 0x80))
                return true;
            m_uDelta <<= 7;
        }
        m_uDelta = 0xFFFFFFFF;
        return false;
    }
    // Copies the event at the cursor (up to 6 bytes, zero-filled); a data byte at the cursor takes the running status.
    void ReadEvent() {
        memset(m_event, 0, sizeof(m_event));
        AkUInt8* pDest = m_event;
        AkUInt32 uMaxSize = sizeof(m_event);
        if (m_byRunningStatus && !(*m_pCursor & 0x80)) {
            pDest = &m_event[1];
            uMaxSize = sizeof(m_event) - 1;
            m_event[0] = m_byRunningStatus;
        }
        AkUInt8 uSize = m_pCursor + uMaxSize <= m_pEnd ? uMaxSize : (AkUInt8)(m_pEnd - m_pCursor);
        memcpy(pDest, m_pCursor, uSize);
    }
    // Whether a status byte is a channel message (0x80..0xEF).
    static bool IsChannelStatus(AkUInt8 in_uStatus) { return in_uStatus >= 0x80 && in_uStatus < 0xF0; }
    // The size in the track of the sysex or meta event at the cursor (its status, its type for a meta event, the
    // variable-length size they hold, the data); 0xFFFFFFFF when it is unreadable.
    AkUInt32 GetSysExSize() const {
        const AkUInt8* pLen;
        if (m_event[0] == 0xF0 || m_event[0] == 0xF7)
            pLen = &m_event[1];
        else if (m_event[0] == 0xFF)
            pLen = &m_event[2];
        else
            return 0xFFFFFFFF;
        AkUInt32 uLen = 0;
        for (AkUInt32 i = 0; i < 4; ++i) {
            AkUInt8 byte = *pLen++;
            uLen = (uLen << 7) | (byte & 0x7F);
            if (!(byte & 0x80))
                return uLen + (AkUInt32)(pLen - m_event);
        }
        return 0xFFFFFFFF;
    }
    // Past the end: no cursor, no event, no delta time.
    void Close() {
        m_pCursor = NULL;
        m_byRunningStatus = 0;
        memset(m_event, 0, sizeof(m_event));
        m_uDelta = 0xFFFFFFFF;
    }
    // Moves to the next event (inlined in fn_71009CF020); false, and closed, past the end or when it is unreadable.
    AkForceInline bool NextEvent() {
        AkUInt8 uStatus = m_event[0];
        AkUInt8* pNext;
        if (IsChannelStatus(uStatus)) {
            // A control change with a data byte past 0x7F is unreadable.
            if ((uStatus & 0xF0) == 0xB0 && (m_event[1] & 0x80)) {
                Close();
                return false;
            }
            bool bRunning = !(*m_pCursor & 0x80);  // the event ran on the running status
            pNext = m_pCursor + ((uStatus & 0xE0) == 0xC0 ? 2 : 3) - bRunning;
            if (pNext > m_pEnd) {
                Close();
                return false;
            }
            m_byRunningStatus = uStatus;
        } else {
            AkUInt32 uSize = GetSysExSize();
            pNext = m_pCursor + uSize;
            if (uSize == 0xFFFFFFFF || pNext > m_pEnd) {
                Close();
                return false;
            }
            m_byRunningStatus = 0;
        }
        m_pCursor = pNext;
        if (m_pCursor == m_pEnd || !ReadDelta() || m_pCursor >= m_pEnd) {
            Close();
            return false;
        }
        ReadEvent();
        return true;
    }

    AkUInt8 m_bEnded;           // +0x00: cleared when the track is set (role unproven)
    AkUInt8* m_pStart;          // +0x08
    AkUInt8* m_pEnd;            // +0x10
    AkUInt8* m_pCursor;         // +0x18: NULL past the end
    AkUInt32 m_uDelta;          // +0x20: the delta time of the event at the cursor
    AkUInt8 m_event[6];         // +0x24: the event at the cursor (status byte first)
    AkUInt8 m_byRunningStatus;  // +0x2A
};

// A MIDI event fn_71009CF440 queues (0x20 bytes, pool 0): the event, when it falls in the elapsed time, its index in
// the track. The names are not the original's.
struct TUnk_MidiEventItem {
    TUnk_MidiEventItem() : m_fOffsetMs(0.0f), m_uEventIndex(0), m_pNext(NULL) {}

    TUnk_MidiEvent m_event;          // +0x0
    AkUInt8 pad_8[0x4];
    float m_fOffsetMs;               // +0xC: from the start of the elapsed time
    AkUInt32 m_uEventIndex;          // +0x10
    TUnk_MidiEventItem* m_pNext;     // +0x18
};

// The queue fn_71009CF440 fills (last, then first: inferred the SDK's AkListBare with its last policy first). The
// name is not the original's.
struct TUnk_MidiEventList {
    void AddLast(TUnk_MidiEventItem* in_pItem) {
        in_pItem->m_pNext = NULL;
        if (m_pFirst == NULL)
            m_pFirst = in_pItem;
        else
            m_pLast->m_pNext = in_pItem;
        m_pLast = in_pItem;
    }

    TUnk_MidiEventItem* m_pLast;   // +0x0
    TUnk_MidiEventItem* m_pFirst;  // +0x8
};

// table 0x7100E57D08: a MIDI reader the clip context holds (constructor fn_71009CEAB0; destructor fn_71009CEB00, empty;
// deleting destructor fn_71009CEB10). 0x70 bytes. Its media is a "MIDI" container (fn_7100A0E900) whose data holds the
// big-endian ticks per quarter note (u16), the tempo (float, unaligned) and one track of delta-timed MIDI events.
// The names are not the original's.
class TUnk_E57D08 {
public:
    TUnk_E57D08();
    virtual ~TUnk_E57D08();

    // Opens the media (1 AK_Success, 2 AK_Fail; the media is dropped on failure).
    AKRESULT fn_71009CEB40(AkUInt8* in_pData, AkUInt32 in_uSize);
    // Rewinds to the first event; false when the first event is unreadable.
    bool fn_71009CECB0();
    // Moves the reader onto a copy of its media (the pointers into it keep their offsets).
    void fn_71009CEE00(AkUInt8* in_pData, AkUInt32 in_uSize);
    // Sets the tempo (0 keeps the current one) and recomputes the tick durations.
    void fn_71009CEEC0(float in_fTempo);
    void fn_71009CEF10(bool in_bLoop);
    // Rewinds, then advances by in_fElapsedMs: 1 when an event is due within it, 2 when none is.
    AkUInt32 fn_71009CEF40(float in_fElapsedMs);
    // Reads the next event (the track restarts when m_bLoop is set); false at the end of the track.
    bool fn_71009CF020();
    void fn_71009CF370();
    // Advances by in_fElapsedMs and queues the channel events that fall in it (pool 0 items).
    void fn_71009CF440(float in_fElapsedMs, TUnk_MidiEventList& io_events);
    // Reads up to the next channel event: true with it, false at the end of the track; out_uEventIndex is its index.
    bool fn_71009CF5A0(TUnk_MidiEvent& out_event, AkUInt32& out_uEventIndex);
    void fn_71009CF380(TUnk_E57D08Position& out_pos) const;
    void fn_71009CF3C0(const TUnk_E57D08Position& in_pos);

    // The channel event at the cursor (a note-on without velocity turns into a note-off); false when there is none.
    bool GetEvent(TUnk_MidiEvent& out_event) const {
        if (m_bReady && m_track.m_pCursor && TUnk_E57D08Track::IsChannelStatus(m_track.m_event[0])) {
            out_event.m_byType = m_track.m_event[0] & 0xF0;
            out_event.m_byChan = m_track.m_event[0] & 0x0F;
            out_event.m_byNote = m_track.m_event[1];
            out_event.m_byVelocity = m_track.m_event[2];
            if (out_event.m_byType == 0x90 && out_event.m_byVelocity == 0)
                out_event.m_byType = 0x80;
            return true;
        }
        return false;
    }
    // Whether events remain: a cursor in the track, or a looping track.
    bool IsPlaying() const { return m_track.m_pCursor != NULL || m_bLoop; }
    void UpdateTickDurations() {
        float fTicksPerMinute = m_fTempo * m_uDivision;
        m_fMsPerTick = 60000.0f / fTicksPerMinute;
        m_fTicksPerMs = fTicksPerMinute / 60000.0f;
    }

    AkUInt8* m_pData;           // +0x08
    AkUInt32 m_uDataSize;       // +0x10
    AkUInt32 m_uFormat;         // +0x14: cleared with the header (role unproven)
    AkUInt32 m_uNumTracks;      // +0x18: cleared with the header (role unproven)
    AkUInt32 m_uDivision;       // +0x1C: ticks per quarter note
    TUnk_E57D08Track m_track;   // +0x20
    float m_fTempo;             // +0x50: beats per minute
    float m_fMsPerTick;         // +0x54
    float m_fTicksPerMs;        // +0x58
    TUnk_E57D08Position m_pos;  // +0x5C
    AkUInt8 m_bHeaderRead : 1;  // +0x6C bit 0
    AkUInt8 m_bReady : 1;       // +0x6C bit 1: the header is valid and the first event readable
    AkUInt8 m_bLoop : 1;        // +0x6C bit 2: set by the constructor
};

class TUnk_9EB7D0;

// table 0x7100E57CE8: a MIDI manager (constructor fn_71009CCCF0, destructor fn_71009CCD30 = the base's).
class TUnk_E57CE8 : public TUnk_E57CC8 {
public:
    TUnk_E57CE8();
    ~TUnk_E57CE8();
    void fn_71009CCF80(TUnk_9CB180List* io_pList, TUnk_9CB180Item* in_pItem) override;
    // Unlinks every context and stops it now (the clip context's fn_710097B590(-1)); the music engine's term
    // (fn_710096F600) calls it.
    void fn_71009CCE40();
    // Stops now (the clip context's TUnk_E54098 slot 0, fn_710097B7C0(-1)) every context whose media comes from the
    // loaded bank in_pSlot (fn_71009CD520) / holds in_pData (fn_71009CD5E0); with in_bReload, only those that cannot
    // take their media again (TUnk_E57AD0::fn_71009C9EA0). Callers fn_7100970840 / fn_71009708C0 (the music engine).
    void fn_71009CD520(TUnk_9EB7D0* in_pSlot, bool in_bReload);
    void fn_71009CD5E0(const AkUInt8* in_pData, bool in_bReload);
    // Collects every context's due events for in_uFrame (TUnk_E57AD0::fn_71009CA5E0), divides their frames by in_fRate
    // (rounded half away from zero) and plays them (fn_71009CB5C0). Caller fn_7100972160 (the music engine; role of
    // in_fRate unproven).
    void fn_71009CCEA0(AkReal32 in_fRate, AkUInt32 in_uFrame);
};

// whether the sound engine is initialized (reads g_bInitialized) (inferred AK::SoundEngine::IsInitialized;
// fw::SoundLibrary::fn_71007289A0 updates nothing before)
bool fn_71009CF670();
// Sets g_uParamMode, calling fn_7100A99C80 first when the mode changes (caller fn_71009EF140; role unproven).
void fn_71009CF680(AkUInt32 in_uMode);

#endif
