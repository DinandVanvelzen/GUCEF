/*
 *  AssetWorkbenchStageOGRENEXT: the socket attachment of the cook target "ogrenext"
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
#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESOCKETATTACHMENT_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESOCKETATTACHMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGESOCKETATTACHMENT_H
#include "AssetWorkbenchLib_CIStageSocketAttachment.h"
#define ASSETWORKBENCHLIB_CISTAGESOCKETATTACHMENT_H
#endif /* ASSETWORKBENCHLIB_CISTAGESOCKETATTACHMENT_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTSOCKETATTACHER_H
#include "animpluginOGRENEXT_COgreNextSocketAttacher.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTSOCKETATTACHER_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTSOCKETATTACHER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H
#include "animpluginOGRE_CAnimationEffectBridge.h"
#define GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextStageModel;

/**
 *  The sockets of a model on OgreNext: the socket attacher of the animation plugin on the item of the model, on the bones of its pose
 *  or, for a model without a driven skeleton, on the origin of the model. With an effect preview whose player runs, binding makes the
 *  item a target of that player and the animation effect bridge plays the effects of the clips on it; without one the sockets are bound
 *  alone. Owned by the COgreNextStageModel it works on.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageSocketAttachment : public ASSETWORKBENCH::CIStageSocketAttachment
{
    public:

    explicit COgreNextStageSocketAttachment( COgreNextStageModel& model );

    virtual ~COgreNextStageSocketAttachment() GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetEffects( ASSETWORKBENCH::CIStageEffectPreview* effects ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETWORKBENCH::CIStageEffectPreview* GetEffects( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetEffectTarget( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasEffectTarget( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 SeekEffects( const ANIMATION::CAnimationClip& clip, Float32 clipTime ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 ConsumeEffects( const ANIMATION::CAnimationEventBuffer& events, Float32 time ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ResetEffects( bool immediate ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnClipEnded( Int32 source, bool immediate ) GUCEF_VIRTUAL_OVERRIDE;

    /** The effect target of the item, made or renewed while the player runs. The sockets on the bones while the skeleton is driven and 'onBones' is set, else those on the model origin; false for a model that is not shown */
    virtual bool Bind( const ANIMATION::CSocketSet& sockets, const ANIMATION::CRigMapping* mapping, bool onBones, const ANIMATION::CPose* pose ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Unbind( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void UnbindBoneSockets( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsBound( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool AreSocketsOnBones( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void UpdatePose( const ANIMATION::CPose& localPose ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetSocketCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 FindSocket( const CORE::CString& name ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetSocketWorldTransform( UInt32 socketIndex, MATH::CTVector3D< Float32 >& position, MATH::CTQuaternion< Float32 >& orientation ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const ANIMATION::CSocketSet::TResolvedSocketVector& GetResolvedSockets( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Float32 GetBoundingRadius( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The socket attacher of the animation plugin: the sockets as they are bound now */
    const ANIMPLUGINOGRENEXT::COgreNextSocketAttacher& GetSocketAttacher( void ) const;

    private:

    COgreNextStageSocketAttachment( const COgreNextStageSocketAttachment& src );
    COgreNextStageSocketAttachment& operator=( const COgreNextStageSocketAttachment& src );

    /** The effect player of the effect preview that is set; NULL without a preview of this line, or when it cannot be started */
    PLUGINGLUE::OGRENEXT::CEffectPlayer* GetPlayer( void ) const;

    private:

    COgreNextStageModel& m_model;
    ASSETWORKBENCH::CIStageEffectPreview* m_effects;
    ANIMPLUGINOGRENEXT::COgreNextSocketAttacher m_sockets;
    ANIMPLUGINOGRENEXT::CAnimationEffectBridge m_fx;
    PLUGINGLUE::OGRENEXT::TEffectTargetId m_target;
    bool m_onBones;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESOCKETATTACHMENT_H ? */
