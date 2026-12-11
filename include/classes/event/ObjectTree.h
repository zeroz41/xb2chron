#ifndef CLASSES_EVENT_OBJECTTREE_H
#define CLASSES_EVENT_OBJECTTREE_H

#include "classes/event/Object.h"

namespace event {
// table 0x7100B3DCB0
class ObjectTree : public ::event::Object {
public:
    // type 1. Out of line on Switch 2 (0x710011D870, ObjectList's constructor calls it for its root and category
    // objects; 2.0.0's ObjectTree::ObjectTree(char const*))
    ObjectTree(const char* name);
    virtual ~ObjectTree();  // slot 0
};
}  // namespace event

#endif
