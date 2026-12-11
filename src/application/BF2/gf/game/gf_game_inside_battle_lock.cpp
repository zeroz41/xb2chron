#include "mm/mtl/Map.h"
#include "classes/fw/UpdatableObject.h"
#include "classes/gf/GfObjSetup.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/gmk/GmkEnemyInsts.h"
#include "classes/gmk/GmkEnemy.h"
#include "classes/gmk/GmkRoute.h"
#include "classes/gmk/GmkRoutedEnemy.h"
#include "classes/gmk/GmkBattleLock.h"
#include "classes/gmk/IGmkList.h"
#include "classes/gmk/GmkSet.h"
#include "classes/gmk/GmkManager.h"
#include "classes/gf/GfSmnEnemyManager.h"
#include "classes/gf/GfRelSmnEnemy.h"
#include "classes/gf/GfGameInsideBattleLock.h"
#include "classes/fw/FrameworkMemory.h"
#include "fw/Transform.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "mm/Vec3.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

GfGameInsideBattleLock::GfGameInsideBattleLock()
    : m_infos(fw::FrameworkMemory::getAllocator(5)), m_hasLock(false), m_updateCount(0) {}

void GfGameInsideBattleLock::build(const GfSetupParam& param) {
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfGameInsideBattleLock();
}

void GfGameInsideBattleLock::destroy() {
    delete get();
}

void GfGameInsideBattleLock::update(const fw::UpdateInfo& info) {
    GfGameInsideBattleLock* battleLock = get();
    if (battleLock == nullptr || gmk::GmkManager::get() == nullptr) {
        return;
    }
    ++battleLock->m_updateCount;
    battleLock->updateInfos();
    battleLock->m_hasLock = false;
    auto f = [battleLock](const gmk::AGmkBase& gmk) {
        const gmk::GmkBattleLock& lock = static_cast<const gmk::GmkBattleLock&>(gmk);
        if (lock.m_collision.m_coliObject != nullptr) {
            battleLock->m_hasLock = true;
        }
    };
    gmk::GmkManager::get()->traverseGmkInst(gmk::GmkBattleLock::TYPE, f);
}

void GfGameInsideBattleLock::updateInfos() {
    updateInfoByGmk<gmk::GmkEnemy>();
    updateInfoByGmk<gmk::GmkRoutedEnemy>();
    GfSmnEnemyManager* manager = GfSmnEnemyManager::get();
    if (manager == nullptr) {
        return;
    }
    unsigned int num = manager->getRelSmnEnemyNum();
    for (unsigned int i = 0; i < num; ++i) {
        const GfRelSmnEnemy* rel = GfSmnEnemyManager::get()->getRelSmnEnemy(i);
        if (rel == nullptr) {
            continue;
        }
        unsigned int enemyNum = rel->getEnemyNum();
        for (unsigned int j = 0; j < enemyNum; ++j) {
            GF_OBJ_HANDLE* handle = rel->getEnemy(j);
            bool inside = isInsideBattleLock(handle);
            Info& info = m_infos[handle];
            info.m_inside = inside;
            info.m_updateCount = m_updateCount;
        }
    }
}

void GfGameInsideBattleLock::updateInfo(GF_OBJ_HANDLE* handle) {
    bool inside = get()->isInsideBattleLock(handle);
    GfGameInsideBattleLock* battleLock = get();
    Info& info = battleLock->m_infos[handle];
    info.m_inside = inside;
    info.m_updateCount = battleLock->m_updateCount;
}

bool GfGameInsideBattleLock::isInsideBattleLock(GF_OBJ_HANDLE* handle) const {
    GfObjAcc acc(handle);
    GfObj* obj = acc.getObj();
    if (obj == nullptr) {
        return false;
    }
    if (obj->m_type != 5) {
        return false;
    }
    mm::Vec3 pos;
    if (acc.isValidTransform()) {
        pos = acc.getWorldTransform().position;
    } else {
        pos = GfObjUtil::getObjSetup(handle)->m_initialPos;
    }
    return isInside(pos);
}

bool GfGameInsideBattleLock::isInside(GF_OBJ_HANDLE* handle) {
    GfObjAcc acc(handle);
    if (acc.getType() != 5) {
        return false;
    }
    GfGameInsideBattleLock* battleLock = get();
    auto it = battleLock->m_infos.find(handle);
    if (it == battleLock->m_infos.end()) {
        return false;
    }
    if (it->second.m_updateCount != battleLock->m_updateCount) {
        return false;
    }
    return it->second.m_inside;
}

bool GfGameInsideBattleLock::isInside(const mm::Vec3& pos) {
    bool inside = false;
    auto f = [&inside, pos](const gmk::AGmkBase& gmk) {
        const gmk::GmkBattleLock& lock = static_cast<const gmk::GmkBattleLock&>(gmk);
        if (lock.m_collision.m_coliObject != nullptr) {
            inside = lock.isInsideShape(pos, 0.0f);
        }
    };
    if (!gmk::GmkManager::get()->traverseGmkInst(gmk::GmkBattleLock::TYPE, f)) {
        return false;
    }
    return inside;
}

template <typename T>
void GfGameInsideBattleLock::updateInfoByGmk() {
    auto f = [this](const gmk::AGmkBase& gmk) {
        const T& enemy = static_cast<const T&>(gmk);
        if (!enemy.isValid()) {
            return;
        }
        unsigned int num = enemy.m_insts.m_popInfo.getGobInstNum();
        for (unsigned int i = 0; i < num; ++i) {
            GF_OBJ_HANDLE* handle = enemy.m_insts.getGobInst(i);
            bool inside = isInsideBattleLock(handle);
            Info& info = m_infos[handle];
            info.m_inside = inside;
            info.m_updateCount = m_updateCount;
        }
    };
    gmk::GmkManager::get()->traverseGmkInst(T::TYPE, f);
}

}  // namespace gf
