#include "fw/PadData.h"
#include "classes/ml/DevGraphCB.h"
#include "classes/ml/DevClock.h"
#include "classes/ml/DevPad.h"
#include "classes/fw/PadManager.h"
#include "classes/fw/PadManager.h"
#include "classes/ml/DevPad.h"
#include "classes/fw/CommonResource.h"
#include "classes/fw/PadFilterStd.h"
#include "classes/fw/PadFilterStd.h"
#include "ml/MlMem.h"
#include "mm/mtl/FixStr.h"
#include "ctype.h"
#include "fw/UpdateInfo.h"
#include "plugin/Bdat.h"
#include <new>

namespace fw {

// the vibration files initVibData loads, by ml::DevPad vibration id (/bnvib/<name lowercased>.bnvib; id 0 is none).
// Proposed name, not the original's: the symbols leave it unnamed (lbl_7100C2FC84). Switch 2 has 114 (Switch 1: 24)
// and keeps them as a table of 32-bit offsets from its start in .rodata: the compiler's relative lookup table, which
// it makes only of a constant table read in one place
static const char* const s_vibNames[114] = {
    "INVALID", "AUDIO_BAM_1", "AUDIO_BAM_2", "AUDIO_BOOM_1", "AUDIO_BOOM_2", "AUDIO_BOOM_3", "AUDIO_BUBOOM",
    "AUDIO_BUBUBU", "AUDIO_BUBU_1", "AUDIO_BUBU_2", "AUDIO_BU_1", "AUDIO_BU_2", "AUDIO_BU_3", "BEAT_20", "BEAT_40",
    "DAMPED_1", "DAMPED_2", "DAMPED_3", "DAMPED_FM_1", "DAMPED_FM_2", "DAMPED_LONG", "SIMPLE_1", "SIMPLE_2",
    "SIMPLE_3", "B01_Bu1", "B02_Bu2", "B03_Bu3", "B04_Bam1", "B05_Bam2", "B06_Bump1", "B07_Bump2", "B08_Boom1",
    "B09_Boom2", "B10_Boom3", "B11_Boom4", "B12_Boom5", "B13_Boom6", "D01_Thump1", "D02_Thump2", "D03_Thumpp1",
    "D04_Thumpp2", "D05_Thumpp3", "D06_Thumpp4", "D07_Thumppp1", "D08_Kerthump1", "D09_Kerthump2", "D10_Kerthumpp1",
    "D11_Kerthumpp2", "D12_DoubleThump1", "D13_DoubleThump2", "D14_TripleThump1", "D15_TripleThump2", "D16_Thumpp5",
    "D17_Thumppp2", "K01_Patter1", "K02_Patter2", "K03_Patter3", "K04_FadingPatter1", "K05_FadingPatter2",
    "L01_RumbleLoop1", "L02_GrumbleLoop1", "L03_GrumbleLoop2", "L04_GrumbleLoop3", "L05_GrumbleLoop4",
    "L06_ThumpLoop1", "L07_ThumpLoop2", "L08_ThumpLoop3", "L09_PatterLoop1", "L10_PatterLoop2", "L11_LowFreqLoop1",
    "L12_LowFreqLoop2", "P01_Damped1", "P02_Damped2", "P03_Damped3", "P04_DampedFm1", "P05_DampedFm2",
    "P06_DampedLong", "P07_SimpleDamped1", "P08_SimpleDamped2", "P09_SimpleDamped3", "P10_SimpleDamped4",
    "P11_SimpleDamped5", "P12_WavyDamped1", "P13_WavyDamped2", "P14_WavyDamped3", "P15_WavyDamped4",
    "P16_WavyDamped5", "P17_SweepDamped1", "P18_SweepDamped2", "P19_SweepDamped3", "P20_SweepDamped4",
    "P21_SweepDamped5", "P22_SweepSquare1", "P23_SweepSquare2", "P24_Vibrato1", "P25_Vibrato2", "P26_Vibrato3",
    "P27_Vibrato4", "P28_Vibrato5", "S01_160HzSingle", "S02_160HzDouble", "S03_160HzTriple", "S04_FadeIn",
    "S05_20HzBeat", "S06_40hzBeat", "T01_Tap1", "T02_Tap2", "T03_Tap3", "T04_Tap4", "T05_DoubleTap1",
    "T06_DoubleTap2", "T07_DoubleTap3", "D07_Thumppp", "T01_Tap",
};

PadManager::~PadManager() {}

bool PadManager::finalize() {
    if (PadManager* manager = get()) {
        // Switch 2 reads the pad number before the connect flag, as playVibration does
        int padNo = manager->m_controlPads[0].m_padNo;
        if (manager->m_controlPads[0].m_isConnect && padNo != -1) {
            ml::DevPad::fn_7100B88210(padNo);
        }
    }
    return true;
}

void PadManager::update(const UpdateInfo& info) {
    unsigned int padMax = ml::DevPad::getPadMax();
    for (unsigned int i = 0; i < padMax; i++) {
        if (m_activePads.test(i)) {
            unsigned int prevRawBtn = m_rawPads[i].m_btn;
            unsigned int prevBtn = m_pads[i].m_btn;
            makePadData(i);
            updatePadData(i, m_rawPads[i], prevRawBtn, m_rawWorks, info.m_frameTime);
            updatePadData(i, m_pads[i], prevBtn, m_works, info.m_frameTime);
        } else {
            m_rawPads[i].clear();
            m_pads[i].clear();
        }
    }
    updateControlPadNo(0);
    for (int i = 0; i < 12; i++) {
        if (m_controlPadNos[i] >= 0) {
            m_controlPads[i] = m_pads[m_controlPadNos[i]];
        } else {
            m_controlPads[i].clear();
        }
    }
    for (int i = 0; i < 12; i++) {
        if (m_rawControlPadNos[i] >= 0) {
            m_rawControlPads[i] = m_rawPads[m_rawControlPadNos[i]];
        } else {
            m_rawControlPads[i].clear();
        }
    }
}

void PadManager::viBeginFrame() {
    if (get() == nullptr) {
        return;
    }
    if (isInitialized()) {
        float time;
        ml::DevClock::getTimeNow(time, m_clock);
        UpdateInfo info;
        info.m_frameTime = time;
        info.m_deltaTime = time;
        update(info);
        ml::DevClock::getClockNow(m_clock);
        const mm::mtl::FixedQueue<ViCallback*, 16>& callbacks = m_viCallbacks;
        for (mm::mtl::FixedQueue<ViCallback*, 16>::const_iterator it = callbacks.begin(); it != callbacks.end(); ++it) {
            (*it)->call();
        }
    } else {
        ml::DevClock::getClockNow(m_clock);
    }
}

void PadManager::makePadData(int padNo) {
    TUnk_B42870* filter = m_filters[padNo];
    float lx = ml::DevPad::getALX(padNo, false);
    float ly = ml::DevPad::getALY(padNo, false);
    float rx = ml::DevPad::getARX(padNo, false);
    float ry = ml::DevPad::getARY(padNo, false);
    unsigned int btn = ml::DevPad::getBtn(padNo);
    unsigned int down = ml::DevPad::getDown(padNo);
    unsigned int up = ml::DevPad::getUp(padNo);
    unsigned int dbl = ml::DevPad::getDbl(padNo);
    if (lx != lx) {
        lx = 0.0f;
    }
    if (ly != ly) {
        ly = 0.0f;
    }
    if (rx != rx) {
        rx = 0.0f;
    }
    if (ry != ry) {
        ry = 0.0f;
    }
    PadData& data = m_rawPads[padNo];
    data.m_btn = filter->filterBtn(btn);
    data.m_down = filter->filterBtn(down);
    data.m_up = filter->filterBtn(up);
    data.m_dbl = filter->filterBtn(dbl);
    data.m_lx = filter->filterALX(lx, ly);
    data.m_ly = filter->filterALY(lx, ly);
    data.m_rx = filter->filterARX(rx, ry);
    data.m_ry = filter->filterARY(rx, ry);
    replacePadData(padNo);
}

bool PadManager::isInitialized() const {
    return ml::DevPad::isInitialized() && ManagerObject::isInitialized();
}

const PadData& PadManager::getControlPadData(int padNo) {
    PadManager* manager = get();
    if (manager == nullptr) {
        return m_nullPad;
    }
    return manager->m_controlPads[padNo];
}

void PadManager::fn_710018D460(ml::PadVibrationInfo* info, VibrationID id) {
    if (info == nullptr) {
        return;
    }
    // the defaults constructed in place (an assignment from a temporary copies it, merging the stores differently)
    new (info) ml::PadVibrationInfo();
    unsigned char* bdat = Bdat::getFP("SYS_Vibration");
    if (bdat == nullptr) {
        return;
    }
    info->m_pattern = static_cast<short>(Bdat::getVal(bdat, "type", id));
    Bdat::uVal val;
    val.uint = Bdat::getVal(bdat, "gainLow", id);
    info->m_scale0 = val.real;
    val.uint = Bdat::getVal(bdat, "gainHigh", id);
    info->m_scale2 = val.real;
    val.uint = Bdat::getVal(bdat, "pitchLow", id);
    info->m_scale1 = val.real;
    val.uint = Bdat::getVal(bdat, "pitchHigh", id);
    info->m_scale3 = val.real;
    val.uint = Bdat::getVal(bdat, "speed", id);
    info->m_rate = val.real;
    info->m_loopInterval = static_cast<short>(Bdat::getVal(bdat, "loopInterval", id));
}

void PadManager::fn_710018D580(VibrationID id) {
    ml::PadVibrationInfo info;
    fn_710018D460(&info, id);
    playVibration(info);
}

void PadManager::playVibration(const ml::PadVibrationInfo& info) {
    PadManager* manager = get();
    if (manager == nullptr) {
        return;
    }
    // Switch 2 reads the pad number before the connect flag (ldr before ldrb, joined by a ccmn)
    int padNo = manager->m_controlPads[0].m_padNo;
    if (manager->m_controlPads[0].m_isConnect && padNo != -1) {
        ml::DevPad::playVibration(padNo, info);
    }
}

void PadManager::initVibData() {
    for (unsigned long id = 1; id < 114; ++id) {
        mm::mtl::FixStr<256> path;
        path.format("/bnvib/%s.bnvib", s_vibNames[id]);
        for (char *p = path.m_str, *end = path.m_str + path.m_nLen; p != end; ++p) {
            *p = tolower(*p);
        }
        CommonResource* resource = CommonResource::blockRequest(ml::MlMem::getDebugMem(), path.m_str, false);
        if (resource != nullptr) {
            if (resource->valid()) {
                void* data = resource->getAssetData();
                int size = resource->getAssetSize();
                ml::DevPad::loadVibration(id, data, size);
            }
            resource->release();
        }
    }
    if (PadManager* manager = get()) {
        manager->fn_710018CF40();
    }
}

void PadManager::fn_710018CF40() {
    for (int i = 0; i < 12; i++) {
        if (m_controlPadNos[i] != -1) {
            ml::DevPad::fn_7100B88270(m_controlPadNos[i]);
        }
    }
}

PadFilterStd::~PadFilterStd() {}

}  // namespace fw
