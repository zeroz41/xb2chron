#ifndef CLASSES_ML_DEVPERFNX_H
#define CLASSES_ML_DEVPERFNX_H

#include "classes/ml/DevPerf.h"
#include "classes/ml/WorkCpu.h"
#include "nn/oe.h"

namespace ml {
// the base at 0x8: ml::DevPerfNx's destructor passes it to WorkCpu::removeSystemInfoListener(IWorkInfomation*)
class IWorkInfomation {
public:
    virtual ~IWorkInfomation() {}
    virtual void changeOperationMode(DevPerfOperationMode mode) = 0;
    virtual void changePerformanceMode(DevPerfMode mode) = 0;
    // Switch 2: the graphics scale changed (DevPerfNx keeps it at 0x24)
    virtual void fn_7100B93410(int scale) = 0;
    virtual void resumeApplication() = 0;
};

// table 0x7100B76808
class DevPerfNx : public TUnk_B76808, public IWorkInfomation {
public:
    // out of line on Switch 2: ml::DeviceNx::createDevice calls it after operator new(0x30)
    DevPerfNx();
    virtual ~DevPerfNx();  // slot 0
    virtual void update();  // slot 2
    virtual DevPerfOperationMode getOperationMode() const;  // slot 3
    virtual DevPerfMode getPerformanceMode() const;  // slot 4
    virtual int getFocusState() const;  // slot 5
    virtual int fn_7100B93480() const;  // slot 6 (Switch 2): the graphics scale
    virtual void setPerfConfig(DevPerfMode mode, DevPerfConfig config);  // slot 7
    virtual DevPerfConfig getPerfConfig(DevPerfMode mode) const;  // slot 8
    virtual void changeOperationMode(DevPerfOperationMode mode);  // slot 9
    virtual void changePerformanceMode(DevPerfMode mode);  // slot 10
    virtual void fn_7100B93410(int scale);  // slot 11 (Switch 2): keeps the new graphics scale
    virtual void resumeApplication();  // slot 12

    // the member names are not the original's
    DevPerfConfig m_perfConfig[3];        // 0x10 setPerfConfig stores the config by mode
    DevPerfOperationMode m_operationMode;  // 0x1C changeOperationMode
    DevPerfMode m_performanceMode;        // 0x20 changePerformanceMode
    int m_graphicsScale;                  // 0x24 (Switch 2) the SDK's graphics scale: 1 or 2, else 0
    int m_focusState;                     // 0x28 update: the SDK's focus state, 0 when out of range
};
}  // namespace ml

#endif
