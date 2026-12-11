#ifndef CLASSES_GF_UNIT_710053D8D0_H
#define CLASSES_GF_UNIT_710053D8D0_H

#include "mm/Vec3.h"

namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; }

namespace gf {
// Switch 2 only: the wave battle's twin of ai::AiData (an object's AI that GfWaveBattleAiList::fn_710053E470 news,
// 0x58 bytes, no table), with the same members in the same order (getHandle .. getScoutStartHp), plus
// fn_710053DCE0. The mplus_ai/playerData script plugins pass it where btl_ai passes an ai::AiData. No symbol, RTTI or
// donor names it (the name is not the original's).
class GfWaveBattleAiData {
public:
    GfWaveBattleAiData();
    ~GfWaveBattleAiData();
    // its frame count and cleared parameters (ai::AiData::init's place in the list; the name is not the original's)
    void init(float frameCount);
    // counts the frame count down (30 a second) while it is above 0 and the object is not in state 5
    void update(const fw::UpdateInfo& info);
    GF_OBJ_HANDLE* getHandle() const;
    void setHandle(GF_OBJ_HANDLE* handle);
    // the handle of the member the object's AI targets, -1 for none
    GF_OBJ_HANDLE* getHandleTarget() const;
    int getId() const;
    void setId(int id);
    bool isValid() const;
    int getParam(int index) const;
    void setParam(int index, int value);
    void setFrameCount(float count);
    bool isFrameCountEnd() const;
    float getRadius() const;
    // the radius of an enemy (its EnEnRadius at its setup's scale), 0.5 for a driver, 1 for type 8, 0 otherwise
    float getRadius(GF_OBJ_HANDLE* handle) const;
    float getRadiusTarget() const;
    const mm::Vec3& getPosition() const;
    // inline: no out-of-line copy (getPosition and getPositionTarget each test m_handle again)
    const mm::Vec3& getPosition(GF_OBJ_HANDLE* handle) const;
    const mm::Vec3& getPositionTarget() const;
    // the object's facing (its world matrix's z row), unitZ and false without the object (a getDirection inferred
    // from its body)
    bool fn_710053DCE0(mm::Vec3& dir) const;
    unsigned int getScoutStartHp() const;

    GF_OBJ_HANDLE* m_handle;  // getHandle/setHandle (the name is not the original's)
    int m_id;                 // getId/setId: its GfBdatMP Ai row (the name is not the original's)
    float m_frameCount;       // setFrameCount; update counts it down (the name is not the original's)
    int m_params[16];         // getParam/setParam (the name is not the original's)
    bool m_invalid;           // set: isValid is false (the name is not the original's)
};

}  // namespace gf

#endif
