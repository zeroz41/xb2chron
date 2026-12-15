#ifndef CLASSES_ML_DRRESMDOINSTPARTSANM_H
#define CLASSES_ML_DRRESMDOINSTPARTSANM_H

#include "classes/ml/DrResMdoInstPartsObj.h"
#include "ml/DrResMdoPosInstAnm.h"

namespace ml {
// table 0x7100B7D8A8. SW2's destructor (0x710087BA40) ends with DrResMdoInstPartsObj's (its table and threadval):
// derived from it
class DrResMdoInstPartsAnm : public DrResMdoInstPartsObj {
public:
    // SW2 has it out of line (0x710087B830; it calls DrResMdoInstPartsObj's 0x710087B530 first)
    DrResMdoInstPartsAnm(const char* names, const Info* info);
    virtual ~DrResMdoInstPartsAnm();  // slot 0
    // SW2 (0x7100897330) also stores the flag in the position animation's calculation copy when the part has one
    virtual void setPosFrame(float frame, bool apply) {
        if (m_info->flags & 0x10) {
            m_posAnm->m_value.m_cpu->m_value.m_apply = apply;
        }
        m_posFrame = frame;
    }  // slot 2
    virtual float getPosFrame() const { return m_posFrame; }  // slot 3
    virtual float getPosMaxFrame() const {
        if (m_posAnm) {
            return m_posAnm->m_frameMax * m_frameScale;
        }
        return 0.0f;
    }  // slot 4
    virtual float getPosStartFrame() const {
        if (m_posAnm && m_info->startFrame) {
            return m_info->startFrame * (1.0f / 255.0f) * m_posAnm->m_frameMax;
        }
        return 0.0f;
    }  // slot 5
    virtual void fn_7100897240(bool apply) { m_applyPosFrame = apply; }  // slot 6 (0x71008973E0)
    virtual void setNodeFrame(float frame, bool flag);  // slot 7
    virtual float getNodeFrame() const;  // slot 7
    virtual float getCalcNodeFrame() const { return m_nodeFrameBase + m_nodeFrame * m_nodeFrameRate; }  // slot 8
    virtual float getCalcOldNodeFrame() const { return m_nodeFrameBase + m_oldNodeFrame * m_nodeFrameRate; }  // slot 9
    virtual float getNodeMaxFrame() const { return m_nodeFrameMax * m_frameScale; }  // slot 10
    virtual float getNodeStartFrame() const {
        if (m_nodeFrameMax && m_info->startFrame) {
            return m_info->startFrame * (1.0f / 255.0f) * m_nodeFrameMax;
        }
        return 0.0f;
    }  // slot 11
    virtual unsigned int getSwitchID() const { return m_switchID; }  // slot 12
    virtual void setSwitchID(unsigned char);  // slot 13
    virtual unsigned char getSwitchMax() const { return m_switchMax; }  // slot 14
    virtual unsigned char getSwitchIndex(unsigned int) const;  // slot 15
    virtual void update();  // slot 16
    // slot 18 (SW2: 0x710087C0B0, the base table's getMatrix slot)
    virtual void getMatrix(mm::Mat44&) const;
    virtual void getAnmMatrix(DrResMdoPosInstAnm::AnmPos& pos) const;  // slot 19
    // slot 20 (0x710087C280): sets bit DrMan::s_nTriStockIdx of the position animation's m_setMatrixFlags and its
    // calculation copy's m_setPos.matrix (SW1 stored the matrix in a double-buffered array)
    virtual void setMatrix(const mm::Mat44& mtx);
    // slot 21 (SW2, 0x710087C2E0): the same with a whole position (ScnObjAccPartsPos's 0x71007AFDE0 calls it)
    virtual void fn_7100897320(const DrResMdoPosInstAnm::AnmPos& pos);

    void updateSwitch();

    // One visibility key (8 bytes) and the key header update reads; names are not the original's.
    struct VisKey {
        float value;           // 0x0: visible when above 0.001
        unsigned short frame;  // 0x4
        unsigned char pad_6[0x2];
    };
    struct VisAnm {
        unsigned int keyOffset;   // 0x0: from m_data
        unsigned char pad_4[0x2];
        unsigned short keyNum;    // 0x6
        // 0x8: the key frame range, start frame in the low 16 bits and end frame in the high 16 (update reads one
        // 32-bit word and converts each half as unsigned)
        unsigned int frameRange;
        unsigned int getStartFrame() const { return frameRange & 0xFFFF; }
        unsigned int getEndFrame() const { return frameRange >> 16; }
    };
    // One switch entry (0x24 bytes; getSwitchIndex reads its byte 2); names are not the original's.
    // updateSwitch reads flags (0x1 = sets the node frame range, 0x2 = sets m_stockFlags bit 2) and the range.
    struct Switch {
        unsigned short flags;  // 0x0
        unsigned char index;   // 0x2
        unsigned char pad_3[0x1];
        // 0x4: the node frame range (bit-fields: updateSwitch reads both with one 32-bit load)
        unsigned int startFrame : 16;
        unsigned int endFrame : 16;
        unsigned char pad_8[0x1C];
    };

    // the node frame setNodeFrame leaves for the calculation thread (SW2; struct and names are not the original's)
    struct NODE_FRAME {
        float m_frame;
        bool m_flag;  // setNodeFrame's flag (the blend, slot 1, clears it on the copy it reads)
    };

    // Field names are not the original's: each follows the getter/setter that reads or writes it. SW2 offsets
    // (the constructor 0x710087B830; size 0x1B0, 0x710087BB00's sized delete). m_flags (0x8) holds the stock bits
    // (bit n: a node frame set for buffer n) and m_names (0x10) the key data update reads.
    DrResMdoPosInstAnm* m_posAnm;       // 0xC8: getAnmMatrix calls its getAnmMatrix
    unsigned char pad_D0[0x8];
    float m_posFrame;                   // 0xD8
    float m_nodeFrame;                  // 0xDC
    float m_oldNodeFrame;               // 0xE0 (getCalcOldNodeFrame)
    threadval<NODE_FRAME> m_nodeFrameStock;  // 0xE8 (SW2, mask 8): in place of SW1's per-buffer floats
    float m_frameScale;                 // 0x188 (get*MaxFrame)
    float m_nodeFrameRate;              // 0x18C (getCalc*NodeFrame)
    unsigned short m_nodeFrameBase;     // 0x190 (getCalc*NodeFrame)
    unsigned short m_nodeFrameMax;      // 0x192 (getNode*Frame)
    const VisAnm* m_visAnm;             // 0x198: update sets m_flags bit 4 from it (0 = none)
    const Switch* m_switches;           // 0x1A0
    unsigned char m_switchID;           // 0x1A8
    unsigned char m_switchMax;          // 0x1A9
    // 0x1AA (SW2): slot 6 sets it; update applies m_posFrame to the position animation once while it is set
    bool m_applyPosFrame;
};
// the node frame's copies (table lbl_7100E52460) have slots of their own, not written: slot 0 (0x7100898660) copies
// the frame and the flag as 4 + 1 bytes in integer registers; slot 1 (0x7100898680) takes the frame, blends it toward
// the next copy's while that one's flag is set and clears the flag on the copy it reads

}  // namespace ml

#endif
