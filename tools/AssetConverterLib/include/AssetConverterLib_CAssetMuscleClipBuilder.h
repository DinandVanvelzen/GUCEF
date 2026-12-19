/*
 *  AssetConverterLib: the muscle space clips of a scene as role space clips of gucefANIMATION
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

#ifndef ASSETCONVERTERLIB_CASSETMUSCLECLIPBUILDER_H
#define ASSETCONVERTERLIB_CASSETMUSCLECLIPBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CMUSCLESPACEDECODER_H
#include "gucefANIMATION_CMuscleSpaceDecoder.h"
#define GUCEF_ANIMATION_CMUSCLESPACEDECODER_H
#endif /* GUCEF_ANIMATION_CMUSCLESPACEDECODER_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#include "gucefANIMATION_CRigProfileRegistry.h"
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes role space clips of the humanoid profile of the muscle space clips in the rig facts of a scene,
 *  decoded with ANIMATION::CMuscleSpaceDecoder and the compiled-in muscle table.
 *
 *  The facts it reads, from CAssetScene::rig:
 *  - "humanoid" / "clips": per clip an object with "name", "sampleRate", "loop", "start", "stop" and "curves", an array
 *    of { "name", "times", "values", "inSlopes", "outSlopes", "stepped" (indices of keys whose value holds until the
 *    next key) };
 *  - "humanoid" / "avatar": when present, "bones", an array of { "bone", "role", "limit" { "min", "max", "center" } }
 *    with the limits in degrees per degree of freedom of the bones that have limits of their own. They replace the
 *    limits of the muscle table for the muscles of the role of the bone. A bone without "role" gets it from the role
 *    hints of the scene ("roles": bone name to role).
 *
 *  The axes and signs of the muscles are those of the muscle table, with or without an avatar. The decode is an
 *  approximation that has not been validated against a reference; without an avatar the default limits of the table are
 *  used as well.
 *
 *  A clip covers the time from "start" to "stop" (all keys when "stop" is not after "start"), which becomes its time
 *  zero. Not thread-bound; one builder per thread.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetMuscleClipBuilder
{
    public:

    static const CORE::CString FactsName;       /**< "humanoid": the member of CAssetScene::rig */

    /** The muscle space clip entries of the rig facts, NULL when there are none */
    static const CORE::CDataNode* FindClips( const CAssetScene& scene );

    static bool HasClips( const CAssetScene& scene );

    /**
     *  The curve restricted to the time from 'begin' to 'end' (after 'begin'), moved so that 'begin' is time zero. The
     *  result has a key at zero and at end - begin and the values of the source curve in between: cubic segments are
     *  cut exactly, held values stay held.
     *
     *  @return false, leaving 'result' unchanged, for a curve without keys or an empty range
     */
    static bool CutCurve( const ANIMATION::CMuscleSpaceDecoder::SCurve& curve  ,
                          Float32 begin                                        ,
                          Float32 end                                          ,
                          ANIMATION::CMuscleSpaceDecoder::SCurve& result       );

    CAssetMuscleClipBuilder( void );

    /**
     *  Prepares the decoder for the clips of the scene: the muscle table, the profile it is of and the limits of the
     *  avatar of the scene.
     *
     *  @param reason   receives why not
     */
    bool Bind( const CAssetScene& scene                         ,
               const ANIMATION::CRigProfileRegistry& profiles   ,
               CORE::CString& reason                            );

    /** Whether the scene had an avatar description when bound */
    bool HasAvatar( void ) const;

    /** The number of muscles whose limits are those of a bone of the avatar */
    UInt32 GetAvatarLimitCount( void ) const;

    /** The profile of the clips, NULL before a successful Bind() */
    const ANIMATION::CRigProfile* GetProfile( void ) const;

    /** The place of the root role in the reference pose of the muscle space, in the profile frame and heights of the source */
    MATH::TFloat32Vector3D GetRootPlace( void ) const;

    /** A position of the muscle space (the body position, an IK goal) in the profile frame and heights of the source: the mirror of the table applied */
    MATH::TFloat32Vector3D GetRolePosition( const MATH::TFloat32Vector3D& musclePosition ) const;

    /**
     *  @param entry                one of the entries of FindClips()
     *  @param minimumSampleRate    the clip is sampled at the rate of the source, at least this
     *  @param clip                 receives the role space clip: name, duration, frame rate, loop and tracks
     *  @param scalarCurves         receives the names of the curves kept as scalar tracks (IK goals and the like), may be NULL
     *  @param reason               receives why not
     *  @return false, leaving 'clip' empty, when the entry has no curve of a muscle or of the body or no clip can be made
     */
    bool Build( const CORE::CDataNode& entry                        ,
                const CORE::CString& name                           ,
                Float32 minimumSampleRate                           ,
                ANIMATION::CAnimationClip& clip                     ,
                CORE::CString::StringVector* scalarCurves           ,
                CORE::CString& reason                               ) const;

    private:

    ANIMATION::CMuscleSpaceDecoder m_decoder;
    ANIMATION::TRigProfilePtr m_profile;
    UInt32 m_avatarLimits;
    bool m_hasAvatar;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETMUSCLECLIPBUILDER_H ? */
