#ifndef AI_EVENT_H
#define AI_EVENT_H

namespace ai {

// what a behavior node's onEvent receives
class Event {
public:
    // 1: the node's active state changed (BehaviorNode::setActiveNotiryChildren); 4: its tree is cleaned up
    // (BehaviorTree::cleanup, to the nodes whose flags ask for it)
    int m_type;
};

// the events by type, as the nodes' handlers take them (1.0.0's TaskFieldSensor::onChangeActivate and
// TaskFieldFollowMainPc::onCreate name them): type 1 a change of the node's active state, type 2 its creation.
// Only the activate event carries the state: Switch 2's createTask keeps its 4-byte create event at sp+0xc
// (AIAgentField::setup), so the base has no second field
class ActivateEvent : public Event {
public:
    bool m_active;  // the new state
};
class CreateEvent : public Event {};
class DestroyEvent : public Event {};

}  // namespace ai

#endif
