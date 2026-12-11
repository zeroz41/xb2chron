#ifndef UNIT_710056D720_H
#define UNIT_710056D720_H

#include "classes/gf/unit_71004C2FC0.h"

namespace gf { class GfAllocator; }

// Switch 2 code with no symbols and no class known yet (unit_710056D720); placeholders GfMenuMissionAdapter's
// display callbacks call with an MP_MissionList row (whether they are free functions or static members is not
// known). Each reads the row's mission (GfBdatMP::fn_7100238A00), its reward (GfQuestUtil::getReward of
// GfDataMercenaries::getMissionRewardID) and the row's "RewardCoeff" (GfBdatMP::fn_7100238A70).
namespace gf {
unsigned int fn_710056E590(unsigned int row);
unsigned int fn_710056E6A0(unsigned int row);
unsigned int fn_710056E930(unsigned int row);
// fn_710056E590's number scaled by MP_Common_Reward's "Value" (row 1), less itself
unsigned int fn_710056EA10(unsigned int row);
unsigned int fn_710056EB60(unsigned int row);
unsigned int fn_710056ECB0(unsigned int row);

// Switch 2 only (Mercenaries Plus): 0x28 bytes GfWaveBattleParty's constructor news at its 0x88 (fn_710056E200,
// deleted with 0x28 after fn_710056E210): the wave battle's result. StateEndBattle's onEnter fills it
// (fn_710056E220) and GfWaveBattleMenuContexts::fn_710055FD90 copies it into the result window's open parameter
// (fn_710056E8D0). No symbol, RTTI or donor names it (the class and field names are not the original's; the fields
// follow GfMenuObjMnu311Result::OpenParam's, which takes them).
class GfWaveBattleResult {
public:
    // clears it (the allocator is not kept)
    explicit GfWaveBattleResult(GfAllocator* allocator);
    ~GfWaveBattleResult();
    // takes the mission row's rewards (fn_710056E590, fn_710056E6A0 and the reward's items 5 and 7) as the base
    // points; with bonus the points are each base point times MP_Common_Reward's "Value" rows 1..4, else the first
    // three times the time rate (fn_710056E7B0) and no fourth. StateEndBattle's onEnter passes the waves' summed time,
    // the objective's mission row and whether the battle's outcome is 1 or 2
    void fn_710056E220(unsigned int missionRow, float time, bool bonus);
    // the rate for time: MP_Common_Reward's "Value" of the first row from 5 to 9 whose "Time" is above it (10 when
    // none is)
    static float fn_710056E7B0(float time);
    // the result window's open parameter: its base points 2 and 3 and points 2 and 3 are the other way round
    void fn_710056E8D0(GfMenuObjMnu311Result::OpenParam& param) const;

    unsigned int m_missionRow;     // 0x0
    unsigned int m_basePoints[4];  // 0x4
    unsigned int m_points[4];      // 0x14
    bool m_bonus;                  // 0x24
};
}  // namespace gf

#endif
