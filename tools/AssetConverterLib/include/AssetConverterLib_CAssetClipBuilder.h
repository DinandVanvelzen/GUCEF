/*
 *  AssetConverterLib: the animations of a scene as skeleton space clips of gucefANIMATION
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

#ifndef ASSETCONVERTERLIB_CASSETCLIPBUILDER_H
#define ASSETCONVERTERLIB_CASSETCLIPBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H
#include "AssetConverterLib_CAssetSkeletonBuilder.h"
#define ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H
#endif /* ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

namespace ANIMATION { class CAnimationClip; }

namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes the skeleton space clip of one animation of a scene for one skeleton of CAssetSkeletonBuilder: keyed tracks
 *  that keep the keys and the interpolation of the source (step, linear, and glTF cubic splines with their tangents).
 *  The keys of a joint below nodes that are no joints are carried through the rest transform of those nodes; a channel
 *  that the animation does not have but whose rest value differs from the binding pose becomes a constant track, so the
 *  clip holds the joint at rest as the cooked Ogre clips do. The weights of the morph targets of the meshes the skins
 *  deform become scalar curves "<node>/<target>". Animations of nodes between joints are not carried over and reported.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetClipBuilder
{
    public:

    typedef CAssetSkeletonBuilder::TUInt32Vector TUInt32Vector;
    typedef CAssetSkeletonBuilder::TJointVector TJointVector;

    /** Whether the animation moves a joint, or a morph target of a mesh one of the skins deforms */
    static bool AnimatesSkeleton( const CAssetScene& scene          ,
                                  const CAssetAnimation& animation  ,
                                  const TJointVector& joints        ,
                                  const TUInt32Vector& skins        );

    /**
     *  @param joints   the scene side of the bones of 'skeleton', as CAssetSkeletonBuilder::Build() gives them
     *  @param skins    the skins of the skeleton
     *  @param clip     receives the clip: name, duration, frame rate, loop, skeleton id and hash, and the tracks
     *  @param report   receives approximations, may be NULL
     *  @return false, leaving 'clip' unchanged, when the animation does not move the skeleton or no clip can be made
     */
    static bool Build( const CAssetScene& scene                         ,
                       const CAssetAnimation& animation                 ,
                       const ANIMATION::CSkeletonDefinition& skeleton   ,
                       const TJointVector& joints                       ,
                       const TUInt32Vector& skins                       ,
                       ANIMATION::CAnimationClip& clip                  ,
                       CConversionReport* report                        );

    /** The name of the clip of an animation: its name, else its take, else "clip<index>" */
    static CORE::CString GetClipName( const CAssetAnimation& animation, UInt32 index );

    /**
     *  Adds the events and the sync markers of the animation to the clip. An event with a duration becomes the events
     *  "<name>.begin" at its time and "<name>.end" at its time plus the duration. A time before the start of the clip,
     *  an event or marker without a name and a time that is no number are left out and reported; a time after the end
     *  is moved to the end of the clip (the duration of the clip must be set) and reported.
     *  @param report   receives what is left out or moved, may be NULL
     *  @return the number of events and markers added
     */
    static UInt32 AddEvents( const CAssetAnimation& animation        ,
                             ANIMATION::CAnimationClip& clip         ,
                             CConversionReport* report               );

    /**
     *  Adds the attributes and children of the extras of the animation to the extras of the clip; what the clip already
     *  has under the same name stays.
     */
    static void AddExtras( const CAssetAnimation& animation, ANIMATION::CAnimationClip& clip );

    /**
     *  Reads the events, sync markers and extras of a clip into the animation (clips authored in the workbench): the
     *  extras the exporter writes for itself (provenance, source skeleton, retarget source) are not taken over.
     */
    static void ReadEvents( const ANIMATION::CAnimationClip& clip, CAssetAnimation& animation );

    private:

    CAssetClipBuilder( void );
    ~CAssetClipBuilder();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETCLIPBUILDER_H ? */
