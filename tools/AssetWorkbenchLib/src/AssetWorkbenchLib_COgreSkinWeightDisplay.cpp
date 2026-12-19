/*
 *  AssetWorkbenchLib: the skin weights of a model shown on it, and changed while it is shown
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

#include <string.h>

#include "AssetWorkbenchLib_COgreSkinWeightDisplay.h"

#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreSubEntity.h>
#include <OgreSubMesh.h>
#include <OgreMeshManager.h>
#include <OgreHardwareBufferManager.h>
#include <OgreSkeletonInstance.h>
#include <OgreBone.h>
#include <OgreStringConverter.h>
#include <OgreMaterial.h>
#include <OgreAnimationState.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

UInt32 g_displaySerial = 0;

UInt32
PackColour( Float32 r, Float32 g, Float32 b )
{
    UInt32 packed = 0;
    UInt8* bytes = reinterpret_cast< UInt8* >( &packed );
    bytes[ 0 ] = (UInt8) ( r * 255.0f + 0.5f );
    bytes[ 1 ] = (UInt8) ( g * 255.0f + 0.5f );
    bytes[ 2 ] = (UInt8) ( b * 255.0f + 0.5f );
    bytes[ 3 ] = 255;
    return packed;
}

/** A position as the key of a map: the bits of its three numbers */
struct SPositionKey
{
    UInt32 x;
    UInt32 y;
    UInt32 z;
    bool operator<( const SPositionKey& o ) const
    {
        if ( x != o.x )
            return x < o.x;
        if ( y != o.y )
            return y < o.y;
        return z < o.z;
    }
};

SPositionKey
MakeKey( const Float32* p )
{
    SPositionKey key;
    memcpy( &key.x, p, 4 );
    memcpy( &key.y, p + 1, 4 );
    memcpy( &key.z, p + 2, 4 );
    return key;
}

/** The floats of an element of a buffer of the data, per vertex, into 'out' (three per vertex) */
bool
ReadVectors( const Ogre::VertexData& data, Ogre::VertexElementSemantic semantic, GUCEF::vector< Float32 >& out )
{
    const Ogre::VertexElement* element = data.vertexDeclaration->findElementBySemantic( semantic );
    if ( GUCEF_NULL == element || Ogre::VET_FLOAT3 != element->getType() )
        return false;
    const Ogre::HardwareVertexBufferSharedPtr& buffer = data.vertexBufferBinding->getBuffer( element->getSource() );
    out.resize( data.vertexCount * 3 );
    Ogre::HardwareBufferLockGuard lock( buffer, Ogre::HardwareBuffer::HBL_READ_ONLY );
    const unsigned char* base = static_cast< const unsigned char* >( lock.pData ) + data.vertexStart * buffer->getVertexSize() + element->getOffset();
    for ( size_t v=0; v<data.vertexCount; ++v )
        memcpy( &out[ v * 3 ], base + v * buffer->getVertexSize(), 3 * sizeof( Float32 ) );
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreSkinWeightDisplay::COgreSkinWeightDisplay( void )
    : m_sceneManager( GUCEF_NULL )
    , m_source( GUCEF_NULL )
    , m_entity( GUCEF_NULL )
    , m_mesh()
    , m_sets()
    , m_positions()
    , m_bones()
    , m_weights()
    , m_dirtyVertex()
    , m_dirtyList()
    , m_dirtyCount( 0 )
    , m_shownNames()
    , m_shownBone()
    , m_highlighted()
    , m_highlightedCount( 0 )
    , m_highlightsShown( false )
    , m_boneCount( 0 )
    , m_bound( false )
    , m_boundMesh( 0 )
    , m_jointBones()
    , m_sceneStart()
    , m_sceneVertices()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreSkinWeightDisplay::~COgreSkinWeightDisplay()
{GUCEF_TRACE;

    Detach();
}

/*-------------------------------------------------------------------------*/

void
COgreSkinWeightDisplay::GetHeatColour( Float32 weight, Float32& r, Float32& g, Float32& b )
{GUCEF_TRACE;

    // blue at 0, green at a third, yellow at two thirds, red at 1
    const Float32 w = weight > 1.0f ? 1.0f : ( weight > 0.0f ? weight : 0.0f );
    const Float32 stops[ 4 ][ 3 ] = { { 0.10f, 0.20f, 0.85f }, { 0.10f, 0.80f, 0.25f }, { 0.98f, 0.90f, 0.10f }, { 0.92f, 0.12f, 0.08f } };
    const Float32 scaled = w * 3.0f;
    Int32 at = (Int32) scaled;
    if ( at > 2 )
        at = 2;
    const Float32 t = scaled - (Float32) at;
    r = stops[ at ][ 0 ] + ( stops[ at + 1 ][ 0 ] - stops[ at ][ 0 ] ) * t;
    g = stops[ at ][ 1 ] + ( stops[ at + 1 ][ 1 ] - stops[ at ][ 1 ] ) * t;
    b = stops[ at ][ 2 ] + ( stops[ at + 1 ][ 2 ] - stops[ at ][ 2 ] ) * t;
}

/*-------------------------------------------------------------------------*/

void
COgreSkinWeightDisplay::GetBoneColour( UInt32 bone, Float32& r, Float32& g, Float32& b )
{GUCEF_TRACE;

    // hues a golden ratio apart: neighbouring handles differ well
    Float32 hue = 0.11f + 0.6180339887f * (Float32) bone;
    hue -= (Float32) (Int32) hue;
    const Float32 saturation = 0 == bone % 3 ? 0.55f : 0.80f;
    const Float32 value = 0 == bone % 2 ? 0.95f : 0.75f;
    const Float32 h = hue * 6.0f;
    const Int32 sector = (Int32) h % 6;
    const Float32 f = h - (Float32) (Int32) h;
    const Float32 p = value * ( 1.0f - saturation );
    const Float32 q = value * ( 1.0f - saturation * f );
    const Float32 t = value * ( 1.0f - saturation * ( 1.0f - f ) );
    switch ( sector )
    {
        case 0:  r = value; g = t;     b = p;     break;
        case 1:  r = q;     g = value; b = p;     break;
        case 2:  r = p;     g = value; b = t;     break;
        case 3:  r = p;     g = q;     b = value; break;
        case 4:  r = t;     g = p;     b = value; break;
        default: r = value; g = p;     b = q;     break;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinWeightDisplay::AddVertexSet( const Ogre::VertexData& source, const Ogre::Mesh::VertexBoneAssignmentList& assignments, Int32 subMesh, Ogre::VertexData*& target, CORE::CString& problem )
{GUCEF_TRACE;

    GUCEF::vector< Float32 > positions;
    GUCEF::vector< Float32 > normals;
    if ( !ReadVectors( source, Ogre::VES_POSITION, positions ) )
    {
        problem = "the positions of the mesh cannot be read";
        return false;
    }
    const bool hasNormals = ReadVectors( source, Ogre::VES_NORMAL, normals );

    SVertexSet set;
    set.first = (UInt32) ( m_positions.size() / 3 );
    set.count = (UInt32) source.vertexCount;
    set.start = (UInt32) source.vertexStart;
    set.subMesh = subMesh;
    set.boneToBlend.assign( m_boneCount, 0 );
    set.dirtyFirst = 0;
    set.dirtyLast = 0;
    set.dirty = false;
    m_positions.insert( m_positions.end(), positions.begin(), positions.end() );
    m_bones.resize( (size_t) ( set.first + set.count ) * Influences, 0 );
    m_weights.resize( (size_t) ( set.first + set.count ) * Influences, 0.0f );
    // the strongest four of the assignments of the mesh
    for ( Ogre::Mesh::VertexBoneAssignmentList::const_iterator i=assignments.begin(); i!=assignments.end(); ++i )
    {
        const Ogre::VertexBoneAssignment& assignment = i->second;
        if ( assignment.vertexIndex >= set.count || assignment.boneIndex >= m_boneCount )
            continue;
        const size_t at = (size_t) ( set.first + assignment.vertexIndex ) * Influences;
        Float32 weight = (Float32) assignment.weight;
        UInt16 bone = assignment.boneIndex;
        for ( UInt32 k=0; k<Influences; ++k )
        {
            if ( weight > m_weights[ at + k ] )
            {
                const Float32 w = m_weights[ at + k ];
                const UInt16 b = m_bones[ at + k ];
                m_weights[ at + k ] = weight;
                m_bones[ at + k ] = bone;
                weight = w;
                bone = b;
            }
        }
    }

    Ogre::HardwareBufferManagerBase& buffers = *m_mesh->getHardwareBufferManager();
    Ogre::VertexData* data = OGRE_NEW Ogre::VertexData( &buffers );
    data->vertexStart = source.vertexStart;
    data->vertexCount = source.vertexCount;
    Ogre::VertexDeclaration* declaration = data->vertexDeclaration;
    const size_t total = source.vertexStart + source.vertexCount;

    // source 0: positions and normals, which software skinning blends into buffers of its own
    size_t offset = 0;
    declaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    offset += Ogre::VertexElement::getTypeSize( Ogre::VET_FLOAT3 );
    if ( hasNormals )
    {
        declaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
        offset += Ogre::VertexElement::getTypeSize( Ogre::VET_FLOAT3 );
    }
    const size_t pointSize = offset / sizeof( Float32 );
    GUCEF::vector< Float32 > points( total * pointSize, 0.0f );
    for ( size_t v=0; v<source.vertexCount; ++v )
    {
        Float32* to = &points[ ( source.vertexStart + v ) * pointSize ];
        memcpy( to, &positions[ v * 3 ], 3 * sizeof( Float32 ) );
        if ( hasNormals )
            memcpy( to + 3, &normals[ v * 3 ], 3 * sizeof( Float32 ) );
    }
    Ogre::HardwareVertexBufferSharedPtr pointBuffer = buffers.createVertexBuffer( offset, total, Ogre::HBU_GPU_ONLY, true );
    pointBuffer->writeData( 0, points.size() * sizeof( Float32 ), &points[ 0 ], true );
    data->vertexBufferBinding->setBinding( 0, pointBuffer );

    // source 1: the blend stream, four influences per vertex
    declaration->addElement( 1, 0, Ogre::VET_UBYTE4, Ogre::VES_BLEND_INDICES );
    declaration->addElement( 1, 4, Ogre::VET_FLOAT4, Ogre::VES_BLEND_WEIGHTS );
    set.blend = buffers.createVertexBuffer( 4 + 4 * sizeof( Float32 ), total, Ogre::HBU_CPU_TO_GPU, true );
    data->vertexBufferBinding->setBinding( 1, set.blend );

    // source 2: the heat coordinate and the colour of the strongest bone
    declaration->addElement( 2, 0, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, HeatTextureSet );
    declaration->addElement( 2, 2 * sizeof( Float32 ), Ogre::VET_UBYTE4_NORM, Ogre::VES_DIFFUSE );
    set.colour = buffers.createVertexBuffer( 2 * sizeof( Float32 ) + 4, total, Ogre::HBU_CPU_TO_GPU, true );
    data->vertexBufferBinding->setBinding( 2, set.colour );

    // the other streams are the buffers of the mesh
    unsigned short nextSource = 3;
    GUCEF::vector< Int32 > sourceOf( 64, -1 );
    const Ogre::VertexDeclaration::VertexElementList& elements = source.vertexDeclaration->getElements();
    for ( Ogre::VertexDeclaration::VertexElementList::const_iterator i=elements.begin(); i!=elements.end(); ++i )
    {
        const Ogre::VertexElementSemantic semantic = i->getSemantic();
        if ( Ogre::VES_POSITION == semantic || Ogre::VES_NORMAL == semantic || Ogre::VES_BLEND_INDICES == semantic ||
             Ogre::VES_BLEND_WEIGHTS == semantic || Ogre::VES_DIFFUSE == semantic ||
             ( Ogre::VES_TEXTURE_COORDINATES == semantic && HeatTextureSet == i->getIndex() ) || i->getSource() >= sourceOf.size() )
            continue;
        if ( sourceOf[ i->getSource() ] < 0 )
        {
            sourceOf[ i->getSource() ] = nextSource;
            data->vertexBufferBinding->setBinding( nextSource, source.vertexBufferBinding->getBuffer( i->getSource() ) );
            ++nextSource;
        }
        declaration->addElement( (unsigned short) sourceOf[ i->getSource() ], i->getOffset(), i->getType(), semantic, i->getIndex() );
    }
    target = data;
    m_sets.push_back( set );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinWeightDisplay::Attach( Ogre::SceneManager& sceneManager, Ogre::SceneNode& node, Ogre::Entity& source, CORE::CString& problem )
{GUCEF_TRACE;

    Detach();
    const Ogre::MeshPtr& from = source.getMesh();
    if ( !from || !source.hasSkeleton() || !from->hasSkeleton() || !from->getSkeleton() )
    {
        problem = "the model has no skeleton";
        return false;
    }
    m_boneCount = source.getSkeleton()->getNumBones();
    try
    {
        const Ogre::String name = "AssetWorkbench/SkinWeights/" + Ogre::StringConverter::toString( ++g_displaySerial );
        m_sceneManager = &sceneManager;
        m_mesh = Ogre::MeshManager::getSingleton().createManual( name, Ogre::RGN_INTERNAL );
        bool weighted = false;
        if ( GUCEF_NULL != from->sharedVertexData )
        {
            weighted = !from->getBoneAssignments().empty();
            if ( !AddVertexSet( *from->sharedVertexData, from->getBoneAssignments(), -1, m_mesh->sharedVertexData, problem ) )
            {
                Detach();
                return false;
            }
        }
        for ( size_t s=0; s<from->getNumSubMeshes(); ++s )
        {
            Ogre::SubMesh* original = from->getSubMesh( s );
            Ogre::SubMesh* subMesh = m_mesh->createSubMesh();
            subMesh->useSharedVertices = original->useSharedVertices;
            subMesh->operationType = original->operationType;
            subMesh->setMaterial( original->getMaterial() );
            OGRE_DELETE subMesh->indexData;
            subMesh->indexData = original->indexData->clone( false );
            if ( original->useSharedVertices )
                continue;
            weighted = weighted || !original->getBoneAssignments().empty();
            if ( !AddVertexSet( *original->vertexData, original->getBoneAssignments(), (Int32) s, subMesh->vertexData, problem ) )
            {
                Detach();
                return false;
            }
        }
        if ( !weighted )
        {
            problem = "the model has no skin weights";
            Detach();
            return false;
        }
        const UInt32 vertices = (UInt32) ( m_positions.size() / 3 );
        m_dirtyVertex.assign( vertices, 0 );
        m_dirtyList.assign( vertices, 0 );
        m_dirtyCount = 0;
        m_shownBone.assign( m_boneCount, 0 );
        m_highlighted.assign( vertices, 0 );
        m_highlightedCount = 0;
        m_mesh->_setBounds( from->getBounds(), false );
        m_mesh->_setBoundingSphereRadius( from->getBoundingSphereRadius() );
        m_mesh->_notifySkeleton( from->getSkeleton() );
        MarkAllDirty();
        m_source = &source;
        Flush();
        m_mesh->load();
        m_entity = sceneManager.createEntity( m_mesh );
        m_entity->shareSkeletonInstanceWith( &source );
        m_entity->setCastShadows( source.getCastShadows() );
        node.attachObject( m_entity );
        source.setVisible( false );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the skin weights cannot be shown: " + CORE::CString( e.getDescription() );
        Detach();
        return false;
    }
    SetShownBones( CORE::CString::StringVector( m_shownNames ) );
    Flush();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreSkinWeightDisplay::Detach( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
    {
        try
        {
            if ( GUCEF_NULL != m_entity )
            {
                m_entity->detachFromParent();
                m_sceneManager->destroyEntity( m_entity );
            }
            if ( GUCEF_NULL != m_source )
                m_source->setVisible( true );
            if ( m_mesh && GUCEF_NULL != Ogre::MeshManager::getSingletonPtr() )
                Ogre::MeshManager::getSingleton().remove( m_mesh );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreSkinWeightDisplay: The skin weights cannot be taken away: " << e.getDescription() );
        }
    }
    m_entity = GUCEF_NULL;
    m_source = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
    m_mesh.reset();
    m_sets.clear();
    m_positions.clear();
    m_bones.clear();
    m_weights.clear();
    m_dirtyVertex.clear();
    m_dirtyList.clear();
    m_dirtyCount = 0;
    m_shownBone.clear();
    m_highlighted.clear();
    m_highlightedCount = 0;
    m_highlightsShown = false;
    m_boneCount = 0;
    m_bound = false;
    m_jointBones.clear();
    m_sceneStart.clear();
    m_sceneVertices.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinWeightDisplay::IsAttached( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity;
}

/*-------------------------------------------------------------------------*/

Ogre::Entity*
COgreSkinWeightDisplay::GetEntity( void ) const
{GUCEF_TRACE;

    return m_entity;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreSkinWeightDisplay::GetVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( m_positions.size() / 3 );
}

/*-------------------------------------------------------------------------*/

COgreSkinWeightDisplay::SVertexSet&
COgreSkinWeightDisplay::GetSetOf( UInt32 vertex )
{GUCEF_TRACE;

    size_t s = 0;
    while ( s + 1 < m_sets.size() && vertex >= m_sets[ s + 1 ].first )
        ++s;
    return m_sets[ s ];
}

/*-------------------------------------------------------------------------*/

Ogre::Mesh::IndexMap&
COgreSkinWeightDisplay::GetIndexMap( const SVertexSet& set )
{GUCEF_TRACE;

    return set.subMesh < 0 ? m_mesh->sharedBlendIndexToBoneIndexMap : m_mesh->getSubMesh( (size_t) set.subMesh )->blendIndexToBoneIndexMap;
}

/*-------------------------------------------------------------------------*/

UInt8
COgreSkinWeightDisplay::GetBlendIndex( SVertexSet& set, UInt16 bone )
{GUCEF_TRACE;

    if ( bone >= set.boneToBlend.size() )
        return 0;
    if ( 0 == set.boneToBlend[ bone ] )
    {
        // a bone the vertex data did not use yet gets the next blend index; a byte addresses 256 of them
        Ogre::Mesh::IndexMap& map = GetIndexMap( set );
        if ( map.size() >= 256 )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreSkinWeightDisplay: A submesh uses 256 bones: the influence of a further bone is not shown" );
            return 0;
        }
        map.push_back( bone );
        set.boneToBlend[ bone ] = (UInt16) map.size();
    }
    return (UInt8) ( set.boneToBlend[ bone ] - 1 );
}

/*-------------------------------------------------------------------------*/

void
COgreSkinWeightDisplay::MarkDirty( UInt32 vertex )
{GUCEF_TRACE;

    if ( 0 != m_dirtyVertex[ vertex ] )
        return;
    m_dirtyVertex[ vertex ] = 1;
    m_dirtyList[ m_dirtyCount++ ] = vertex;
}

/*-------------------------------------------------------------------------*/

void
COgreSkinWeightDisplay::MarkAllDirty( void )
{GUCEF_TRACE;

    for ( UInt32 v=0; v<(UInt32) m_dirtyVertex.size(); ++v )
        MarkDirty( v );
}

/*-------------------------------------------------------------------------*/

void
COgreSkinWeightDisplay::SetInfluences( UInt32 vertex, const UInt16* bones, const Float32* weights )
{GUCEF_TRACE;

    if ( vertex >= (UInt32) m_dirtyVertex.size() )
        return;
    const size_t at = (size_t) vertex * Influences;
    bool differs = false;
    for ( UInt32 k=0; k<Influences; ++k )
        differs = differs || m_bones[ at + k ] != bones[ k ] || m_weights[ at + k ] != weights[ k ];
    if ( !differs )
        return;
    for ( UInt32 k=0; k<Influences; ++k )
    {
        m_bones[ at + k ] = bones[ k ];
        m_weights[ at + k ] = weights[ k ];
    }
    MarkDirty( vertex );
}

/*-------------------------------------------------------------------------*/

const UInt16*
COgreSkinWeightDisplay::GetBones( UInt32 vertex ) const
{GUCEF_TRACE;

    return &m_bones[ (size_t) vertex * Influences ];
}

/*-------------------------------------------------------------------------*/

const Float32*
COgreSkinWeightDisplay::GetWeights( UInt32 vertex ) const
{GUCEF_TRACE;

    return &m_weights[ (size_t) vertex * Influences ];
}

/*-------------------------------------------------------------------------*/

Float32
COgreSkinWeightDisplay::GetShownWeight( UInt32 vertex ) const
{GUCEF_TRACE;

    if ( vertex >= GetVertexCount() )
        return 0.0f;
    const size_t at = (size_t) vertex * Influences;
    Float32 weight = 0.0f;
    for ( UInt32 k=0; k<Influences; ++k )
        if ( m_weights[ at + k ] > 0.0f && m_bones[ at + k ] < m_shownBone.size() && 0 != m_shownBone[ m_bones[ at + k ] ] )
            weight += m_weights[ at + k ];
    return weight > 1.0f ? 1.0f : weight;
}

/*-------------------------------------------------------------------------*/

Float32
COgreSkinWeightDisplay::GetHeat( UInt32 vertex ) const
{GUCEF_TRACE;

    if ( vertex >= (UInt32) m_highlighted.size() )
        return 0.0f;
    if ( m_highlightsShown )
        return 0 != m_highlighted[ vertex ] ? 1.0f : 0.0f;
    return GetShownWeight( vertex );
}

/*-------------------------------------------------------------------------*/

void
COgreSkinWeightDisplay::SetHighlighted( UInt32 vertex, bool highlighted )
{GUCEF_TRACE;

    if ( vertex >= (UInt32) m_highlighted.size() || ( 0 != m_highlighted[ vertex ] ) == highlighted )
        return;
    m_highlighted[ vertex ] = highlighted ? 1 : 0;
    if ( highlighted )
        ++m_highlightedCount;
    else
        --m_highlightedCount;
    if ( m_highlightsShown )
        MarkDirty( vertex );
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinWeightDisplay::IsHighlighted( UInt32 vertex ) const
{GUCEF_TRACE;

    return vertex < (UInt32) m_highlighted.size() && 0 != m_highlighted[ vertex ];
}

/*-------------------------------------------------------------------------*/

void
COgreSkinWeightDisplay::SetSceneVertexHighlighted( UInt32 sceneVertex, bool highlighted )
{GUCEF_TRACE;

    if ( !m_bound || (size_t) sceneVertex + 1 >= m_sceneStart.size() )
        return;
    for ( UInt32 i=m_sceneStart[ sceneVertex ]; i<m_sceneStart[ sceneVertex + 1 ]; ++i )
        SetHighlighted( m_sceneVertices[ i ], highlighted );
}

/*-------------------------------------------------------------------------*/

void
COgreSkinWeightDisplay::ClearHighlights( void )
{GUCEF_TRACE;

    for ( UInt32 v=0; v<(UInt32) m_highlighted.size() && m_highlightedCount > 0; ++v )
        SetHighlighted( v, false );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreSkinWeightDisplay::GetHighlightedCount( void ) const
{GUCEF_TRACE;

    return m_highlightedCount;
}

/*-------------------------------------------------------------------------*/

void
COgreSkinWeightDisplay::SetHighlightsShown( bool shown )
{GUCEF_TRACE;

    if ( shown == m_highlightsShown )
        return;
    m_highlightsShown = shown;
    MarkAllDirty();
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinWeightDisplay::AreHighlightsShown( void ) const
{GUCEF_TRACE;

    return m_highlightsShown;
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinWeightDisplay::FindNearestVertex( Float32 x, Float32 y, Float32 z, UInt32& vertex ) const
{GUCEF_TRACE;

    Float32 best = -1.0f;
    for ( UInt32 v=0; v<GetVertexCount(); ++v )
    {
        const Float32 dx = m_positions[ (size_t) v * 3 ] - x, dy = m_positions[ (size_t) v * 3 + 1 ] - y, dz = m_positions[ (size_t) v * 3 + 2 ] - z;
        const Float32 squared = dx*dx + dy*dy + dz*dz;
        if ( best < 0.0f || squared < best )
        {
            best = squared;
            vertex = v;
        }
    }
    return best >= 0.0f;
}

/*-------------------------------------------------------------------------*/

void
COgreSkinWeightDisplay::SetShownBones( const CORE::CString::StringVector& names )
{GUCEF_TRACE;

    m_shownNames = names;
    if ( !IsAttached() )
        return;
    GUCEF::vector< UInt8 > shown( m_boneCount, 0 );
    const Ogre::SkeletonInstance* skeleton = m_entity->getSkeleton();
    for ( size_t i=0; i<names.size(); ++i )
    {
        const Ogre::String name = names[ i ].STL_String();
        if ( skeleton->hasBone( name ) && skeleton->getBone( name )->getHandle() < m_boneCount )
            shown[ skeleton->getBone( name )->getHandle() ] = 1;
    }
    bool differs = false;
    for ( UInt32 b=0; b<m_boneCount; ++b )
        differs = differs || shown[ b ] != m_shownBone[ b ];
    if ( !differs )
        return;
    m_shownBone = shown;
    MarkAllDirty();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
COgreSkinWeightDisplay::GetShownBones( void ) const
{GUCEF_TRACE;

    return m_shownNames;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreSkinWeightDisplay::Flush( void )
{GUCEF_TRACE;

    if ( 0 == m_dirtyCount || GUCEF_NULL == m_source )
        return 0;
    // the range of every vertex set that changed
    for ( size_t s=0; s<m_sets.size(); ++s )
        m_sets[ s ].dirty = false;
    for ( UInt32 i=0; i<m_dirtyCount; ++i )
    {
        const UInt32 v = m_dirtyList[ i ];
        SVertexSet& set = GetSetOf( v );
        const UInt32 local = v - set.first;
        if ( !set.dirty )
        {
            set.dirty = true;
            set.dirtyFirst = local;
            set.dirtyLast = local;
        }
        else if ( local < set.dirtyFirst )
            set.dirtyFirst = local;
        else if ( local > set.dirtyLast )
            set.dirtyLast = local;
    }
    for ( size_t s=0; s<m_sets.size(); ++s )
    {
        SVertexSet& set = m_sets[ s ];
        if ( !set.dirty )
            continue;
        const size_t blendSize = set.blend->getVertexSize();
        const size_t colourSize = set.colour->getVertexSize();
        const size_t from = set.start + set.dirtyFirst;
        const size_t length = set.dirtyLast - set.dirtyFirst + 1;
        Ogre::HardwareBufferLockGuard blend( set.blend, from * blendSize, length * blendSize, Ogre::HardwareBuffer::HBL_NORMAL );
        Ogre::HardwareBufferLockGuard colour( set.colour, from * colourSize, length * colourSize, Ogre::HardwareBuffer::HBL_NORMAL );
        for ( UInt32 local=set.dirtyFirst; local<=set.dirtyLast; ++local )
        {
            const UInt32 v = set.first + local;
            if ( 0 == m_dirtyVertex[ v ] )
                continue;
            const size_t at = (size_t) v * Influences;
            UInt8* b = static_cast< UInt8* >( blend.pData ) + ( local - set.dirtyFirst ) * blendSize;
            Float32 weights[ Influences ];
            UInt32 strongest = 0;
            Float32 shown = 0.0f;
            for ( UInt32 k=0; k<Influences; ++k )
            {
                weights[ k ] = m_weights[ at + k ];
                // an unused slot names the first bone of the vertex: its weight is 0
                b[ k ] = GetBlendIndex( set, weights[ k ] > 0.0f ? m_bones[ at + k ] : m_bones[ at ] );
                if ( weights[ k ] > m_weights[ at + strongest ] )
                    strongest = k;
                if ( weights[ k ] > 0.0f && m_bones[ at + k ] < m_shownBone.size() && 0 != m_shownBone[ m_bones[ at + k ] ] )
                    shown += weights[ k ];
            }
            if ( !( weights[ strongest ] > 0.0f ) )
            {
                // a vertex without weights follows the first bone, as Ogre makes it: nothing collapses
                for ( UInt32 k=0; k<Influences; ++k )
                    b[ k ] = GetBlendIndex( set, 0 );
                weights[ 0 ] = 1.0f;
            }
            memcpy( b + 4, weights, sizeof( weights ) );
            UInt8* c = static_cast< UInt8* >( colour.pData ) + ( local - set.dirtyFirst ) * colourSize;
            if ( m_highlightsShown )
                shown = 0 != m_highlighted[ v ] ? 1.0f : 0.0f;
            const Float32 heat[ 2 ] = { shown > 1.0f ? 1.0f : shown, 0.5f };
            memcpy( c, heat, sizeof( heat ) );
            Float32 r = 0.3f, g = 0.3f, bl = 0.3f;
            if ( m_weights[ at + strongest ] > 0.0f )
                GetBoneColour( m_bones[ at + strongest ], r, g, bl );
            const UInt32 packed = PackColour( r, g, bl );
            memcpy( c + sizeof( heat ), &packed, 4 );
        }
    }
    const UInt32 written = m_dirtyCount;
    for ( UInt32 i=0; i<m_dirtyCount; ++i )
        m_dirtyVertex[ m_dirtyList[ i ] ] = 0;
    m_dirtyCount = 0;
    // the software skinning runs again with the new weights
    if ( GUCEF_NULL != m_entity && GUCEF_NULL != m_entity->getAllAnimationStates() )
        m_entity->getAllAnimationStates()->_notifyDirty();
    return written;
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinWeightDisplay::BindScene( const ASSETCONVERTER::CAssetScene& scene, UInt32 mesh, UInt32 skin, CORE::CString& problem )
{GUCEF_TRACE;

    m_bound = false;
    if ( !IsAttached() || mesh >= (UInt32) scene.meshes.size() || skin >= (UInt32) scene.skins.size() )
    {
        problem = "the scene does not have the mesh that is shown";
        return false;
    }
    // the joints of the skin to the bones by name
    const ASSETCONVERTER::CAssetSkin& source = scene.skins[ skin ];
    const Ogre::SkeletonInstance* skeleton = m_entity->getSkeleton();
    m_jointBones.assign( source.joints.size(), 0 );
    for ( size_t j=0; j<source.joints.size(); ++j )
    {
        const Ogre::String name = source.joints[ j ] < scene.nodes.size() ? scene.nodes[ source.joints[ j ] ].name.STL_String() : Ogre::String();
        if ( skeleton->hasBone( name ) )
            m_jointBones[ j ] = skeleton->getBone( name )->getHandle();
        else if ( j < m_boneCount )
            m_jointBones[ j ] = (UInt16) j;
    }

    // the vertices: the cooker keeps their order and puts whole submeshes one after another, so a run of the display is a submesh
    // of the scene; what does not match that way is found by its position
    const ASSETCONVERTER::CAssetMesh& meshSource = scene.meshes[ mesh ];
    GUCEF::vector< UInt32 > starts;
    UInt32 sceneCount = 0;
    for ( size_t s=0; s<meshSource.subMeshes.size(); ++s )
    {
        starts.push_back( sceneCount );
        sceneCount += meshSource.subMeshes[ s ].GetVertexCount();
    }
    const UInt32 displayCount = GetVertexCount();
    const UInt32 none = 0xFFFFFFFF;
    GUCEF::vector< UInt32 > sceneOf( displayCount, none );
    GUCEF::vector< UInt8 > used( meshSource.subMeshes.size(), 0 );
    GUCEF::map< SPositionKey, UInt32 > byPosition;
    for ( size_t set=0; set<m_sets.size(); ++set )
    {
        UInt32 offset = 0;
        while ( offset < m_sets[ set ].count )
        {
            const UInt32 at = m_sets[ set ].first + offset;
            bool found = false;
            for ( size_t s=0; s<meshSource.subMeshes.size() && !found; ++s )
            {
                const ASSETCONVERTER::CAssetSubMesh& subMesh = meshSource.subMeshes[ s ];
                const UInt32 count = subMesh.GetVertexCount();
                if ( 0 != used[ s ] || 0 == count || count > m_sets[ set ].count - offset )
                    continue;
                if ( 0 != memcmp( &subMesh.positions[ 0 ], &m_positions[ (size_t) at * 3 ], (size_t) count * 3 * sizeof( Float32 ) ) )
                    continue;
                for ( UInt32 v=0; v<count; ++v )
                    sceneOf[ at + v ] = starts[ s ] + v;
                used[ s ] = 1;
                offset += count;
                found = true;
            }
            if ( !found )
                break;
        }
        for ( ; offset<m_sets[ set ].count; ++offset )
        {
            if ( byPosition.empty() )
            {
                for ( size_t s=0; s<meshSource.subMeshes.size(); ++s )
                    for ( UInt32 v=0; v<meshSource.subMeshes[ s ].GetVertexCount(); ++v )
                        byPosition[ MakeKey( &meshSource.subMeshes[ s ].positions[ (size_t) v * 3 ] ) ] = starts[ s ] + v;
            }
            const UInt32 at = m_sets[ set ].first + offset;
            GUCEF::map< SPositionKey, UInt32 >::const_iterator i = byPosition.find( MakeKey( &m_positions[ (size_t) at * 3 ] ) );
            if ( i == byPosition.end() )
            {
                problem = "the vertices of the shown model are not those of the rig edit scene";
                return false;
            }
            sceneOf[ at ] = i->second;
        }
    }
    m_sceneStart.assign( (size_t) sceneCount + 1, 0 );
    for ( UInt32 v=0; v<displayCount; ++v )
        ++m_sceneStart[ sceneOf[ v ] + 1 ];
    for ( UInt32 v=0; v<sceneCount; ++v )
        m_sceneStart[ v + 1 ] += m_sceneStart[ v ];
    m_sceneVertices.assign( displayCount, 0 );
    GUCEF::vector< UInt32 > fill( m_sceneStart.begin(), m_sceneStart.end() - 1 );
    for ( UInt32 v=0; v<displayCount; ++v )
        m_sceneVertices[ fill[ sceneOf[ v ] ]++ ] = v;
    m_boundMesh = mesh;
    m_bound = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinWeightDisplay::IsBound( void ) const
{GUCEF_TRACE;

    return m_bound;
}

/*-------------------------------------------------------------------------*/

void
COgreSkinWeightDisplay::SetSceneVertex( UInt32 sceneVertex, const UInt16* joints, const Float32* weights )
{GUCEF_TRACE;

    if ( !m_bound || (size_t) sceneVertex + 1 >= m_sceneStart.size() )
        return;
    UInt16 bones[ Influences ];
    for ( UInt32 k=0; k<Influences; ++k )
        bones[ k ] = weights[ k ] > 0.0f && joints[ k ] < m_jointBones.size() ? m_jointBones[ joints[ k ] ] : 0;
    for ( UInt32 i=m_sceneStart[ sceneVertex ]; i<m_sceneStart[ sceneVertex + 1 ]; ++i )
        SetInfluences( m_sceneVertices[ i ], bones, weights );
}

/*-------------------------------------------------------------------------*/

void
COgreSkinWeightDisplay::ReadSceneVertex( const ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 vertex, UInt16* bones, Float32* weights ) const
{GUCEF_TRACE;

    for ( UInt32 k=0; k<Influences; ++k )
    {
        bones[ k ] = 0;
        weights[ k ] = 0.0f;
    }
    const UInt32 n = subMesh.influencesPerVertex;
    for ( UInt32 i=0; i<n; ++i )
    {
        const size_t at = (size_t) vertex * n + i;
        if ( at >= subMesh.weights.size() || at >= subMesh.joints.size() || !( subMesh.weights[ at ] > 0.0f ) )
            continue;
        Float32 weight = subMesh.weights[ at ];
        UInt16 joint = (UInt16) subMesh.joints[ at ];
        for ( UInt32 k=0; k<Influences; ++k )
        {
            if ( weight > weights[ k ] )
            {
                const Float32 w = weights[ k ];
                const UInt16 j = bones[ k ];
                weights[ k ] = weight;
                bones[ k ] = joint;
                weight = w;
                joint = j;
            }
        }
    }
    Float32 sum = 0.0f;
    for ( UInt32 k=0; k<Influences; ++k )
        sum += weights[ k ];
    if ( sum > 0.0f && ( sum < 0.999999f || sum > 1.000001f ) )
        for ( UInt32 k=0; k<Influences; ++k )
            weights[ k ] /= sum;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreSkinWeightDisplay::SyncFromScene( const ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    if ( !m_bound || m_boundMesh >= (UInt32) scene.meshes.size() )
        return 0;
    const UInt32 before = m_dirtyCount;
    UInt32 sceneVertex = 0;
    const ASSETCONVERTER::CAssetMesh& mesh = scene.meshes[ m_boundMesh ];
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v, ++sceneVertex )
        {
            if ( !subMesh.IsSkinned() )
                continue;
            UInt16 joints[ Influences ];
            Float32 weights[ Influences ];
            ReadSceneVertex( subMesh, v, joints, weights );
            SetSceneVertex( sceneVertex, joints, weights );
        }
    }
    return m_dirtyCount - before;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
