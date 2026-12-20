/*
 *  AssetWorkbenchStageOGRE: the skin weights of a model shown on it, and changed while it is shown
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

#include "AssetWorkbenchStageOGRE_COgreSkinWeightDisplay.h"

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

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

using namespace ASSETWORKBENCH;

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
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

COgreSkinWeightDisplay::~COgreSkinWeightDisplay()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Detach();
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
    set.start = (UInt32) source.vertexStart;
    set.subMesh = subMesh;
    set.boneToBlend.assign( m_boneNames.size(), 0 );
    const UInt32 first = AddVertexRange( &positions[ 0 ], (UInt32) source.vertexCount );
    // the strongest four of the assignments of the mesh
    for ( Ogre::Mesh::VertexBoneAssignmentList::const_iterator i=assignments.begin(); i!=assignments.end(); ++i )
        if ( i->second.vertexIndex < source.vertexCount )
            AddInfluence( first + i->second.vertexIndex, i->second.boneIndex, (Float32) i->second.weight );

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
    CORE::CString::StringVector boneNames;
    for ( unsigned short b=0; b<source.getSkeleton()->getNumBones(); ++b )
        boneNames.push_back( CORE::CString( source.getSkeleton()->getBone( b )->getName() ) );
    SetBoneNames( boneNames );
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
    SetShownBones( CORE::CString::StringVector( GetShownBones() ) );
    Flush();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreSkinWeightDisplay::Detach( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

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
    ClearVertices();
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

UInt32
COgreSkinWeightDisplay::Flush( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL == m_source || !FindDirtyRanges() )
        return 0;
    for ( size_t s=0; s<m_sets.size(); ++s )
    {
        SVertexSet& set = m_sets[ s ];
        if ( 0 == m_setDirty[ s ] )
            continue;
        const size_t blendSize = set.blend->getVertexSize();
        const size_t colourSize = set.colour->getVertexSize();
        const size_t from = set.start + m_setDirtyFirst[ s ];
        const size_t length = m_setDirtyLast[ s ] - m_setDirtyFirst[ s ] + 1;
        Ogre::HardwareBufferLockGuard blend( set.blend, from * blendSize, length * blendSize, Ogre::HardwareBuffer::HBL_NORMAL );
        Ogre::HardwareBufferLockGuard colour( set.colour, from * colourSize, length * colourSize, Ogre::HardwareBuffer::HBL_NORMAL );
        for ( UInt32 local=m_setDirtyFirst[ s ]; local<=m_setDirtyLast[ s ]; ++local )
        {
            const UInt32 v = m_setFirst[ s ] + local;
            if ( 0 == m_dirtyVertex[ v ] )
                continue;
            UInt16 bones[ Influences ];
            Float32 weights[ Influences ];
            const UInt32 strongest = GetDrawnInfluences( v, bones, weights );
            UInt8* b = static_cast< UInt8* >( blend.pData ) + ( local - m_setDirtyFirst[ s ] ) * blendSize;
            for ( UInt32 k=0; k<Influences; ++k )
                b[ k ] = GetBlendIndex( set, bones[ k ] );
            memcpy( b + 4, weights, sizeof( weights ) );
            UInt8* c = static_cast< UInt8* >( colour.pData ) + ( local - m_setDirtyFirst[ s ] ) * colourSize;
            const Float32 heat[ 2 ] = { GetHeat( v ), 0.5f };
            memcpy( c, heat, sizeof( heat ) );
            Float32 r = 0.3f, g = 0.3f, bl = 0.3f;
            if ( NoBone != strongest )
                GetBoneColour( strongest, r, g, bl );
            const UInt32 packed = PackColour( r, g, bl );
            memcpy( c + sizeof( heat ), &packed, 4 );
        }
    }
    const UInt32 written = ClearDirty();
    // the software skinning runs again with the new weights
    if ( GUCEF_NULL != m_entity && GUCEF_NULL != m_entity->getAllAnimationStates() )
        m_entity->getAllAnimationStates()->_notifyDirty();
    return written;
}

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
