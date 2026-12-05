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

#include <math.h>

#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreResourceGroupManager.h"
#include "OgreShaderGenerator.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWLAYER_H
#include "pluginglueOGRE_COgreDebugDrawLayer.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWLAYER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWRENDERER_H
#include "pluginglueOGRE_COgreDebugDrawRenderer.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWRENDERER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWRENDERER_H ? */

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

typedef GEOMETRY::CDebugDrawList            TList;
typedef COgreDebugDrawSection::SVertex      TVertex;

const Float32 DefaultXRayAlpha = 0.45f;
const UInt16 FirstPriority = 100;

/* the three kinds of occlusion, each with the same three batches */
enum EOcclusion
{
    OCCLUSION_SOLID = 0 ,
    OCCLUSION_HIDDEN    ,
    OCCLUSION_VISIBLE
};

enum EShape
{
    SHAPE_TRIANGLES = 0 ,
    SHAPE_SPHERES       ,
    SHAPE_LINES         ,
    SHAPE_COUNT
};

inline UInt32
SectionOf( UInt32 occlusion, UInt32 shape )
{
    return occlusion * SHAPE_COUNT + shape;
}

/*-------------------------------------------------------------------------*/

/** What the layers of a list need, and where it is written */
struct SLayerBatches
{
    UInt32 count[ COgreDebugDrawLayer::SectionCount ];
    TVertex* cursor[ COgreDebugDrawLayer::SectionCount ];
    Float32 minimum[ 3 ];
    Float32 maximum[ 3 ];
    UInt32 hiddenAlpha;                     /* 0 to 256 */
};

/*-------------------------------------------------------------------------*/

inline void
Grow( SLayerBatches& layer, Float32 x, Float32 y, Float32 z )
{
    if ( x < layer.minimum[ 0 ] ) layer.minimum[ 0 ] = x;
    if ( y < layer.minimum[ 1 ] ) layer.minimum[ 1 ] = y;
    if ( z < layer.minimum[ 2 ] ) layer.minimum[ 2 ] = z;
    if ( x > layer.maximum[ 0 ] ) layer.maximum[ 0 ] = x;
    if ( y > layer.maximum[ 1 ] ) layer.maximum[ 1 ] = y;
    if ( z > layer.maximum[ 2 ] ) layer.maximum[ 2 ] = z;
}

/*-------------------------------------------------------------------------*/

inline void
Put( TVertex*& cursor, Float32 x, Float32 y, Float32 z, UInt32 colour )
{
    cursor->x = x;
    cursor->y = y;
    cursor->z = z;
    cursor->rgba[ 0 ] = (UInt8) ( colour >> 24 );
    cursor->rgba[ 1 ] = (UInt8) ( colour >> 16 );
    cursor->rgba[ 2 ] = (UInt8) ( colour >> 8 );
    cursor->rgba[ 3 ] = (UInt8) colour;
    ++cursor;
}

/*-------------------------------------------------------------------------*/

/** Where the vertices of one primitive go: one batch, or the two of an x-ray primitive */
class CVertexWriter
{
    public:

    CVertexWriter( SLayerBatches& layer, UInt8 flags, EShape shape, UInt32 colour )
        : m_layer( layer )
        , m_first( GUCEF_NULL )
        , m_second( GUCEF_NULL )
        , m_colour( colour )
        , m_secondColour( colour )
    {
        if ( 0 == ( flags & TList::DRAWFLAG_XRAY ) )
        {
            m_first = &layer.cursor[ SectionOf( OCCLUSION_SOLID, shape ) ];
            return;
        }
        m_first = &layer.cursor[ SectionOf( OCCLUSION_VISIBLE, shape ) ];
        if ( 0 != layer.hiddenAlpha )
        {
            m_second = &layer.cursor[ SectionOf( OCCLUSION_HIDDEN, shape ) ];
            const UInt32 alpha = ( ( colour & 0xFF ) * layer.hiddenAlpha + 128 ) >> 8;
            m_secondColour = ( colour & 0xFFFFFF00 ) | alpha;
        }
    }

    inline void Add( Float32 x, Float32 y, Float32 z )
    {
        Put( *m_first, x, y, z, m_colour );
        if ( GUCEF_NULL != m_second )
            Put( *m_second, x, y, z, m_secondColour );
        Grow( m_layer, x, y, z );
    }

    inline void Add( const TList::TPoint& point ) { Add( point.x, point.y, point.z ); }

    private:

    SLayerBatches& m_layer;
    TVertex** m_first;
    TVertex** m_second;
    UInt32 m_colour;
    UInt32 m_secondColour;
};

/*-------------------------------------------------------------------------*/

/** Counts 'vertices' for a primitive with these flags */
inline void
Count( SLayerBatches& layer, UInt8 flags, EShape shape, UInt32 vertices )
{
    if ( 0 == ( flags & TList::DRAWFLAG_XRAY ) )
    {
        layer.count[ SectionOf( OCCLUSION_SOLID, shape ) ] += vertices;
        return;
    }
    layer.count[ SectionOf( OCCLUSION_VISIBLE, shape ) ] += vertices;
    if ( 0 != layer.hiddenAlpha )
        layer.count[ SectionOf( OCCLUSION_HIDDEN, shape ) ] += vertices;
}

/*-------------------------------------------------------------------------*/

/** The midpoint of two points of the unit sphere, on the sphere */
void
SphereMidpoint( const Float32* a, const Float32* b, Float32* result )
{
    const Float32 x = a[ 0 ] + b[ 0 ];
    const Float32 y = a[ 1 ] + b[ 1 ];
    const Float32 z = a[ 2 ] + b[ 2 ];
    const Float32 inverse = 1.0f / sqrtf( x * x + y * y + z * z );
    result[ 0 ] = x * inverse;
    result[ 1 ] = y * inverse;
    result[ 2 ] = z * inverse;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreDebugDrawRenderer::COgreDebugDrawRenderer( void )
    : m_sceneManager( GUCEF_NULL )
    , m_node( GUCEF_NULL )
    , m_xrayAlpha( DefaultXRayAlpha )
    , m_bufferCreations( 0 )
    , m_labelCount( 0 )
    , m_queueGroup( (UInt8) DefaultRenderQueueGroup )
    , m_xrayEnabled( true )
    , m_visible( true )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TList::LayerCount; ++i )
    {
        m_layers[ i ] = GUCEF_NULL;
        m_layerXRayAlpha[ i ] = -1.0f;
    }
    BuildSphereTables();
}

/*-------------------------------------------------------------------------*/

COgreDebugDrawRenderer::~COgreDebugDrawRenderer()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawRenderer::BuildSphereTables( void )
{GUCEF_TRACE;

    // an icosahedron with every face split in four: 42 vertices, 80 triangles, wound counter clockwise seen from outside
    const Float32 g = 1.61803398875f;
    Float32 corners[ 12 ][ 3 ] =
    {
        { -1,  g,  0 }, {  1,  g,  0 }, { -1, -g,  0 }, {  1, -g,  0 },
        {  0, -1,  g }, {  0,  1,  g }, {  0, -1, -g }, {  0,  1, -g },
        {  g,  0, -1 }, {  g,  0,  1 }, { -g,  0, -1 }, { -g,  0,  1 }
    };
    const UInt8 faces[ 20 ][ 3 ] =
    {
        { 0, 11, 5 }, { 0, 5, 1 }, { 0, 1, 7 }, { 0, 7, 10 }, { 0, 10, 11 },
        { 1, 5, 9 }, { 5, 11, 4 }, { 11, 10, 2 }, { 10, 7, 6 }, { 7, 1, 8 },
        { 3, 9, 4 }, { 3, 4, 2 }, { 3, 2, 6 }, { 3, 6, 8 }, { 3, 8, 9 },
        { 4, 9, 5 }, { 2, 4, 11 }, { 6, 2, 10 }, { 8, 6, 7 }, { 9, 8, 1 }
    };
    const Float32 unit = 1.0f / sqrtf( 1.0f + g * g );
    for ( UInt32 i=0; i<12; ++i )
        for ( UInt32 k=0; k<3; ++k )
            corners[ i ][ k ] *= unit;

    UInt32 vertex = 0;
    for ( UInt32 f=0; f<20; ++f )
    {
        const Float32* a = corners[ faces[ f ][ 0 ] ];
        const Float32* b = corners[ faces[ f ][ 1 ] ];
        const Float32* c = corners[ faces[ f ][ 2 ] ];
        Float32 ab[ 3 ], bc[ 3 ], ca[ 3 ];
        SphereMidpoint( a, b, ab );
        SphereMidpoint( b, c, bc );
        SphereMidpoint( c, a, ca );
        const Float32* split[ 12 ] = { a, ab, ca,  ab, b, bc,  ca, bc, c,  ab, bc, ca };
        for ( UInt32 i=0; i<12; ++i, ++vertex )
            for ( UInt32 k=0; k<3; ++k )
                m_solidSphere[ vertex ][ k ] = split[ i ][ k ];
    }

    for ( UInt32 i=0; i<WireSphereSegments; ++i )
    {
        const Float32 angle = 6.28318530718f * (Float32) i / (Float32) WireSphereSegments;
        m_circle[ i ][ 0 ] = cosf( angle );
        m_circle[ i ][ 1 ] = sinf( angle );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreDebugDrawRenderer::CreateMaterials( void )
{GUCEF_TRACE;

    const CORE::CString baseName = "GUCEF/DebugDraw/" + CORE::PointerToString( this ) + "/";
    for ( UInt32 i=0; i<MaterialCount; ++i )
    {
        const UInt32 occlusion = i / 2;
        const bool culled = 1 == i % 2;
        const CORE::CString name = baseName + CORE::UInt32ToString( i );
        m_materials[ i ] = Ogre::MaterialManager::getSingleton().create( name.C_String(), Ogre::RGN_INTERNAL );
        if ( !m_materials[ i ] )
            return false;
        m_materials[ i ]->setReceiveShadows( false );
        Ogre::Pass* pass = m_materials[ i ]->getTechnique( 0 )->getPass( 0 );
        pass->setLightingEnabled( false );
        pass->setVertexColourTracking( Ogre::TVC_AMBIENT | Ogre::TVC_DIFFUSE );
        pass->setSceneBlending( Ogre::SBT_TRANSPARENT_ALPHA );
        pass->setDepthCheckEnabled( true );
        pass->setDepthWriteEnabled( OCCLUSION_SOLID == occlusion );
        pass->setDepthFunction( OCCLUSION_HIDDEN == occlusion ? Ogre::CMPF_GREATER : Ogre::CMPF_LESS_EQUAL );
        pass->setCullingMode( culled ? Ogre::CULL_CLOCKWISE : Ogre::CULL_NONE );
        pass->setManualCullingMode( Ogre::MANUAL_CULL_NONE );
        pass->setFog( true );                       // not that of the scene
        pass->setPolygonModeOverrideable( false );  // a wire frame camera leaves the overlay as it is
        pass->setTransparentSortingEnabled( false );
        m_materials[ i ]->load();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawRenderer::DestroyMaterials( void )
{GUCEF_TRACE;

    Ogre::RTShader::ShaderGenerator* shaderGenerator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    for ( UInt32 i=0; i<MaterialCount; ++i )
    {
        if ( !m_materials[ i ] )
            continue;
        if ( GUCEF_NULL != shaderGenerator )
            shaderGenerator->removeAllShaderBasedTechniques( *m_materials[ i ] );
        Ogre::MaterialManager::getSingleton().remove( m_materials[ i ] );
        m_materials[ i ].reset();
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreDebugDrawRenderer::Initialize( Ogre::SceneManager* sceneManager, Ogre::SceneNode* parentNode )
{GUCEF_TRACE;

    if ( GUCEF_NULL == sceneManager || GUCEF_NULL != m_sceneManager || GUCEF_NULL == Ogre::Root::getSingletonPtr() )
        return false;
    try
    {
        if ( !CreateMaterials() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreDebugDrawRenderer: The materials could not be made" );
            DestroyMaterials();
            return false;
        }
        Ogre::SceneNode* parent = GUCEF_NULL != parentNode ? parentNode : sceneManager->getRootSceneNode();
        m_node = parent->createChildSceneNode();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreDebugDrawRenderer: Not initialized: " << e.getFullDescription().c_str() );
        DestroyMaterials();
        return false;
    }
    m_sceneManager = sceneManager;
    m_bufferCreations = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawRenderer::Shutdown( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return;
    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() )
    {
        // what Ogre owned is gone with it, and what is left here cannot be freed without it
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "OgreDebugDrawRenderer: The Ogre Root went before Shutdown(), its objects are left behind" );
        for ( UInt32 i=0; i<TList::LayerCount; ++i )
            m_layers[ i ] = GUCEF_NULL;
    }
    else
    {
        for ( UInt32 i=0; i<TList::LayerCount; ++i )
        {
            if ( GUCEF_NULL != m_layers[ i ] )
            {
                m_node->detachObject( m_layers[ i ] );
                delete m_layers[ i ];
                m_layers[ i ] = GUCEF_NULL;
            }
        }
        m_sceneManager->destroySceneNode( m_node );
        DestroyMaterials();
    }
    m_node = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
    m_labelCount = 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreDebugDrawRenderer::IsInitialized( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_sceneManager;
}

/*-------------------------------------------------------------------------*/

COgreDebugDrawLayer*
COgreDebugDrawRenderer::GetOrCreateLayer( UInt32 layer )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_layers[ layer ] )
        return m_layers[ layer ];

    const CORE::CString name = "GUCEF/DebugDraw/" + CORE::PointerToString( this ) + "/Layer" + CORE::UInt32ToString( layer );
    COgreDebugDrawLayer* object = new COgreDebugDrawLayer( name.C_String() );
    for ( UInt32 occlusion=OCCLUSION_SOLID; occlusion<=OCCLUSION_VISIBLE; ++occlusion )
    {
        for ( UInt32 shape=0; shape<SHAPE_COUNT; ++shape )
        {
            const UInt32 section = SectionOf( occlusion, shape );
            object->GetSection( section ).Setup( m_materials[ occlusion * 2 + ( SHAPE_SPHERES == shape ? 1 : 0 ) ],
                                                 SHAPE_LINES == shape ? Ogre::RenderOperation::OT_LINE_LIST : Ogre::RenderOperation::OT_TRIANGLE_LIST,
                                                 (UInt16) ( FirstPriority + layer * COgreDebugDrawLayer::SectionCount + section ) );
        }
    }
    object->_notifyManager( m_sceneManager );
    object->setRenderQueueGroup( m_queueGroup );
    object->setVisible( m_visible );
    m_node->attachObject( object );
    m_layers[ layer ] = object;
    return object;
}

/*-------------------------------------------------------------------------*/

bool
COgreDebugDrawRenderer::Render( const GEOMETRY::CDebugDrawList& list )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return false;

    SLayerBatches batches[ TList::LayerCount ];
    for ( UInt32 l=0; l<TList::LayerCount; ++l )
    {
        SLayerBatches& layer = batches[ l ];
        for ( UInt32 s=0; s<COgreDebugDrawLayer::SectionCount; ++s )
        {
            layer.count[ s ] = 0;
            layer.cursor[ s ] = GUCEF_NULL;
        }
        for ( UInt32 k=0; k<3; ++k )
        {
            layer.minimum[ k ] = 3.402823466e+38f;
            layer.maximum[ k ] = -3.402823466e+38f;
        }
        const Float32 alpha = m_xrayEnabled ? GetLayerXRayAlpha( (UInt8) l ) : 0.0f;
        layer.hiddenAlpha = (UInt32) ( alpha * 256.0f + 0.5f );
    }

    // what every batch needs
    for ( UInt32 i=0; i<list.GetSegmentCount(); ++i )
    {
        const TList::SSegment& segment = list.GetSegment( i );
        Count( batches[ segment.layer & 31 ], segment.flags, SHAPE_LINES, 2 );
    }
    for ( UInt32 i=0; i<list.GetTriangleCount(); ++i )
    {
        const TList::STriangle& triangle = list.GetTriangle( i );
        Count( batches[ triangle.layer & 31 ], triangle.flags, SHAPE_TRIANGLES, 3 );
    }
    for ( UInt32 i=0; i<list.GetSphereCount(); ++i )
    {
        const TList::SSphere& sphere = list.GetSphere( i );
        if ( 0 != ( sphere.flags & TList::DRAWFLAG_SOLID ) )
            Count( batches[ sphere.layer & 31 ], sphere.flags, SHAPE_SPHERES, SolidSphereVertices );
        else
            Count( batches[ sphere.layer & 31 ], sphere.flags, SHAPE_LINES, 3 * 2 * WireSphereSegments );
    }

    // the room for it
    for ( UInt32 l=0; l<TList::LayerCount; ++l )
    {
        SLayerBatches& layer = batches[ l ];
        UInt32 total = 0;
        for ( UInt32 s=0; s<COgreDebugDrawLayer::SectionCount; ++s )
            total += layer.count[ s ];
        if ( 0 == total && GUCEF_NULL == m_layers[ l ] )
            continue;
        COgreDebugDrawLayer* object = GetOrCreateLayer( l );
        for ( UInt32 s=0; s<COgreDebugDrawLayer::SectionCount; ++s )
        {
            bool created = false;
            layer.cursor[ s ] = object->GetSection( s ).BeginWrite( layer.count[ s ], created );
            if ( created )
                ++m_bufferCreations;
        }
    }

    // the vertices
    for ( UInt32 i=0; i<list.GetTriangleCount(); ++i )
    {
        const TList::STriangle& triangle = list.GetTriangle( i );
        CVertexWriter writer( batches[ triangle.layer & 31 ], triangle.flags, SHAPE_TRIANGLES, triangle.colour );
        writer.Add( triangle.a );
        writer.Add( triangle.b );
        writer.Add( triangle.c );
    }
    for ( UInt32 i=0; i<list.GetSegmentCount(); ++i )
    {
        const TList::SSegment& segment = list.GetSegment( i );
        CVertexWriter writer( batches[ segment.layer & 31 ], segment.flags, SHAPE_LINES, segment.colour );
        writer.Add( segment.start );
        writer.Add( segment.end );
    }
    for ( UInt32 i=0; i<list.GetSphereCount(); ++i )
    {
        const TList::SSphere& sphere = list.GetSphere( i );
        const TList::TPoint& c = sphere.centre;
        const Float32 r = sphere.radius;
        if ( 0 != ( sphere.flags & TList::DRAWFLAG_SOLID ) )
        {
            CVertexWriter writer( batches[ sphere.layer & 31 ], sphere.flags, SHAPE_SPHERES, sphere.colour );
            for ( UInt32 v=0; v<SolidSphereVertices; ++v )
                writer.Add( c.x + r * m_solidSphere[ v ][ 0 ], c.y + r * m_solidSphere[ v ][ 1 ], c.z + r * m_solidSphere[ v ][ 2 ] );
        }
        else
        {
            CVertexWriter writer( batches[ sphere.layer & 31 ], sphere.flags, SHAPE_LINES, sphere.colour );
            for ( UInt32 plane=0; plane<3; ++plane )
            {
                for ( UInt32 s=0; s<WireSphereSegments; ++s )
                {
                    for ( UInt32 end=0; end<2; ++end )
                    {
                        const Float32* point = m_circle[ ( s + end ) % WireSphereSegments ];
                        Float32 offset[ 3 ] = { 0.0f, 0.0f, 0.0f };
                        offset[ plane ] = r * point[ 0 ];
                        offset[ ( plane + 1 ) % 3 ] = r * point[ 1 ];
                        writer.Add( c.x + offset[ 0 ], c.y + offset[ 1 ], c.z + offset[ 2 ] );
                    }
                }
            }
        }
    }

    for ( UInt32 l=0; l<TList::LayerCount; ++l )
    {
        COgreDebugDrawLayer* object = m_layers[ l ];
        if ( GUCEF_NULL == object )
            continue;
        for ( UInt32 s=0; s<COgreDebugDrawLayer::SectionCount; ++s )
            object->GetSection( s ).EndWrite();
        Ogre::AxisAlignedBox box;
        const SLayerBatches& layer = batches[ l ];
        if ( layer.minimum[ 0 ] <= layer.maximum[ 0 ] )
            box.setExtents( layer.minimum[ 0 ], layer.minimum[ 1 ], layer.minimum[ 2 ], layer.maximum[ 0 ], layer.maximum[ 1 ], layer.maximum[ 2 ] );
        object->SetBounds( box );
    }
    m_labelCount = list.GetLabelCount();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawRenderer::Clear( void )
{GUCEF_TRACE;

    for ( UInt32 l=0; l<TList::LayerCount; ++l )
    {
        if ( GUCEF_NULL == m_layers[ l ] )
            continue;
        bool created = false;
        for ( UInt32 s=0; s<COgreDebugDrawLayer::SectionCount; ++s )
            m_layers[ l ]->GetSection( s ).BeginWrite( 0, created );
        m_layers[ l ]->SetBounds( Ogre::AxisAlignedBox() );
    }
    m_labelCount = 0;
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawRenderer::SetVisible( bool visible )
{GUCEF_TRACE;

    m_visible = visible;
    for ( UInt32 l=0; l<TList::LayerCount; ++l )
        if ( GUCEF_NULL != m_layers[ l ] )
            m_layers[ l ]->setVisible( visible );
}

/*-------------------------------------------------------------------------*/

bool
COgreDebugDrawRenderer::GetVisible( void ) const
{GUCEF_TRACE;

    return m_visible;
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawRenderer::SetRenderQueueGroup( UInt8 queueGroup )
{GUCEF_TRACE;

    m_queueGroup = queueGroup;
    for ( UInt32 l=0; l<TList::LayerCount; ++l )
        if ( GUCEF_NULL != m_layers[ l ] )
            m_layers[ l ]->setRenderQueueGroup( queueGroup );
}

/*-------------------------------------------------------------------------*/

UInt8
COgreDebugDrawRenderer::GetRenderQueueGroup( void ) const
{GUCEF_TRACE;

    return m_queueGroup;
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawRenderer::SetXRayEnabled( bool enabled )
{GUCEF_TRACE;

    m_xrayEnabled = enabled;
}

/*-------------------------------------------------------------------------*/

bool
COgreDebugDrawRenderer::GetXRayEnabled( void ) const
{GUCEF_TRACE;

    return m_xrayEnabled;
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawRenderer::SetXRayAlpha( Float32 alpha )
{GUCEF_TRACE;

    m_xrayAlpha = alpha < 0.0f ? 0.0f : ( alpha > 1.0f ? 1.0f : alpha );
}

/*-------------------------------------------------------------------------*/

Float32
COgreDebugDrawRenderer::GetXRayAlpha( void ) const
{GUCEF_TRACE;

    return m_xrayAlpha;
}

/*-------------------------------------------------------------------------*/

void
COgreDebugDrawRenderer::SetLayerXRayAlpha( UInt8 layer, Float32 alpha )
{GUCEF_TRACE;

    if ( layer < TList::LayerCount )
        m_layerXRayAlpha[ layer ] = alpha < 0.0f ? -1.0f : ( alpha > 1.0f ? 1.0f : alpha );
}

/*-------------------------------------------------------------------------*/

Float32
COgreDebugDrawRenderer::GetLayerXRayAlpha( UInt8 layer ) const
{GUCEF_TRACE;

    if ( layer < TList::LayerCount && m_layerXRayAlpha[ layer ] >= 0.0f )
        return m_layerXRayAlpha[ layer ];
    return m_xrayAlpha;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreDebugDrawRenderer::GetSceneNode( void ) const
{GUCEF_TRACE;

    return m_node;
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
COgreDebugDrawRenderer::GetLayerObject( UInt8 layer ) const
{GUCEF_TRACE;

    return layer < TList::LayerCount ? m_layers[ layer ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreDebugDrawRenderer::GetVertexCount( UInt8 layer, ESection section ) const
{GUCEF_TRACE;

    if ( layer >= TList::LayerCount || GUCEF_NULL == m_layers[ layer ] || (UInt32) section >= (UInt32) SECTION_COUNT )
        return 0;
    return m_layers[ layer ]->GetSection( (UInt32) section ).GetVertexCount();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreDebugDrawRenderer::GetBufferCreationCount( void ) const
{GUCEF_TRACE;

    return m_bufferCreations;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreDebugDrawRenderer::GetLabelCount( void ) const
{GUCEF_TRACE;

    return m_labelCount;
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
