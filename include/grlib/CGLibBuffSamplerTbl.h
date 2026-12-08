#ifndef GRLIB_CGLIBBUFFSAMPLERTBL_H
#define GRLIB_CGLIBBUFFSAMPLERTBL_H

#include "grlib/GrlTypes.h"
#include "mm/Col4.h"
#include "grlib/CGLibSamplerDescriptor.h"
#include "grlib/CGLibObjList.h"

namespace grlib {

// a sampler's state (0x18 bytes), what CGLibBuffSamplerTbl::allocSampler shares a sampler object by. The bit
// positions are CGLibSampler's setters'; the field names are not the original's.
struct CGLibWkrSamplerParams {
    CGLibWkrSamplerParams() : m_clampS(0), m_clampT(0), m_clampR(0), m_compare(0), m_magFilter(0), m_minFilter(0),
        m_aniso(0), m_border(0), m_pad(0) {
        m_borderColor.r = m_borderColor.g = m_borderColor.b = m_borderColor.a = 1.0f;
        m_lod = 0.0f;
    }

    union {
        struct {
            unsigned int m_clampS : 4;     // bits 0..3
            unsigned int m_clampT : 4;     // bits 4..7
            unsigned int m_clampR : 4;     // bits 8..11
            unsigned int m_compare : 4;    // bits 12..15: setDepthCompare
            unsigned int m_magFilter : 1;  // bit 16
            unsigned int m_minFilter : 5;  // bits 17..21
            unsigned int m_aniso : 4;      // bits 22..25
            unsigned int m_border : 1;     // bit 26: a clamp mode above 5 (the border modes) is in use
            unsigned int m_pad : 5;        // bits 27..31: unused
        };
        // the state bits as one word (allocSampler compares them at once; the name is not the original's)
        unsigned int m_bits;
    };
    mm::Col4 m_borderColor;        // 0x04
    float m_lod;                   // 0x14: setLOD
};

// a sampler the table hands out, shared by every user of the same state (SW2: 0x78 bytes, CGLibBuffSamplerTbl::setup;
// the field names are not the original's)
class CGLibBuffResSamObj {
public:
    // SW2: out of line (0x71008D6BB0, CGLibBuffSamplerTbl::setup calls it)
    CGLibBuffResSamObj();

    CGLibBuffResSamObj* m_pPrev;     // 0x00: in the list the object is in
    CGLibBuffResSamObj* m_pNext;     // 0x08
    CGLibWkrSamplerParams m_params;  // 0x10: the state it was made for
    CGLibSamplerParam m_param;       // 0x28
    short m_refCount;                // 0x70: its users (allocSampler adds one, freeSampler drops one)
    short m_hash;                    // 0x72: its bucket in CGLibBuffSamplerTbl::m_hashList
};

// the shared sampler objects (CGLibSystemContext holds one at 0x608)
class CGLibBuffSamplerTbl {
public:
    // SW2: the lists count their objects (freeSampler drops one from the bucket it unlinks from and adds one to the
    // release list)
    typedef CGLibObjList<CGLibBuffResSamObj> ObjList;

    CGLibBuffSamplerTbl();
    ~CGLibBuffSamplerTbl();
    // releases every object and frees the buffer
    void release();
    // makes num objects (in the free list) in a buffer from handle; the bytes taken
    unsigned int setup(mtl::ALLOC_HANDLE handle, unsigned int num);
    CGLibBuffResSamObj* allocSampler(const CGLibWkrSamplerParams& params);
    // drops a reference to the object (and clears the pointer)
    void freeSampler(CGLibBuffResSamObj*& pObj);

    CGLibBuffResSamObj* m_pBuff;  // 0x000: the objects
    int m_useNum;                 // 0x008: the objects in use
    unsigned int m_num;           // 0x00C
    // SW2 (0x3040 bytes, constructor 0x71008D6BE0): 512 lists of 0x18 bytes from 0x10
    ObjList m_hashList[512];
    ObjList m_freeList;           // 0x3010: the unused objects (allocSampler takes the first)
    ObjList m_releaseList;        // 0x3028: the objects freeSampler hands back, until their delayed release
};

}  // namespace grlib

#endif
