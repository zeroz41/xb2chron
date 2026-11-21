#include "classes/gf/GfSound.h"
#include "classes/gf/GfWeapon.h"
#include "classes/gf/GfArenaBattle.h"
#include "classes/gf/GfArenaJingle.h"
#include "classes/gf/GfArenaParty.h"
#include "gf/GfItemUtil.h"
#include "classes/gf/GfBdatChrBl.h"
#include "classes/gf/GfEvent.h"
#include "gf/GfDataBlade.h"
#include "classes/gf/GfGameArena.h"
#include "gf/GfArenaUtil.h"
#include "classes/gf/GfMenuObjBtlchTelop.h"
#include "btl/Utility.h"
#include "classes/gf/GfBdatBtl.h"
#include "classes/gf/GfGameParty.h"
#include "gf/GfDataParty.h"
#include "classes/gf/GfGameCond.h"
#include "classes/gf/GfPlayComStartTutorial.h"
#include "classes/gmk/GmkBattleChallenge.h"
#include "classes/gf/GfMenuObjBtlTime.h"
#include "classes/gf/GfAppendWire.h"
#include "classes/anm/Skeleton.h"
#include "classes/fw/ModelObject.h"
#include "classes/gf/GfComModel.h"
#include "classes/gmk/AGmkBase.h"
#include "fw/Transform.h"
#include "fw/UpdateInfo.h"
#include "gf/GfDataDriver.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/DataParamAcc.h"
#include "gf/GfUtil.h"
#include "ml/ScnObjAccResNode.h"
#include <string.h>
#include "gf/GfGameUtilDiff.h"
#include "gf/GfGameUtil.h"
#include "gf/GfKizunaringBlade.h"
#include "gf/GfPlayFactory.h"
#include "gf/MapJumpForBattleStart.h"
#include "classes/gf/SCOM_FADE.h"
#include "classes/gf/GfBdatChrDr.h"
#include "classes/gf/GfReqManager.h"
#include "gf/GfReqCommand.h"
#include "gf/SDataBlade.h"
#include "gf/MsgGameBtlArena.h"

namespace gf {

bool GfArenaBattle::recieveMessage(fw::MessageObject* sender, fw::Message& msg) {
    if (msg.m_id == MsgGameBtlArena::ID) {
        procMsgGameBtlArena(sender, static_cast<MsgGameBtlArena&>(msg));
        return true;
    }
    return false;
}

}
