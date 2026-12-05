/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#include "OgreHardwareBufferManager.h"
#include "OgreVertexIndexData.h"
#include "OgreMovableObject.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWSECTION_H
#include "pluginglueOGRE_COgreDebugDrawSection.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWSECTION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWSECTION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 MinimumCapacity = 256;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreDebugDrawSection::COgreDebugDrawSection( const Ogre::MovableObject& owner )
    : Ogre::Renderable()
    , m_owner( owner )
    , m_material()
    , m_operation()
    , m_buffer()
    , m_noLights()
    , m_capacity( 0 )
    , m_priority( 0 )
{GUCEF_TRACE;

    m_operation.vertexData = OGRE_NEW Ogre::VertexData();
    m_operation.vertexData->vertexStart = 0;
    m_operation.vertexData->vertexCount = 0;
    Ogre::VertexDeclaration* declaration = m_operation.vertexData->vertexDeclaration;
    declaration->addElement( 0, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    declaration->addElement( 0, 3 * sizeof( float ), Ogre::VET_UBYTE4_NORM, Ogre::VES_DIFFUSE );
    m_operation.useIndexes = false;
    m_operation.operationType = Ogre::RenderOperation::OT_TRIANGLE_LIST;
}

/*-------------------------------------------------------------------------*/

COgreDebugDrawSection::~COgreDebugDrawSection()
{GUCEF_TRACE;

    OGRE_DELETE m_operation.vertexData;
    m_operation.vertexData = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawSection::Setup( const Ogre::MaterialPtr& material, Ogre::RenderOperation::OperationType operationType, UInt16 priority )
{GUCEF_TRACE;

    m_material = material;
    m_operation.operationType = operationType;
    m_priority = priority;
}

/*-------------------------------------------------------------------------*/

COgreDebugDrawSection::SVertex*
COgreDebugDrawSection::BeginWrite( UInt32 vertexCount, bool& bufferCreated )
{GUCEF_TRACE;

    m_operation.vertexData->vertexCount = vertexCount;
    if ( 0 == vertexCount )
        return GUCEF_NULL;

    if ( vertexCount > m_capacity )
    {
        UInt32 capacity = m_capacity * 2 > MinimumCapacity ? m_capacity * 2 : MinimumCapacity;
        if ( capacity < vertexCount )
            capacity = vertexCount;
        m_buffer = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer( sizeof( SVertex ), capacity, Ogre::HBU_CPU_TO_GPU );
        m_operation.vertexData->vertexBufferBinding->setBinding( 0, m_buffer );
        m_capacity = capacity;
        bufferCreated = true;
    }
    return static_cast< SVertex* >( m_buffer->lock( 0, vertexCount * sizeof( SVertex ), Ogre::HardwareBuffer::HBL_DISCARD ) );
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawSection::EndWrite( void )
{GUCEF_TRACE;

    if ( m_buffer && m_buffer->isLocked() )
        m_buffer->unlock();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreDebugDrawSection::GetVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_operation.vertexData->vertexCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreDebugDrawSection::GetVertexCapacity( void ) const
{GUCEF_TRACE;

    return m_capacity;
}

/*-------------------------------------------------------------------------*/

UInt16
COgreDebugDrawSection::GetPriority( void ) const
{GUCEF_TRACE;

    return m_priority;
}

/*-------------------------------------------------------------------------*/

const Ogre::MaterialPtr&
COgreDebugDrawSection::getMaterial( void ) const
{GUCEF_TRACE;

    return m_material;
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawSection::getRenderOperation( Ogre::RenderOperation& op )
{GUCEF_TRACE;

    op = m_operation;
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawSection::getWorldTransforms( Ogre::Matrix4* xform ) const
{GUCEF_TRACE;

    *xform = Ogre::Matrix4( m_owner._getParentNodeFullTransform() );
}

/*-------------------------------------------------------------------------*/

Ogre::Real
COgreDebugDrawSection::getSquaredViewDepth( const Ogre::Camera* camera ) const
{GUCEF_TRACE;

    // the order is that of the priorities, the materials are not sorted by depth
    return 0;
}

/*-------------------------------------------------------------------------*/

const Ogre::LightList&
COgreDebugDrawSection::getLights( void ) const
{GUCEF_TRACE;

    return m_noLights;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
