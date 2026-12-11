#ifndef CLASSES_EVENT_TODOMANAGER_H
#define CLASSES_EVENT_TODOMANAGER_H

#include "classes/event/Param.h"
#include "classes/event/TodoItem.h"
#include "classes/event/ITodo.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"

namespace event { enum MSG_TYPE : int; class ITodo; }

namespace event {
// table 0x7100B3DBA8; base at 0x0 event::IManager, base at 0x8 mm::mtl::Singleton<event::TodoManager>
class TodoManager : public IManager, public mm::mtl::Singleton<TodoManager> {
public:
    // out of line (mm::mtl::Singleton<event::TodoManager>::getPtr's static calls it)
    TodoManager();
    virtual ~TodoManager();  // slot 0
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2
    // the script plugins' commands: exec makes the command, which then runs with a copy of the parameters
    void add(ITodo* (*exec)(), const Param& param);
    void updateAdd();
    static Param s_zero;
    // each item's parameters as text into m_texts while m_dispFlags bit 0 is set (2.0.0 0x7100139A70; Switch 2
    // inlines it into OnEventProc's message 14)
    void update();
    void render();
    // deletes every item's command, empties the queue (2.0.0 0x710013975C; inline on Switch 2: the destructor and
    // OnEventProc's messages 4, 7, 8 and 12)
    void clear() {
        for (unsigned long i = 0; i < m_items.size(); i++) {
            if (m_items[i].m_todo) {
                delete m_items[i].m_todo;
                m_items[i].m_todo = nullptr;
            }
        }
        m_items.clear();
        m_runCount = 0;
        m_state = 0;
    }
    // zeroed by the constructor and clear, read nowhere in 2.0.0 or Switch 2 (the name is not the original's)
    unsigned int m_state;  // 0x10
    // bit 0 (byte test): update dumps the items, render draws them (the name is not the original's)
    unsigned int m_dispFlags;  // 0x14
    mm::mtl::FixedVector<TodoItem, 128> m_items;  // 0x18 (count 0x8c18); the name is not the original's
    // how many items have run: add runs item m_runCount and counts it, render greys the items from it on, updateAdd
    // drops the ones not run (2.0.0's doit/undo/redo move it); the name is not the original's
    long m_runCount;  // 0x8c20
    // each item's parameters as text (update; render draws them); the name is not the original's
    mm::mtl::FixedVector<mm::mtl::FixStr<256>, 128> m_texts;  // 0x8c28 (count 0x10e28)
};
}  // namespace event

#endif
