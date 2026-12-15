#ifndef CLASSES_GF_GFMENUOBJQUESTLOG_H
#define CLASSES_GF_GFMENUOBJQUESTLOG_H

#include "classes/gf/GfMenuObject.h"
#include "classes/gf/GfMenuReferenceQuest.h"
#include "classes/gf/GfMenuReferenceNumber.h"
#include "classes/gf/GfMenuReferenceItem.h"
#include "gf/GfMenuSequence.h"
#include "mm/mtl/IntrusivePtr.h"

namespace gf { class QuestTaskParam; }
namespace gf { class GfMenuCallContext; }
#include "gf/QuestID.h"
namespace gf {
// table 0x7100B644A0
class GfMenuObjQuestLog : public ::gf::GfMenuObject {
public:
    static void completeTask(const QuestTaskParam& param);  // 1.0.0 symbol
    static void updateTask();  // 1.0.0 symbol
    static void lockLogOpen();  // 1.0.0 symbol
    static void unlockLogOpen();  // 1.0.0 symbol
    class CompleteListener;
    class LogListener;
    class OrderListener;
    class TitleListener;
    GfMenuObjQuestLog(unsigned int handle);
    virtual ~GfMenuObjQuestLog();  // slot 0
    // open the quest log for a quest just ordered / just completed, under a call context
    static void order(GfMenuCallContext* context, QuestID id);
    static void complete(GfMenuCallContext* context, QuestID id);
    static void openLog();
    static void closeLog();
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    bool seqLogTaskComplete(float deltaTime);
    // 2.0.0's symbols name it. What it does: the first task after index the log shows (GfQuestInfo::getTaskHide is 0),
    // below m_taskCount, else index. Caller: LogListener::reciveEvent.
    unsigned int nextTaskIndex(unsigned int index);
    // 2.0.0's symbols name it. What it does: GfMenuObjUtil::playJingle(6), returns true.
    bool seqOrderJingle(float deltaTime);
    // 2.0.0's symbols name it. What it does: GfMenuObjUtil::playJingle(7), returns true.
    bool seqCompleteJingle(float deltaTime);
    bool seqTitleStart(float deltaTime);  // TitleListener queues it
    bool seqTitleEndWait(float deltaTime);
    bool seqLogStart(float deltaTime);
    // Switch 2 only: seqLogOpen queues it on m_logSeq (seqLogStart's body: LAY_log's input enabled, done)
    bool fn_7100509640(float deltaTime);
    bool seqLogNextWaitInfo(float deltaTime);
    bool seqLogNextEnd(float deltaTime);
    bool seqOrderWait(float deltaTime);
    void setupLogClear();
    bool seqLogOut(float deltaTime);
    bool seqTitleFadeInText(float deltaTime);
    bool seqTitleFadeInScenario(float deltaTime);
    bool seqTitleFadeOutScenario(float deltaTime);
    bool seqTitleFadeInNormal(float deltaTime);
    bool seqTitleFadeOutNormal(float deltaTime);
    bool seqLogIn(float deltaTime);
    bool seqLogOpen(float deltaTime);
    bool seqOrderStart(float deltaTime);
    bool seqLogNext(float deltaTime);
    void setupLog();
    void setupLogItem();
    bool seqLogClose(float deltaTime);
    bool seqLogCloseEnd(float deltaTime);
    bool seqOrderActivation(float deltaTime);
    bool seqOrderWaitCtrl(float deltaTime);
    bool seqCompleteStart(float deltaTime);  // CompleteListener queues it
    bool seqCompleteWaitCtrl(float deltaTime);
    bool seqCompleteWait(float deltaTime);

    unsigned char pad_24[4];
    // the references the log's UI shows, created in initialize and released first in the destructor (one loop):
    // 0-2 GfMenuReferenceQuest, 3-4 GfMenuReferenceNumber, 5 GfMenuReferenceItem (the name is not the original's)
    mm::mtl::IntrusivePtr<mm::mtl::ReferenceObject> m_refs[6];
    // the reference at that index as its class (operator->'s assert; the name is not the original's)
    template <typename R>
    R* getRef(int index) const {
        return static_cast<R*>(m_refs[index].operator->());
    }
    // the log is shown: LogListener sets it when it queues seqLogIn (event 0x21) and clears it when it queues seqLogOut
    // (0x22); the name is not the original's
    bool m_logShown;
    // the log is open: set by seqLogOpen once its animation ends, cleared by seqLogCloseEnd (setupLog then updates
    // LAY_log_to_detail; the name is not the original's)
    bool m_logOpened;
    bool pad_5A;           // cleared by the constructor; seqLogCloseEnd queues seqLogOut when set
    // setupLog: the quest is visible in the quest list (shows LAY_log_to_detail; the name is not the original's)
    bool m_listVisible;
    // the sequences' names are not the original's: seqTitleStart's (12 jobs), the log's (seqLogTaskComplete,
    // seqLogCloseEnd) and the order/complete windows' (seqOrderWaitCtrl, seqCompleteWaitCtrl)
    GfMenuSequence<GfMenuObjQuestLog, 12> m_titleSeq;
    GfMenuSequence<GfMenuObjQuestLog, 8> m_logSeq;
    GfMenuSequence<GfMenuObjQuestLog, 8> m_orderSeq;
    // a sequence job's first pass is done (it started its control or animation and now waits for it); cleared by the
    // constructor and when the job ends (the name is not the original's)
    bool m_seqStarted;
    int m_infoCtrl;  // seqLogNextWaitInfo waits for this control to finish (the name is not the original's)
    // the title shows an order: OrderListener sets it on its open event (0x21), CompleteListener clears it on its own;
    // seqTitleStart then queues seqOrderActivation and seqTitleFadeInText skips the jingle (the name is not the original's)
    bool m_orderTitle;
    // the reward window's call context: CompleteListener creates it on the first complete event (0x21) and opens
    // GfMenuObjQuestReward under it; the destructor releases it (the name is not the original's)
    GfMenuCallContext* m_rewardContext;
    // setupLog: the quest's task count (GfQuestInfo::getQuestTaskInfo; the name is not the original's)
    unsigned int m_taskCount;
    unsigned char pad_95C[4];
};
}  // namespace gf

#endif
