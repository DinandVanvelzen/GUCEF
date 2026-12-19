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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreItem.h"
#include "OgreSceneNode.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H
#include "animpluginOGRENEXT_COgreNextAnimatedItem.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#include "pluginglueOGRECOMMON_SfxConversion.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H ? */

#include "animpluginOGRENEXT_COgreNextSocketAttacher.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextSocketAttacher::COgreNextSocketAttacher( void )
    : SFX::CIEffectSocketSource()
    , m_animated( GUCEF_NULL )
    , m_item( GUCEF_NULL )
    , m_boundingRadius( 0.0f )
    , m_definition()
    , m_resolved()
    , m_modelPose()
    , m_hasPose( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextSocketAttacher::~COgreNextSocketAttacher()
{GUCEF_TRACE;

    Unbind();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSocketAttacher::Bind( COgreNextAnimatedItem& item, const ANIMATION::CSocketSet& sockets,
                               const ANIMATION::CRigMapping* mapping, Float32 boundingRadius )
{GUCEF_TRACE;

    Unbind();
    Ogre::Item* ogreItem = item.GetItem();
    const ANIMATION::TSkeletonDefinitionPtr& definition = item.GetApplier().GetDefinition();
    if ( !item.IsBound() || GUCEF_NULL == ogreItem || definition.IsNULL() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSocketAttacher: the sockets \"" << sockets.id << "\" cannot be bound: the animated item is not bound" );
        return false;
    }
    if ( GUCEF_NULL == ogreItem->getParentSceneNode() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSocketAttacher: the sockets \"" << sockets.id << "\" cannot be bound: the item \""
            << ogreItem->getName() << "\" is not attached to a scene node" );
        return false;
    }

    const Float32 radius = boundingRadius > 0.0f ? boundingRadius : (Float32) ogreItem->getLocalRadius();
    CORE::CString problems;
    if ( !sockets.Resolve( *definition, mapping, radius, m_resolved, &problems ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSocketAttacher: sockets of \"" << sockets.id << "\" are left out on the item \""
            << ogreItem->getName() << "\": " << problems );
    }

    // the bind pose until the first UpdatePose()
    ANIMATION::CPose bindPose;
    definition->GetBindPose( bindPose );
    m_modelPose.Reserve( definition->GetBoneCount() );
    if ( !ANIMATION::CTransformHierarchySolver::LocalToModel( *definition, bindPose, m_modelPose ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSocketAttacher: the bind pose of the skeleton \"" << definition->GetId() << "\" has no model space form" );
        m_resolved.clear();
        return false;
    }

    m_animated = &item;
    m_item = ogreItem;
    m_boundingRadius = radius;
    m_definition = definition;
    m_hasPose = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSocketAttacher::BindStatic( Ogre::Item& item, const ANIMATION::CSocketSet& sockets, Float32 boundingRadius )
{GUCEF_TRACE;

    Unbind();
    if ( GUCEF_NULL == item.getParentSceneNode() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSocketAttacher: the sockets \"" << sockets.id << "\" cannot be bound: the item \""
            << item.getName() << "\" is not attached to a scene node" );
        return false;
    }

    // a skeleton without bones: only the sockets on the model origin resolve
    const Float32 radius = boundingRadius > 0.0f ? boundingRadius : (Float32) item.getLocalRadius();
    const ANIMATION::CSkeletonDefinition noBones;
    CORE::CString problems;
    if ( !sockets.Resolve( noBones, GUCEF_NULL, radius, m_resolved, &problems ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "COgreNextSocketAttacher: the static item \"" << item.getName() << "\" has only the origin sockets of \""
            << sockets.id << "\": " << problems );
    }

    m_animated = GUCEF_NULL;
    m_item = &item;
    m_boundingRadius = radius;
    m_definition = ANIMATION::TSkeletonDefinitionPtr();
    m_hasPose = false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSocketAttacher::Unbind( void )
{GUCEF_TRACE;

    m_animated = GUCEF_NULL;
    m_item = GUCEF_NULL;
    m_boundingRadius = 0.0f;
    m_definition = ANIMATION::TSkeletonDefinitionPtr();
    m_resolved.clear();
    m_hasPose = false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSocketAttacher::IsBound( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_item;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSocketAttacher::UpdatePose( const ANIMATION::CPose& localPose ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    if ( m_definition.IsNULL() || localPose.GetBoneCount() != m_definition->GetBoneCount() )
        return;
    // m_modelPose has the bone count of the definition since Bind(): the solver writes in place
    if ( ANIMATION::CTransformHierarchySolver::LocalToModel( *m_definition, localPose, m_modelPose ) )
        m_hasPose = true;
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRENEXT::CEffectTarget
COgreNextSocketAttacher::MakeTarget( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item )
        return PLUGINGLUE::OGRENEXT::CEffectTarget();

    PLUGINGLUE::OGRENEXT::CEffectTarget target( m_item->getParentSceneNode(), m_boundingRadius, this );
    target.entities.push_back( m_item );
    return target;
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CSocketSet::TResolvedSocketVector&
COgreNextSocketAttacher::GetResolvedSockets( void ) const
{GUCEF_TRACE;

    return m_resolved;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextSocketAttacher::GetBoundingRadius( void ) const
{GUCEF_TRACE;

    return m_boundingRadius;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSocketAttacher::FindSocket( const CORE::CString& name ) const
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
COgreNextSocketAttacher::GetSocketCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_resolved.size();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSocketAttacher::GetSocketWorldTransform( UInt32 socketIndex, MATH::TFloat32Vector3D& position, MATH::TFloat32Quaternion& orientation ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item || socketIndex >= m_resolved.size() )
        return false;
    Ogre::Node* parent = m_item->getParentNode();
    if ( GUCEF_NULL == parent )
        return false;

    // the model space of the pose is the space of the skeleton, which is that of the item's node; GUCEF and Ogre-Next
    // share the axes and units (as COgreNextPoseApplier writes the bones)
    const ANIMATION::CSocketSet::SResolvedSocket& socket = m_resolved[ socketIndex ];
    if ( socket.boneIndex >= 0 && (UInt32) socket.boneIndex >= m_modelPose.GetBoneCount() )
        return false;
    const MATH::TFloat32Transform3D model = ANIMATION::CSocketSet::GetModelTransform( m_modelPose, socket );

    const Ogre::Quaternion parentOrientation = parent->_getDerivedOrientationUpdated();
    const Ogre::Vector3 modelPosition( (Ogre::Real) model.position.x, (Ogre::Real) model.position.y, (Ogre::Real) model.position.z );
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::AssignToMath( parent->_getDerivedPositionUpdated() + parentOrientation * ( parent->_getDerivedScaleUpdated() * modelPosition ), position );
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::AssignToMath( parentOrientation * ToOgreQuaternion( model.rotation ), orientation );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
