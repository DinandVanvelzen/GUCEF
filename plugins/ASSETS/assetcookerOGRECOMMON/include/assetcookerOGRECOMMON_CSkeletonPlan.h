/*
 *  assetcookerOGRECOMMON: the skeleton of a skin of the intermediate as an engine with offset keys and nlerp plays it
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANBONE_H
#include "assetcookerOGRECOMMON_CSkeletonPlanBone.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANBONE_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANBONE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANCLIP_H
#include "assetcookerOGRECOMMON_CSkeletonPlanClip.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANCLIP_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANCLIP_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The bones and the clips of a skin of the intermediate with the values a .skeleton file holds; the cooker of an engine
 *  writes them with the skeleton classes of the engine.
 *
 *  - Bones: one per joint of the skin, its handle the index of the joint in the skin, which is the index the joints of
 *    the vertices use; the parent of a bone is the nearest ancestor node that is a joint of the same skin.
 *  - Skeleton space is the space of the scene: the world bind transform of a joint is the inverse of its inverse bind
 *    matrix (the world transform of its node at rest without inverse bind matrices), and the binding pose of a bone
 *    is that transform relative to the one of its parent bone, so a skinned vertex is in scene space as in glTF.
 *  - Clips: every clip of the scene that animates at least one joint of the skin becomes a clip of its length. A joint
 *    that the clip animates gets a track with a key per key time of its channels; the engine applies keys on top of the
 *    binding pose, so a key holds the offset from the binding pose (translation added, rotation and scale multiplied). A
 *    joint whose rest transform differs from its binding pose and that the clip does not animate gets a track with one
 *    key at its rest transform, as glTF leaves such joints at rest. Nodes between a joint and its parent joint, and
 *    above the root joints, contribute their rest transforms.
 *  - Playback: a track holds its first key before it and its last one after it, as glTF does, so a track needs no keys at
 *    the start and the end of the clip. A .skeleton file stores no interpolation modes and its rotations are played with
 *    nlerp: keys on the spherical arc are added where two keys turn a joint so far that nlerp would leave the arc by 0.1
 *    degrees or more.
 *  - Reduction: with a key tolerance the keys go that the playback between the others makes up for. The tolerance is the
 *    distance that a point at the end of a chain of bones can move, as a part of the size of the skeleton: every bone of the
 *    chain has an equal share of it, and a turn counts by the length of the chain behind the bone.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CSkeletonPlan
{
    public:

    typedef GUCEF::vector< CSkeletonPlanBone > TBoneVector;
    typedef GUCEF::vector< CSkeletonPlanClip > TClipVector;

    CSkeletonPlan( void );

    ~CSkeletonPlan();

    /** The names of the bones of a skin, in the order of its joints, as Build() gives them */
    static void GetBoneNames( const ASSETCONVERTER::CAssetScene& scene, UInt32 skinIndex, CORE::CString::StringVector& names );

    /**
     *  Plans the skeleton of the skin.
     *  @param reportSource the name of the cooker in the report
     *  @return false, with an error in the report, when the skin has no joints or more than a skeleton takes
     */
    bool Build( const ASSETCONVERTER::CAssetScene& scene, UInt32 skinIndex, const CORE::CString& reportSource, ASSETCONVERTER::CConversionReport& report );

    /** For Build(): the tolerance of the key reduction as a part of the size of the skeleton; 0, the default, keeps every key */
    void SetKeyTolerance( Float32 tolerance );

    void Clear( void );

    /** The bones, a bone per joint of the skin; a parent can come after its children */
    const TBoneVector& GetBones( void ) const;

    const TClipVector& GetClips( void ) const;

    private:

    /** Removes the keys that the tolerance makes superfluous; the number of keys that went */
    UInt32 ReduceKeys( void );

    TBoneVector m_bones;
    TClipVector m_clips;
    Float32 m_keyTolerance;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H ? */
