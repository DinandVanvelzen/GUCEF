/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIPBAKER_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIPBAKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CCLIPBINDING_H
#include "gucefANIMATION_CClipBinding.h"
#define GUCEF_ANIMATION_CCLIPBINDING_H
#endif /* GUCEF_ANIMATION_CCLIPBINDING_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIP_H
#include "animpluginOGRENEXT_CCrowdClip.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIP_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIP_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Samples clips of one skeleton at even times into skinning matrices, which the shaders of COgreNextCrowd read in place of the
 *  bones of a skeleton instance. It needs no renderer.
 *
 *  A matrix takes a vertex from the bind pose to the pose of a frame in the space of the model: three rows of four values, those of
 *  ANIMATION::CSkinningPalette. A frame has one for each bone, in the order of the skeleton definition. The matrix between two frames is the
 *  linear mix of both, as the shader makes it.
 *
 *  Root motion that a clip has in its tracks is baked with it: clips for a crowd stay in place.
 */
class GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP CCrowdClipBaker
{
    public:

    static const UInt32 ValuesPerBone = 12;
    static const UInt32 DefaultFrameRate = 30;

    /** 'frameRate' is the least number of frames per second */
    explicit CCrowdClipBaker( const ANIMATION::TSkeletonDefinitionPtr& skeleton, Float32 frameRate = (Float32) DefaultFrameRate );

    /** Bakes a clip that is bound to the skeleton. False with the reason; nothing is added then */
    bool AddClip( const CORE::CString& name, const ANIMATION::CClipBinding& clip, bool isLooped, CORE::CString& problem );

    const ANIMATION::TSkeletonDefinitionPtr& GetSkeleton( void ) const;

    UInt32 GetBoneCount( void ) const;

    UInt32 GetClipCount( void ) const;

    /** 'index' has to be less than GetClipCount() */
    const CCrowdClip& GetClip( UInt32 index ) const;

    /** The index of a clip, -1 when there is none of the name */
    Int32 FindClip( const CORE::CString& name ) const;

    /** The frames of all clips */
    UInt32 GetFrameCount( void ) const;

    /** ValuesPerBone values for each bone of each frame, NULL without a clip */
    const Float32* GetFrames( void ) const;

    /** The matrix of a bone at a frame of CCrowdClip::GetFrame(): 'rows' gets ValuesPerBone values */
    void GetMatrix( Float32 frame, UInt32 bone, Float32* rows ) const;

    private:

    typedef GUCEF::vector< CCrowdClip > TClipVector;
    typedef GUCEF::vector< Float32 >    TFloatVector;

    ANIMATION::TSkeletonDefinitionPtr m_skeleton;
    Float32 m_frameRate;
    TClipVector m_clips;
    TFloatVector m_frames;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIPBAKER_H ? */
