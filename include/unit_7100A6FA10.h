#ifndef UNIT_7100A6FA10_H
#define UNIT_7100A6FA10_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100A6FA10 with no symbols, no RTTI. The class and member names are not
// the original's: TUnk_<table> after each vtable, slots after their base implementation.

// The SDK's assertion, empty in release builds (inferred AKASSERT). An asserting body is not a trivial one: the
// destructors below keep their vtable store because of it.
#ifndef AKASSERT
#define AKASSERT(Condition) ((void)0)
#endif

class TUnk_9FA300;
class TUnk_A72000;

// A 16-byte media description (copied whole into TUnk_A6F9E0::m_media). The names are not the original's.
struct TUnk_A6FDB0 {
    AkUInt32 m_uId;    // +0x0
    AkUInt32 m_uFile;  // +0x4: 0xFFFFFFFF when none
    AkUInt32 m_uSize;  // +0x8
    AkUInt16 m_bFlag0 : 1;
    AkUInt16 m_bFlag1 : 1;
    AkUInt16 m_eType : 5;       // bits 2-6
    AkUInt16 m_bSet : 1;        // bit 7: the description was given
    AkUInt16 m_bByName : 1;     // bit 8: m_pData is a name (TUnk_A6F9E0)
    AkUInt16 m_bFlag9 : 1;
    AkUInt16 m_bOwnsData : 1;   // bit 10: TUnk_A6F9E0 frees m_pData from pool 0
    AkUInt16 m_bFlag11 : 1;
    AkUInt16 m_uKept : 4;       // bits 12-15: kept by TUnk_A6F9E0's resets
};

// A source description (0x20 bytes; constructor fn_7100A6F9E0 in unit_7100A6F280): the media, its data or name, and
// a key. The names are not the original's.
class TUnk_A6F9E0 {
public:
    TUnk_A6F9E0();  // fn_7100A6F9E0

    // Frees owned data and clears the description (the top four flag bits stay).
    void fn_7100A6FA10();
    // Takes a description with its data pointer and key (the data is not owned).
    void fn_7100A6FDB0(AkUInt32 in_uKey, void* in_pData, const TUnk_A6FDB0& in_media);
    // Clears it to an id of type 2 with no file and no key.
    void fn_7100A6FE30(AkUInt32 in_uId);
    // A copy from pool 0.
    TUnk_A6F9E0* fn_7100A70110();

    TUnk_A6FDB0 m_media;  // +0x0
    void* m_pData;        // +0x10
    AkUInt32 m_uKey;      // +0x18
    AkUInt32 pad_1C;      // copied with the rest (fn_7100A70110 copies 0x20 bytes)
};

// The base of the objects a voice context keeps in m_pVoiceTracker (vtable lbl_7100E5DE88, 0x10 bytes). Slot 0
// attaches it to the context, slot 3 detaches it; slots 6..9 are the questions TUnk_E5E048 counts the answers of.
class TUnk_E5DE88 {
public:
    TUnk_E5DE88() : m_pOwner(NULL) {}

    virtual AKRESULT fn_7100A702A0(TUnk_9FA300* in_pOwner);  // slot 0
    virtual ~TUnk_E5DE88() { AKASSERT(m_pOwner == NULL); }  // D2 fn_7100A70AB0, D0 fn_7100A70A10
    virtual void fn_7100A702B0();                            // slot 3
    virtual void fn_7100A702C0();                            // slot 4
    virtual void fn_7100A702D0(TUnk_A72000* in_pArg);        // slot 5
    virtual bool fn_7100A702E0();                            // slot 6
    virtual bool fn_7100A702F0();                            // slot 7
    virtual bool fn_7100A70300();                            // slot 8
    virtual bool fn_7100A70310();                            // slot 9
    virtual bool fn_7100A70A20() { return false; }           // slot 10
    virtual bool fn_7100A70A30() { return false; }           // slot 11

    // The voice context's tracker object for it, or NULL (TUnk_9FA300's fn_71009FA300 stores it).
    static TUnk_E5DE88* fn_7100A70160(TUnk_9FA300* in_pOwner);

    TUnk_9FA300* m_pOwner;  // +0x8
};

// Made when the game object's tracked entry has the context's key (vtable lbl_7100E5DEF8, 0x10 bytes): holds a
// reference on that entry while attached.
class TUnk_E5DEF8 : public TUnk_E5DE88 {
public:
    virtual AKRESULT fn_7100A702A0(TUnk_9FA300* in_pOwner);  // fn_7100A70860
    virtual void fn_7100A702B0();                            // fn_7100A70890
    virtual bool fn_7100A702E0() { return false; }           // fn_7100A70A50
    virtual bool fn_7100A702F0() { return true; }            // fn_7100A70A60
    virtual bool fn_7100A70300() { return true; }            // fn_7100A70A70
    virtual bool fn_7100A70A20() { return true; }            // fn_7100A70A80
};

// Made when the game object's tracker knows the context's key (vtable lbl_7100E5DF68, 0x10 bytes).
class TUnk_E5DF68 : public TUnk_E5DE88 {
public:
    virtual AKRESULT fn_7100A702A0(TUnk_9FA300* in_pOwner);  // fn_7100A708C0
    virtual void fn_7100A702B0();                            // fn_7100A709A0
    virtual void fn_7100A702D0(TUnk_A72000* in_pArg);        // fn_7100A709F0
    virtual bool fn_7100A70A30() { return true; }            // fn_7100A70AA0

    // The context's key (TUnk_9FA300::fn_71009FAC30), 0 when detached.
    AkUInt32 fn_7100A709E0();
};

// Made for trackable contexts (vtable lbl_7100E5DFD8, 0x20 bytes); TUnk_E5E048 links it (m_pNext), files it under
// m_uKey and caches its slot 6..9 answers.
class TUnk_E5DFD8 : public TUnk_E5DE88 {
public:
    TUnk_E5DFD8() : m_pNext(NULL), m_uKey(0), m_bAnswer6(false), m_bAnswer7(false), m_bAnswer8(false), m_bAnswer9(false) {}

    virtual AKRESULT fn_7100A702A0(TUnk_9FA300* in_pOwner);  // fn_7100A70410
    virtual void fn_7100A702B0();                            // fn_7100A704F0
    virtual void fn_7100A702C0();                            // fn_7100A70530
    virtual void fn_7100A702D0(TUnk_A72000* in_pArg);        // fn_7100A70550
    virtual bool fn_7100A702E0();                            // fn_7100A70670
    virtual bool fn_7100A702F0();                            // fn_7100A706B0
    virtual bool fn_7100A70300();                            // fn_7100A706E0
    virtual bool fn_7100A70310();                            // fn_7100A70710

    AkReal32 fn_7100A70740();
    // The context's m_uTrackKey, 0 when detached.
    AkUInt32 fn_7100A70840();

    TUnk_E5DFD8* m_pNext;  // +0x10
    AkUInt32 m_uKey;       // +0x18
    bool m_bAnswer6;       // +0x1C
    bool m_bAnswer7;       // +0x1D
    bool m_bAnswer8;       // +0x1E
    bool m_bAnswer9;       // +0x1F
};

// Whether voice contexts get tracker objects (lbl_71011CB738; set by fn_7100AD6D00). The name is not the original's.
extern bool g_bVoiceTrackers;
// The SDK's level threshold in dB, -96.3 (lbl_7100E90294; inferred AK's g_fVolumeThresholdDB).
extern AkReal32 g_fVolumeThresholdDB;
// The SDK's linear level threshold, 1/65536 (lbl_7100E90290; inferred AK's g_fVolumeThreshold).
extern AkReal32 g_fVolumeThreshold;

#endif
