#include "mm/mtl/FixedVector.h"
#include "classes/fw/ManagerObject.h"
#include "classes/fw/ManagerRegister.h"

namespace fw {

ManagerRegister::ManagerRegister() {}

ManagerRegister::~ManagerRegister() {}

// the objects' search (Switch 2 keeps this hand loop's form, as Framework's pause trigger search)
static inline ManagerObject** findObject(mm::mtl::FixedVector<ManagerObject*, 256>& objects, ManagerObject* object) {
    for (ManagerObject** it = objects.begin(); it != objects.end(); ++it) {
        if (*it == object) {
            return it;
        }
    }
    return objects.end();
}

void ManagerRegister::regist(ManagerObject* object) {
    if (object != nullptr) {
        if (findObject(m_objects, object) == m_objects.end()) {
            m_objects.push_back(object);
        }
    }
}

void ManagerRegister::remove(ManagerObject* object) {
    if (object != nullptr) {
        ManagerObject** it = findObject(m_objects, object);
        if (it != m_objects.end()) {
            m_objects.erase(it);
        }
    }
}

bool ManagerRegister::initialize() {
    if (m_objects.empty()) {
        return true;
    }
    bool result = true;
    for (mm::mtl::FixedVector<ManagerObject*, 256>::iterator it = m_objects.begin(); it != m_objects.end(); ++it) {
        ManagerObject* object = *it;
        if (!object->isInitialized()) {
            bool initialized = object->initialize();
            result = false;
            if (initialized) {
                object->m_flags |= 1;
            }
        }
    }
    return result;
}

bool ManagerRegister::finalize() {
    if (m_objects.empty()) {
        return true;
    }
    bool result = true;
    for (int i = m_objects.size(); i > 0; i--) {
        ManagerObject* object = m_objects[i - 1];
        if (!object->isFinalized()) {
            bool finalized = object->finalize();
            result = false;
            if (finalized) {
                object->m_flags |= 2;
            }
        }
    }
    return result;
}

void ManagerRegister::enterFinalizeApplet() {
    for (mm::mtl::FixedVector<ManagerObject*, 256>::iterator it = m_objects.begin(); it != m_objects.end(); ++it) {
        (*it)->enterFinalizeApplet();
    }
}

}  // namespace fw
