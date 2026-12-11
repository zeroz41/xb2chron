#ifndef CLASSES_GF_GFQUESTMANAGER_H
#define CLASSES_GF_GFQUESTMANAGER_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "gf/QuestID.h"
#include "gf/QuestListAcc.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedQueue.h"
#include "mm/mtl/FixedList.h"
#include "mm/mtl/FixedVector.h"
#include "gf/QuestParam.h"
#include "gf/GfQuestInfo.h"
#include "gf/GfQuestReward.h"

namespace gf { class GfQuestManager; }
namespace gf { enum GEV : int; class MapjumpCallbackInfo; class QuestCompleteParam; class QuestCompleteChildParam; }
namespace gf { class GfSetupParam; class IQuestEvent; class GfBdatQuest; class GfQuestEvent; class GfQuestTarget; }
namespace fw { class UpdateInfo; }

namespace gf { enum RELOAD_BDAT : int; }
namespace gf {
// an element of GfQuestManager's order queues (FixedQueue<gf::QuestData, 8000>::insert's signature names it): 4
// bytes, the quest (getOrderQuest(unsigned) returns it)
class QuestData {
public:
    // out of line (removeOrder, resetQuest and addEntryQuest call it)
    QuestData(QuestID id);
    // setupAchievementTaskCheck finds the quest in a queue before it pushes it
    bool operator==(const QuestData& other) const {
        return m_id == other.m_id;
    }

    QuestID m_id;  // the name is not the original's
};

// table 0x7100B56DB0
class GfQuestManager : public ::mm::mtl::PtrSingleton< ::gf::GfQuestManager> {
public:
    GfQuestManager(const GfSetupParam& param);
    // inline (no symbol in either build): the constructor's setup after the member initializers. The name follows
    // the gf managers' own initialize(const GfSetupParam&) symbols (GfAssetManager, GfFieldManager, GfGameManager...),
    // not this class's; the constructor must pass param on for build() to hand it over (dead-argument elimination
    // drops it otherwise).
    void initialize(const GfSetupParam& param);
    static void build(const GfSetupParam& param);
    static void destroy();
    // empties the order, complete and link lists and the queued event parameters, then rebuilds the order list
    static void setupGame();
    static void removeOrder(QuestID id);
    // resets the quest and its chain of next quests when its cancel condition holds
    static void cancelCondition(QuestID id);
    // the parent quest of next takes state; pad_2E160 gets id
    static void setCompleteState(QuestID id, QuestID next, QSTATE state);
    static void updateQuestTask(const QuestData& data);
    // updates the tasks of pad_3E418's quests, taking up to 8 a call unless m_requestOrderQuest is set
    void updateParallelTask();
    // updates the tasks of the ordered quests (category 3 first), checking the completions each pass queues
    void updateSortQuestTask();
    // adds id to the link list of its linked quest, making one when there is none
    void reqistLinkQuest(QuestID id);
    static void resetQuest(QuestID id);
    // orders the quest
    void acceptOrder(QuestID id);
    // the quests linked to id (GfMenuLocation::refreshLocatorFromQuest makes locators for the uncompleted ones)
    static void getLinkQuest(mm::mtl::FixedVector<QuestID, 16>& quests, QuestID id);
    void destroyEvent();
    static void addEvent(IQuestEvent* event);
    static void removeEvent(IQuestEvent* event);
    static ::mm::mtl::FixedQueue<QuestData, 15000>* getOrderAchievementQuest();
    static ::mm::mtl::FixedQueue<QuestData, 8000>* getOrderQuest();
    static void update(const fw::UpdateInfo& info);
    void updateOrderQuest();
    static void updateCurrentTaskCondition();
    void refreshOrderQuestList();
    void setupParallelTaskCheck();
    void setupAchievementTaskCheck();
    void addEntryQuest(QuestID id);
    static void refreshQuestTaskState();
    static void eventCheckTaskAll();
    static void eventChangeCurrentQuest(QuestID before, QuestID after);
    static void setCurrentQuest(QuestID id);
    // members whose bodies never use this: callers pass any value (setCurrentQuest passes what its call left in x0)
    // members whose bodies never use this: setCurrentQuest calls them with whatever x0 holds (clang passes undef for
    // the dead this), and they take the quest in w1
    void setCurrentQuestScenario(QuestID id);
    void setCurrentQuestSelect(QuestID id);
    static void setCurrentQuestForScenario();
    static QuestID getPrevCompleteQuest();
    static QuestID getLastOrder();
    static unsigned int getOrderQuestMax();
    static unsigned int getOrderQuestMaxWithAchievement();
    static QuestID getOrderQuest(unsigned int index);
    // the ordered quest of the purpose (GfQuestUtil::addTaskHanyouCount)
    static QuestID getOrderQuestId(unsigned int purposeId);
    static unsigned int getReduceHpQuestMax();
    static QuestID getReduceHpQuest(unsigned int index);
    static void requestOrderAchievementQuestForce();
    static void resetBattleTaskForPlayerDead();
    static QuestID getOrderQuestWithAchievement(unsigned int index);
    static void requestOrderQuestForce();
    static void gevBattleEnd();
    static void gevPlayEvent(GEV gev, unsigned int id);
    // SCOM_REFRESH_COMPASS's and SCOM_BATTLE_TASK_RESET's requests, three frames after they are made
    static void requestRefreshQuestTaskState();
    static void setCompleteQuest(QuestID id, QuestID next, QSTATE state);
    static void resetBattleTaskForBattleEnd();
    static void gevReloadBdat(RELOAD_BDAT, unsigned int);
    static void gevChangeWeather(unsigned int, unsigned int);
    static void gevChangeTimeRange(unsigned int);
    static void gevItemAdd(unsigned int, int);
    virtual ~GfQuestManager();  // slot 0
    static void entryOrderAchievQuest(gf::QuestID id);
    // whether the quest's order opened (GfQuestEvent::setQuestEntry tests it)
    static bool openOrder(gf::QuestID id, bool notify);
    static bool getRewardItem(GfQuestReward& reward, gf::QuestID id, bool);
    static gf::QuestID getCurrentQuest(QTYPE type);
    static void eventChangeQuestState(gf::QuestID id, gf::QSTATE before, gf::QSTATE after);
    static void addCompleteQuest(gf::QuestID id);
    static gf::QuestID getProgressCurrentQuest(gf::QTYPE type);
    static void gevMapjump(gf::GEV gev, const gf::MapjumpCallbackInfo& info);
    static void gevMercenariesMissionFlag(unsigned int, unsigned int, unsigned int);
    static void eventCheckTask(gf::QuestID id);
    // GfQuestTask::setupOrderTask passes an affinity chart quest and updateQuestTask's state (2 or more) when its
    // level is complete
    // fn_71003772D0 passes a collect task whose count changed
    static void eventChangeTaskState(const QuestTaskParam& param);
    static void checkQuestComplete(gf::QuestID id, gf::QSTATE state);
    // the event* functions queue their parameters (kinds of QuestParam) for flushEventParam
    static void eventOrderQuest(QuestID id);
    static void eventCompleteQuest(QuestID id, QSTATE state);
    static void eventCompleteChildQuest(QuestID id);
    static void eventAchievementCount(QuestID id);
    // passes the parameters to every event of m_events, by their kind
    static void flushEventParam(const QuestParam* param);
    // a member whose body never uses this (openOrder calls it with whatever x0 holds); whether the quest is ordered
    bool setOrder(QuestID id);
    // setOrder's part after its checks (2.0.0 names it; Switch 2 keeps it out of line, its callers pass no this):
    // accepts the quest and its next one, then queues the order event
    void orderQuest(QuestID id);
    // addEntryQuest's ordering of the entries (the queue's insert position) against the quest it holds
    class compEntryQuest {
    public:
        bool operator()(const QuestData& data) const;

        QuestID m_id;  // the name is not the original's
    };

    static GfQuestManager* s_pThis;
    static GfBdatQuest* s_bdat;
    static GfQuestEvent* s_event;
    static GfQuestTarget* s_target;

    // the field names below are not the original's: each is named after the functions that use it
    ::mm::mtl::FixedQueue<IQuestEvent*, 16> m_events;  // addEvent, removeEvent
    // the constructor sets it last, destroy clears it (the name is not the original's)
    bool m_active;
    ::mm::mtl::FixedQueue<QuestData, 8000> m_orderQuest;  // getOrderQuest
    ::mm::mtl::FixedQueue<QuestData, 15000> m_orderAchievementQuest;  // getOrderAchievementQuest
    // three more queues of 8000 (resetQuest picks one by the quest's category: 2, 3, 4 or 5); the element types are
    // inferred from their size
    ::mm::mtl::FixedQueue<QuestData, 8000> pad_16820;
    ::mm::mtl::FixedQueue<QuestData, 8000> pad_1E530;
    ::mm::mtl::FixedQueue<QuestData, 8000> pad_26240;
    // Switch 2 doubles both queues: getPrevCompleteQuest reads m_completeQuest's count at 0x2E350 (its elements stay
    // at 0x2DF50) and setCompleteState masks pad_2E160's index with 0xFF
    ::mm::mtl::FixedQueue<QuestID, 256> m_completeQuest;  // getPrevCompleteQuest reads its last (name not original)
    ::mm::mtl::FixedQueue<QuestID, 256> pad_2E160;  // setCompleteState pushes the quest (at 0x2E360 here)
    // a quest and its state (updateOrderQuest passes each to checkQuestComplete; the names are not the original's)
    struct CompleteCheck {
        // updateQuestTask finds the pair in the queue before it pushes it
        bool operator==(const CompleteCheck& other) const {
            return m_id == other.m_id && m_state == other.m_state;
        }

        QuestID m_id;
        QSTATE m_state;
    };
    ::mm::mtl::FixedQueue<CompleteCheck, 128> pad_2E370;
    QuestID m_lastOrder;  // getLastOrder
    // the event parameters the event* functions queue, flushed by flushEventParam, deleted by destroyEvent (the
    // name is not the original's)
    ::mm::mtl::FixedList<QuestParam*, 256> m_eventParams;
    ::mm::mtl::FixedQueue<QuestData, 15000> pad_2F9A8;  // the element type is inferred from its size
    ::mm::mtl::FixedQueue<QuestID, 1024> pad_3E418;  // the element type is inferred from its size
    ::mm::mtl::FixedQueue<QuestID, 1024> m_reduceHpQuest;  // getReduceHpQuest (the name is not the original's)
    // per quest, the quests linked to it, the first being the quest itself (reqistLinkQuest adds, getLinkQuest
    // copies one out; the name is not the original's)
    ::mm::mtl::FixedVector< ::mm::mtl::FixedVector<QuestID, 16>, 64> m_linkQuest;
    // set by requestRefreshQuestTaskState, requestOrderAchievementQuestForce and requestOrderQuestForce (the names
    // are not the original's)
    bool m_requestRefreshQuestTaskState;
    bool m_requestOrderAchievementQuest;
    bool m_requestOrderQuest;
};
}  // namespace gf

#endif
