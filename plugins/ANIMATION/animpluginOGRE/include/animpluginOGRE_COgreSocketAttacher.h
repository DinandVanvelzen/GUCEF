/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESOCKETATTACHER_H
#define GUCEF_ANIMPLUGIN_OGRE_COGRESOCKETATTACHER_H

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

#ifndef GUCEF_PLUGINGLUE_OGRE_CIEFFECTSOCKETSOURCE_H
#include "pluginglueOGRE_CIEffectSocketSource.h"
#define GUCEF_PLUGINGLUE_OGRE_CIEFFECTSOCKETSOURCE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CIEFFECTSOCKETSOURCE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H
#include "pluginglueOGRE_CEffectTarget.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#include "animpluginOGRE_macros.h"
#define GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre { class SceneNode; class Entity; }

namespace GUCEF {
namespace ANIMATION { class CRigMapping; class CPose; }
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreAnimatedEntity;

/**
 *  The sockets of a socket set on an animated Ogre entity, as a socket source for the effect player: the world
 *  transform of a socket is the entity's scene node transform times the socket's model-space transform in the pose
 *  last given to UpdatePose(). It reads no Ogre bones, so sockets are current also while the entity is not rendered,
 *  and it makes no scene nodes.
 *
 *  Per frame: apply the pose to the entity, UpdatePose() with the same local pose, then CEffectPlayer::Update().
 *  MakeTarget() gives the description to register with the player. Unbind(), or destroy it, only after the target is
 *  released in the player.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgreSocketAttacher : public PLUGINGLUE::OGRE::CIEffectSocketSource
{
    public:

    COgreSocketAttacher( void );
    virtual ~COgreSocketAttacher() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Resolves the sockets for the bound entity's skeleton definition (roles through 'mapping', which may be NULL) and
     *  takes the definition's bind pose as the current pose. The bounding radius is that of the entity's mesh when
     *  'boundingRadius' is <= 0. False when the entity is not bound or has no parent scene node; sockets that do not
     *  resolve are logged and left out.
     */
    bool Bind( COgreAnimatedEntity& entity, const ANIMATION::CSocketSet& sockets,
               const ANIMATION::CRigMapping* mapping, Float32 boundingRadius = 0.0f );

    /** For an entity without a skeleton (a tower): only origin sockets resolve */
    bool BindStatic( Ogre::Entity& entity, const ANIMATION::CSocketSet& sockets, Float32 boundingRadius = 0.0f );

    void Unbind( void );

    bool IsBound( void ) const;

    /** Takes a local pose of the skeleton definition the entity is bound with; allocation-free */
    void UpdatePose( const ANIMATION::CPose& localPose ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The description of the entity as an effect target: its scene node, the entity, the bounding radius and this source */
    PLUGINGLUE::OGRE::CEffectTarget MakeTarget( void ) const;

    const ANIMATION::CSocketSet::TResolvedSocketVector& GetResolvedSockets( void ) const;

    Float32 GetBoundingRadius( void ) const;

    virtual UInt32 FindSocket( const CORE::CString& name ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetSocketCount( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetSocketWorldTransform( UInt32 socketIndex, Ogre::Vector3& position, Ogre::Quaternion& orientation ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreSocketAttacher( const COgreSocketAttacher& src );              /**< not implemented */
    COgreSocketAttacher& operator=( const COgreSocketAttacher& src );   /**< not implemented */

    private:

    COgreAnimatedEntity* m_animated;
    Ogre::Entity* m_entity;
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

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESOCKETATTACHER_H ? */
