#ifndef GF_GFOBJFACTORY_H
#define GF_GFOBJFACTORY_H

class CBdatWrapper;
namespace mm { class Vec3; }
namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfInitParamDriver; class GfInitParamBlade; class GfInitParamEnemy; }
namespace gf { class GfInitParamMapSeamless; class GfInitParamGimmick; class GfInitParamNpc; class GfInitParamMob; }
namespace gf { class GfInitParamFobj; class GfInitParamWeapon; class GfInitParamEnWeapon; class GfInitParamBelonging; }
namespace gf { class GfInitParamExtra; class GfInitParamEventObj; class GfInitParamUiObj; }
namespace gf { class GfAppendHandles; class GfAppendInfo; }
namespace gf { class GfComSound; class GfExtendPacking; class GfObj; class GF_ASSET_HANDLE; }
namespace fw { struct ResSoundTriggerInfo; }
namespace gf { enum GfFileIdx : int; }
namespace anm { class Skeleton; }
namespace fw { class ForceCalculator; }
namespace mm { namespace mtl { template <typename T> class IntrusivePtr; } }

namespace gf {
// makes the game's objects (functions, by its symbols)
class GfObjFactory {
public:
    // the driver object param describes, -1 when none is made
    static GF_OBJ_HANDLE* createDriver(GfInitParamDriver& param);
    // the driver's weapon remade for the UI (false when handle is not a driver with appends)
    static bool createUiWeapon(GF_OBJ_HANDLE* handle, unsigned int id);
    static GF_OBJ_HANDLE* createBlade(GfInitParamBlade& param);
    static GF_OBJ_HANDLE* createMap(const GfInitParamMapSeamless& param);
    static GF_OBJ_HANDLE* createMapLodAnim();
    static GF_OBJ_HANDLE* createGmkMapObj(const CBdatWrapper& bdat, int row);
    static GF_OBJ_HANDLE* createMapObj(const GfInitParamGimmick& param);
    static GF_OBJ_HANDLE* createGmkTbox(const CBdatWrapper& bdat, int row);
    // Switch 2 only (placeholder name): createGmkTbox for a row of RSC_MPlusGmkList (gimmick type 2); called by
    // fn_71006AA9E0
    static GF_OBJ_HANDLE* fn_7100607A80(const CBdatWrapper& bdat, int row);
    // Switch 2 only (placeholder name): createGmkMapObj for a row of RSC_MPlusEscortGmkList (gimmick type 3); called by
    // fn_71006AB480
    static GF_OBJ_HANDLE* fn_7100607BC0(const CBdatWrapper& bdat, int row);
    static GF_OBJ_HANDLE* createGmkTboxBattleChallenge(const CBdatWrapper& bdat, int row, int id);
    static GF_OBJ_HANDLE* createGmkNpc(const CBdatWrapper& bdat, int row);
    static GF_OBJ_HANDLE* createNpc(const GfInitParamNpc& param);
    static GF_OBJ_HANDLE* createGmkMob(int id, unsigned short a, unsigned short b, unsigned short c, unsigned short d);
    static GF_OBJ_HANDLE* createMob(const GfInitParamMob& param);
    static GF_OBJ_HANDLE* createMobNull();
    static GF_OBJ_HANDLE* createGmkEnemy(int id, signed char a, unsigned short b, const mm::Vec3& pos,
                                         const mm::Vec3& rot, bool flag);
    static GF_OBJ_HANDLE* createEnemy(GfInitParamEnemy& param);
    static GF_OBJ_HANDLE* createSmnEnemy(int id, const mm::Vec3& pos, const mm::Vec3& rot, bool flag);
    static GF_OBJ_HANDLE* createGmkEvent(const CBdatWrapper& bdat, int row);
    static GF_OBJ_HANDLE* createGmkCollection(const CBdatWrapper& bdat, int row);
    static GF_OBJ_HANDLE* createGmkMapGimmick(const CBdatWrapper& bdat, int row);
    static GF_OBJ_HANDLE* createGmkBlade(const CBdatWrapper& bdat, int row, int index);
    static GF_OBJ_HANDLE* createFieldObj(const GfInitParamFobj& param);
    // the weapons it made for the driver (GfEvtModelWeapon's constructor copies them into its own GfAppendHandles)
    static GfAppendHandles* createDriverWeapon(GfInitParamWeapon& param);
    // the enemy blade's weapons (the parameter's own GfAppendHandles when the mount has none)
    static GfAppendHandles* createEnemyBladeWeapon(GfInitParamWeapon& param, unsigned int id, GF_OBJ_HANDLE* owner,
                                                   GF_OBJ_HANDLE* blade);
    static GF_OBJ_HANDLE* createEnWeapon(GfInitParamEnWeapon& param);
    static GF_OBJ_HANDLE* createBelonging(GfInitParamBelonging& param);
    static GF_OBJ_HANDLE* createExtraModel(GfInitParamExtra& param);
    static GF_OBJ_HANDLE* createEventObj(const GfInitParamEventObj& param);
    static GF_OBJ_HANDLE* createUiObj(const GfInitParamUiObj& param);
    static GF_OBJ_HANDLE* createDummyMover();
    static void loadedAsset(GF_OBJ_HANDLE* handle);
    static void createComponent(GF_OBJ_HANDLE* handle);
    static void destroyComponent(GF_OBJ_HANDLE* handle);
    static bool destroyObjHandle(GF_OBJ_HANDLE* handle);
    static void rebuildAssetHandle(GF_OBJ_HANDLE* handle);
    static void destroyObj(GF_OBJ_HANDLE* handle);
};

// Placeholder name: 1.0.0 leaves it unnamed too (fn_7100587AF8, a file static there). A free function of the module
// because only GfObjFactory::createNpc and createMob (this unit) call it. What it does: GfAppendUtil::setupBelonging
// (handle, a, b, c, d) when b is not 0; when the object's attach-2 append list is not empty, mounts it
// (GfMountManager::createMount, attach 2, option 2) and creates one belonging per append of that list
// (createBelonging with a GfInitParamBelonging: owner handle, the append's resource id and model, a..d), keeping
// each in the mount's append handles. Callers pass their parameter's four belonging values.
void fn_7100608300(GF_OBJ_HANDLE* handle, unsigned int a, unsigned int b, unsigned int c, unsigned int d);
// Placeholder name (no symbol names it). Called by GfObjFactory::createDriver and rebuildAssetHandle (this unit)
// on the driver's init param before GfAssetFactory::createAssetPackDriver; it reads the driver's blades and their
// weapons (GfDataDriver::getIraBlade, DataParamAcc::getWeaponType, GfDataBlade::getAttribute).
void fn_7100604C60(GfInitParamDriver& param);
// Placeholder name (no symbol names it). Called twice by GfObjFactory::createDriverWeapon (this unit), once per set of
// handles (m_useSecond and the append info's list set to 1, then 0): makes the weapons of info's current list into
// handles' current set.
void fn_710060ACC0(GfAppendHandles& handles, GfInitParamWeapon& param, GfAppendInfo& info);
// Placeholder name (no symbol names it). Called by GfObjFactory::createEnemyBladeWeapon (this unit) once per append,
// after it copied the append into param.pad_98: makes that weapon object and returns its handle.
GF_OBJ_HANDLE* fn_710060B460(GfInitParamWeapon& param, GF_OBJ_HANDLE* owner, GF_OBJ_HANDLE* blade);
// a GfComSound's trigger filter (its m_triggerFilter's signature): the jump states' sound triggers ("S_jump_02",
// "S_jumpdmg") play only while the ground under the object is above the water it is in (when it is in water
// and on ground); every other trigger plays
bool checkSoundTriggerPlayer(GfComSound* sound, const fw::ResSoundTriggerInfo& info);
// queues the sound triggers of every file of the asset's archive file into the packing's queue
void addExtendPackingSoundTrigger(GF_ASSET_HANDLE* asset, GfFileIdx file, GfExtendPacking* packing);
// a driver's or a blade's slope IK limits (pitch, roll) in radians from its character data; false for other objects
bool getSlopeIKLimit(GfObj* obj, float* pitch, float* roll);
// Placeholder name (no symbol names it). Called by GfObjFactory::createDriver and createUiWeapon (this unit) with the
// driver's init param and handle: the party blade's appends (GfAppendUtil::setupPartyBlade) in the Ira game or for
// creation types 1 and 7, the act viewer's (setupActViewer, the weapon found from the blade's weapon type) for an
// all-weapon param, then the extra model for types 1, 2, 3, 7 and 11 unless pad_1a2 is set.
void fn_71006051C0(GfInitParamDriver& param, GF_OBJ_HANDLE* handle);
// Placeholder name (no symbol names it). Called by GfObjFactory::createDriver (this unit) with the driver's handle and
// a weapon: the blade of the weapon's type (GfBdatChrBl's first blade of the weapon's GfBdatItem type, else the
// driver setup's param entry of that type; the Ira driver's own blade and its weapon in the Ira game) goes into an
// all-weapon setup's m_allWeaponBlade; mounts the driver (attach 0, option 2) if it has no mount and makes the weapon
// (creation type 10) through createDriverWeapon.
void fn_7100605B00(GF_OBJ_HANDLE* handle, unsigned int weapon);
// Placeholder name (no symbol names it). Called by GfObjFactory::createDriver (this unit): when the driver's data
// has a blade, mounts it (attach 0, option 1) if it has no mount and makes its equipped weapon (creation type 7,
// m_layer 12) through createDriverWeapon.
void fn_7100605D90(GF_OBJ_HANDLE* handle);
// Placeholder name (no symbol names it). Called by GfObjFactory::createDriver (this unit): mounts the driver
// (attach 0, option 2) if it has no mount and, when its blade (m_bladeId, else the driver's data's) has an equipped
// weapon, makes it through createDriverWeapon.
void fn_7100606320(GfInitParamDriver& driver, GF_OBJ_HANDLE* handle);
// Placeholder name (no symbol names it). Called by GfObjFactory::loadedAsset (this unit): the skeleton of the
// asset's file 0x44 archive, read from its "<asset name without path and extension>.skl" file; none when the asset
// has no such resource or pack.
anm::Skeleton* fn_7100622A80(GF_ASSET_HANDLE* asset);
// Placeholder name (no symbol names it). Called by fn_7100622B60 and fn_7100623590 (this unit): the skeleton of the
// asset's file resource, the named file of its archive when name is given and the data is an archive, else the
// resource's data itself; none when there is no resource or no such file.
anm::Skeleton* fn_7100623040(GF_ASSET_HANDLE* asset, GfFileIdx file, const char* name);
// Placeholder name (no symbol names it). Called by GfObjFactory::loadedAsset (this unit): the skeleton read from the
// "<pack's pad_258>.skl" file of the asset's file archive; none when there is no resource.
anm::Skeleton* fn_71006234B0(GF_ASSET_HANDLE* asset, GfFileIdx file);
// Placeholder name (no symbol names it). Called by GfObjFactory::createComponent and fn_710053B178 (this unit): sets
// up the object's effect caster (component slot 7) with the object's asset and view, its layer, kind and value.
void fn_7100626980(GfObj* obj, unsigned int kind, float value);
// Placeholder name (no symbol names it). Called by GfObjFactory::createComponent and fn_710053B178 (this unit): sets
// up the object's transform (component slot 0) at pos, rotated by the half-angle quaternion of the angles rot.
void fn_7100541A00(GfObj* obj, const mm::Vec3& pos, const mm::Vec3& rot);
// Placeholder name (no symbol names it). Called by GfObjFactory::createComponent (this unit): sets up the object's
// dynamics (component slot 8) from the dynamics resource of the asset's file (the named file of its archive when
// name is given), level 6, or 30 when high is set.
void fn_7100626A30(GfObj* obj, GfFileIdx file, const char* name, bool high);
// Placeholder name (no symbol names it). Called by GfObjFactory::createComponent (this unit): for an object of type 3
// shows or hides its scenario parts by bdat id (Rex's crystal, Metsu's crystal, Laura's medal, fn_7100626DE0).
void fn_7100626B40(GF_OBJ_HANDLE* handle);
// Placeholder name (no symbol names it). Called by fn_7100626B40 (this unit) for bdat id 0x14: sets up the object's
// extra parts (GfObjAcc::setupExtraParts), then shows or hides Metsu's crystal on an "np100201" model and the sin
// mask on an "np100101" or "pc700401" model.
void fn_7100626DE0(GF_OBJ_HANDLE* handle);
// Placeholder name (no symbol names it). Called by GfObjFactory::createComponent: sets up the object's transform
// (component slot 0) at pos, rotated by the half-angle quaternion of the angles rot, with two frames per list and a
// child frame (fn_7100541A00's with other settings).
void fn_7100544354(GfObj* obj, const mm::Vec3& pos, const mm::Vec3& rot);
// Placeholder name (no symbol names it). Called by GfObjFactory::createComponent: sets up the object's dynamics
// (component slot 8) from the dynamics resource of the asset's file 0x3B (the named file of its archive when name is
// given), level 6, driven by force.
void fn_7100626F70(GfObj* obj, const char* name, mm::mtl::IntrusivePtr<fw::ForceCalculator> force);
// Placeholder name (no symbol names it). Called by GfObjFactory::createComponent: gives the object's collider
// (component slot 4) its character collision 0, a kind 3 shape of height and radius, at collision priority.
void fn_710054461C(GfObj* obj, unsigned int priority, float height, float radius);
// Placeholder name (no symbol names it). Called by GfObjFactory::createComponent: when the object's model component
// (slot 1) has a model, gives its IK component (slot 3) a blow-rotate solver on the object data's rotate bone.
void fn_71006270C0(GfObj* obj);
// Placeholder name (no symbol names it). Called by GfObjFactory::loadedAsset (this unit): gives the asset a new
// GfExtendPacking (extend resource 0) and, when the skeleton of skeletonFile (fn_7100623040) and the first of the
// count archives of files exist, fills its state machine resource from the name file of that archive (resolved
// against the archives, bound to the skeleton and srcSkeleton); the packing, none when no state machine was made.
GfExtendPacking* fn_7100622B60(GF_ASSET_HANDLE* asset, const char* name, GfFileIdx skeletonFile,
                               const char* skeletonName, unsigned int count, const GfFileIdx* files,
                               const anm::Skeleton* srcSkeleton);
// Placeholder name (no symbol names it). Called by GfObjFactory::loadedAsset (this unit): gives the packing an effect
// data (fw::EffectResData) made from the annotation tables of the object's .eab resource and of its asset's ".wieab"
// files (each resource once by its name's hash; one named as the .eab or differing from it in the name's characters
// 11 and 12 is left out); none when there is no table.
void fn_7100622D20(GF_OBJ_HANDLE* handle, GfExtendPacking* packing);
// Placeholder name (no symbol names it). Called by GfObjFactory::createComponent and fn_710053B178 (this unit): sets
// up the object's model component (slot 1) from the asset's file, with the skeleton of skeletonFile (fn_7100623040)
// when it is not negative, the object's asset and view, flag (SetupInfo::pad_20) and scale; then the camera fade
// and the collide model clip of the object's flags 0x16 and 0x17.
void fn_7100623590(GF_OBJ_HANDLE* handle, GfFileIdx file, GfFileIdx skeletonFile, const char* name, float scale,
                   bool flag);
// Placeholder name (no symbol names it). Called by GfObjFactory::destroyComponent (this unit): unmounts the object
// from its bone, cleans up its sound, effect caster, asm, model and transform components, then deletes its sound,
// property, model, transform, asm, effect caster and weapon behavior components (each only when its slot holds that
// kind).
// Placeholder names (no symbol names them). Called by GfObjFactory::destroyComponent (this unit): fn_7100621EB0's
// teardown for UI objects (GfComBehaviorUI in slot 7): cleans up the UI behavior, sound, dynamics, effect caster,
// asm, model and transform components, then deletes the UI behavior, sound, dynamics, effect caster, property, asm,
// model and transform components (each only when its slot holds that kind); fn_710061FD20 takes the effect caster
// before the dynamics. Neither unmounts the object from its bone.
// Placeholder names (no symbol names them). Called by GfObjFactory::destroyComponent (this unit), the same teardown
// per kind of object: each cleans up its components (each only when its slot holds that kind) and then deletes them.
// fn_710061EE80: a salvage object (GfComBehaviorSalvage, env sensor, sound, effect caster, IK, asm, model,
// transform; also deletes the property). fn_710061F6E0: a player character, after GfGameUtil::resetFormationParam
// (env sensor, sound, dynamics, effect caster, wind, GfComBehaviorPc, GfComPropertyPc, collider, IK, asm, model,
// transform). fn_7100620110: a wave battle player, the same after the wave player's property (TUnk_E3FD40::
// fn_71005BB1D0) and behavior (GfComBehaviorWavePlayer::fn_71005A7D00) placeholders.
void fn_710061EE80(GF_OBJ_HANDLE* handle);
void fn_710061F6E0(GF_OBJ_HANDLE* handle);
void fn_7100620110(GF_OBJ_HANDLE* handle);
void fn_710061F2F0(GF_OBJ_HANDLE* handle);
void fn_710061FD20(GF_OBJ_HANDLE* handle);
// Placeholder name (no symbol names it). Called by GfObjFactory::destroyComponent (this unit): fn_7100621EB0 for a
// wave battle weapon: unmounts the object from its bone, cleans up its sound, forgets the wave weapon behavior's
// property (GfComBehaviorWaveWeapon::fn_71005AA0C0), cleans up its effect caster, asm, model and transform, then
// deletes its sound, wave weapon property, property, model, transform, asm, effect caster, wave weapon behavior and
// weapon behavior components (each only when its slot holds that kind).
void fn_7100621AE0(GF_OBJ_HANDLE* handle);
// Placeholder names (no symbol names them). Called by GfObjFactory::destroyComponent (this unit): the teardowns that
// take every component of their kind first, then clean them up and delete them. fn_7100620850: sound, effect caster,
// property, asm, model, transform, dynamics; fn_7100620AB0: an enemy (GfComBehaviorEnemy, GfComPropertyEnemy, and the
// wave battle's GfComBehaviorWaveEnemy and GfComPropertyWaveEnemy placeholders first); fn_7100620FC0: an NPC
// (GfComBehaviorNpc, visible); fn_7100621420: sound, property, asm, model, transform, dynamics; fn_7100621630: a mob
// (GfComBehaviorMob, visible, env sensor).
void fn_7100620850(GF_OBJ_HANDLE* handle);
void fn_7100620AB0(GF_OBJ_HANDLE* handle);
void fn_7100620FC0(GF_OBJ_HANDLE* handle);
void fn_7100621420(GF_OBJ_HANDLE* handle);
void fn_7100621630(GF_OBJ_HANDLE* handle);
void fn_7100621EB0(GF_OBJ_HANDLE* handle);
// Placeholder name (no symbol names it). Called by GfObjFactory::destroyComponent (this unit): fn_7100621EB0's
// teardown for an object with a pack animation (GfComPackAnim in slot 2): unmounts the object from its bone, cleans
// up its effect caster, pack animation, model and transform components, then deletes its property, model,
// transform, pack animation and effect caster components (each only when its slot holds that kind).
void fn_71006221D0(GF_OBJ_HANDLE* handle);
// Placeholder name (no symbol names it). Called by GfObjFactory::destroyComponent (this unit): fn_7100621EB0 without
// the weapon behavior: unmounts the object from its bone, cleans up its sound, effect caster, asm, model and
// transform components, then deletes its sound, property, model, transform, asm and effect caster components (each
// only when its slot holds that kind).
void fn_7100622440(GF_OBJ_HANDLE* handle);
}  // namespace gf

#endif
