#ifndef CLASSES_GF_GFINITPARAM_H
#define CLASSES_GF_GFINITPARAM_H

#include "mm/Vec3.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfCreateType.h"

class CBdatWrapper;
namespace gf { class GfAssetSetup; class GF_OBJ_HANDLE; }

namespace gf {
// table none (its derived classes')
class GfInitParam {
public:
    virtual bool isAllWeapon() const { return false; }  // slot 0
    virtual unsigned int getBladeID() const { return m_objId; }  // slot 1 (GfEvtModelBlade's constructor compares it with 0x451)
    virtual unsigned int getEnArrangeID() const { return 0; }  // slot 2
    // Switch 2 adds slot 3 (0x7100147020: return 0, in all 15 GfInitParam* tables; the Switch 1 and 2.0.0 tables have
    // three slots). GfInitParamEnemy's override (0x7100147070) returns the id it keeps after the arrange id
    virtual unsigned int fn_7100147020() const { return 0; }  // slot 3

    // inline: no copy of it exists. GfObjFactory's createGmk* and createMapLodAnim build their parameters on the
    // stack with these values (kind is pad_c's); m_assetSetup is the derived class's
    // (GfInitParamGimmick's zeroing of it merges with its own members')
    // Switch 2's also zeroes m_initialPos and m_initialRot (GfObjFactory::createMapLodAnim's stack stores)
    GfInitParam(int kind, int layer = 4)
        : m_createType(GF_CREATE_TYPE_0), pad_c(kind), m_layer(layer), m_objId(0), m_bdat(nullptr), m_partyId(-1),
          m_viewCam(0), pad_28(-1), m_gimmickType(GimmickType(0)), m_scale(1.0f), m_alphaNormal(1.0f),
          m_hasTransform(false), m_fadeIn(true), m_cameraFade(0), m_dbModel(false), pad_84(0), m_priority(0),
          pad_30(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), m_parentHandle(reinterpret_cast<GF_OBJ_HANDLE*>(-1)),
          m_initialPos(0.0f, 0.0f, 0.0f), m_initialRot(0.0f, 0.0f, 0.0f) {}

    // what the object is made for: GfAssetFactory picks the event (2, 3, 11), salvage (9, 13) and UI (6, 7, 12)
    // setups by it (the name is not the original's)
    int m_createType;
    // set by the derived classes' constructors: 8 for a gimmick, 1 for a map's LOD animation (what it means is not
    // known yet)
    int pad_c;
    // Switch 2 orders the base's fields otherwise and drops its tail padding (0x70 bytes; GfObjSetupDriver's
    // constructor, GfObjFactory::createGmkMapObj's and createMapLodAnim's stack stores); each field's comment is
    // in the Switch 1 layout below
    // 0x10: the object's render layer: GfGameEvent::createEventObj and the GfEvtModel constructors pass it to
    // GfEvtModel::changeLayerUI while a menu covers the event; the setups store 7-12 by kind (GfObjSetup copies it)
    // (the name is not the original's)
    int m_layer;
    unsigned int m_objId;  // 0x14
    // the BDAT table the object's row is read from (GfAssetSetup::setupParam copies it, GfObjSetup::createSetupParam
    // reads its paramid column; GfGameEvent::createEnemy and GfObjFactory::createGmkMapObj point it at a stack
    // CBdatWrapper on Switch 2, whose unordered_map they destroy after) (the name is not the original's)
    CBdatWrapper* m_bdat;
    // the id the setup keeps as its m_partyId (GfObjSetup's constructor copies it; the name is not the original's)
    unsigned int m_partyId;
    // the view camera the object is drawn for: the setupForUi functions store their VIEWCAM camera, GfObjFactory
    // copies it into the info's m_view (GfObjAcc::getView); 0 by default (the name is not the original's)
    unsigned int m_viewCam;
    int pad_28;
    GimmickType m_gimmickType;  // 0x2c
    float m_scale;  // 0x30
    // the object's normal alpha: GfObjSetup's constructor copies it into the setup's m_alphaNormal (the name is not
    // the original's)
    float m_alphaNormal;
    bool m_hasTransform;  // 0x38
    // the object fades in: true by default, cleared for event, UI and menu objects; GfObjSetup copies it, and the
    // factory then starts the GfAlphaProperty's life alpha and total at 0 (fn_7100612F90 and its siblings);
    // GfGameObj::enterStayObjectWithVolumeFade clears the setup's copy (the name is not the original's)
    bool m_fadeIn;
    // the model fades near the camera: GfObjManager::createGfObj sets the object's flag 22 from it, which
    // fn_7100623590 turns into GfObjAcc::setRenderCameraFade(true); the character kinds' constructors set it, the
    // event setups clear it (the name is not the original's)
    unsigned char m_cameraFade;
    // load the model from the db/ files: GfAssetSetupWeapon adds "DBW" to the asset name and passes it to
    // fn_71001B1C40 as dbPath; DebugManager's flag 10 sets it for event drivers and weapons, a driver passes it
    // on to its weapon (the name is not the original's)
    bool m_dbModel;
    unsigned char pad_84;  // 0x3c (GfInitParamDriver's constructor sets it)
    unsigned char pad_3d[0x3e - 0x3d];
    // 0x3e: the object's load priority, the gimmick row's "Priority" column (GfObjFactory::createGmkMapObj); the asset
    // setups copy it (the name is not the original's)
    unsigned short m_priority;
    GF_OBJ_HANDLE* pad_30;  // 0x40
    // the object the new one belongs to, -1 for none: GfObjFactory keeps it as the info's m_subHandle (and has
    // GfObjManager::addFollowObj follow it) and mounts blades and weapons on it; Switch 2's GfGameParty::entryHandle
    // takes a create-type-2 weapon's GfWeapon from it (the name is not the original's)
    GF_OBJ_HANDLE* m_parentHandle;
    mm::Vec3 m_initialPos;  // 0x50
    // the initial rotation as euler angles: GfObjSetup's constructor copies it into its m_initialRot with the
    // position, GfMenuModelView's add*Object functions turn a quaternion into it (the name is not the original's)
    mm::Vec3 m_initialRot;  // 0x60
};
}  // namespace gf

#endif
