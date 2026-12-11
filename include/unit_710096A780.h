#ifndef UNIT_710096A780_H
#define UNIT_710096A780_H

// Wwise (Audiokinetic) code with no symbols; placeholders of unit_710096A780. Both jump through the memory hook
// table at lbl_71011C9F38: fn_710096C370 through its +0x18 entry (allocation; the spatial-audio code passes it a
// pool id 0 and a size), fn_710096C3B0 through its +0x38 entry (gives a block back: pool id 0 and the block).
void* fn_710096C370(int pool, unsigned long size);
void fn_710096C3B0(int pool, void* block);

#endif
