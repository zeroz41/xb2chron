#ifndef CLASSES_GF_LOCATORGIMMICK_H
#define CLASSES_GF_LOCATORGIMMICK_H

#include "classes/gf/AFieldLocator.h"
#include "classes/gmk/AGmkBase.h"

namespace gf {
// table 0x7100B51D98
class LocatorGimmick : public ::gf::AFieldLocator {
public:
    // out of line on Switch 2 (GfFieldLocator::createByQuest calls it)
    LocatorGimmick(QuestID questId, unsigned short id);
    virtual ~LocatorGimmick() {  // slot 0
        dispose();
    }
    virtual unsigned int getPosNum() const {  // slot 3
        return m_posNum;
    }
    virtual const mm::Vec3* getPos(unsigned int) const {  // slot 4
        return &m_pos;
    }
    virtual void update();  // slot 6
    // reads its gimmick from row's MapID and *GimmickID/*PopID columns of BDAT table 0xD1 (1.0.0's symbols name it
    // create, 0x71002DDBCC; 3.0.1's GfFieldLocator::createByQuest calls it)
    void create(QuestID questId, unsigned short row);
    // the destructor's clearing; 1.0.0's symbols name it dispose() (3.0.1 inlines it)
    void dispose() {
        m_posNum = 0;
        m_gmkId = 0;
        m_gmkType = gmk::GMK_TYPE_NUM + 1;  // one past the kinds: 0x41, Switch 2 0x45 (0x71002C7F20)
    }

    int m_gmkType;  // a gmk::GmkType; GMK_TYPE_NUM + 1 when cleared
    unsigned short m_gmkId;
    unsigned char m_posNum;
    mm::Vec3 m_pos;
};
}  // namespace gf

#endif
