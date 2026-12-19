/*
 *  assetpluginUNREAL: Reads the reference skeleton and the sockets of a Skeleton asset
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALREFERENCESKELETON_H
#include "assetpluginUNREAL_CUnrealReferenceSkeleton.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALREFERENCESKELETON_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALREFERENCESKELETON_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads an export of the class Skeleton: after the tagged properties the object guid flag and the reference skeleton
 *  (the same layout as in a skeletal mesh) follow. The skeleton asset is the shared skeleton of the meshes and animations
 *  that use it; the reference skeleton of a skeletal mesh stays authoritative for the skinning of that mesh. The sockets
 *  and the number of virtual bones declared in the properties are counted, they are not read further at this step.
 *
 *  Two things of the skeleton are kept for the rig facts of the scene: the translation retargeting mode of every bone (the
 *  BoneTree property: Animation, Skeleton, AnimationScaled, AnimationRelative, OrientAndScale; Animation is the default) and
 *  the retarget sources (AnimRetargetSources, the native map after the reference skeleton: per source its name and a local
 *  reference pose with a transform per bone, in editor packages followed by the reference mesh). A source that cannot be read
 *  is left out with a note; the skeleton itself still reads.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSkeletonReader
{
    public:

    /** A retarget source: the reference pose of the skeleton that a mesh gave, the local transforms per bone in file order */
    class SRetargetSource
    {
        public:

        CORE::CString name;
        GUCEF::vector< Float64 > pose;      /**< ten numbers per bone: rotation x y z w, translation x y z, scale x y z */
    };
    typedef GUCEF::vector< SRetargetSource > TRetargetSourceVector;

    CUnrealSkeletonReader( void );

    bool Read( CUnrealPackage& package, UInt32 exportIndex, CUnrealReferenceSkeleton& skeleton );

    const CORE::CString& GetError( void ) const;

    UInt32 GetSocketCount( void ) const;

    UInt32 GetVirtualBoneCount( void ) const;

    /** The translation retargeting mode per bone of the reference skeleton as the token of the rig facts ("skeleton", "animationScaled", ...); empty for the default (animation) */
    const CORE::CString::StringVector& GetTranslationModes( void ) const;

    const TRetargetSourceVector& GetRetargetSources( void ) const;

    /** Remarks on what was left out */
    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    CUnrealSkeletonReader( const CUnrealSkeletonReader& src );            /**< not implemented */
    CUnrealSkeletonReader& operator=( const CUnrealSkeletonReader& src ); /**< not implemented */

    CORE::CString m_error;
    UInt32 m_socketCount;
    UInt32 m_virtualBoneCount;
    CORE::CString::StringVector m_translationModes;
    TRetargetSourceVector m_retargetSources;
    CORE::CString::StringVector m_notes;
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H ? */
