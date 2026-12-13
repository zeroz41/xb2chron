// Switch 2 only (Mercenaries Plus): the mission rewards GfMenuMissionAdapter shows for an MP_MissionList row and the
// wave battle's result (see the header); the rest of the unit (not written) belongs to classes not declared yet.
#include "unit_710056D720.h"
#include "classes/gf/unit_710056CEA0.h"
#include "classes/gf/unit_7100639270.h"
#include "classes/gf/GfBdatMP.h"
#include "classes/gf/GfDataBdat.h"
#include "gf/GfDataMercenaries.h"
#include "gf/GfQuestReward.h"
#include "gf/GfQuestUtil.h"
#include "plugin/Bdat.h"

namespace gf {

// (the projectile list's tail: its other functions are unit_710056CEA0's)
void GfWaveBattleProjectileList::fn_710056D720(const ::fw::UpdateInfo& info) {
    m_impl->fn_710056D740(info);
}

void GfWaveBattleProjectileList::Impl::fn_710056D740(const ::fw::UpdateInfo& info) {
    m_flags |= 2;
    for (GfWaveBattleProjectileBase* projectile : m_projectiles) {
        projectile->update(info);
    }
    m_flags &= ~2;
    if (m_pendingRemoves.size() != 0) {
        for (GfWaveBattleProjectileBase*& projectile : m_pendingRemoves) {
            ProjectileSet::iterator it = m_projectiles.find(projectile);
            if (it != m_projectiles.end()) {
                m_projectiles.erase(it);
            }
            projectile->release();
        }
        m_pendingRemoves.clear();
    }
    if (m_pendingAdds.size() != 0) {
        for (GfWaveBattleProjectileBase*& projectile : m_pendingAdds) {
            m_projectiles.insert(projectile);
        }
        m_pendingAdds.clear();
    }
}

GfWaveBattleResult::GfWaveBattleResult(GfAllocator*)
    : m_missionRow(0), m_basePoints(), m_points(), m_bonus(false) {}

GfWaveBattleResult::~GfWaveBattleResult() {}

void GfWaveBattleResult::fn_710056E8D0(GfMenuObjMnu311Result::OpenParam& param) const {
    param.m_missionRow = m_missionRow;
    param.m_basePoints[0] = m_basePoints[0];
    param.m_basePoints[1] = m_basePoints[1];
    param.m_basePoints[3] = m_basePoints[2];
    param.m_basePoints[2] = m_basePoints[3];
    param.m_points[0] = m_points[0];
    param.m_points[1] = m_points[1];
    param.m_points[3] = m_points[2];
    param.m_points[2] = m_points[3];
    param.m_amiiboBonus = m_bonus;
}

unsigned int fn_710056E590(unsigned int row) {
    GfBdatMP* bdat = GfBdatMP::sys();
    unsigned int id = GfDataMercenaries::getMissionRewardID(bdat->fn_7100238A00(row));
    GfQuestReward reward;
    GfQuestUtil::getReward(reward, id, false);
    return bdat->fn_7100238A70(row) * 0.01f * reward.m_items[0].m_value;
}

unsigned int fn_710056E6A0(unsigned int row) {
    GfBdatMP* bdat = GfBdatMP::sys();
    unsigned int id = GfDataMercenaries::getMissionRewardID(bdat->fn_7100238A00(row));
    GfQuestReward reward;
    GfQuestUtil::getReward(reward, id, false);
    return bdat->fn_7100238A70(row) * 0.01f * reward.m_items[3].m_value;
}

unsigned int fn_710056E930(unsigned int row) {
    unsigned int id = GfDataMercenaries::getMissionRewardID(GfBdatMP::sys()->fn_7100238A00(row));
    GfQuestReward reward;
    GfQuestUtil::getReward(reward, id, false);
    return reward.m_items[7].m_low;
}

unsigned int fn_710056EA10(unsigned int row) {
    float reward = fn_710056E590(row);
    union { unsigned int bits; float value; } rate;
    rate.bits = Bdat::getValCheck(GfDataBdat::getFP(503), "Value", 1, 8);
    return reward * rate.value - reward;
}

unsigned int fn_710056EB60(unsigned int row) {
    float reward = fn_710056E6A0(row);
    union { unsigned int bits; float value; } rate;
    rate.bits = Bdat::getValCheck(GfDataBdat::getFP(503), "Value", 2, 8);
    return reward * rate.value - reward;
}

unsigned int fn_710056ECB0(unsigned int row) {
    unsigned int id = GfDataMercenaries::getMissionRewardID(GfBdatMP::sys()->fn_7100238A00(row));
    GfQuestReward reward;
    GfQuestUtil::getReward(reward, id, false);
    // the count is read again after the bdat read (the original reloads it for the subtraction)
    float count = reward.m_items[7].m_low;
    union { unsigned int bits; float value; } rate;
    rate.bits = Bdat::getValCheck(GfDataBdat::getFP(503), "Value", 4, 8);
    return count * rate.value - reward.m_items[7].m_low;
}

}  // namespace gf
