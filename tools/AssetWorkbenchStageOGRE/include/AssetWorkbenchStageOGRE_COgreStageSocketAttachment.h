/*
 *  AssetWorkbenchStageOGRE: the sockets and animation effects of a model on Ogre 1.x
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGESOCKETATTACHMENT_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGESOCKETATTACHMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGESOCKETATTACHMENT_H
#include "AssetWorkbenchLib_CIStageSocketAttachment.h"
#define ASSETWORKBENCHLIB_CISTAGESOCKETATTACHMENT_H
#endif /* ASSETWORKBENCHLIB_CISTAGESOCKETATTACHMENT_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESOCKETATTACHER_H
#include "animpluginOGRE_COgreSocketAttacher.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESOCKETATTACHER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESOCKETATTACHER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H
#include "animpluginOGRE_CAnimationEffectBridge.h"
#define GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_CANIMATIONEFFECTBRIDGE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreStageModel;

/**
 *  The sockets and the animation effects of a model of the Ogre 1.x line: the socket attacher and the animation effect bridge of the
 *  animation plugin, on the entity of the model and the effect player of the effect preview. Owned by the COgreStageModel it works on.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStageSocketAttachment : public ASSETWORKBENCH::CIStageSocketAttachment
{
    public:

    explicit COgreStageSocketAttachment( COgreStageModel& model );

    virtual ~COgreStageSocketAttachment() GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetEffects( ASSETWORKBENCH::CIStageEffectPreview* effects ) GUCEF_VIRTUAL_OVERRIDE;
    virtual ASSETWORKBENCH::CIStageEffectPreview* GetEffects( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetEffectTarget( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool HasEffectTarget( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 SeekEffects( const ANIMATION::CAnimationClip& clip, Float32 clipTime ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 ConsumeEffects( const ANIMATION::CAnimationEventBuffer& events, Float32 time ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void ResetEffects( bool immediate ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnClipEnded( Int32 source, bool immediate ) GUCEF_VIRTUAL_OVERRIDE;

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
    const ANIMPLUGINOGRE::COgreSocketAttacher& GetSocketAttacher( void ) const;

    private:

    COgreStageSocketAttachment( const COgreStageSocketAttachment& src );
    COgreStageSocketAttachment& operator=( const COgreStageSocketAttachment& src );

    /** The effect player of the effect preview that is set; NULL without a preview of the Ogre 1.x line */
    PLUGINGLUE::OGRE::CEffectPlayer* GetPlayer( void ) const;

    private:

    COgreStageModel& m_model;
    ASSETWORKBENCH::CIStageEffectPreview* m_effects;
    ANIMPLUGINOGRE::COgreSocketAttacher m_sockets;
    ANIMPLUGINOGRE::CAnimationEffectBridge m_fx;
    PLUGINGLUE::OGRE::TEffectTargetId m_target;
    bool m_onBones;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGESOCKETATTACHMENT_H ? */
