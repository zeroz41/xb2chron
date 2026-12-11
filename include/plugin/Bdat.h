#ifndef PLUGIN_BDAT_H
#define PLUGIN_BDAT_H

#include <unordered_map>
#include <vector>

// the BDAT tables (application/BF2/plugin/bdat.cpp)
namespace Bdat {
// a value read from a table, as the library hands it around (convertType rewrites it in place): 8 bytes, cleared
// before one value type's bytes are written (the field names are not the original's)
union uVal {
    unsigned char ubyte;
    unsigned short ushort;
    unsigned int uint;
    signed char sbyte;
    short sshort;
    int sint;
    char* str;
    unsigned long ulong;  // all 8 bytes, as the getters return them
    float real;
};
// a BDAT file: its table count, its size and each table's offset from the file's start (the field names are not
// the original's)
struct BdatFile {
    unsigned int tableCount;
    unsigned int size;
    unsigned int tableOfs[1];  // tableCount entries
};
// the registered BDAT files, one per slot (regist stores, unregist clears, getFP searches them all)
extern unsigned char* m_pBin[16];
// the BDAT file in a slot (fw::BdatManager's layers 0-15): its data registered, its tables' count and names, and the
// slot released (fw::BdatManager::Impl registers a loaded file's data and indexes its tables by name)
void regist(int slot, void* data);
void unregist(int slot);
int getFileCount(int slot);
const char* getFileName(int slot, int index);
// the loaded table of that name
unsigned char* getFP(const char* name);
// the table's name, stored in the table (ui::UITextManager::registTextFile hashes it)
const char* getSheetName(unsigned char* fp);
// its first and last row ids, and how many rows there are from the first
int getIdTop(unsigned char* fp);
int getIdEnd(unsigned char* fp);
int getIdCount(unsigned char* fp);
unsigned short getMemberSize(unsigned char* fp);  // the table's number of columns
// Switch 2's by-index member calls, out of line (placeholder names; bdat's unit holds them; CBdatWrapper::
// fn_71001E71A0 reads every column through them):
// the member at that index (Switch 1's static getMember(fp, int): the member table entry, 6 bytes each)
unsigned char* fn_710074CDF0(unsigned char* fp, int member);
// an array member's element count by index, 0 for other kinds (Switch 1's static getArrayCount on that member)
int fn_710074D940(unsigned char* fp, int member);
// getArrayVal by member index (row id range, array kind and element index checked like getArrayVal's)
unsigned long fn_710074D680(unsigned char* fp, int member, int id, int index);
// a member's kind, the first byte of its info (1 scalar, 2 array, 3 flag): the member table entry starts with the
// info's offset in the table. fn_71001E71A0 reads it inline (the name is not the original's)
inline unsigned char getMemberKind(unsigned char* fp, const void* member) {
    return fp[*static_cast<const unsigned short*>(member)];
}
// the named member (column) of a table; null when the table has none
unsigned char* getMember(unsigned char* fp, const char* name);
// a row's value of the named column, in 64 bits: a string column's text address, a number column's value (0 when
// there is no such member; 1.0.0's ui::UIManager::createLayer tests bits of it above 16). The getters return the
// value as an integer, not a pointer: the original's getMSText/getMSLabel, GfMenuTagHomuriName::convBegin and
// GfDataBlade's getters call them without a tail call (the integer-to-pointer conversion after the call), and
// getValCheck returns all 64 bits of the converted value (ldr x0)
unsigned long getVal(unsigned char* fp, const char* column, int id);
// the index-th value of an array column (the bdat script class's getArrayVal hands it on like getVal's)
unsigned long getArrayVal(unsigned char* fp, const char* column, int id, int index);
int getArrayCount(unsigned char* fp, const char* column);
// a column's value type: 1 u8, 2 u16, 3 u32, 4 s8, 5 s16, 6 s32, 7 string, 8 float (the bdat script class's getVal
// converts by it)
int getVarType(unsigned char* fp, const char* column);
// getVal for a column of that value type (7: a string; ai::AiScriptDataManager reads its Script column so)
unsigned long getValCheck(unsigned char* fp, const char* column, int id, int type);
// getValCheck of a u8 / u16 column, narrowed by an inline callee (no copy of them exists; the names are not the
// original's). The original compares such values in 32 bits after the call (and w8, w0, #0xff / #0xffff; cmp w8):
// the narrowing done in a callee keeps the compare narrow, the same cast written at the call site widens it to
// and x8/cmp x8 (GmkCollection::BdatInfo::create, gf::npc::StateIdle::enter/leave, GfMenuObjWorldMap's shop test)
inline unsigned char getValCheckU8(unsigned char* fp, const char* column, int id) {
    return getValCheck(fp, column, id, 1);
}
inline unsigned short getValCheckU16(unsigned char* fp, const char* column, int id) {
    return getValCheck(fp, column, id, 2);
}
// a row's text in a message table
const char* getMSText(unsigned char* fp, int id);
// a row's style in a message table (its 16 bits: the code masks them into the int it returns)
int getMSStyle(unsigned char* fp, int id);
// a row's value of a member getMember found, unconverted (the value type's bytes; 0 when the id is out of range or
// the member is not a scalar)
unsigned long getVal(unsigned char* fp, unsigned char* member, int id);
// the value of the member at that index
unsigned long getVal(unsigned char* fp, int member, int id);
unsigned long getArrayVal(unsigned char* fp, unsigned char* member, int id, int index);
// the table's scramble undone in place (regist calls it on each table of a file it registers)
void decodeScramble(void* data);
// a value converted from the member's value type to another (an integer widened or narrowed, 0 for strings
// and floats)
void convertType(unsigned char* fp, unsigned char* member, int type, uVal* val);
const char* getMSLabel(unsigned char* fp, int id);
// a row's value of a member getMember found, read as the given value type (2: 16 bits, 1: 8 bits, 7: a string), in
// 64 bits (a string column's text address); 0 when the member is null
unsigned long getValCheck(unsigned char* fp, unsigned char* member, int id, int type);
// the named table when it is loaded, else null (GfFobjManager::update polls for RSC_dropitemList so)
unsigned char* isExistFP(const char* name);
// a row's value of the member at that index, as the given value type (8: a float's 32 bits)
unsigned long getValCheck(unsigned char* fp, int member, int id, int type);
// a row's flag: the flag word member's bit that the bit member names (nonzero when set)
int getFlagVal(unsigned char* fp, unsigned char* member, int id, unsigned char* bitMember);
// getFlagVal by the columns' names (gf::GfFieldMapGimmick::BdatInfo::create reads its row's "flag" bits so; the
// symbols spell this overload, 0x7100655F2C)
int getFlagVal(unsigned char* fp, const char* member, int id, const char* bitMember);
// getValCheck for an array member: element index of the row's value (1.0.0's gf::_gfbcd::getChrDrWpnType reads the
// WpnType array so, type 1, keeping the low 8 bits)
unsigned long getArrayValCheck(unsigned char* fp, unsigned char* member, int id, int index, int type);
// getArrayValCheck by the column's name (bdat.cpp defines it; TalkManager::PlaySpWin reads "Voice" and "Timer" so)
unsigned long getArrayValCheck(unsigned char* fp, const char* column, int id, int index, int type);
// getArrayValCheck of a u16 array column, narrowed by an inline callee like getValCheckU16 (the name is not the
// original's): TalkManager::PlaySpWin tests the "Timer" value in 32 bits (tst w0, #0xffff)
inline unsigned short getArrayValCheckU16(unsigned char* fp, const char* column, int id, int index) {
    return getArrayValCheck(fp, column, id, index, 2);
}
}  // namespace Bdat

// a loaded BDAT table, as the generated column accessors take it (1.0.0's gf::_gfbbg and gf::_gfbdb functions take a
// CBdatWrapper const&); it holds the table and nothing else, and its calls are inline (no copy of them exists), so
// a column handle, an argument, is read before the table (the method names are not the original's)
class CBdatWrapper {
public:
    // Switch 2's is 0x40 bytes: after the table, a flag, the table's first id and id count and a cache of its
    // values by column (GfBdatBtl::createFP's new(0x40) passes true and then calls fn_71001E71A0, which empties the
    // cache and, when the flag is set, reads every column into it; GfAssetSetup::setupParam's copy passes nothing)
    // (the createFPs that pass true call fn_71001E71A0 on the new wrapper before they store it, so the constructor
    // makes that call; the copies that pass nothing make none)
    CBdatWrapper(unsigned char* fp, bool useCache = false)
        : m_fp(fp), m_useCache(useCache), m_idTop(0), m_idCount(0) {
        if (useCache) {
            fn_71001E71A0();
        }
    }
    // Placeholder name (gf_bdat_btl's unit holds it): empties the cache and, when m_useCache is set, reads every
    // column's values into it, with the table's first id and id count (GfBdatChrEnParam::createFP and
    // GfBdatBtl::createFP call it on each wrapper they make with true)
    void fn_71001E71A0();
    unsigned char* getMember(const char* name) const { return Bdat::getMember(m_fp, name); }
    int getIdTop() const { return Bdat::getIdTop(m_fp); }
    int getIdCount() const { return Bdat::getIdCount(m_fp); }
    unsigned long getValCheck(unsigned char* member, int id, int type) const {
        // Switch 2 reads a cached column from the cache (a plain column's, in the table's id range), else the table
        // without the type check (the getters behind gf::_gfbit's column handles, fn_7100211900 and its siblings)
        if (m_useCache) {
            auto it = m_cache.find(member);
            if (it != m_cache.end() && it->second.m_count == 1) {
                int index = id - m_idTop;
                if (index >= 0 && index < m_idCount) {
                    return it->second.m_values[index];
                }
            }
            return Bdat::getVal(m_fp, member, id);
        }
        return Bdat::getValCheck(m_fp, member, id, type);
    }
    int getFlagVal(unsigned char* member, int id, unsigned char* bitMember) const {
        return Bdat::getFlagVal(m_fp, member, id, bitMember);
    }
    unsigned long getArrayValCheck(unsigned char* member, int id, int index, int type) const {
        return Bdat::getArrayValCheck(m_fp, member, id, index, type);
    }
    unsigned char* m_fp;  // the name is not the original's
    // one column's values, as fn_71001E71A0 reads them: the array size (1 for a plain column) and every row's
    // values (the names are not the original's)
    struct CacheEntry {
        unsigned int m_count;
        std::vector<unsigned long> m_values;
    };
    // fn_71001E71A0 fills the cache only when it is set (the names are not the original's)
    bool m_useCache;
    int m_idTop;  // 0xc, Bdat::getIdTop's
    int m_idCount;  // 0x10, Bdat::getIdCount's
    // keyed by the column (the pointer Bdat's member lookup returns; libc++'s pointer hash and node 0x38). The key is
    // const void*: find() then converts the getters' unsigned char* into a temporary (Switch 2 spills it to the stack
    // on the cached path only); a const unsigned char* key binds the reference directly and the spill is gone
    std::unordered_map<const void*, CacheEntry> m_cache;
};

#endif
