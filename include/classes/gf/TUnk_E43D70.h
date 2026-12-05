#ifndef CLASSES_GF_TUNK_E43D70_H
#define CLASSES_GF_TUNK_E43D70_H

#ifdef XC2_SW2
namespace gf {

// table 0x7100E43D70. Placeholder name: a class new in Switch 2 (unit_710062D300), vtable lbl_7100E43D70 (no RTTI; slots fn_710062DB20,
// fn_710062DC50). Its constructor fn_710062D8A0 stores this in s_instance, stores the vtable and an allocator (+0x8,
// +0x28) and clears the group list (+0x10-+0x20: 0x50-byte groups); fn_710062DB20 resets the vtable and frees each
// group's list, so it is the destructor. fn_710062EAF0 clears s_instance.
class TUnk_E43D70 {
public:
    virtual ~TUnk_E43D70();
    // Placeholder name. What it does: for the first group with a selected member (+0x4 >= 0) that lists id (its
    // 0x18-byte members from +0x10 to +0x18 start with an id), writes the selected member's id to out and answers
    // true; false for id 0 or no such group. gf::DataObjDriver's blade getters run the driver's blade through it.
    bool fn_710062E580(unsigned int id, unsigned int& out);

    // proposed name (lbl_7100E9A2E0): the one instance, set by the constructor
    static TUnk_E43D70* s_instance;
};

}  // namespace gf
#endif

#endif
