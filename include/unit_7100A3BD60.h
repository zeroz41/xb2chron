#ifndef UNIT_7100A3BD60_H
#define UNIT_7100A3BD60_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) audio output of unit_7100A3BD60 with no symbols (inferred the platform sink): only what other
// units use so far. The names are proposed, not the original's.

// lbl_71011CB450: the output's state (fn_7100A3E170 sets 0; the audio manager's starvation check skips state 2 unless
// g_bOutputSignaled is set; role unproven).
extern AkUInt32 g_uOutputState;
// lbl_7100E900A4: set from !g_bOfflineRendering by fn_7100A3E170 and from the first argument of fn_7100A40360
// (role unproven).
extern bool g_bOutputSignaled;
// lbl_7100E900F8 (.data; its owner unit is not split yet): the audio thread's wait in milliseconds (fn_7100A3ED80
// makes it 10 when not positive; the audio manager divides uMaxHardwareTimeoutMs by it; inferred AK_PC_WAIT_TIME).
extern AkInt32 g_iAudioWaitTimeMs;

// Resets the output (the audio manager's starvation check calls it with (true, true) once the hardware timed out):
// walks the devices at lbl_71011CB458+0x10, stores in_bSignaled into g_bOutputSignaled (role unproven).
AKRESULT fn_7100A40360(bool in_bSignaled, bool in_bArg1);

// lbl_71011CB23C: the output requests (fn_7100A404A0 adds 1 atomically; proposed name, role unproven).
extern AkUInt32 g_uOutputRequests;
// lbl_71011CB240: the output requests handled (fn_7100A3ED80 copies g_uOutputRequests into it; the ProcessMsgQueue job
// recounts the buffers due while they differ; proposed name, role unproven).
extern AkUInt32 g_uOutputRequestsSeen;

#endif
