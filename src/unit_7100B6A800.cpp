// The end of the Vorbis decoder unit: the Vorbis codec's descriptor and registration (id 4).
#include "AK/SoundEngine/unit_7100B6A800.h"

#include "AK/SoundEngine/unit_7100B66060.h"

void TUnk_E61320::fn_7100B6BDD0(TUnk_E61378* task) {
    AkAutoLock<CAkLock> lock(m_lockTasks);
    task->m_ioStartTick = 0;
    nn::os::BroadcastConditionVariable(&m_taskDone);
}

// lbl_7100E902F0 / lbl_71011CE9B0 (the names are not the original's).
AkCodecDescriptor AkVorbisCodecDescriptor = {fn_7100B6BE10, fn_7100B6BE10, fn_7100B6BE60, fn_7100B6BEA0};

AK::PluginRegistration AkVorbisCodecRegistration(AKCOMPANYID_AUDIOKINETIC, 4, AkVorbisCodecDescriptor);
