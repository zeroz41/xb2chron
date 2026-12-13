#ifndef CLASSES_LAYER_LAYEROBJ_H
#define CLASSES_LAYER_LAYEROBJ_H

#include "layer/LayerBase.h"
#include "layer/LayerAccObjBase.h"
#include "mm/Col3.h"
#include "mm/Col4.h"
#include "mm/Mat44.h"
#include "classes/layer/LayerManager.h"
#include "layer/LayerSortMan.h"
#include "classes/ml/DevGraph.h"
#include "classes/ml/threadval.h"

namespace layer { class LayerRenderView; }
namespace layer { class LayerSortMan; }
namespace layer { class LayerSortObj; }
namespace layer { class LayerAnimeObj; class LayerResSecTexture; }
namespace grlib { class CGLibDblUniformBlock; }
namespace grlib { class CGLibRenderTarget; }

namespace layer {
// a layer object's screen bounds: the TopTexObj/TopMemObj/TopPolyObj applyParams reset them to +-100000, then
// LayerObjUtil::calcDispInfo computes them (the field names are not the original's)
class LayerResDispInfo {
public:
    float m_minX;
    float m_minY;
    float m_maxX;
    float m_maxY;
};
// what LayerObjUtil::calcDispInfo reads the object's size from; only the fields LayerAccObjBase reads are known
class LayerResRenderInfo {
public:
    float m_scale[2];  // LayerObjTopLayout::workLayoutCreate sets both to 1 (the name is not the original's)
    float m_width;  // calcScl_Correction_Up's size (the name is not the original's)
    float m_height;  // calcScl_Correction_Up's size (the name is not the original's)
    short m_pixelX;  // calcScl_Pixel_Up adds it to m_pixelWidth (the name is not the original's)
    short m_pixelY;  // calcScl_Pixel_Up adds it to m_pixelHeight (the name is not the original's)
    short m_pixelWidth;  // getPixelWidth (calcScl_Pixel_Up reads it signed)
    short m_pixelHeight;  // getPixelHeight
    unsigned char m_centerType;  // set/getCenterType (a LayerCenterType)
};
// a 2D affine matrix: the translation, then the 2x2 part (the field names and their order are inferred from
// mul, not the original's)
class LayerResMatrix {
public:
    // this = a then b (applyEnd: the object's matrix in its parent's)
    void mul(const LayerResMatrix& a, const LayerResMatrix& b) {
        m_xx = a.m_xx * b.m_xx + a.m_xy * b.m_yx;
        m_yx = a.m_yx * b.m_xx + a.m_yy * b.m_yx;
        m_transX = a.m_transX * b.m_xx + a.m_transY * b.m_yx + b.m_transX;
        m_xy = a.m_xx * b.m_xy + a.m_xy * b.m_yy;
        m_yy = a.m_yx * b.m_xy + a.m_yy * b.m_yy;
        m_transY = a.m_transX * b.m_xy + a.m_transY * b.m_yy + b.m_transY;
    }

    float m_transX;
    float m_transY;
    float m_xx;
    float m_yy;
    float m_xy;
    float m_yx;
};
// a multiplied and an added color (the field names are not the original's)
class LayerResColor {
public:
    // this = a's colors combined with b's (applyEnd: the object's in its parent's)
    void mul(const LayerResColor& a, const LayerResColor& b) {
        m_mulCol.r = a.m_mulCol.r * b.m_mulCol.r;
        m_mulCol.g = a.m_mulCol.g * b.m_mulCol.g;
        m_mulCol.b = a.m_mulCol.b * b.m_mulCol.b;
        m_mulCol.a = a.m_mulCol.a * b.m_mulCol.a;
        m_addCol.r = a.m_addCol.r + b.m_addCol.r;
        m_addCol.g = a.m_addCol.g + b.m_addCol.g;
        m_addCol.b = a.m_addCol.b + b.m_addCol.b;
    }

    mm::Col4 m_mulCol;
    mm::Col3 m_addCol;
};
// the parameters an object's animation moves (LayerAnimeObj::calcParm blends each group toward a key's; the groups
// follow the key flags, LayerAnimeInfo::FLAG_). The field names are not the original's
struct LayerResParmInfo {
    // x, y: LayerActBase::actcmd_pos/scl interpolate them element by element
    float m_pos[2];    // 0x0: FLAG_POS
    float m_rot;       // 0x8: FLAG_ROT
    float m_scale[2];  // 0xC: FLAG_SCALE
    float m_size[2];   // 0x14: FLAG_SIZE
    // 0x1C: m_mulCol FLAG_COLOR, m_addCol FLAG_PARM; LayerObj::setMulCol / setAddCol
    LayerResColor m_color;
};
// what one thread's setters write (LayerObj's threadval, 0x40 bytes: the copies' table copies only the priority,
// and blends the parameters only between copies that both allow it; the names are not the original's)
struct ThreadParm {
    ThreadParm() : m_blend(true) {}
    LayerResParmInfo m_param;  // 0x0
    unsigned int m_flags;      // 0x38: LayerObj::FLAG_*
    unsigned short m_priority;  // 0x3C: LayerAccObjBase::setPriority, LayerActBase::actcmd_priority
    // 0x3E: the copies' blend (0x7100922000) blends only from and to a copy that has it (the copies' table's third
    // slot sets it again; the name is not the original's)
    bool m_blend;
};
}  // namespace layer
namespace ml {
// LayerObj's copies (table 0x7100E533E8, the 6 the constructor installs) have slots of their own:
// slot 0 copies only the priority (0x7100921FF0)
template <>
void threadval<layer::ThreadParm>::VALUE::fn_7100BBFCE0(VALUE* dst) const;
// slot 1 (0x7100922000) blends the copy toward the next one (not written yet: the generic slot stands in)
// slot 2 (0x71009222B0): with DevGraph::fn_7100B86C10 the new calculation copy starts with no flags and blends
template <>
void threadval<layer::ThreadParm>::VALUE::fn_7100147910();
}  // namespace ml
namespace layer {
class LayerBase;
// what an object's applyBegin/applyEnd pass down to its children (only the fields applyEnd reads and writes are
// known; the field names are not the original's)
class LayerResUpdateInfo {
public:
    unsigned char pad_0[0x40];
    const LayerResMatrix* m_matrix;  // 0x40: the parent's matrix
    const LayerResColor* m_color;  // 0x48: the parent's colors
    bool m_flag50;  // LayerObjTopLayout::applyEnd sets it for its children (the name is not the original's)
    unsigned char pad_51[0x7];
    unsigned int m_blendType;  // 0x58: LayerObjTopLayout::applyEnd passes its m_blendType down
    unsigned char pad_5C[0x14];
    const LayerBase* m_maskObj;  // 0x70: the mask object the children inherit
    unsigned char pad_78[0x10];  // LayerObjTopLayout::applyEnd's local copy is 0x88 bytes
};
// table 0x7100B7F9E8
class LayerObj : public ::layer::LayerBase {
public:
    // 0x71009133B0: every LayerObjTop* constructor's first step (SW2: out of line)
    LayerObj();
    // inline: its deleting destructor sits in the unit's tail with the table's other inline slots
    virtual ~LayerObj() {}  // slot 0
    virtual void release();  // slot 2
    // the derived destructors' first step
    void baseRelease();
    virtual void resourceInit() {}  // slot 3
    virtual void apply(layer::LayerSortMan*, layer::LayerRenderView const*);  // slot 4
    virtual void applyBegin(layer::LayerResUpdateInfo&, layer::LayerRenderView const*);  // slot 5
    virtual void applyEnd(layer::LayerResUpdateInfo&, layer::LayerRenderView const*);  // slot 6
    virtual void setDrawList(layer::LayerSortMan*, bool) = 0;  // slot 7
    virtual void applyPartsSetup() {}  // slot 8
    virtual void applyParams(layer::LayerRenderView const*, layer::LayerResMatrix const&, layer::LayerResColor const&) {}  // slot 9
    // SW2: two more virtuals (what they are is not known): slot 10 does nothing; slot 11 returns false
    // (LayerObjTopDef's, fn_7100918BB0, tests its icon counts by LayerManager::s_nDebIdx)
    virtual void fn_7100921B40() {}  // slot 10
    virtual bool fn_7100921B50() { return false; }  // slot 11

    // Switch 2: sets or clears STATE_COVER (UIScreenObject::create sets it on its texture object through
    // LayerAccObjBase::fn_710090E2B0)
    void fn_7100915130(bool on);
    void setPos(float x, float y);
    // sets the position: m_initParam always, then with allCopies every copy
    // of m_work, without it only the current one (LayerActBase::actcmd_pos and
    // LayerObjTopLayout::workLayoutCreate pass true, UIObjectAcc::setLayout's callers false; the name is not the
    // original's)
    void setInitPos(float x, float y, bool allCopies);
    // setInitPos with the size too (LayerAccLayoutBinary::setLayoutObj passes a layout position's x, y, width, height)
    // (SW2 0x71009137C0; allCopies as setInitPos)
    void setInitPosScl(float x, float y, float width, float height, bool allCopies);
    // inline (inferred name): the x half of setInitPosScl, written once per coordinate mode
    void setInitPosX(float x, bool update);
    void setRot(float rot);
    // recomputes the default position from the parameters (apply, applyBegin, the TopDef/TopLayout updateFast)
    void updateDefPos();
    // space 1 (3D) and 2 (world matrix uniform) take their depth from mtx; uniform is freed a frame after it is
    // no longer used
    void updateDefSpace(grlib::CGLibDblUniformBlock*& uniform, LAYER_SPACE_TYPE space, const mm::Mat44& mtx);
    void setScale(float x, float y);
    void setMulCol(const mm::Col4& col);
    void setAddCol(const mm::Col3& col);
    void setMatrix(const mm::Mat44& mtx);
    void getPos(float& x, float& y) const;
    void getRot(float& rot) const;
    void getScale(float& x, float& y) const;
    const mm::Col4& getMulCol() const;
    const mm::Mat44& getMatrix() const;
    void setDisp(bool disp);
    void setFlip(LayerFlipType type, bool flip);

    // The field names follow LayerAccObjBase's accessors that read and write them (not the original's).
    // the bits the calculation copy's m_flags collects: what was set this frame (the names are not the original's)
    enum {
        // release: LayerObjManager::begin moves the object to its delete list (the name is not the original's)
        FLAG_RELEASE = 0x1,
        FLAG_POS = 0x2,  // setPos
        FLAG_SCALE = 0x4,  // setScale
        FLAG_ROT = 0x8,  // setRot
        FLAG_SIZE = 0x10,  // updateDefPos copies the parameters' size (the name is not the original's)
        FLAG_MUL_COL = 0x20,  // setMulCol
        FLAG_ADD_COL = 0x40,  // setAddCol
        FLAG_DISP_ON = 0x80,  // setDisp(true)
        FLAG_DISP_OFF = 0x100,  // setDisp(false)
        // updateDefPos deletes the current animation (the name is not the original's)
        FLAG_ANIME_STOP = 0x200,
        FLAG_UV = 0x400,  // updateDefPos copies m_uvParams' entry (the name is not the original's)
        FLAG_PRIORITY_TBL = 0x800,  // LayerAccLayoutObj::createPriorityTbl clears it
        FLAG_ACTION_RUNNING = 0x10000,  // LayerAccAction::isRunning
        FLAG_ACTION_END = 0x20000,  // LayerActBase::actionEnd
        FLAG_MATRIX = 0x40000,  // setMatrix
        FLAG_FLIP_ON = 0x80000,  // setFlip(type, true), shifted by the type
        FLAG_FLIP_OFF = 0x200000,  // setFlip(type, false), shifted by the type
        // updateDefPos deletes the current secondary texture (the name is not the original's)
        FLAG_SEC_TEXTURE_STOP = 0x1000000,
        // LayerObjTopDef::updateFast sets/clears STATE_ANIME_PAUSE and STATE_HIDE from them (the names are not the
        // original's)
        FLAG_ANIME_PAUSE_ON = 0x1000,
        FLAG_ANIME_PAUSE_OFF = 0x2000,
        FLAG_HIDE_ON = 0x4000,
        FLAG_HIDE_OFF = 0x8000,
    };
    // the bits of m_stateFlags (the names are not the original's)
    enum {
        // set while the object's resource still needs resourceInit (LayerObjTopDef::resourceInit clears it)
        STATE_RESOURCE_INIT = 0x1,
        STATE_VIEWPORT = 0x10,
        // applyEnd: the object is skipped (its matrix and colors are not updated)
        STATE_NO_UPDATE = 0x10000,  // LayerAccLayoutObj::setViewPortMode
        STATE_PARTS_ACTION = 0x40,  // LayerAccAction reads the running action from m_actionData
        // LayerObjUtil::updatePosMatrixUniformBlock leaves the position unscaled by the LayerManager's screen
        // scale (LayerObjMesh::call_uniform_noImage passes it)
        STATE_RAW_POS = 0x800,
        // setDrawList: puts the object in the 3D sort space when its caller asks for it
        STATE_3D_SPACE = 0x400,
        // setDrawList: either bit keeps the object out of the sort lists
        STATE_NO_DRAW = 0x90000,
        // LayerObjTopDef::resourceInit sets it when its first texture has one of the formats 0x4D, 0x4F or 0x50
        STATE_TEX_FORMAT = 0x400000,
        // LayerObjMesh's uv uniform mirrors u / v (scale negated, offset moved by 1)
        STATE_FLIP_U = 0x100000,
        STATE_FLIP_V = 0x200000,
        // updateDefPos: set while setDisp(true) holds; without it the object gets STATE_NO_UPDATE
        STATE_DISP = 0x20000,
        // LayerObjTopDef::updateFast: the animation does not advance (the name is not the original's)
        STATE_ANIME_PAUSE = 0x200,
        STATE_HIDE = 0x80,  // LayerObjTopDef::updateFast (the name is not the original's)
        // LayerObjTopDef::updateFast sets it while the object's alpha is 0 (part of STATE_NO_DRAW; the name is not
        // the original's)
        STATE_ALPHA_ZERO = 0x80000,
        // Switch 2: fn_7100915130 sets it (UIScreenObject::create on its texture object); an opaque, drawn object
        // with it sets LayerShdManager::m_coverSeen, and the next frame's finalRender functions skip what is drawn
        // before it (the name is not the original's)
        STATE_COVER = 0x800000,
    };
    // a uv transform (offset, scale, rotation), one per m_flags entry; updateDefPos copies the FLAG_UV one into
    // m_uvOfs/m_uvScl/m_uvRot (the type and names are not the original's)
    struct UvParam {
        float m_ofs[2];
        float m_scl[2];
        float m_rot;
    };

    // the calculation copy `back` banks before the current one: the work keeps two banks at 30 frames a second,
    // three otherwise (getPos, LayerAccAction::isRunning; the name is not the original's)
    ThreadParm* getCpuBefore(int back) const {
        int count = ml::DevGraph::fn_7100B871A0() == 30 ? 2 : 3;
        ml::WorkCpu* cpu = ml::WorkCpu::sys();
        unsigned char bank = cpu != nullptr ? cpu->m_cpuBank : 0;
        unsigned int index = static_cast<unsigned short>(count + bank - back) % count;
        return const_cast<ThreadParm*>(&(m_work.m_buf[0] + index)->m_value);
    }
    // the entry the getters read for a value: the current calculation copy when it set it, else the one before when
    // that set it, else m_initParam (the name is not the original's)
    const LayerResParmInfo& getParam(unsigned int flag) const;
    // the current calculation copy's bits (the names are not the original's)
    bool isFlag(unsigned int flag) const { return (m_work.m_cpu->m_value.m_flags & flag) != 0; }
    void onFlag(unsigned int flag) { m_work.m_cpu->m_value.m_flags |= flag; }
    void offFlag(unsigned int flag) { m_work.m_cpu->m_value.m_flags &= ~flag; }
    // the bits the update reads (SW1's s_nDebIdx entry): the current calculation copy's while
    // LayerManager::s_nStkIdx and s_nDebIdx agree, else the render copy's (LayerObjTopDef::updateFast; the name is
    // not the original's)
    unsigned int getUpdateFlags() const { return getWork(LayerManager::s_nDebIdx).m_flags; }
    // the idx-th entry of SW1's per-index work: the current calculation copy for LayerManager::s_nStkIdx, else the
    // render copy (the name is not the original's)
    const ThreadParm& getWork(int idx) const {
        if (idx == LayerManager::s_nStkIdx) return m_work.m_cpu->m_value;
        return m_work.m_render->m_value;
    }
    // SW1's m_flags[idx]: the current copy's bits when idx is LayerManager::s_nStkIdx, else those of the two
    // calculation copies before it (LayerAccAction::isRunning passes s_nDebIdx, which it loads before s_nStkIdx;
    // the name is not the original's)
    unsigned int getFlags(int idx) const {
        if (LayerManager::s_nStkIdx == idx) return m_work.m_cpu->m_value.m_flags;
        return getCpuBefore(1)->m_flags | getCpuBefore(2)->m_flags;
    }
    // m_initParam and the calculation copies: with now the current copy, which marks it, else all three (the
    // actions and setInitPosScl; the names are not the original's)
    void setInitRot(float rot) {
        m_initParam.m_rot = rot;
        m_work.m_cpu->m_value.m_param.m_rot = rot;
    }
    void setInitScale(float x, float y) {
        m_initParam.m_scale[0] = x;
        m_initParam.m_scale[1] = y;
        m_work.m_cpu->m_value.m_param.m_scale[0] = x;
        m_work.m_cpu->m_value.m_param.m_scale[1] = y;
    }
    // updates the object's default uniform block from its matrix and color (the TopTexObj/TopMemObj/TopPolyObj
    // applyParams)
    void updateDefUniformBlock(grlib::CGLibDblUniformBlock& uniform, const LayerResMatrix& matrix,
                               const LayerResColor& color, const grlib::CGLibRenderTarget* target);
    // setDrawList's 2D case: puts obj in sortMan's 2D space while the object is on screen (the name is not the
    // original's)
    void set2DSpace(LayerSortMan* sortMan, LayerSortObj* obj) const {
        if (m_dispInfo.m_minX <= 0.0f || m_dispInfo.m_minY <= 0.0f || m_dispInfo.m_maxX >= 1.0f || m_dispInfo.m_maxY >= 1.0f) {
            return;
        }
        sortMan->set2DSpace(obj, m_work.m_render->m_value.m_priority);
    }

    // The field names follow the accessors that read and write them (not the original's).
    // setMatrix writes the one m_matrixIdx does not name; SW2 has three, the constructor sets all of them (what
    // reads the third is not known)
    mm::Mat44 m_matrix[3];
    unsigned int m_stateFlags;  // 0xE0: STATE_*
    unsigned char pad_E4[0x4];
    // 0xE8: the constructor clears it; nothing known reads it (the name is not the original's)
    void* m_reservedE8;
    const void* m_resData;  // getResData
    unsigned char m_matrixIdx;  // getMatrix
    unsigned char m_space;  // setSpace (a LAYER_SPACE_TYPE)
    unsigned char m_blendType;  // setBlendType (a LayerBlendType)
    // the blend the finalRender functions draw with (LayerShdManager::s_resDefBlend index; the name is not the
    // original's)
    unsigned char m_curBlendType;
    unsigned char m_texFilterType;  // setTexFilterType (a LayerTexFilterType)
    unsigned char pad_FD[0x3];
    // 0x100 (SW2): what the setters write, kept per thread (table lbl_7100E533A0, its copies' table lbl_7100E533E8;
    // the constructor (0x71009133B0) enters it with WorkCpu::entrySwap and mask 0x20): the setters write the m_cpu
    // copy, setDrawList reads the m_render one's priority (the name is not the original's)
    ml::threadval<ThreadParm> m_work;
    // 0x2F0: the parameters the getters fall back to when no recent copy set one (setInitPos, applyEnd's colors;
    // SW1's m_params[2]; the name is not the original's)
    LayerResParmInfo m_initParam;
    // the screen bounds setDrawList tests: drawn only while [0] > 0, [1] > 0, [2] < 1 and [3] < 1 (the name is not
    // the original's)
    LayerResDispInfo m_dispInfo;
    LayerResRenderInfo m_renderInfo;  // 0x180 (SW2 0x338)
    // 0x354 (SW2): three, updateDefPos copies the s_nDebIdx one
    UvParam m_uvParams[3];
    // the uv transform LayerObjMesh's call_uniform_def/uvscl/hdr write (offset, scale, rotation about the scaled
    // center; the names are not the original's)
    float m_uvOfs[2];  // 0x1C4 (SW2 0x390)
    float m_uvScl[2];  // 0x1CC
    float m_uvRot;     // 0x1D4
    // 0x3A4 (SW2): three, LayerActBase::actionIdx writes the s_nStkIdx one; the constructor clears all six bytes
    unsigned short m_runningActIdx[3];
    unsigned char pad_3AA[0x2];
    LayerResMatrix m_localMatrix;  // 0x1DC: applyEnd multiplies it by its parent's (the name is not the original's)
    float m_ctrlSpd;  // LayerActBase::actcmd_ctrlspd (the name is not the original's)
    // m_ctrlSpd as of this frame's update: the animation advances by it times the frame time (the name is not the
    // original's)
    float m_frameCtrlSpd;
    // the z LayerObjUtil::updatePosMatrixUniformBlock writes into the position uniform (LayerObjMesh's
    // call_uniform_noImage; the name is not the original's)
    float m_posZ;
    float m_depth;  // setDrawList's set3DSpace distance (the name is not the original's)
    unsigned char pad_204[0x4];
    // what baseRelease deletes (the names are not the original's)
    // 0x3D8 (SW2): four of each, the constructor clears them all; baseRelease deletes [0], [1] and [3], and
    // updateDefPos deletes [3] for FLAG_ANIME_STOP and reads the s_nDebIdx one
    LayerAnimeObj* m_animeObj[4];
    LayerResSecTexture* m_secTexture[4];  // 0x3F8
    grlib::CGLibDblUniformBlock* m_defUniform;  // 0x238
    const LayerBase* m_maskObj;  // setMaskObj
    // the mask object it draws with: m_maskObj, else its parent's (applyEnd; the name is not the original's)
    const LayerBase* m_curMaskObj;
};
inline const LayerResParmInfo& LayerObj::getParam(unsigned int flag) const {
    if (isFlag(flag)) return m_work.m_cpu->m_value.m_param;
    if (getCpuBefore(1)->m_flags & flag) return getCpuBefore(1)->m_param;
    return m_initParam;
}
}  // namespace layer

#endif
