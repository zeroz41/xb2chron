#ifndef NN_NFP_H
#define NN_NFP_H

#include "nn/result.h"
#include "nn/os.h"
#include "nn/hid.h"

namespace nn { namespace nfp {

// the SDK's amiibo (NFP) library, as the Switch 2 module imports it (the functions' mangled names give the types;
// the sizes come from the one user, fw::TUnk_E1D820: handles 8 bytes apart, TagInfo at 0x128 up to ModelInfo at
// 0x180, ModelInfo and CommonInfo 0x40 each)
struct DeviceHandle {
    unsigned char _id[8];
};
struct TagInfo {
    unsigned char pad_0[0x58];
};
struct ModelInfo {
    unsigned char characterId[3];  // fw::TUnk_E1D820::fn_71001550D0 reads the three bytes as one id
    unsigned char seriesId;
    unsigned short numberingId;  // gf::util::fn_7100660B70 returns it
    unsigned char nfpType;
    unsigned char _reserved[0x39];
};
struct CommonInfo {
    unsigned char pad_0[0x40];
};

// GetState's values (the library's state: 1 once Initialize ran)
enum State {
    State_None = 0,
    State_Init = 1,
};
// GetDeviceState's values (TUnk_E1D820 starts detection in Init or Deactive, keeps waiting in Search or Active)
enum DeviceState {
    DeviceState_Init = 0,
    DeviceState_Search = 1,
    DeviceState_Active = 2,
    DeviceState_Deactive = 3,
    DeviceState_Mount = 4,
};
enum ModelType {
    ModelType_Amiibo = 0,
};
enum MountTarget {
    MountTarget_Rom = 1,
};

Result Initialize();
Result Finalize();
State GetState();
Result ListDevices(DeviceHandle* devices, int* count, int capacity);
Result GetNpadId(hid::NpadIdType* id, const DeviceHandle& device);
Result AttachActivateEvent(os::SystemEventType* event, const DeviceHandle& device);
Result AttachDeactivateEvent(os::SystemEventType* event, const DeviceHandle& device);
Result AttachAvailabilityChangeEvent(os::SystemEventType* event);
DeviceState GetDeviceState(const DeviceHandle& device);
Result StartDetection(const DeviceHandle& device);
Result Mount(const DeviceHandle& device, ModelType modelType, MountTarget mountTarget);
Result Unmount(const DeviceHandle& device);
Result GetTagInfo(TagInfo* info, const DeviceHandle& device);
Result GetModelInfo(ModelInfo* info, const DeviceHandle& device);
Result GetCommonInfo(CommonInfo* info, const DeviceHandle& device);

}}  // namespace nn::nfp

#endif
