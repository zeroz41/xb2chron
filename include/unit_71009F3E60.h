#ifndef UNIT_71009F3E60_H
#define UNIT_71009F3E60_H

// The kinds the bank readers make through AkIndexItem::fn_71009F3FA0 (unit_71009F3E60): each kind's maker and type
// number (its slot 3 answer); for the bank readers TUnk_9F3320::fn_71009F0760 (unit_71009EBA20) also its entry of
// the engine's index (kIndex) and the reading of its bank data (SetInitialValues, inferred the SDK's name). The names are not the original's.
#include "unit_71009CF7B0.h"
#include "unit_7100A02D00.h"
#include "unit_7100A6DF60.h"
#include "unit_7100A61E00.h"
#include "unit_7100A8C4F0.h"
#include "AkAudiolib/Common/TUnk_E5ACF8.h"
#include "unit_71009F6DB0.h"
#include "unit_71009F7060.h"
#include "unit_7100A2B760.h"
#include "unit_7100A89490.h"  // g_akHashPrimes

template <>
struct TUnk_9F3FA0Traits<TUnk_E5A598> {
    static TUnk_E5A598* Create() { return TUnk_E5A598::fn_7100A0DEE0(); }
    static const AkUInt32 kType = 15;
    static const AkUInt32 kIndex = 2;
    static AKRESULT SetInitialValues(TUnk_E5A598* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_7100A0E0A0(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E5D688> {
    static TUnk_E5D688* Create() { return TUnk_E5D688::fn_7100A6E600(); }
    static const AkUInt32 kType = 3;
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E5CEB0> {
    static TUnk_E5CEB0* Create() { return TUnk_E5CEB0::fn_7100A61CA0(); }
    static const AkUInt32 kType = 5;
    static const AkUInt32 kIndex = 0;
    static AKRESULT SetInitialValues(TUnk_E5CEB0* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_7100A612A0(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E5E418> {
    static TUnk_E5E418* Create() { return TUnk_E5E418::fn_7100A8D7E0(); }
    static const AkUInt32 kType = 6;
    static const AkUInt32 kIndex = 0;
    static AKRESULT SetInitialValues(TUnk_E5E418* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_7100A8C7E0(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E5ACF8> {
    static TUnk_E5ACF8* Create() { return TUnk_E5ACF8::fn_7100A25970(); }
    static const AkUInt32 kType = 7;
    static const AkUInt32 kIndex = 0;
    static AKRESULT SetInitialValues(TUnk_E5ACF8* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_7100A24CC0(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E58FB0> {
    static TUnk_E58FB0* Create() { return TUnk_E58FB0::fn_71009F7300(); }
    static const AkUInt32 kType = 4;
    static const AkUInt32 kIndex = 0;
    static AKRESULT SetInitialValues(TUnk_E58FB0* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_71009F7420(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E59408> {
    static TUnk_E59408* Create() { return TUnk_E59408::fn_71009F8180(); }
    static const AkUInt32 kType = 2;
    static const AkUInt32 kIndex = 1;
    static AKRESULT SetInitialValues(TUnk_E59408* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_7100A01780(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_9DA4A0> {
    static TUnk_9DA4A0* Create() { return TUnk_9DA4A0::fn_71009F7630(); }
    static const AkUInt32 kType = 24;
    static const AkUInt32 kIndex = 5;
    static AKRESULT SetInitialValues(TUnk_9DA4A0* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_71009F7AC0(io_pData, io_uSize);
    }
};
// The three modulator kinds share their maker, which takes the kind (0, 1, 2).
template <>
struct TUnk_9F3FA0Traits<TUnk_E5B600> {
    static TUnk_E5B600* Create() { return static_cast<TUnk_E5B600*>(TUnk_E5B5A0::fn_7100A2B9B0(0)); }
    static const AkUInt32 kType = 20;
    static const AkUInt32 kIndex = 6;
    static AKRESULT SetInitialValues(TUnk_E5B600* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_7100A2BB30(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E5B660> {
    static TUnk_E5B660* Create() { return static_cast<TUnk_E5B660*>(TUnk_E5B5A0::fn_7100A2B9B0(1)); }
    static const AkUInt32 kType = 21;
    static const AkUInt32 kIndex = 6;
    static AKRESULT SetInitialValues(TUnk_E5B660* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_7100A2BB30(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E5B6C0> {
    static TUnk_E5B6C0* Create() { return static_cast<TUnk_E5B6C0*>(TUnk_E5B5A0::fn_7100A2B9B0(2)); }
    static const AkUInt32 kType = 22;
    static const AkUInt32 kIndex = 6;
    static AKRESULT SetInitialValues(TUnk_E5B6C0* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_7100A2BB30(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E5A308> {
    static TUnk_E5A308* Create() { return TUnk_E5A308::fn_7100A080F0(); }
    static const AkUInt32 kType = 14;
    static const AkUInt32 kIndex = 8;
    static AKRESULT SetInitialValues(TUnk_E5A308* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_7100A08130(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E5A728> {
    static TUnk_E5A728* Create() { return TUnk_E5A728::fn_7100A10090(); }
    static const AkUInt32 kType = 18;
    static const AkUInt32 kIndex = 10;
    static AKRESULT SetInitialValues(TUnk_E5A728* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_7100A0ECC0(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E5A830> {
    static TUnk_E5A830* Create() { return TUnk_E5A830::fn_7100A102D0(); }
    static const AkUInt32 kType = 19;
    static const AkUInt32 kIndex = 11;
    static AKRESULT SetInitialValues(TUnk_E5A830* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_7100A0ECC0(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E5A980> {
    static TUnk_E5A980* Create() { return TUnk_E5A980::fn_7100A106F0(); }
    static const AkUInt32 kType = 17;
    static const AkUInt32 kIndex = 9;
    static AKRESULT SetInitialValues(TUnk_E5A980* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_7100A0ECC0(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E59980> {
    static TUnk_E59980* Create() { return TUnk_E59980::fn_71009FE520(); }
    static const AkUInt32 kType = 1;
};

#endif
