#ifndef CLASSES_ML_DEBDRAWCMD_H
#define CLASSES_ML_DEBDRAWCMD_H

#include "classes/ml/DebDraw.h"
#include "mm/Col3.h"
#include "mm/Col4.h"
#include "mm/Vec3.h"

namespace grlib { class CGLibVtxVertex; }
namespace grlib { class CGLibVtlMemPool; }

namespace mm { class Col3; }
namespace mm { class Col4; }
namespace mm { class Vec3; }
namespace mm { template <typename> class Pnt; }
namespace mm { template <typename> class Rect; }

namespace ml {
// table 0x7100B762C8
class DebDrawCmd : public ::ml::DebDraw {
public:
    // a vertex in the buffer, 0x18 bytes: position, rgba8 colour, uv (the names are not the original's)
    struct VERTEX {
        float x;
        float y;
        float z;
        unsigned char r;
        unsigned char g;
        unsigned char b;
        unsigned char a;
        float u;
        float v;
        void setPos(float px, float py, float pz) {
            x = px;
            y = py;
            z = pz;
        }
        void setPos(const mm::Vec3& p) {
            x = p.x;
            y = p.y;
            z = p.z;
        }
        void setCol(const mm::Col4& col) {
            r = col.r * 255.0f;
            g = col.g * 255.0f;
            b = col.b * 255.0f;
            a = col.a * 255.0f;
        }
        void setUV(float pu, float pv) {
            u = pu;
            v = pv;
        }
        void clrUV() {
            u = 0.0f;
            v = 0.0f;
        }
    };
    // out of line on Switch 2: it queues thInitialize on the render thread itself
    DebDrawCmd();
    virtual ~DebDrawCmd();  // slot 0
    virtual void fastSetup();  // slot 7
    virtual void restoreShader() {}  // slot 8
    virtual void begin(unsigned int, unsigned int);  // slot 9
    virtual void end();  // slot 10
    virtual void add(mm::Vec3 const&, mm::Vec3 const&);  // slot 11
    virtual void add(mm::Pnt<int> const&, mm::Pnt<int> const&);  // slot 12
    virtual void add(int, int, int, int);  // slot 13
    virtual void add(mm::Vec3 const&);  // slot 14
    virtual void add(mm::Pnt<int> const&);  // slot 15
    virtual void add(float, float, float);  // slot 16
    virtual void add(int, int, int);  // slot 17
    virtual void add(int, int);  // slot 18
    virtual void add(mm::Vec3 const&, mm::Col4 const&);  // slot 19
    virtual void add(mm::Vec3 const&, mm::Col3 const&);  // slot 20
    virtual void add(int, int, mm::Col4 const&);  // slot 21
    virtual void add(int, int, mm::Col3 const&);  // slot 22
    virtual void add(mm::Vec3 const&, mm::Vec3 const&, mm::Col4 const&);  // slot 23
    virtual void add(mm::Rect<int> const&);  // slot 24
    virtual void add(mm::Vec3 const&, mm::Vec3 const&, mm::Vec3 const&);  // slot 25

    // render-thread jobs: allocate the vertex buffer / delete the one the argument points to
    // (Switch 2: thDestroy takes a DESTROY)
    static unsigned int thInitialize(void*, void*);
    static unsigned int thDestroy(void*, void*);
    // what the destructor hands thDestroy: the buffer, its pool and the pool's memory (the name and its fields'
    // names are not the original's)
    struct DESTROY {
        grlib::CGLibVtxVertex* m_vtx;
        grlib::CGLibVtlMemPool* m_pool;
        void* m_poolMem;
    };

    // p relative to pad_160 through the matrix (the name is not the original's)
    void transform(const mm::Vec3& p, mm::Vec3& out) const {
        // one vector subtraction on Switch 2 (ldr q, fsub v.4s; the products take its lanes by element)
        mm::Vec3 d = p - pad_160;
        float tx = d.x * m_mtx.m[0][0] + d.y * m_mtx.m[1][0] + d.z * m_mtx.m[2][0] + m_mtx.m[3][0];
        float ty = d.x * m_mtx.m[0][1] + d.y * m_mtx.m[1][1] + d.z * m_mtx.m[2][1] + m_mtx.m[3][1];
        float tz = d.x * m_mtx.m[0][2] + d.y * m_mtx.m[1][2] + d.z * m_mtx.m[2][2] + m_mtx.m[3][2];
        out.y = ty;
        out.z = tz;
        out.x = tx;
    }
    // the position through the matrix when it is on (m_flags bit 3) (the name is not the original's)
    const mm::Vec3* transform(const mm::Vec3* p, mm::Vec3& tmp) const {
        if (m_flags & 8) {
            transform(*p, tmp);
            return &tmp;
        }
        return p;
    }
    // writes one vertex at the cursor (the name is not the original's)
    void putVtx(float x, float y, float z, const mm::Col4& col) {
        m_cur->setPos(x, y, z);
        m_cur->setCol(col);
        m_cur->clrUV();
        m_ofs += sizeof(VERTEX);
        m_cur++;
    }
    void putVtx(const mm::Vec3& p, const mm::Col4& col, float u, float v) {
        m_cur->setPos(p);
        m_cur->setCol(col);
        m_cur->setUV(u, v);
        m_ofs += sizeof(VERTEX);
        m_cur++;
    }
    void putVtx(const mm::Vec3& p, const mm::Col4& col) {
        m_cur->setPos(p);
        m_cur->setCol(col);
        m_cur->clrUV();
        m_ofs += sizeof(VERTEX);
        m_cur++;
    }

    bool pad_219;                    // false from the constructor
    mm::Col4 pad_21c;                // white from the constructor
    mm::Vec3 pad_230;                // mm::Vec3::unitY from the constructor
    mm::Col4 pad_240;                // white from the constructor
    mm::Col4 pad_250;                // white from the constructor
    mm::Col4 pad_260;                // white from the constructor
    bool pad_270;                    // false from the constructor
    unsigned char pad_271[0xF];
    mm::Mat44 m_mdlMtx;              // 0x280 end uploads it as the U_MDL uniform block (the name is not the original's)
    unsigned char pad_2c0[0x10];
    grlib::CGLibVtxVertex* m_vtx;    // 0x2D0 thInitialize's vertex buffer (the name is not the original's)
    // Switch 2 builds the buffer in a pool of its own over debug memory (thInitialize; the size is 0x310)
    grlib::CGLibVtlMemPool* m_pool;  // 0x2D8 (the name is not the original's)
    void* m_poolMem;                 // 0x2E0 m_size bytes, 0x1000-aligned (the name is not the original's)
    // 0x2D8 (Switch 2 0x2E8) the first byte offset not yet drawn: fastSetup sets the frame's, end flushes the pool
    // from it to m_ofs and moves it there (the name is not the original's)
    unsigned int m_drawOfs;
    unsigned int m_ofs;              // 0x2DC (0x2EC) byte offset of the cursor (the name is not the original's)
    unsigned int m_size;             // 0x2E0 (0x2F0) the buffer's bytes, 0xC00000 (the name is not the original's)
    VERTEX* m_cur;                   // 0x2E8 (0x2F8) the next vertex (the name is not the original's)
    // 0x2F0 (0x300) which half of the buffer: fastSetup starts the next frame at the second half while it is set,
    // else at the first, and flips it (the name is not the original's)
    bool m_secondHalfNext;
};
}  // namespace ml

#endif
