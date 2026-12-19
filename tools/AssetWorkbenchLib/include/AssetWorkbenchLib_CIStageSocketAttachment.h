/*
 *  AssetWorkbenchLib: the sockets of a model and its animation effects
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

#ifndef ASSETWORKBENCHLIB_CISTAGESOCKETATTACHMENT_H
#define ASSETWORKBENCHLIB_CISTAGESOCKETATTACHMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef GUCEF_ANIMATION_CSOCKETSET_H
#include "gucefANIMATION_CSocketSet.h"
#define GUCEF_ANIMATION_CSOCKETSET_H
#endif /* GUCEF_ANIMATION_CSOCKETSET_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {
class CAnimationClip;
class CAnimationEventBuffer;
class CRigMapping;
class CPose;
}
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIStageEffectPreview;

/**
 *  The sockets of a model (the places on its bones that effects are attached to) and the link between the animation events of the
 *  model and the effects it starts. Made by CIStageModel::GetSocketAttachment() and owned by the model.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageSocketAttachment
{
    public:

    virtual ~CIStageSocketAttachment();

    /*
     *  Effects
     */

    /**
     *  The effect preview whose effects the animation events of the model start (NULL for none). The sockets and the effect target
     *  are bound by Bind() when the effect preview is ready
     */
    virtual void SetEffects( CIStageEffectPreview* effects ) = 0;

    virtual CIStageEffectPreview* GetEffects( void ) const = 0;

    /** The id the effects of the preview know this model by; 0 while none is registered */
    virtual UInt32 GetEffectTarget( void ) const = 0;

    /** Whether the events of the animation can start effects: effects are set and the model is registered as their target */
    virtual bool HasEffectTarget( void ) const = 0;

    /** Starts the effects of the clip events up to a time, at their ages */
    virtual UInt32 SeekEffects( const ANIMATION::CAnimationClip& clip, Float32 clipTime ) = 0;

    /** Starts the effects of events that were collected */
    virtual UInt32 ConsumeEffects( const ANIMATION::CAnimationEventBuffer& events, Float32 time ) = 0;

    /** Stops the effects that clip events started */
    virtual void ResetEffects( bool immediate ) = 0;

    virtual void OnClipEnded( Int32 source, bool immediate ) = 0;

    /*
     *  Sockets
     */

    /**
     *  Binds the sockets and registers the model as a target of the effects. 'onBones': the sockets follow the bones of the
     *  skeleton that the pose drives (needs BindPose() of the model), else they stay on the model origin. 'pose' is the pose the
     *  sockets start from (NULL for none). Nothing is bound while the effects are not ready; false then
     */
    virtual bool Bind( const ANIMATION::CSocketSet& sockets, const ANIMATION::CRigMapping* mapping, bool onBones, const ANIMATION::CPose* pose ) = 0;

    /** Stops the effects of the events, gives the target back and unbinds the sockets */
    virtual void Unbind( void ) = 0;

    /** Unbinds the sockets that follow the bones; they come back on the model origin with the next Bind() */
    virtual void UnbindBoneSockets( void ) = 0;

    virtual bool IsBound( void ) const = 0;

    virtual bool AreSocketsOnBones( void ) const = 0;

    /** Moves the sockets that follow the bones to a pose; the sockets on the model origin do not move */
    virtual void UpdatePose( const ANIMATION::CPose& localPose ) = 0;

    virtual UInt32 GetSocketCount( void ) const = 0;

    /** The index of a socket by name; a value of GetSocketCount() or more for none */
    virtual UInt32 FindSocket( const CORE::CString& name ) const = 0;

    /** The place of a socket in the world; false for a socket that is not there */
    virtual bool GetSocketWorldTransform( UInt32 socketIndex, MATH::CTVector3D< Float32 >& position, MATH::CTQuaternion< Float32 >& orientation ) const = 0;

    virtual const ANIMATION::CSocketSet::TResolvedSocketVector& GetResolvedSockets( void ) const = 0;

    /** The radius of the bounds the sockets were bound with: 0 while none is bound */
    virtual Float32 GetBoundingRadius( void ) const = 0;

    protected:

    CIStageSocketAttachment( void );

    private:

    CIStageSocketAttachment( const CIStageSocketAttachment& src );
    CIStageSocketAttachment& operator=( const CIStageSocketAttachment& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGESOCKETATTACHMENT_H ? */
