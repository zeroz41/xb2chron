#ifndef CLASSES_EVENT_CMDQUEUE_H
#define CLASSES_EVENT_CMDQUEUE_H

#include "classes/event/CmdItem.h"
#include "classes/event/ICmd.h"
#include "classes/event/ICmd/Param.h"
#include "mm/mtl/FixedVector.h"

namespace event {
// a template: 4 instances in the module
template <unsigned long T0, int T1>
class CmdQueue {
public:
    virtual ~CmdQueue() {}  // slot T1
    void update();
    // the commands destroyed from the last (RandManager::clear inlines it)
    void clear() { m_items.clear(); }
    bool empty() const { return m_items.empty(); }
    // removes the item running cmd (out of line in CharaObj.cpp, one instance per queue size)
    void erase(const ICmd* cmd);
    // erases every command, first to last (CharaObj::clear inlines it); the name is not the original's
    void eraseAll() {
        while (!empty()) {
            erase(m_items.begin()->m_cmd);
        }
    }
    // whether cmd is queued (inlined by the event script commands and CharaObj::stopHead); the name is not the original's
    // not const: the original reads the item through the mutable operator[] (the room plus 8, then i * 0x128 added in
    // the load: ScriptCharaFacial::doit), which the const operator[] does not give
    bool contains(const ICmd* cmd) {
        for (unsigned int i = 0; i < m_items.size(); i++) {
            if (m_items[i].m_cmd == cmd) {
                return true;
            }
        }
        return false;
    }
    // queues cmd with its parameters, dropping the oldest while the queue is full (one instance per queue size)
    void push_back(ICmd* cmd, const CmdParam& param);
    mm::mtl::FixedVector<CmdItem, T0> m_items;  // 0x8 (the name is not the original's)
};
template <unsigned long T0, int T1>
void CmdQueue<T0, T1>::erase(const ICmd* cmd) {
    for (CmdItem* it = m_items.begin(); it != m_items.end(); ++it) {
        if (it->m_cmd == cmd) {
            it->m_cmd->term();
            m_items.erase(it);
            return;
        }
    }
}

// runs the queued commands from the first until one waits: a command returning 2 keeps running and the next one
// runs too, 1 is finished (terminated, erased, the queue run again from the first after the running ones), 0 stops
// the queue; then every item's wait counts down
template <unsigned long T0, int T1>
void CmdQueue<T0, T1>::update() {
    unsigned int running = 0;
    unsigned int i = 0;
    CmdItem* it = m_items.begin();
    while (true) {
        if (it == m_items.end() || it->m_wait > 0) {
            break;
        }
        if (running > i) {
            ++it;
            i++;
            continue;
        }
        int result = it->m_cmd->update(ICmd::Param(it->m_param, it->m_count));
        if (it->m_count != 0x7fffffff) {
            it->m_count++;
        }
        if (result == 2) {
            ++it;
            running++;
            i++;
        } else if (result == 1) {
            it->m_cmd->term();
            m_items.erase(it);
            i = 0;
            it = m_items.begin();
        } else if (result == 0) {
            break;
        }
    }
    for (unsigned int j = 0; j < m_items.size(); j++) {
        if (m_items[j].m_wait > 0) {
            m_items[j].m_wait--;
        }
    }
}

template <unsigned long T0, int T1>
void CmdQueue<T0, T1>::push_back(ICmd* cmd, const CmdParam& param) {
    while (m_items.size() >= m_items.capacity()) {
        m_items.erase(m_items.begin());
    }
    cmd->init();
    m_items.push_back(CmdItem(cmd, param));
}
}  // namespace event

#endif
