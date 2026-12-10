#ifndef CLASSES_GF_GFCOMBEHAVIOR_H
#define CLASSES_GF_GFCOMBEHAVIOR_H

#include "mm/mtl/RTTI.h"
#include "classes/gf/GfComponent.h"
#include "fw/Allocator.h"
#include "gf/PluginManager.h"

namespace fw { class UpdateInfo; }
namespace gf { class CallBackCache; }
namespace gf { class GfComAsm; }
namespace gf { class GfComEvtAnim; }
namespace gf { class FootIkControllerPlugin; }

namespace gf {
// table 0x7100B65EE0
class GfComBehavior : public ::gf::GfComponent {
public:
    GfComBehavior() : m_pluginManager(fw::Allocator::getProcAllocator()) {}
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual ~GfComBehavior() {}  // slot 1: inline (GfComBehaviorMapLodAnim's deleting one has its body)
    virtual void changeLayer(unsigned int, unsigned int);  // slot 3
    virtual void update(fw::UpdateInfo const&) = 0;  // slot 5
    virtual void procAnimCallback(gf::GfComAsm*, gf::CallBackCache const&);  // slot 6
    // what the asm component calls back with its animation events
    void callbackAnim(gf::GfComAsm* com, const gf::CallBackCache& cache);
    // the events every behavior handles ("footStep", "attachmentTrans"): whether it was one
    bool procAsmCallbackCommon(const gf::CallBackCache& cache);
    // what an event animation calls back with: only the common events
    void callbackAnimForEvent(gf::GfComEvtAnim* com, const gf::CallBackCache& cache);
    // the plugin at index as a T, none when there is none or it is another kind (inline: the name is not the
    // original's)
    template <typename T>
    T* getPlugin(unsigned int index) const {
        if (index < m_pluginManager.m_plugins.size()) {
            Plugin* plugin = m_pluginManager.m_plugins[index];
            if (plugin != nullptr) {
                return plugin->getRTTI()->isKindOf(&T::m_rtti) ? static_cast<T*>(plugin) : nullptr;
            }
        }
        return nullptr;
    }
    // its FootIkControllerPlugin, none when there is none or it is another kind: Switch 2 has it out of line
    // (callbackAnim's "ikEvent" calls it with the behavior; 2.0.0 and Switch 1 inline it there, so no name)
    FootIkControllerPlugin* fn_710057F560() const;
    static mm::mtl::RTTI m_rtti;
    PluginManager m_pluginManager;  // destroyed by the destructor
};
}  // namespace gf

#endif
