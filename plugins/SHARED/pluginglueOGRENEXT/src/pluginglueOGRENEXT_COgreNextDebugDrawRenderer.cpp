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

#include <math.h>

#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreManualObject2.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsUnlit.h"
#include "OgreHlmsDatablock.h"
#include "OgreRenderSystem.h"
#include "Vao/OgreVaoManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWLAYER_H
#include "pluginglueOGRENEXT_COgreNextDebugDrawLayer.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWLAYER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H
#include "pluginglueOGRENEXT_COgreNextHlmsUnlit.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H ? */

#include "pluginglueOGRENEXT_COgreNextDebugDrawRenderer.h"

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

typedef GEOMETRY::CDebugDrawList            TList;
typedef COgreNextDebugDrawLayer             TLayer;

const Float32 DefaultXRayAlpha = 0.45f;
const UInt8 HighestRenderQueueGroup = 252;      // the first of three consecutive groups, the last of which is 254

/*-------------------------------------------------------------------------*/

/** The room that a sphere of the list needs, and where its vertices go */
inline UInt32
ShapeOfSphere( const TList::SSphere& sphere )
{
    return 0 != ( sphere.flags & TList::DRAWFLAG_SOLID ) ? (UInt32) TLayer::SHAPE_SPHERES : (UInt32) TLayer::SHAPE_LINES;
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

COgreNextDebugDrawRenderer::COgreNextDebugDrawRenderer( void )
    : m_sceneManager( GUCEF_NULL )
    , m_node( GUCEF_NULL )
    , m_xrayAlpha( DefaultXRayAlpha )
    , m_bufferCreations( 0 )
    , m_labelCount( 0 )
    , m_queueGroup( (UInt8) DefaultRenderQueueGroup )
    , m_xrayEnabled( true )
    , m_visible( true )
    , m_linearLight( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TList::LayerCount; ++i )
    {
        m_layers[ i ] = GUCEF_NULL;
        m_layerXRayAlpha[ i ] = -1.0f;
    }
    BuildSphereTables();
}

/*-------------------------------------------------------------------------*/

COgreNextDebugDrawRenderer::~COgreNextDebugDrawRenderer()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawRenderer::BuildSphereTables( void )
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

UInt32
COgreNextDebugDrawRenderer::GetFrameCount( void ) const
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    Ogre::RenderSystem* renderSystem = GUCEF_NULL != root ? root->getRenderSystem() : GUCEF_NULL;
    Ogre::VaoManager* vaoManager = GUCEF_NULL != renderSystem ? renderSystem->getVaoManager() : GUCEF_NULL;
    return GUCEF_NULL != vaoManager ? (UInt32) vaoManager->getFrameCount() : 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDebugDrawRenderer::CreateDatablocks( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    Ogre::Hlms* unlit = root->getHlmsManager()->getHlms( Ogre::HLMS_UNLIT );
    if ( GUCEF_NULL == unlit )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextDebugDrawRenderer: HlmsUnlit is not registered" );
        return false;
    }

    // the three kinds of occlusion, each with a datablock that culls nothing and one that culls the back faces, for solid spheres
    const CORE::CString baseName = "GUCEF/DebugDraw/" + CORE::PointerToString( this ) + "/";
    for ( UInt32 i=0; i<6; ++i )
    {
        const UInt32 occlusion = i / 2;
        const bool culled = 1 == i % 2;
        m_datablockNames[ i ] = baseName + CORE::UInt32ToString( i );

        Ogre::HlmsMacroblock macroblock;
        macroblock.mDepthCheck = true;
        macroblock.mDepthWrite = OCCLUSION_SOLID == occlusion;
        macroblock.mDepthFunc = OCCLUSION_HIDDEN == occlusion ? Ogre::CMPF_GREATER : Ogre::CMPF_LESS_EQUAL;
        macroblock.mCullMode = culled ? Ogre::CULL_CLOCKWISE : Ogre::CULL_NONE;
        Ogre::HlmsBlendblock blendblock;
        blendblock.setBlendType( Ogre::SBT_TRANSPARENT_ALPHA );

        Ogre::HlmsDatablock* datablock = unlit->createDatablock( m_datablockNames[ i ].C_String(), m_datablockNames[ i ].C_String(),
                                                                 macroblock, blendblock, Ogre::HlmsParamVec(), true, Ogre::BLANKSTRING,
                                                                 Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
        if ( GUCEF_NULL == datablock )
            return false;
        COgreNextHlmsUnlit* gucefUnlit = COgreNextHlmsUnlit::Get( root->getHlmsManager() );
        if ( GUCEF_NULL != gucefUnlit )
            gucefUnlit->SetIsInAir( *datablock, false );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawRenderer::DestroyDatablocks( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    Ogre::Hlms* unlit = GUCEF_NULL != root ? root->getHlmsManager()->getHlms( Ogre::HLMS_UNLIT ) : GUCEF_NULL;
    for ( UInt32 i=0; i<6; ++i )
    {
        if ( m_datablockNames[ i ].IsNULLOrEmpty() )
            continue;
        if ( GUCEF_NULL != unlit && GUCEF_NULL != unlit->getDatablock( m_datablockNames[ i ].C_String() ) )
            unlit->destroyDatablock( m_datablockNames[ i ].C_String() );
        m_datablockNames[ i ].Clear();
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDebugDrawRenderer::Initialize( Ogre::SceneManager* sceneManager, Ogre::SceneNode* parentNode )
{GUCEF_TRACE;

    if ( GUCEF_NULL == sceneManager || GUCEF_NULL != m_sceneManager || GUCEF_NULL == Ogre::Root::getSingletonPtr() )
        return false;
    try
    {
        if ( !CreateDatablocks() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextDebugDrawRenderer: The datablocks could not be made" );
            DestroyDatablocks();
            return false;
        }
        Ogre::SceneNode* parent = GUCEF_NULL != parentNode ? parentNode : sceneManager->getRootSceneNode( Ogre::SCENE_DYNAMIC );
        m_node = parent->createChildSceneNode( Ogre::SCENE_DYNAMIC );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextDebugDrawRenderer: Not initialized: " << e.getFullDescription().c_str() );
        DestroyDatablocks();
        return false;
    }
    m_sceneManager = sceneManager;
    m_bufferCreations = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawRenderer::Shutdown( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return;
    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() )
    {
        // what OgreNext owned is gone with it, and what is left here cannot be freed without it
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextDebugDrawRenderer: The OgreNext Root went before Shutdown(), its objects are left behind" );
        for ( UInt32 i=0; i<TList::LayerCount; ++i )
        {
            if ( GUCEF_NULL != m_layers[ i ] )
                m_layers[ i ]->Abandon();
            delete m_layers[ i ];
            m_layers[ i ] = GUCEF_NULL;
        }
        for ( UInt32 i=0; i<6; ++i )
            m_datablockNames[ i ].Clear();
    }
    else
    {
        for ( UInt32 i=0; i<TList::LayerCount; ++i )
        {
            delete m_layers[ i ];
            m_layers[ i ] = GUCEF_NULL;
        }
        m_sceneManager->destroySceneNode( m_node );
        DestroyDatablocks();
    }
    m_node = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
    m_labelCount = 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDebugDrawRenderer::IsInitialized( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_sceneManager;
}

/*-------------------------------------------------------------------------*/

COgreNextDebugDrawLayer*
COgreNextDebugDrawRenderer::GetOrCreateLayer( UInt32 layer )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_layers[ layer ] )
    {
        m_layers[ layer ] = new TLayer( m_sceneManager, m_node, m_datablockNames );
        m_layers[ layer ]->SetRenderQueueGroup( m_queueGroup );
        m_layers[ layer ]->SetVisible( m_visible );
        m_layers[ layer ]->SetLinearLight( m_linearLight );
    }
    return m_layers[ layer ];
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDebugDrawRenderer::Render( const GEOMETRY::CDebugDrawList& list )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return false;

    try
    {
        const UInt32 frame = GetFrameCount();

        // the layers that this list draws in exist, the layers that exist start a frame
        bool used[ TList::LayerCount ];
        for ( UInt32 l=0; l<TList::LayerCount; ++l )
            used[ l ] = false;
        for ( UInt32 i=0; i<list.GetSegmentCount(); ++i )
            used[ list.GetSegment( i ).layer & 31 ] = true;
        for ( UInt32 i=0; i<list.GetTriangleCount(); ++i )
            used[ list.GetTriangle( i ).layer & 31 ] = true;
        for ( UInt32 i=0; i<list.GetSphereCount(); ++i )
            used[ list.GetSphere( i ).layer & 31 ] = true;
        for ( UInt32 l=0; l<TList::LayerCount; ++l )
        {
            if ( used[ l ] )
                GetOrCreateLayer( l );
            if ( GUCEF_NULL != m_layers[ l ] )
            {
                const Float32 alpha = m_xrayEnabled ? GetLayerXRayAlpha( (UInt8) l ) : 0.0f;
                m_layers[ l ]->BeginFrame( (UInt32) ( alpha * 256.0f + 0.5f ) );
            }
        }

        // what every batch needs
        for ( UInt32 i=0; i<list.GetSegmentCount(); ++i )
        {
            const TList::SSegment& segment = list.GetSegment( i );
            m_layers[ segment.layer & 31 ]->Count( segment.flags, TLayer::SHAPE_LINES, 2 );
        }
        for ( UInt32 i=0; i<list.GetTriangleCount(); ++i )
        {
            const TList::STriangle& triangle = list.GetTriangle( i );
            m_layers[ triangle.layer & 31 ]->Count( triangle.flags, TLayer::SHAPE_TRIANGLES, 3 );
        }
        for ( UInt32 i=0; i<list.GetSphereCount(); ++i )
        {
            const TList::SSphere& sphere = list.GetSphere( i );
            const UInt32 shape = ShapeOfSphere( sphere );
            m_layers[ sphere.layer & 31 ]->Count( sphere.flags, shape, TLayer::SHAPE_SPHERES == shape ? (UInt32) SolidSphereVertices : 3 * 2 * (UInt32) WireSphereSegments );
        }
        for ( UInt32 l=0; l<TList::LayerCount; ++l )
            if ( GUCEF_NULL != m_layers[ l ] )
                m_layers[ l ]->BeginWrite();

        // the vertices
        for ( UInt32 i=0; i<list.GetTriangleCount(); ++i )
        {
            const TList::STriangle& triangle = list.GetTriangle( i );
            TLayer& layer = *m_layers[ triangle.layer & 31 ];
            layer.AddVertex( triangle.flags, TLayer::SHAPE_TRIANGLES, triangle.a.x, triangle.a.y, triangle.a.z, triangle.colour );
            layer.AddVertex( triangle.flags, TLayer::SHAPE_TRIANGLES, triangle.b.x, triangle.b.y, triangle.b.z, triangle.colour );
            layer.AddVertex( triangle.flags, TLayer::SHAPE_TRIANGLES, triangle.c.x, triangle.c.y, triangle.c.z, triangle.colour );
        }
        for ( UInt32 i=0; i<list.GetSegmentCount(); ++i )
        {
            const TList::SSegment& segment = list.GetSegment( i );
            TLayer& layer = *m_layers[ segment.layer & 31 ];
            layer.AddVertex( segment.flags, TLayer::SHAPE_LINES, segment.start.x, segment.start.y, segment.start.z, segment.colour );
            layer.AddVertex( segment.flags, TLayer::SHAPE_LINES, segment.end.x, segment.end.y, segment.end.z, segment.colour );
        }
        for ( UInt32 i=0; i<list.GetSphereCount(); ++i )
        {
            const TList::SSphere& sphere = list.GetSphere( i );
            TLayer& layer = *m_layers[ sphere.layer & 31 ];
            const TList::TPoint& c = sphere.centre;
            const Float32 r = sphere.radius;
            if ( TLayer::SHAPE_SPHERES == ShapeOfSphere( sphere ) )
            {
                for ( UInt32 v=0; v<SolidSphereVertices; ++v )
                    layer.AddVertex( sphere.flags, TLayer::SHAPE_SPHERES, c.x + r * m_solidSphere[ v ][ 0 ], c.y + r * m_solidSphere[ v ][ 1 ], c.z + r * m_solidSphere[ v ][ 2 ], sphere.colour );
            }
            else
            {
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
                            layer.AddVertex( sphere.flags, TLayer::SHAPE_LINES, c.x + offset[ 0 ], c.y + offset[ 1 ], c.z + offset[ 2 ], sphere.colour );
                        }
                    }
                }
            }
        }

        for ( UInt32 l=0; l<TList::LayerCount; ++l )
            if ( GUCEF_NULL != m_layers[ l ] )
                m_bufferCreations += m_layers[ l ]->EndWrite( frame );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextDebugDrawRenderer: The list was not drawn: " << e.getFullDescription().c_str() );
        return false;
    }
    m_labelCount = list.GetLabelCount();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawRenderer::Clear( void )
{GUCEF_TRACE;

    const UInt32 frame = GetFrameCount();
    for ( UInt32 l=0; l<TList::LayerCount; ++l )
        if ( GUCEF_NULL != m_layers[ l ] )
            m_bufferCreations += m_layers[ l ]->Clear( frame );
    m_labelCount = 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawRenderer::SetVisible( bool visible )
{GUCEF_TRACE;

    m_visible = visible;
    for ( UInt32 l=0; l<TList::LayerCount; ++l )
        if ( GUCEF_NULL != m_layers[ l ] )
            m_layers[ l ]->SetVisible( visible );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDebugDrawRenderer::GetVisible( void ) const
{GUCEF_TRACE;

    return m_visible;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawRenderer::SetRenderQueueGroup( UInt8 queueGroup )
{GUCEF_TRACE;

    m_queueGroup = queueGroup > HighestRenderQueueGroup ? HighestRenderQueueGroup : queueGroup;
    for ( UInt32 l=0; l<TList::LayerCount; ++l )
        if ( GUCEF_NULL != m_layers[ l ] )
            m_layers[ l ]->SetRenderQueueGroup( m_queueGroup );
}

/*-------------------------------------------------------------------------*/

UInt8
COgreNextDebugDrawRenderer::GetRenderQueueGroup( void ) const
{GUCEF_TRACE;

    return m_queueGroup;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawRenderer::SetLinearLight( bool linear )
{GUCEF_TRACE;

    m_linearLight = linear;
    for ( UInt32 i=0; i<TList::LayerCount; ++i )
        if ( GUCEF_NULL != m_layers[ i ] )
            m_layers[ i ]->SetLinearLight( linear );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDebugDrawRenderer::GetLinearLight( void ) const
{GUCEF_TRACE;

    return m_linearLight;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawRenderer::SetXRayEnabled( bool enabled )
{GUCEF_TRACE;

    m_xrayEnabled = enabled;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDebugDrawRenderer::GetXRayEnabled( void ) const
{GUCEF_TRACE;

    return m_xrayEnabled;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawRenderer::SetXRayAlpha( Float32 alpha )
{GUCEF_TRACE;

    m_xrayAlpha = alpha < 0.0f ? 0.0f : ( alpha > 1.0f ? 1.0f : alpha );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextDebugDrawRenderer::GetXRayAlpha( void ) const
{GUCEF_TRACE;

    return m_xrayAlpha;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDebugDrawRenderer::SetLayerXRayAlpha( UInt8 layer, Float32 alpha )
{GUCEF_TRACE;

    if ( layer < TList::LayerCount )
        m_layerXRayAlpha[ layer ] = alpha < 0.0f ? -1.0f : ( alpha > 1.0f ? 1.0f : alpha );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextDebugDrawRenderer::GetLayerXRayAlpha( UInt8 layer ) const
{GUCEF_TRACE;

    if ( layer < TList::LayerCount && m_layerXRayAlpha[ layer ] >= 0.0f )
        return m_layerXRayAlpha[ layer ];
    return m_xrayAlpha;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreNextDebugDrawRenderer::GetSceneNode( void ) const
{GUCEF_TRACE;

    return m_node;
}

/*-------------------------------------------------------------------------*/

Ogre::ManualObject*
COgreNextDebugDrawRenderer::GetLayerObject( UInt8 layer, EOcclusion occlusion ) const
{GUCEF_TRACE;

    return layer < TList::LayerCount && GUCEF_NULL != m_layers[ layer ] ? m_layers[ layer ]->GetObject( (UInt32) occlusion ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugDrawRenderer::GetVertexCount( UInt8 layer, ESection section ) const
{GUCEF_TRACE;

    if ( layer >= TList::LayerCount || GUCEF_NULL == m_layers[ layer ] || (UInt32) section >= (UInt32) SECTION_COUNT )
        return 0;
    return m_layers[ layer ]->GetVertexCount( (UInt32) section );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugDrawRenderer::GetVertexCapacity( UInt8 layer, ESection section ) const
{GUCEF_TRACE;

    if ( layer >= TList::LayerCount || GUCEF_NULL == m_layers[ layer ] || (UInt32) section >= (UInt32) SECTION_COUNT )
        return 0;
    return m_layers[ layer ]->GetCapacity( (UInt32) section );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugDrawRenderer::GetVertexColour( UInt8 layer, ESection section, UInt32 vertex ) const
{GUCEF_TRACE;

    if ( layer >= TList::LayerCount || GUCEF_NULL == m_layers[ layer ] || (UInt32) section >= (UInt32) SECTION_COUNT )
        return 0;
    return m_layers[ layer ]->GetVertexColour( (UInt32) section, vertex );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugDrawRenderer::GetBufferCreationCount( void ) const
{GUCEF_TRACE;

    return m_bufferCreations;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDebugDrawRenderer::GetLabelCount( void ) const
{GUCEF_TRACE;

    return m_labelCount;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextDebugDrawRenderer::GetDatablockName( EOcclusion occlusion, bool spheres ) const
{GUCEF_TRACE;

    return m_datablockNames[ TLayer::GetDatablockIndex( (UInt32) occlusion, spheres ? (UInt32) TLayer::SHAPE_SPHERES : (UInt32) TLayer::SHAPE_TRIANGLES ) ];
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
