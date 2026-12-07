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
    virtual void update(GF_MENU_UPDATE_INFO);  // slot 4
    bool seqLogTaskComplete(GF_MENU_SEQ_DELTA);
    // 2.0.0's symbols name it. What it does: GfMenuObjUtil::playJingle(6), returns true.
    bool seqOrderJingle(GF_MENU_SEQ_DELTA);
    // 2.0.0's symbols name it. What it does: GfMenuObjUtil::playJingle(7), returns true.
    bool seqCompleteJingle(GF_MENU_SEQ_DELTA);
    bool seqTitleStart(GF_MENU_SEQ_DELTA);  // TitleListener queues it
    bool seqTitleEndWait(GF_MENU_SEQ_DELTA);
    bool seqLogStart(GF_MENU_SEQ_DELTA);
    bool seqLogNextWaitInfo(GF_MENU_SEQ_DELTA);
    bool seqLogNextEnd(GF_MENU_SEQ_DELTA);
    bool seqOrderWait(GF_MENU_SEQ_DELTA);
    void setupLogClear();
    bool seqLogOut(GF_MENU_SEQ_DELTA);
    bool seqTitleFadeInText(GF_MENU_SEQ_DELTA);
    bool seqTitleFadeInScenario(GF_MENU_SEQ_DELTA);
    bool seqTitleFadeOutScenario(GF_MENU_SEQ_DELTA);
    bool seqTitleFadeInNormal(GF_MENU_SEQ_DELTA);
    bool seqTitleFadeOutNormal(GF_MENU_SEQ_DELTA);
    bool seqLogIn(GF_MENU_SEQ_DELTA);
    bool seqLogOpen(GF_MENU_SEQ_DELTA);
    bool seqOrderStart(GF_MENU_SEQ_DELTA);
    bool seqLogNext(GF_MENU_SEQ_DELTA);
    void setupLog();
    void setupLogItem();
    bool seqLogClose(GF_MENU_SEQ_DELTA);
    bool seqLogCloseEnd(GF_MENU_SEQ_DELTA);
    bool seqOrderActivation(GF_MENU_SEQ_DELTA);
    bool seqOrderWaitCtrl(GF_MENU_SEQ_DELTA);
    bool seqCompleteStart(GF_MENU_SEQ_DELTA);  // CompleteListener queues it
    bool seqCompleteWaitCtrl(GF_MENU_SEQ_DELTA);
    bool seqCompleteWait(GF_MENU_SEQ_DELTA);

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
    bool pad_940;  // cleared by the constructor
    int m_infoCtrl;  // seqLogNextWaitInfo waits for this control to finish (the name is not the original's)
    bool pad_948;  // cleared by the constructor; seqTitleFadeInText tests it
    // the reward window's call context: CompleteListener creates it on the first complete event (0x21) and opens
    // GfMenuObjQuestReward under it; the destructor releases it (the name is not the original's)
    GfMenuCallContext* m_rewardContext;
    // setupLog: the quest's task count (GfQuestInfo::getQuestTaskInfo; the name is not the original's)
    unsigned int m_taskCount;
    unsigned char pad_95C[4];
};
}  // namespace gf

#endif
