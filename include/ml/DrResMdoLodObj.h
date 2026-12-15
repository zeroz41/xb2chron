#ifndef ML_DRRESMDOLODOBJ_H
#define ML_DRRESMDOLODOBJ_H

#include "mm/Vec3.h"
#include "mm/Vec3NA.h"

namespace mm {
class Mat44;
class Vec3;
}  // namespace mm

namespace ml {
// LOD update argument passed to DrResMdoLodParts/DrResMdoLodGrp (field names are not the original's).
struct DrResMdlLodArg {
    const mm::Vec3* m_camPos;  // 0x0
    const mm::Mat44* m_mtx;    // 0x8
    bool m_skip;               // 0x10
};

// One LOD level of the model data's LOD resource, 0x20 bytes (field names are not the original's).
struct MdsMdlLodData {
    mm::Vec3NA m_pos;  // 0x0: DrResMdoLodParts::calcPos transforms it into the part's m_pos
    unsigned char pad_C[0x4];
    float m_range;     // 0x10: calcPos compares the view distance with it
    unsigned char pad_14[0x2];
    unsigned char m_type;  // 0x16: DrResMdoLodGrp::setup's state: 0 -> 8, 1 -> 4
    unsigned char pad_17[0x9];
};

// One LOD part of a DrResMdoLodObj, 0x20 bytes (2.0.0 names: constructor, setup(const MdsMdlLodData*), calcPos,
// calcPixel, calcAutoPixel, update). Field names are not the original's.
class DrResMdoLodParts {
public:
    DrResMdoLodParts();  // Switch 2 0x7100877890
    void setup(const MdsMdlLodData* data) { m_data = data; }
    void calcPos(const DrResMdlLodArg& arg, bool& inRange);
    bool update(int& cnt, DrResMdlLodArg& arg);

    mm::Vec3 m_pos;        // 0x0: calcPos's world position of m_data's m_pos (2.0.0)
    float m_rate;          // 0x10: the constructor sets 1; calcPos sets 0 or 1 by m_flags bit 2
    unsigned int m_flags;  // 0x14: calcPos clears bits 1-5 and sets bit 5 when in range
    const MdsMdlLodData* m_data;  // 0x18, setup's
};

// A group of LOD parts of a DrResMdoLodObj, 0x20 bytes (2.0.0 names: constructor, setup(DrResMdoLodParts*, int,
// bool, bool), update). Field names are not the original's.
class DrResMdoLodGrp {
public:
    DrResMdoLodGrp();
    // the group's first part and part count; isLod: a group of the LOD resource (its state follows the part's
    // MdsMdlLodData::m_type), else the model's base group (state 17 when enable, else 1)
    void setup(DrResMdoLodParts* parts, int num, bool isLod, bool enable) {
        m_parts = parts;
        m_num = num;
        m_state = 0;
        if (!isLod) {
            m_state = enable ? 17 : 1;
        } else if (parts->m_data->m_type == 1) {
            m_state = 4;
        } else if (parts->m_data->m_type == 0) {
            m_state = 8;
        }
    }
    // returns true when the group's pick changed (DrResMdoLodObj::update ors the results; 0x7100877BC0)
    bool update(DrResMdlLodArg& arg, unsigned int& dispBits);

    DrResMdoLodParts* m_parts;  // 0x0
    int m_num;                  // 0x8
    int m_curIdx;               // 0xC: update stores the index of the part it picks (or 0)
    unsigned int m_state;       // 0x10: update tests bits 0-4 and sets bit 5
    unsigned char pad_14[0xC];
};

// Only release is declared so far.
class DrResMdoLodObj {
public:
    // builds the object at work (its data follows it); returns setup's result
    // the model data's header: the LOD resource sits m_lodOfs bytes from it when FLAG_LOD is set in m_flags
    // (struct, field and flag names are not the original's)
    struct MdoHeader {
        unsigned int m_flags;  // 0x0 (setup reads the word; bit 17 is byte 2's bit 1)
        unsigned char pad_4[0x88];
        unsigned int m_lodOfs;  // 0x8C
        enum { FLAG_LOD = 1 << 17 };
    };
    // a group of MdoLod: its first part's index in the LOD parts (after the base part) and its part count
    struct MdoLodGrp {
        unsigned short m_partsIdx;  // 0x0
        short m_num;                // 0x2
    };
    struct MdoLod {
        unsigned int m_flags;     // 0x0: bit 0 enables the base group (DrResMdoLodGrp::setup's enable)
        unsigned int m_partsOfs;  // 0x4: m_partsNum MdsMdlLodData, from the MdoLod
        int m_partsNum;           // 0x8: one DrResMdoLodParts work each, plus the base part
        unsigned int m_grpOfs;    // 0xC: m_grpNum MdoLodGrp, from the MdoLod
        int m_grpNum;             // 0x10: one DrResMdoLodGrp work each, plus the base group
    };
    // the object, (m_grpNum + 1) group works and (m_partsNum + 1) parts works
    static unsigned int calcWorkSize(const unsigned char* data);
    static unsigned int create(unsigned char* work, const unsigned char* data);
    unsigned int setup(const unsigned char* data, unsigned char* work);
    static void release(DrResMdoLodObj*& obj);
    // updates the groups' picks; returns true when one changed (0x71008781C0: the only caller of DrResMdoLodGrp::update,
    // as 2.0.0's DrResMdoLodObj::update is; DrMdoCtlNom::updateEtcMdl calls it)
    bool update(DrResMdlLodArg& arg);
    // create places the object's data 0x30 bytes after it: m_partsNum parts, then m_grpNum groups (setup)
    DrResMdoLodParts* m_parts;  // 0x0 (the name is not the original's)
    DrResMdoLodGrp* m_grp;      // 0x8 (the name is not the original's)
    int m_partsNum;             // 0x10 (the name is not the original's)
    int m_grpNum;               // 0x14 (the name is not the original's)
    // 0x18, bit 1: DrMdoCtlNom::callNomSetupRender updates the morph object only while it is set (the name is not
    // the original's)
    unsigned int m_flags;
    // 0x1C: DrMdoCtlNom's alpha passes pass it to DrMdoCtl::createWeightVtx, which tests bit i per part (the name is
    // not the original's)
    unsigned int m_dispBits;
    unsigned char pad_20[0x10];
};
}  // namespace ml

#endif
