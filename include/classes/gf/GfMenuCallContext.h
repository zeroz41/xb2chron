#ifndef CLASSES_GF_GFMENUCALLCONTEXT_H
#define CLASSES_GF_GFMENUCALLCONTEXT_H

#include "classes/mm/mtl/ReferenceObject.h"
#include "mm/mtl/FixedVector.h"

namespace gf {
// table 0x7100B5E3F0; GfMenuCallManager releases it through reference_object.h
class GfMenuCallContext : public ::mm::mtl::ReferenceObject {
public:
    // what a menu reports back: GfMenuCallManager copies it from a UI event's parameters
    // (the field names are not the original's: GfMenuCallManager::reciveUIEvent fills m_value from the event's
    // second parameter and m_id from its first, and passes them on to the handler in that order's reverse)
    struct GfMenuResult {
        int m_value;
        int m_id;
    };
    // Switch 2's is out of line (0x71003C51A0, called by create) and numbers the context itself
    GfMenuCallContext();
    virtual ~GfMenuCallContext();  // slot 0
    static GfMenuCallContext* create();
    int getState();
    bool isTerm() const;
    bool isActive() const;
    void reset();
    void terminate();
    void abort();
    bool popResult(GfMenuResult& result);
    void addResult(const GfMenuResult& result);
    void setup(unsigned int handle, unsigned int objectId);
    void callNext(unsigned int objectId);
    unsigned int m_id;        // numbered by create; GfMenuCallManager finds a context by it
    unsigned int m_objectId;  // the menu object it calls (setup, callNext); GfMenuObject::startCallContext passes
                              // the number it gives getAttachedObject
    unsigned int m_handle;    // its UI object's (setup), 0 once terminated
    mm::mtl::FixedVector<GfMenuResult, 4> m_results;  // addResult, popResult
    bool m_terminated;        // terminate sets it, setup and reset clear it
};
}  // namespace gf

#endif
