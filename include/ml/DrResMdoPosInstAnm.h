#ifndef ML_DRRESMDOPOSINSTANM_H
#define ML_DRRESMDOPOSINSTANM_H

#include "classes/ml/threadval.h"
#include "ml/MdsInstAnmObj.h"
#include "ml/MdsPosKeepData.h"
#include "mm/Mat44.h"
#include "mm/Quat.h"
#include "mm/Vec3.h"

namespace ml {
// Only the instance position animation callbacks, their table and the fields DrResMdoInstPartsAnm uses are declared
// so far.
// pos points at translation, rotation, scale (three mm::Vec3).
// SW2: 0xD90 bytes (DrResMdoInstAnmObj's setup, 0x710087C6C0, builds its array with 0x710087A230 and strides by
// 0xD90); the per-frame state moved into a threadval at 0x90 (0x710087A230 installs its table there).
class DrResMdoPosInstAnm {
public:
    typedef void (*AnmInsPosFunc)(mm::Vec3* pos, float value);
    static void anmInsPosParm_TranX(mm::Vec3* pos, float value);
    static void anmInsPosParm_TranY(mm::Vec3* pos, float value);
    static void anmInsPosParm_TranZ(mm::Vec3* pos, float value);
    static void anmInsPosParm_RotX(mm::Vec3* pos, float value);
    static void anmInsPosParm_RotY(mm::Vec3* pos, float value);
    static void anmInsPosParm_RotZ(mm::Vec3* pos, float value);
    static void anmInsPosParm_SclX(mm::Vec3* pos, float value);
    static void anmInsPosParm_SclY(mm::Vec3* pos, float value);
    static void anmInsPosParm_SclZ(mm::Vec3* pos, float value);

    static AnmInsPosFunc s_pCallAnmInsPos[9];

    // SW2's getAnmMatrix result (0x710087A900 fills one: the translation, the scale, the rotation as a quaternion
    // and the matrix built from them) and what DrResMdoInstPartsAnm's slot 21 (0x710087C2E0) sets whole; the
    // struct and its names are not the original's
    struct AnmPos {
        mm::Vec3 trans;   // 0x0
        mm::Vec3 scale;   // 0x10
        mm::Quat rot;     // 0x20
        mm::Mat44 matrix; // 0x30
    };

    // the per-thread value (0x200 bytes, 16-aligned: the copies are 0x210 apart); the struct and its names are not
    // the original's
    struct KEEP_INFO {
        MdsPosKeepData m_res;     // 0x0: the constructor copies its keep data into the calculation copies
        AnmPos m_setPos;          // 0x70: DrResMdoInstPartsAnm's slot 20 (0x710087C280) sets its matrix, slot 21 all
        AnmPos m_anmPos;          // 0xE0: setup's getAnmMatrix result
        MdsPosKeepData m_data;    // 0x150: the current matrix and bounding sphere (setup; getMatrix reads its matrix)
        unsigned char pad_1C0[0x30];
        bool m_apply = true;      // 0x1F0: DrResMdoInstPartsAnm::setPosFrame's flag (the constructor sets it in all six)
    };

    // SW2: 0x710087A230 (DrResMdoInstAnmObj's setup builds each with it); its threadval has mask 8
    DrResMdoPosInstAnm(const MdsInstAnmObj* obj, const unsigned char* names, const MdsPosKeepData* res);
    void setup(float frame);
    void update();
    // SW2 0x710087A900 fills a whole position (SW1/2.0.0 took the matrix): DrResMdoInstPartsAnm::getAnmMatrix
    // tail-calls it where SW1 called getAnmMatrix(mtx, frame)
    void getAnmMatrix(AnmPos* pos, float frame) const;
    // the matrix a set copy holds (the newest of the calculation copies DrMan::s_nTriStockIdx picks), else the
    // render copy's current one (SW2: 0x710087B230, DrResMdoInstPartsAnm::getMatrix's tail call; 2.0.0 names it)
    void getMatrix(mm::Mat44& mtx) const;
    // the calculation copy `back` banks before the current one: the work keeps two banks at 30 frames a second,
    // three otherwise (getMatrix; LayerObj::getCpuBefore's form; the name is not the original's)
    const KEEP_INFO& getCpuBefore(int back) const {
        int count = DevGraph::fn_7100B871A0() == 30 ? 2 : 3;
        WorkCpu* cpu = WorkCpu::sys();
        unsigned char bank = cpu != nullptr ? cpu->m_cpuBank : 0;
        unsigned int index = static_cast<unsigned short>(count + bank - back) % count;
        return (m_value.m_buf[0] + index)->m_value;
    }

    // Field names are not the original's (DrResMdoInstPartsAnm reads and writes them).
    MdsPosKeepData m_data;          // 0x0: the current matrix and bounding sphere (DrResMdoPos keeps a pointer to it)
    const MdsInstAnmObj* m_obj;     // 0x70: 2.0.0's constructor's first argument
    const unsigned char* m_names;   // 0x78
    const MdsPosKeepData* m_res;    // 0x80: setup copies it to the calculation copy
    threadval<KEEP_INFO> m_value;   // 0x90 (the constructor 0x710087A230 installs its table)
    mm::Mat44 m_anmMatrix;          // 0xD40: setup copies the current matrix here; update saves the previous one
    // 0xD80: bit n = the threadval's calculation copy n holds a set matrix (DrResMdoInstPartsAnm's slot 20 sets bit
    // DrMan::s_nTriStockIdx); 0x80 = m_anmMatrix holds the previous matrix; update sets 0x4 when the bounding
    // sphere is clipped, 0x8/0x10/0x20 from clipDirShadowChk's 0x3800 bits
    unsigned short m_setMatrixFlags;
    unsigned short m_frameMax;      // 0xD82: DrResMdoInstPartsAnm::get*PosMaxFrame scales it; updateSwitch sets it
    unsigned short m_frameStart;    // 0xD84: DrResMdoInstPartsAnm::updateSwitch sets it
};
}  // namespace ml

#endif
