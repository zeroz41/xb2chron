// The end of "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/AkSinkBase.cpp" (the split starts this unit at the
// 0x18-byte sink's constructor): the built-in sinks' and the system output metadata's registrations.
#include "AkAudiolib/Common/AkSinkBase.h"
#include "AkAudiolib/Common/AkSinkPluginParams.h"
#include "AkAudiolib/Common/AkSystemOutputMeta.h"
#include "AkAudiolib/Ounce/AkSink.h"

// lbl_71011CB578, lbl_71011CB5E8, lbl_71011CB658, lbl_71011CB6C8 (the names are not the original's).
AK::PluginRegistration AkSystemOutputMetaRegistration(AkPluginTypeMetadata, AKCOMPANYID_AUDIOKINETIC, 900, NULL,
                                                      fn_7100A90250);
AK::PluginRegistration AkDefaultSinkRegistration(AkPluginTypeSink, AKCOMPANYID_AUDIOKINETIC, 174, fn_7100AD0800,
                                                 fn_7100A6D940);
AK::PluginRegistration AkDummySinkRegistration(AkPluginTypeSink, AKCOMPANYID_AUDIOKINETIC, 181, fn_7100A6D630,
                                               fn_7100A6D990);
AK::PluginRegistration AkDVRSinkRegistration(AkPluginTypeSink, AKCOMPANYID_AUDIOKINETIC, 175, fn_7100AD0800,
                                             fn_7100A6DC60);
