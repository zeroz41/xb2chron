#ifndef AK_PLUGIN_PLUGINSERVICES_AKFXTAILHANDLER_H
#define AK_PLUGIN_PLUGINSERVICES_AKFXTAILHANDLER_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// The effects' tail bookkeeping (SDK AkFXTailHandler): the peak limiter's constructor (fn_71009BB9F0) stores -1 and
// 0 into the pair, and its Execute (fn_71009BBD80) resets the first to -1 whenever the buffer is not ending, counts it
// down from the tail length otherwise. Names follow the SDK.
class AkFXTailHandler {
public:
    AkFXTailHandler() : uTailFramesRemaining((AkUInt32)-1), uTotalTailFrames(0) {}

    AkUInt32 uTailFramesRemaining;
    AkUInt32 uTotalTailFrames;
};

#endif
