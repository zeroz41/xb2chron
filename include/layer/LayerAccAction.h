#ifndef LAYER_LAYERACCACTION_H
#define LAYER_LAYERACCACTION_H

namespace layer { class LayerBase; }
namespace layer { class LayerActBase; }

namespace layer {
// access to a layer object's actions (animations): UIImageObject starts, stops and reads them
class LayerAccAction {
public:
    LayerAccAction(LayerBase* layer);
    bool isActionData() const;  // it has actions
    bool isRunning() const;
    unsigned int getRunningActIdx() const;
    void setRunningActSec(float sec);
    unsigned int getActionMax() const;
    float getActionSec(unsigned int index) const;  // the action's length in seconds
    bool actionIdx(unsigned int index);  // starts the action; false when there is no such action
    bool actionID(unsigned int id);
    bool actionName(const char* name);  // starts the action of that name; false when there is none
    void actionEnd();
    // m_layer as the action object it is (defined in LayerAccObjBase.cpp; setRunningActSec reads m_layer again for
    // each store; the name is not the original's)
    inline LayerActBase* getActBase() const;

    LayerBase* m_layer;  // the constructor's
};
}  // namespace layer

#endif
