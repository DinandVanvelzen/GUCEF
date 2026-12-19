/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreManualObject2.h"
#include "OgreAabb.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

#include "pluginglueOGRENEXT_COgreNextDebugDrawLayer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GEOMETRY::CDebugDrawList TList;

const Float32 MaximumFloat = 3.402823466e+38f;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
COgreNextDebugDrawLayer::GetSectionIndex( UInt32 occlusion, UInt32 shape )
{GUCEF_TRACE;

    return occlusion * SHAPE_COUNT + shape;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugDrawLayer::GetDatablockIndex( UInt32 occlusion, UInt32 shape )
{GUCEF_TRACE;

    return occlusion * 2 + ( SHAPE_SPHERES == shape ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

COgreNextDebugDrawLayer::COgreNextDebugDrawLayer( Ogre::SceneManager* sceneManager, Ogre::SceneNode* node, const CORE::CString* datablockNames )
    : m_sceneManager( sceneManager )
    , m_node( node )
    , m_hiddenAlpha( 0 )
    , m_queueGroup( 0 )
    , m_visible( true )
    , m_linearLight( false )
{GUCEF_TRACE;

    for ( UInt32 o=0; o<OCCLUSION_COUNT; ++o )
    {
        m_objects[ o ] = GUCEF_NULL;
        m_writtenFrames[ o ] = 0;
        for ( UInt32 k=0; k<3; ++k )
        {
            m_minimum[ o ][ k ] = MaximumFloat;
            m_maximum[ o ][ k ] = -MaximumFloat;
        }
    }
    for ( UInt32 s=0; s<SectionCount; ++s )
    {
        m_counts[ s ] = 0;
        m_cursors[ s ] = 0;
        m_capacities[ s ] = 0;
    }
    for ( UInt32 d=0; d<DatablockCount; ++d )
        m_datablockNames[ d ] = datablockNames[ d ];
}

/*-------------------------------------------------------------------------*/

COgreNextDebugDrawLayer::~COgreNextDebugDrawLayer()
{GUCEF_TRACE;

    DestroyObjects();
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawLayer::DestroyObjects( void )
{GUCEF_TRACE;

    for ( UInt32 o=0; o<OCCLUSION_COUNT; ++o )
    {
        if ( GUCEF_NULL == m_objects[ o ] )
            continue;
        m_node->detachObject( m_objects[ o ] );
        m_sceneManager->destroyManualObject( m_objects[ o ] );
        m_objects[ o ] = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawLayer::Abandon( void )
{GUCEF_TRACE;

    for ( UInt32 o=0; o<OCCLUSION_COUNT; ++o )
        m_objects[ o ] = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawLayer::BeginFrame( UInt32 hiddenAlpha )
{GUCEF_TRACE;

    m_hiddenAlpha = hiddenAlpha;
    for ( UInt32 s=0; s<SectionCount; ++s )
    {
        m_counts[ s ] = 0;
        m_cursors[ s ] = 0;
    }
    for ( UInt32 o=0; o<OCCLUSION_COUNT; ++o )
    {
        for ( UInt32 k=0; k<3; ++k )
        {
            m_minimum[ o ][ k ] = MaximumFloat;
            m_maximum[ o ][ k ] = -MaximumFloat;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawLayer::Count( UInt8 flags, UInt32 shape, UInt32 vertices )
{GUCEF_TRACE;

    if ( 0 == ( flags & TList::DRAWFLAG_XRAY ) )
    {
        m_counts[ GetSectionIndex( OCCLUSION_SOLID, shape ) ] += vertices;
        return;
    }
    m_counts[ GetSectionIndex( OCCLUSION_VISIBLE, shape ) ] += vertices;
    if ( 0 != m_hiddenAlpha )
        m_counts[ GetSectionIndex( OCCLUSION_HIDDEN, shape ) ] += vertices;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawLayer::BeginWrite( void )
{GUCEF_TRACE;

    for ( UInt32 s=0; s<SectionCount; ++s )
    {
        // resize() keeps the capacity of the vector: nothing is allocated once a frame of this size was seen
        m_positions[ s ].resize( (size_t) m_counts[ s ] * 3 );
        m_colours[ s ].resize( (size_t) m_counts[ s ] );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawLayer::Grow( UInt32 occlusion, Float32 x, Float32 y, Float32 z )
{GUCEF_TRACE;

    Float32* minimum = m_minimum[ occlusion ];
    Float32* maximum = m_maximum[ occlusion ];
    if ( x < minimum[ 0 ] ) minimum[ 0 ] = x;
    if ( y < minimum[ 1 ] ) minimum[ 1 ] = y;
    if ( z < minimum[ 2 ] ) minimum[ 2 ] = z;
    if ( x > maximum[ 0 ] ) maximum[ 0 ] = x;
    if ( y > maximum[ 1 ] ) maximum[ 1 ] = y;
    if ( z > maximum[ 2 ] ) maximum[ 2 ] = z;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawLayer::AddVertex( UInt8 flags, UInt32 shape, Float32 x, Float32 y, Float32 z, UInt32 colour )
{GUCEF_TRACE;

    UInt32 occlusion = OCCLUSION_SOLID;
    if ( 0 != ( flags & TList::DRAWFLAG_XRAY ) )
    {
        occlusion = OCCLUSION_VISIBLE;
        if ( 0 != m_hiddenAlpha )
        {
            const UInt32 hidden = GetSectionIndex( OCCLUSION_HIDDEN, shape );
            const UInt32 alpha = ( ( colour & 0xFF ) * m_hiddenAlpha + 128 ) >> 8;
            UInt32& cursor = m_cursors[ hidden ];
            Float32* position = &m_positions[ hidden ][ (size_t) cursor * 3 ];
            position[ 0 ] = x;
            position[ 1 ] = y;
            position[ 2 ] = z;
            m_colours[ hidden ][ cursor ] = ( colour & 0xFFFFFF00 ) | alpha;
            ++cursor;
            Grow( OCCLUSION_HIDDEN, x, y, z );
        }
    }
    const UInt32 section = GetSectionIndex( occlusion, shape );
    UInt32& cursor = m_cursors[ section ];
    Float32* position = &m_positions[ section ][ (size_t) cursor * 3 ];
    position[ 0 ] = x;
    position[ 1 ] = y;
    position[ 2 ] = z;
    m_colours[ section ][ cursor ] = colour;
    ++cursor;
    Grow( occlusion, x, y, z );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawLayer::WriteSection( Ogre::ManualObject& object, UInt32 section, bool update )
{GUCEF_TRACE;

    const UInt32 shape = section % SHAPE_COUNT;
    const UInt32 occlusion = section / SHAPE_COUNT;
    const UInt32 count = m_counts[ section ];
    const UInt32 capacity = m_capacities[ section ];
    const Float32* positions = m_positions[ section ].empty() ? GUCEF_NULL : &m_positions[ section ][ 0 ];
    const UInt32* colours = m_colours[ section ].empty() ? GUCEF_NULL : &m_colours[ section ][ 0 ];

    if ( update )
        object.beginUpdate( shape );
    else
        object.begin( m_datablockNames[ GetDatablockIndex( occlusion, shape ) ].C_String(),
                      SHAPE_LINES == shape ? Ogre::OT_LINE_LIST : Ogre::OT_TRIANGLE_LIST );

    const Float32 inverse = 1.0f / 255.0f;
    for ( UInt32 v=0; v<count; ++v )
    {
        object.position( positions[ v * 3 ], positions[ v * 3 + 1 ], positions[ v * 3 + 2 ] );
        const UInt32 colour = colours[ v ];
        Float32 rgb[ 3 ] = { (Float32) ( ( colour >> 24 ) & 0xFF ) * inverse, (Float32) ( ( colour >> 16 ) & 0xFF ) * inverse, (Float32) ( ( colour >> 8 ) & 0xFF ) * inverse };
        if ( m_linearLight )
        {
            for ( UInt32 c=0; c<3; ++c )
                rgb[ c ] = MATH::SrgbToLinear( rgb[ c ] );
        }
        object.colour( rgb[ 0 ], rgb[ 1 ], rgb[ 2 ], (Float32) ( colour & 0xFF ) * inverse );
    }
    for ( UInt32 v=count; v<capacity; ++v )
    {
        object.position( 0.0f, 0.0f, 0.0f );
        object.colour( 0.0f, 0.0f, 0.0f, 0.0f );
    }
    // the buffers of an update are the ones of another frame in flight: the indices are written every time
    for ( UInt32 v=0; v<capacity; ++v )
        object.index( v );
    object.end();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugDrawLayer::FlushOcclusion( UInt32 occlusion, UInt32 frame )
{GUCEF_TRACE;

    bool anything = false;
    bool fits = GUCEF_NULL != m_objects[ occlusion ];
    const bool writtenInThisFrame = fits && m_writtenFrames[ occlusion ] == frame;
    for ( UInt32 shape=0; shape<SHAPE_COUNT; ++shape )
    {
        const UInt32 section = GetSectionIndex( occlusion, shape );
        anything = anything || m_counts[ section ] > 0;
        fits = fits && m_counts[ section ] <= m_capacities[ section ];
    }
    if ( !anything && GUCEF_NULL == m_objects[ occlusion ] )
        return 0;

    UInt32 made = 0;
    if ( !fits || writtenInThisFrame )
    {
        for ( UInt32 shape=0; shape<SHAPE_COUNT; ++shape )
        {
            const UInt32 section = GetSectionIndex( occlusion, shape );
            UInt32 capacity = m_capacities[ section ] < (UInt32) MinimumCapacity ? (UInt32) MinimumCapacity : m_capacities[ section ];
            while ( capacity < m_counts[ section ] )
                capacity *= 2;
            m_capacities[ section ] = capacity;
        }
        if ( GUCEF_NULL == m_objects[ occlusion ] )
        {
            Ogre::ManualObject* object = m_sceneManager->createManualObject( Ogre::SCENE_DYNAMIC );
            object->setCastShadows( false );
            object->setQueryFlags( 0 );
            object->setRenderQueueGroup( (Ogre::uint8) ( m_queueGroup + occlusion ) );
            m_node->attachObject( object );
            object->setVisible( m_visible );
            m_objects[ occlusion ] = object;
        }
        else
        {
            m_objects[ occlusion ]->clear();
        }
        for ( UInt32 shape=0; shape<SHAPE_COUNT; ++shape )
        {
            WriteSection( *m_objects[ occlusion ], GetSectionIndex( occlusion, shape ), false );
            ++made;
        }
    }
    else
    {
        for ( UInt32 shape=0; shape<SHAPE_COUNT; ++shape )
            WriteSection( *m_objects[ occlusion ], GetSectionIndex( occlusion, shape ), true );
    }

    m_writtenFrames[ occlusion ] = frame;

    // the merge of the sections only grows the box: the box of what the frame holds replaces it
    const Float32* minimum = m_minimum[ occlusion ];
    const Float32* maximum = m_maximum[ occlusion ];
    if ( minimum[ 0 ] <= maximum[ 0 ] )
        m_objects[ occlusion ]->setLocalAabb( Ogre::Aabb::newFromExtents( Ogre::Vector3( minimum[ 0 ], minimum[ 1 ], minimum[ 2 ] ),
                                                                         Ogre::Vector3( maximum[ 0 ], maximum[ 1 ], maximum[ 2 ] ) ) );
    else
        m_objects[ occlusion ]->setLocalAabb( Ogre::Aabb::BOX_NULL );
    return made;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugDrawLayer::EndWrite( UInt32 frame )
{GUCEF_TRACE;

    UInt32 made = 0;
    for ( UInt32 o=0; o<OCCLUSION_COUNT; ++o )
        made += FlushOcclusion( o, frame );
    return made;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugDrawLayer::Clear( UInt32 frame )
{GUCEF_TRACE;

    BeginFrame( m_hiddenAlpha );
    BeginWrite();
    return EndWrite( frame );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugDrawLayer::GetTotalCount( void ) const
{GUCEF_TRACE;

    UInt32 total = 0;
    for ( UInt32 s=0; s<SectionCount; ++s )
        total += m_counts[ s ];
    return total;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugDrawLayer::GetVertexCount( UInt32 section ) const
{GUCEF_TRACE;

    return section < (UInt32) SectionCount ? m_counts[ section ] : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugDrawLayer::GetCapacity( UInt32 section ) const
{GUCEF_TRACE;

    return section < (UInt32) SectionCount ? m_capacities[ section ] : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugDrawLayer::GetVertexColour( UInt32 section, UInt32 vertex ) const
{GUCEF_TRACE;

    if ( section >= (UInt32) SectionCount || vertex >= m_counts[ section ] || vertex >= (UInt32) m_colours[ section ].size() )
        return 0;
    return m_colours[ section ][ vertex ];
}

/*-------------------------------------------------------------------------*/

Ogre::ManualObject*
COgreNextDebugDrawLayer::GetObject( UInt32 occlusion ) const
{GUCEF_TRACE;

    return occlusion < (UInt32) OCCLUSION_COUNT ? m_objects[ occlusion ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawLayer::SetLinearLight( bool linear )
{GUCEF_TRACE;

    m_linearLight = linear;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawLayer::SetVisible( bool visible )
{GUCEF_TRACE;

    m_visible = visible;
    for ( UInt32 o=0; o<OCCLUSION_COUNT; ++o )
        if ( GUCEF_NULL != m_objects[ o ] )
            m_objects[ o ]->setVisible( visible );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawLayer::SetRenderQueueGroup( UInt8 queueGroup )
{GUCEF_TRACE;

    m_queueGroup = queueGroup;
    for ( UInt32 o=0; o<OCCLUSION_COUNT; ++o )
        if ( GUCEF_NULL != m_objects[ o ] )
            m_objects[ o ]->setRenderQueueGroup( (Ogre::uint8) ( queueGroup + o ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
