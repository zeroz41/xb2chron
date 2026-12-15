#ifndef AK_SOUNDENGINE_COMMON_IAKSTREAMMGR_H
#define AK_SOUNDENGINE_COMMON_IAKSTREAMMGR_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// The stream manager's profiling interface (inferred AK::IAkStreamMgrProfile; the name is not the original's).
class TUnk_StreamMgrProfile;
class TUnk_E61678;
struct TUnk_FileOpenData;
class TUnk_E614D0;
struct TUnk_AutoStmHeuristics;
struct TUnk_FileFlags;
struct TUnk_AutoStmBufSettings;

namespace AK {

// The stream manager interface (g_pStreamMgr, lbl_71011CE960). Its only implementation seen is the table
// lbl_7100E60C08 (installed by fn_7100B61890, unit_7100B60DF0): two destructors and ten slots. The slots are named
// after that table's overriders; SDK leads (inferred, IAkStreamMgr.h) in the comments. Types of the slots no
// written code calls yet are not known.
class IAkStreamMgr {
public:
    virtual ~IAkStreamMgr() {}  // fn_7100B618C0, D0 fn_7100B619C0
    // Terms the devices and the static arrays, then deletes the manager (lead: Destroy).
    virtual void fn_7100B617A0() = 0;
    // The profiling interface: null in this build (lead: GetStreamMgrProfile).
    virtual TUnk_StreamMgrProfile* fn_7100B62680() = 0;
    // opens a standard stream on a file, the stream out; waits for the open when sync is set (lead: CreateStd;
    // TUnk_E4DC40::fn_7100731BD0 passes a package file's name)
    virtual AKRESULT fn_7100B61A40(const TUnk_FileOpenData& openData, TUnk_E614D0*& stream, bool sync) = 0;
    // opens an automatic stream on a file with its heuristics and optional buffer constraints, the stream out; caching
    // makes it a cached stream (type 2) of the flags' prefetch size (lead: CreateAuto)
    virtual AKRESULT fn_7100B61B10(const TUnk_FileOpenData& openData, const TUnk_AutoStmHeuristics& heuristics,
                                   const TUnk_AutoStmBufSettings* bufSettings, TUnk_E61678*& stream, bool sync,
                                   bool caching) = 0;
    // makes an automatic stream over a buffer in memory, the stream out (null when it fails); AK_InvalidParameter for
    // a negative throughput or a priority past 100 (lead: CreateAuto over memory)
    virtual AKRESULT fn_7100B61BF0(void* buffer, AkUInt64 size, const TUnk_AutoStmHeuristics& heuristics,
                                   TUnk_E61678*& stream) = 0;
    // Pins a file in the cache with a priority (lead: PinFileInCache); AK_Success when pinned.
    virtual AKRESULT fn_7100B61CA0(AkUInt32 in_fileID, const TUnk_FileFlags* in_pFlags, AkInt8 in_priority) = 0;
    // Unpins it (lead: UnpinFileInCache): AK_Success once the last pin is gone, AK_Fail while pinned.
    virtual AKRESULT fn_7100B62100(AkUInt32 in_fileID, AkInt8 in_priority) = 0;
    // Changes the priority of a pinned file (lead: UpdateCachingPriority).
    virtual AKRESULT fn_7100B62320(AkUInt32 in_fileID, AkInt8 in_priority, AkInt8 in_oldPriority) = 0;
    // How much of a pinned file is buffered, in percent of its nominal buffering, and whether the cache is too full
    // to buffer the rest (lead: GetBufferStatusForPinnedFile); AK_Fail for a file not pinned.
    virtual AKRESULT fn_7100B624C0(AkUInt32 in_fileID, AkReal32& out_percentBuffered, bool& out_cacheFull) = 0;
    // Points a stream over memory at another buffer (lead: RelocateMemoryStream).
    virtual AKRESULT fn_7100B62670(TUnk_E61678* stream, AkUInt8* newStart) = 0;
};

}  // namespace AK

// The stream manager instance (lbl_71011CE960, unsplit .bss; inferred AK::IAkStreamMgr::m_pStreamMgr).
extern AK::IAkStreamMgr* g_pStreamMgr;

#endif
