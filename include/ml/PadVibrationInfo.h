#ifndef ML_PADVIBRATIONINFO_H
#define ML_PADVIBRATIONINFO_H

namespace ml {
// a pad vibration: its pattern and how it plays (fw::PadManager::playVibration takes one; the names are not the
// original's: the salvage states give a pattern and leave the rest as the constructor sets it)
class PadVibrationInfo {
public:
    // Switch 2's callers build it with pattern 0 and fill it from SYS_Vibration (fw::PadManager::fn_710018D460)
    // (Switch 2 stores the pattern first: stp of pattern and mode, then the scales)
    PadVibrationInfo(int pattern = 0) {
        m_pattern = pattern;
        m_mode = 3;
        m_scale0 = 1.0f;
        m_scale2 = 1.0f;
        m_scale1 = 1.0f;
        m_scale3 = 1.0f;
        m_rate = 1.0f;
        m_loopInterval = -1;
    }

    int m_pattern;  // Switch 2: SYS_Vibration's "type"
    int m_mode;
    // Switch 2 reads them from SYS_Vibration's "gainLow", "pitchLow", "gainHigh", "pitchHigh"
    float m_scale0;
    float m_scale1;
    float m_scale2;
    float m_scale3;
    // the playback rate (DevPadNx::Impl::playVibration clamps it at 0 into the player) and the loop interval
    // (negative: the player's own loop setting) (Switch 2 only: gf::GfMenuObjUtil::playVibration's info sets 1.0 and
    // -1; the names are not the original's)
    float m_rate;       // Switch 2: SYS_Vibration's "speed"
    int m_loopInterval;  // Switch 2: SYS_Vibration's "loopInterval"
};
}  // namespace ml

#endif
