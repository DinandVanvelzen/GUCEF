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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTSOCKETATTACHER_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTSOCKETATTACHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CSOCKETSET_H
#include "gucefANIMATION_CSocketSet.h"
#define GUCEF_ANIMATION_CSOCKETSET_H
#endif /* GUCEF_ANIMATION_CSOCKETSET_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H
#include "pluginglueOGRE_CEffectTarget.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#include "animpluginOGRENEXT_macros.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION { class CRigMapping; class CPose; }
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextAnimatedItem;

/**
 *  The sockets of a socket set on an animated Ogre-Next item, as a socket source for the effect player: the world
 *  transform of a socket is the transform of the scene node of the item times the model-space transform of the socket in
 *  the pose last given to UpdatePose(). It reads no Ogre-Next bones, so sockets are current also while the item is not
 *  rendered, and it makes no scene nodes.
 *
 *  Per frame: apply the pose to the item, UpdatePose() with the same local pose, then read the socket transforms or call
 *  CEffectPlayer::Update(). MakeTarget() gives the description to register with the player. Unbind(), or destroy it, only
 *  after the target is released in the player and before the item is destroyed.
 */
class GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP COgreNextSocketAttacher : public SFX::CIEffectSocketSource
{
    public:

    COgreNextSocketAttacher( void );

    virtual ~COgreNextSocketAttacher() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Resolves the sockets for the bound item's skeleton definition (roles through 'mapping', which may be NULL) and
     *  takes the definition's bind pose as the current pose. The bounding radius is that of the item's mesh when
     *  'boundingRadius' is <= 0. False when the item is not bound or has no parent scene node; sockets that do not
     *  resolve are logged and left out.
     */
    bool Bind( COgreNextAnimatedItem& item, const ANIMATION::CSocketSet& sockets,
               const ANIMATION::CRigMapping* mapping, Float32 boundingRadius = 0.0f );

    /** For an item without a skeleton (a tower): only origin sockets resolve */
    bool BindStatic( Ogre::Item& item, const ANIMATION::CSocketSet& sockets, Float32 boundingRadius = 0.0f );

    void Unbind( void );

    bool IsBound( void ) const;

    /** Takes a local pose of the skeleton definition the item is bound with; allocation-free */
    void UpdatePose( const ANIMATION::CPose& localPose ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The description of the item as an effect target: its scene node, the item, the bounding radius and this source */
    PLUGINGLUE::OGRENEXT::CEffectTarget MakeTarget( void ) const;

    const ANIMATION::CSocketSet::TResolvedSocketVector& GetResolvedSockets( void ) const;

    Float32 GetBoundingRadius( void ) const;

    /** The index of a named socket, InvalidSocket when there is none */
    virtual UInt32 FindSocket( const CORE::CString& name ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetSocketCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The world transform of a socket; false when unbound or the index is not a socket */
    virtual bool GetSocketWorldTransform( UInt32 socketIndex, MATH::TFloat32Vector3D& position, MATH::TFloat32Quaternion& orientation ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextSocketAttacher( const COgreNextSocketAttacher& src );              /**< not implemented */
    COgreNextSocketAttacher& operator=( const COgreNextSocketAttacher& src );   /**< not implemented */

    private:

    COgreNextAnimatedItem* m_animated;
    Ogre::Item* m_item;
    Float32 m_boundingRadius;
    ANIMATION::TSkeletonDefinitionPtr m_definition;
    ANIMATION::CSocketSet::TResolvedSocketVector m_resolved;
    ANIMATION::CModelSpacePose m_modelPose;
    bool m_hasPose;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTSOCKETATTACHER_H ? */
