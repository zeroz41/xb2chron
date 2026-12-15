// Wwise (Audiokinetic) 2024.1 code of unit_71009F3E60 (no symbols, no RTTI): the bank manager's bank list
// (TUnk_9F6480, unit_71009CF7B0.h). The names are not the original's.
#include "unit_71009F3E60.h"

// lbl_71011CAB10 (this unit's .bss); its construction and destruction are the unit's static initializer.
CAkLock TUnk_9F6480::s_lock;

// The bank readers' copies (unit_71009EBA20 calls them; the original has them here, in this order).
template TUnk_E5A598* AkIndexItem::fn_71009F3FA0<TUnk_E5A598>(AkUInt32, bool&);
template TUnk_E5D688* AkIndexItem::fn_71009F3FA0<TUnk_E5D688>(AkUInt32, bool&);
template TUnk_E5CEB0* AkIndexItem::fn_71009F3FA0<TUnk_E5CEB0>(AkUInt32, bool&);
template TUnk_E5E418* AkIndexItem::fn_71009F3FA0<TUnk_E5E418>(AkUInt32, bool&);
template TUnk_E5ACF8* AkIndexItem::fn_71009F3FA0<TUnk_E5ACF8>(AkUInt32, bool&);
template TUnk_E58FB0* AkIndexItem::fn_71009F3FA0<TUnk_E58FB0>(AkUInt32, bool&);
template TUnk_E59408* AkIndexItem::fn_71009F3FA0<TUnk_E59408>(AkUInt32, bool&);
template TUnk_9DA4A0* AkIndexItem::fn_71009F3FA0<TUnk_9DA4A0>(AkUInt32, bool&);
template TUnk_E5B600* AkIndexItem::fn_71009F3FA0<TUnk_E5B600>(AkUInt32, bool&);
template TUnk_E5B660* AkIndexItem::fn_71009F3FA0<TUnk_E5B660>(AkUInt32, bool&);
template TUnk_E5B6C0* AkIndexItem::fn_71009F3FA0<TUnk_E5B6C0>(AkUInt32, bool&);
template TUnk_E5A308* AkIndexItem::fn_71009F3FA0<TUnk_E5A308>(AkUInt32, bool&);
template TUnk_E5A728* AkIndexItem::fn_71009F3FA0<TUnk_E5A728>(AkUInt32, bool&);
template TUnk_E5A830* AkIndexItem::fn_71009F3FA0<TUnk_E5A830>(AkUInt32, bool&);
template TUnk_E5A980* AkIndexItem::fn_71009F3FA0<TUnk_E5A980>(AkUInt32, bool&);
template TUnk_E59980* AkIndexItem::fn_71009F3FA0<TUnk_E59980>(AkUInt32, bool&);

bool TUnk_9F6480::fn_71009F6480() {
    return m_list.fn_71009F64A0(11);
}

void TUnk_9F6480::fn_71009F6650() {
    m_list.Term();
}

TUnk_9EB7D0* TUnk_9F6480::fn_71009F67C0(TUnk_9F67C0Key in_key, AkUInt64 in_uMemoryKey) {
    AkAutoLock<CAkLock> lock(s_lock);
    return m_list.Exists(in_key, in_uMemoryKey);
}

void TUnk_9F6480::fn_71009F6880(TUnk_9F67C0Key in_key, AkUInt64 in_uMemoryKey) {
    AkAutoLock<CAkLock> lock(s_lock);
    m_list.Unset(in_key, in_uMemoryKey);
}
