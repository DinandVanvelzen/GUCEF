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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreEntity.h"
#include "OgreSceneNode.h"

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#include "animpluginOGRE_COgreAnimatedEntity.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#include "pluginglueOGRECOMMON_SfxConversion.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H ? */

#include "animpluginOGRE_COgreSocketAttacher.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreSocketAttacher::COgreSocketAttacher( void )
    : SFX::CIEffectSocketSource()
    , m_animated( GUCEF_NULL )
    , m_entity( GUCEF_NULL )
    , m_boundingRadius( 0.0f )
    , m_definition()
    , m_resolved()
    , m_modelPose()
    , m_hasPose( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreSocketAttacher::~COgreSocketAttacher()
{GUCEF_TRACE;

    Unbind();
}

/*-------------------------------------------------------------------------*/

bool
COgreSocketAttacher::Bind( COgreAnimatedEntity& entity, const ANIMATION::CSocketSet& sockets,
                           const ANIMATION::CRigMapping* mapping, Float32 boundingRadius )
{GUCEF_TRACE;

    Unbind();
    Ogre::Entity* ogreEntity = entity.GetEntity();
    const ANIMATION::TSkeletonDefinitionPtr& definition = entity.GetApplier().GetDefinition();
    if ( !entity.IsBound() || GUCEF_NULL == ogreEntity || definition.IsNULL() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreSocketAttacher: the sockets \"" << sockets.id << "\" cannot be bound: the animated entity is not bound" );
        return false;
    }
    if ( GUCEF_NULL == ogreEntity->getParentSceneNode() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreSocketAttacher: the sockets \"" << sockets.id << "\" cannot be bound: the entity \""
            << ogreEntity->getName() << "\" is not attached to a scene node" );
        return false;
    }

    const Float32 radius = boundingRadius > 0.0f ? boundingRadius : (Float32) ogreEntity->getBoundingRadius();
    CORE::CString problems;
    if ( !sockets.Resolve( *definition, mapping, radius, m_resolved, &problems ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreSocketAttacher: sockets of \"" << sockets.id << "\" are left out on the entity \""
            << ogreEntity->getName() << "\": " << problems );
    }

    // the bind pose until the first UpdatePose()
    ANIMATION::CPose bindPose;
    definition->GetBindPose( bindPose );
    m_modelPose.Reserve( definition->GetBoneCount() );
    if ( !ANIMATION::CTransformHierarchySolver::LocalToModel( *definition, bindPose, m_modelPose ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreSocketAttacher: the bind pose of the skeleton \"" << definition->GetId() << "\" has no model space form" );
        m_resolved.clear();
        return false;
    }

    m_animated = &entity;
    m_entity = ogreEntity;
    m_boundingRadius = radius;
    m_definition = definition;
    m_hasPose = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreSocketAttacher::BindStatic( Ogre::Entity& entity, const ANIMATION::CSocketSet& sockets, Float32 boundingRadius )
{GUCEF_TRACE;

    Unbind();
    if ( GUCEF_NULL == entity.getParentSceneNode() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreSocketAttacher: the sockets \"" << sockets.id << "\" cannot be bound: the entity \""
            << entity.getName() << "\" is not attached to a scene node" );
        return false;
    }

    // a skeleton without bones: only the sockets on the model origin resolve
    const Float32 radius = boundingRadius > 0.0f ? boundingRadius : (Float32) entity.getBoundingRadius();
    const ANIMATION::CSkeletonDefinition noBones;
    CORE::CString problems;
    if ( !sockets.Resolve( noBones, GUCEF_NULL, radius, m_resolved, &problems ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "COgreSocketAttacher: the static entity \"" << entity.getName() << "\" has only the origin sockets of \""
            << sockets.id << "\": " << problems );
    }

    m_animated = GUCEF_NULL;
    m_entity = &entity;
    m_boundingRadius = radius;
    m_definition = ANIMATION::TSkeletonDefinitionPtr();
    m_hasPose = false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreSocketAttacher::Unbind( void )
{GUCEF_TRACE;

    m_animated = GUCEF_NULL;
    m_entity = GUCEF_NULL;
    m_boundingRadius = 0.0f;
    m_definition = ANIMATION::TSkeletonDefinitionPtr();
    m_resolved.clear();
    m_hasPose = false;
}

/*-------------------------------------------------------------------------*/

bool
COgreSocketAttacher::IsBound( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity;
}

/*-------------------------------------------------------------------------*/

void
COgreSocketAttacher::UpdatePose( const ANIMATION::CPose& localPose ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    if ( m_definition.IsNULL() || localPose.GetBoneCount() != m_definition->GetBoneCount() )
        return;
    // m_modelPose has the bone count of the definition since Bind(): the solver writes in place
    if ( ANIMATION::CTransformHierarchySolver::LocalToModel( *m_definition, localPose, m_modelPose ) )
        m_hasPose = true;
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRE::CEffectTarget
COgreSocketAttacher::MakeTarget( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity )
        return PLUGINGLUE::OGRE::CEffectTarget();

    PLUGINGLUE::OGRE::CEffectTarget target( m_entity->getParentSceneNode(), m_boundingRadius, this );
    target.entities.push_back( m_entity );
    return target;
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CSocketSet::TResolvedSocketVector&
COgreSocketAttacher::GetResolvedSockets( void ) const
{GUCEF_TRACE;

    return m_resolved;
}

/*-------------------------------------------------------------------------*/

Float32
COgreSocketAttacher::GetBoundingRadius( void ) const
{GUCEF_TRACE;

    return m_boundingRadius;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreSocketAttacher::FindSocket( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_resolved.size(); ++i )
    {
        if ( m_resolved[ i ].name == name )
            return (UInt32) i;
    }
    return InvalidSocket;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreSocketAttacher::GetSocketCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_resolved.size();
}

/*-------------------------------------------------------------------------*/

bool
COgreSocketAttacher::GetSocketWorldTransform( UInt32 socketIndex, MATH::TFloat32Vector3D& position, MATH::TFloat32Quaternion& orientation ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity || socketIndex >= m_resolved.size() )
        return false;
    const Ogre::Node* parent = m_entity->getParentNode();
    if ( GUCEF_NULL == parent )
        return false;

    // the model space of the pose is the space of the skeleton, which is that of the entity's node; GUCEF and Ogre
    // share the axes and units (as COgrePoseApplier writes the bones)
    const ANIMATION::CSocketSet::SResolvedSocket& socket = m_resolved[ socketIndex ];
    if ( socket.boneIndex >= 0 && (UInt32) socket.boneIndex >= m_modelPose.GetBoneCount() )
        return false;
    const MATH::TFloat32Transform3D model = ANIMATION::CSocketSet::GetModelTransform( m_modelPose, socket );

    const Ogre::Quaternion parentOrientation = parent->_getDerivedOrientation();
    const Ogre::Vector3 modelPosition( (Ogre::Real) model.position.x, (Ogre::Real) model.position.y, (Ogre::Real) model.position.z );
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::AssignToMath( parent->_getDerivedPosition() + parentOrientation * ( parent->_getDerivedScale() * modelPosition ), position );
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::AssignToMath( parentOrientation * ToOgreQuaternion( model.rotation ), orientation );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
