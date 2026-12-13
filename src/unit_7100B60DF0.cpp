#include "AK/SoundEngine/unit_7100B60DF0.h"

#include "AK/SoundEngine/unit_7100B66060.h"  // TUnk_E61718

// Wwise 2024.1 default stream manager (inferred AkStreamMgr.cpp); see the unit header.

// The current language's name (lbl_71011CE990; the name is not the original's). File-local: the original reaches it
// with a direct adrp/offset store, where the class's statics go through GOT slots.
static char s_currentLanguage[32];

void fn_7100B60DF0() {}

void fn_7100B60E00() {}

TUnk_E1FBA0* fn_7100B60E10() {
    return TUnk_E60C08::s_fileLocationResolver;
}

TUnk_AsyncFileOpenData::~TUnk_AsyncFileOpenData() {
    if (m_streamFileName) {
        fn_710096C3B0(7, m_streamFileName);
        m_streamFileName = nullptr;
    }
}

AK::IAkStreamMgr* fn_7100B60E60(const TUnk_StreamMgrSettings& settings) {
    if (!fn_710096C310()) {
        return nullptr;
    }
    if (g_pStreamMgr == nullptr) {
        s_currentLanguage[0] = '\0';
        AkNew(7, TUnk_E60C08());
    }
    return g_pStreamMgr;
}

void fn_7100B60ED0(TUnk_StreamMgrSettings& settings) {}

void fn_7100B60F30(TUnk_E1FBA0* resolver) {
    TUnk_E60C08::s_fileLocationResolver = resolver;
}

AKRESULT fn_7100B61200(AkDeviceID deviceId) {
    return static_cast<TUnk_E60C08*>(g_pStreamMgr)->fn_7100B61220(deviceId);
}

const char* fn_7100B614B0() {
    return s_currentLanguage;
}

TUnk_E60C08::TUnk_E60C08() {
    m_cachedFiles.m_pItems = nullptr;
    m_cachedFiles.m_uLength = 0;
    m_cachedFiles.m_uReserved = 0;
    g_pStreamMgr = this;
}

TUnk_StreamMgrProfile* TUnk_E60C08::fn_7100B62680() {
    return nullptr;
}

AKRESULT TUnk_E60C08::fn_7100B62670(TUnk_E61678* stream, AkUInt8* newStart) {
    return static_cast<TUnk_E61718*>(stream)->fn_7100B69AE0(newStart);
}

TUnk_E1FBA0* TUnk_E60C08::s_fileLocationResolver;
TUnk_StmArray<TUnk_StmDevice*> TUnk_E60C08::s_devices;
TUnk_StmArray<TUnk_LanguageObserver> TUnk_E60C08::s_languageObservers;

AKRESULT fn_7100B614C0(TUnk_LanguageChangeHandler handler, void* cookie) {
    if (g_pStreamMgr) {
        return static_cast<TUnk_E60C08*>(g_pStreamMgr)->fn_7100B61500(handler, cookie);
    }
    return AK_Success;
}

AKRESULT TUnk_E60C08::fn_7100B61500(TUnk_LanguageChangeHandler handler, void* cookie) {
    TUnk_LanguageObserver* observer = s_languageObservers.AddLast();
    if (observer) {
        observer->m_handler = handler;
        observer->m_cookie = cookie;
        return AK_Success;
    }
    return AK_Fail;
}
