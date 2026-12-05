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

#include "OgreRenderQueue.h"
#include "OgreSceneNode.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWLAYER_H
#include "pluginglueOGRE_COgreDebugDrawLayer.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWLAYER_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreDebugDrawLayer::COgreDebugDrawLayer( const Ogre::String& name )
    : Ogre::MovableObject( name )
    , m_box()
    , m_radius( 0 )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<SectionCount; ++i )
        m_sections[ i ] = new COgreDebugDrawSection( *this );
    setCastShadows( false );
    setQueryFlags( 0 );
}

/*-------------------------------------------------------------------------*/

COgreDebugDrawLayer::~COgreDebugDrawLayer()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<SectionCount; ++i )
    {
        delete m_sections[ i ];
        m_sections[ i ] = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

COgreDebugDrawSection&
COgreDebugDrawLayer::GetSection( UInt32 index )
{GUCEF_TRACE;

    return *m_sections[ index ];
}

/*-------------------------------------------------------------------------*/

const COgreDebugDrawSection&
COgreDebugDrawLayer::GetSection( UInt32 index ) const
{GUCEF_TRACE;

    return *m_sections[ index ];
}

/*-------------------------------------------------------------------------*/

UInt32
COgreDebugDrawLayer::GetVertexCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<SectionCount; ++i )
        count += m_sections[ i ]->GetVertexCount();
    return count;
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawLayer::SetBounds( const Ogre::AxisAlignedBox& box )
{GUCEF_TRACE;

    if ( box == m_box )
        return;
    m_box = box;
    m_radius = box.isNull() ? 0 : Ogre::Math::boundingRadiusFromAABB( box );
    if ( GUCEF_NULL != getParentNode() )
        getParentNode()->needUpdate();
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
COgreDebugDrawLayer::getMovableType( void ) const
{GUCEF_TRACE;

    static const Ogre::String movableType = "GucefDebugDrawLayer";
    return movableType;
}

/*-------------------------------------------------------------------------*/

const Ogre::AxisAlignedBox&
COgreDebugDrawLayer::getBoundingBox( void ) const
{GUCEF_TRACE;

    return m_box;
}

/*-------------------------------------------------------------------------*/

Ogre::Real
COgreDebugDrawLayer::getBoundingRadius( void ) const
{GUCEF_TRACE;

    return m_radius;
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawLayer::_updateRenderQueue( Ogre::RenderQueue* queue )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<SectionCount; ++i )
    {
        if ( m_sections[ i ]->GetVertexCount() > 0 )
            queue->addRenderable( m_sections[ i ], getRenderQueueGroup(), m_sections[ i ]->GetPriority() );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawLayer::visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<SectionCount; ++i )
        visitor->visit( m_sections[ i ], 0, false );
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
