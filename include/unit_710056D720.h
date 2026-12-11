#ifndef UNIT_710056D720_H
#define UNIT_710056D720_H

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
}  // namespace gf

#endif
