#ifndef CLASSES_ANM_ADDBLENDTREE_H
#define CLASSES_ANM_ADDBLENDTREE_H

#include "anm/AsmBlender.h"
#include "mm/mtl/Vector.h"

namespace anm { class AsmListener; }
namespace anm { class Variable; }
namespace anm { struct ResAddTree; }
namespace anm { struct ResStateData; }
namespace mm { namespace mtl { class IAllocator; } }

namespace anm {
// table 0x7100E4FD78; a state playing its base clips at its weight and adding the rest, each weighted by a float
// variable (the fields' names are not the original's)
class AddBlendTree : public ::anm::AsmState {
public:
    // pClips: room for the clips (the Switch 2 createState places them right after the state); without it the state
    // allocates them and owns them (the default keeps the not yet rewritten Switch 1 form of createState building)
    AddBlendTree(const ResStateData* pRes, const ResAddTree* pTree, mm::mtl::Vector<Variable>& variables,
                  mm::mtl::IAllocator& allocator, AsmClip* pClips = nullptr);
    virtual ~AddBlendTree();  // slot 0
    virtual void attach(AsmBlender* blender);  // slot 2
    virtual void dettach(AsmBlender* blender);  // slot 3
    virtual void onEnter(AsmListener* listener);  // slot 4
    virtual void onLeave(AsmListener* listener);  // slot 5
    virtual void update(float dt, AsmListener* listener);  // slot 6
    virtual void setLocalTime(float time);  // slot 7
    virtual float getLocalTime() const;  // slot 8
    virtual void onSetSpeed();  // slot 9
    virtual void onSetWeight();  // slot 10
    virtual AsmClip* getBaseClip() const;  // slot 11
    // the clips' weights from the variables' values
    void adjustWeight();

    const ResAddTree* m_pTree;
    AsmClip* m_pClips;          // one per clip of the state, the caller's room or from the allocator
    unsigned int m_clipCount;
    const mm::mtl::Vector<Variable>* m_pVariables;  // the state machine's (adjustWeight reads them through the const index)
    bool m_ownsClips;           // the clips came from the allocator: the destructor frees them
};
}  // namespace anm

#endif
