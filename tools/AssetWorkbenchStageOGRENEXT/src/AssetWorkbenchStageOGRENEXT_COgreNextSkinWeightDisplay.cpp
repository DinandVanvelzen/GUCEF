/*
 *  AssetWorkbenchStageOGRENEXT: the skin weight display of the cook target "ogrenext"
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

#include <OgreRoot.h>
#include <OgreException.h>
#include <OgreRenderSystem.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreItem.h>
#include <OgreSubItem.h>
#include <OgreMeshManager.h>
#include <OgreMeshManager2.h>
#include <OgreMesh2.h>
#include <OgreSubMesh2.h>
#include <OgreHlmsDatablock.h>
#include <Vao/OgreVaoManager.h>
#include <Vao/OgreVertexBufferPacked.h>
#include <Vao/OgreIndexBufferPacked.h>
#include <Vao/OgreVertexArrayObject.h>
#include <Animation/OgreSkeletonDef.h>
#include <Animation/OgreSkeletonInstance.h>
#include <Animation/OgreBone.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"

#ifndef ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H
#include "AssetWorkbenchLib_SSubMeshGeometry.h"
#define ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H
#endif /* ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H
#include "AssetWorkbenchLib_CStageBoneAssignments.h"
#define ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H
#endif /* ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTMESHINSPECTOR_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextMeshInspector.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTMESHINSPECTOR_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTMESHINSPECTOR_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHDATABLOCKS_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchDatablocks.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHDATABLOCKS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHDATABLOCKS_H ? */

#include "AssetWorkbenchStageOGRENEXT_COgreNextSkinWeightDisplay.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The record of a vertex in the vertex buffer: position (3 floats), colour (4 bytes), blend indices (4 bytes), blend weights (4 floats) */
const UInt32 VertexStride = 36;
const UInt32 ColourOffset = 12;
const UInt32 BlendIndexOffset = 16;
const UInt32 BlendWeightOffset = 20;

const UInt32 NoVertex = 0xFFFFFFFF;

UInt32
NextDisplaySerial( void )
{
    static UInt32 serial = 0;
    return ++serial;
}

UInt8
ToByte( Float32 value )
{
    const Float32 clamped = value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
    return (UInt8) ( clamped * 255.0f + 0.5f );
}

/** A position as the key of a map: the bits of its three numbers */
class CPositionKey
{
    public:

    CPositionKey( const Float32* p )
    {
        ::memcpy( &m_bits[ 0 ], p, 3 * sizeof( UInt32 ) );
    }

    bool operator<( const CPositionKey& other ) const
    {
        for ( UInt32 i=0; i<3; ++i )
            if ( m_bits[ i ] != other.m_bits[ i ] )
                return m_bits[ i ] < other.m_bits[ i ];
        return false;
    }

    private:

    UInt32 m_bits[ 3 ];
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextSkinWeightDisplay::COgreNextSkinWeightDisplay( void )
    : CIStageSkinWeightDisplay()
    , m_sceneManager( GUCEF_NULL )
    , m_node( GUCEF_NULL )
    , m_item( GUCEF_NULL )
    , m_boneMatrices()
    , m_mesh()
    , m_setFirst()
    , m_setCount()
    , m_setBuffer()
    , m_setDirtyFirst()
    , m_setDirtyLast()
    , m_setDirty()
    , m_positions()
    , m_bones()
    , m_weights()
    , m_dirtyVertex()
    , m_dirtyList()
    , m_dirtyCount( 0 )
    , m_upload()
    , m_boneNames()
    , m_shownNames()
    , m_shownBone()
    , m_highlighted()
    , m_highlightedCount( 0 )
    , m_highlightsShown( false )
    , m_dominantColours( false )
    , m_bound( false )
    , m_boundMesh( 0 )
    , m_jointBones()
    , m_sceneStart()
    , m_sceneVertices()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextSkinWeightDisplay::~COgreNextSkinWeightDisplay()
{GUCEF_TRACE;

    Detach();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkinWeightDisplay::Attach( Ogre::SceneManager& sceneManager, Ogre::SceneNode& node, Ogre::Item& source, CORE::CString& problem )
{GUCEF_TRACE;

    Detach();
    m_sceneManager = &sceneManager;
    m_node = &node;
    try
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
        if ( !MakeStandIn( source, problem ) )
        {
            DestroyStandIn();
            return false;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getDescription().c_str();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSkinWeightDisplay: The stand in cannot be made: " << e.getDescription() );
        DestroyStandIn();
        return false;
    }
    m_item->setVisible( source.getVisible() );
    m_boneMatrices.clear();
    SetShownBones( m_shownNames );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkinWeightDisplay::MakeStandIn( Ogre::Item& source, CORE::CString& problem )
{GUCEF_TRACE;

    const Ogre::MeshPtr sourceMesh = source.getMesh();
    if ( !sourceMesh || !sourceMesh->hasSkeleton() || !sourceMesh->getSkeleton() )
    {
        problem = "the model has no skin weights";
        return false;
    }
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    Ogre::VaoManager* vaoManager = GUCEF_NULL != root && GUCEF_NULL != root->getRenderSystem() ? root->getRenderSystem()->getVaoManager() : GUCEF_NULL;
    Ogre::HlmsDatablock* datablock = COgreNextWorkbenchDatablocks::EnsureVertexColour();
    if ( GUCEF_NULL == vaoManager || GUCEF_NULL == datablock )
    {
        problem = "the render system has no buffers or there is no unlit HLMS for the weight colours";
        return false;
    }

    const Ogre::SkeletonDef::BoneDataVec& bones = sourceMesh->getSkeleton()->getBones();
    const UInt32 boneCount = (UInt32) bones.size();
    if ( 0 == boneCount || boneCount > (UInt32) MaxBones )
    {
        problem = "the skeleton of the model has no bones or more than " + CORE::UInt32ToString( (UInt32) MaxBones );
        return false;
    }
    m_boneNames.clear();
    for ( UInt32 b=0; b<boneCount; ++b )
        m_boneNames.push_back( CORE::CString( bones[ b ].name.c_str() ) );

    // what the vertices hold, per sub mesh
    const UInt32 subMeshCount = (UInt32) sourceMesh->getNumSubMeshes();
    GUCEF::vector< SSubMeshGeometry > geometry( subMeshCount );
    GUCEF::vector< CStageBoneAssignments > assignments( subMeshCount );
    UInt32 total = 0;
    bool anySkin = false;
    for ( UInt32 i=0; i<subMeshCount; ++i )
    {
        if ( !COgreNextMeshInspector::ReadSubMesh( sourceMesh, i, geometry[ i ] ) || 0 == geometry[ i ].vertexCount )
        {
            problem = "the geometry of the sub mesh " + CORE::UInt32ToString( i ) + " cannot be read";
            return false;
        }
        anySkin = COgreNextMeshInspector::ReadBoneAssignments( sourceMesh, i, assignments[ i ] ) || anySkin;
        total += geometry[ i ].vertexCount;
    }
    if ( !anySkin )
    {
        problem = "the model has no skin weights";
        return false;
    }

    m_positions.assign( (size_t) total * 3, 0.0f );
    m_bones.assign( (size_t) total * Influences, 0 );
    m_weights.assign( (size_t) total * Influences, 0.0f );
    m_dirtyVertex.assign( total, 0 );
    m_dirtyList.assign( total, 0 );
    m_dirtyCount = 0;
    m_highlighted.assign( total, 0 );
    m_highlightedCount = 0;
    m_shownBone.assign( boneCount, 0 );
    m_setFirst.clear();
    m_setCount.clear();
    UInt32 maxCount = 0;
    UInt32 first = 0;
    for ( UInt32 i=0; i<subMeshCount; ++i )
    {
        const SSubMeshGeometry& sub = geometry[ i ];
        m_setFirst.push_back( first );
        m_setCount.push_back( sub.vertexCount );
        maxCount = sub.vertexCount > maxCount ? sub.vertexCount : maxCount;
        const CStageBoneAssignments& skin = assignments[ i ];
        for ( UInt32 v=0; v<sub.vertexCount; ++v )
        {
            const size_t at = (size_t) ( first + v );
            ::memcpy( &m_positions[ at * 3 ], &sub.positions[ (size_t) v * 3 ], 3 * sizeof( Float32 ) );
            if ( v >= skin.GetVertexCount() )
                continue;
            // the strongest influences first
            for ( UInt32 k=0; k<skin.GetInfluencesPerVertex(); ++k )
            {
                Float32 weight = skin.GetWeight( v, k );
                UInt16 bone = skin.GetJoint( v, k );
                if ( !( weight > 0.0f ) || bone >= boneCount )
                    continue;
                for ( UInt32 slot=0; slot<(UInt32) Influences; ++slot )
                {
                    if ( weight > m_weights[ at * Influences + slot ] )
                    {
                        const Float32 keptWeight = m_weights[ at * Influences + slot ];
                        const UInt16 keptBone = m_bones[ at * Influences + slot ];
                        m_weights[ at * Influences + slot ] = weight;
                        m_bones[ at * Influences + slot ] = bone;
                        weight = keptWeight;
                        bone = keptBone;
                    }
                }
            }
        }
        first += sub.vertexCount;
    }
    m_upload.assign( (size_t) maxCount * VertexStride, 0 );

    // the mesh of the stand in: a vertex buffer and an index buffer per sub mesh
    const CORE::CString meshName = "AssetWorkbench/WeightDisplay/" + CORE::UInt32ToString( NextDisplaySerial() );
    m_mesh = Ogre::MeshManager::getSingleton().createManual( meshName.STL_String(), sourceMesh->getGroup() );
    Ogre::VertexElement2Vec declaration;
    declaration.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_POSITION ) );
    declaration.push_back( Ogre::VertexElement2( Ogre::VET_UBYTE4_NORM, Ogre::VES_DIFFUSE ) );
    declaration.push_back( Ogre::VertexElement2( Ogre::VET_UBYTE4, Ogre::VES_BLEND_INDICES ) );
    declaration.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT4, Ogre::VES_BLEND_WEIGHTS ) );
    m_setBuffer.clear();
    for ( UInt32 i=0; i<subMeshCount; ++i )
    {
        const SSubMeshGeometry& sub = geometry[ i ];
        Ogre::SubMesh* subMesh = m_mesh->createSubMesh();

        UInt8* vertexData = static_cast< UInt8* >( OGRE_MALLOC_SIMD( (size_t) sub.vertexCount * VertexStride, Ogre::MEMCATEGORY_GEOMETRY ) );
        Ogre::FreeOnDestructor vertexGuard( vertexData );
        for ( UInt32 v=0; v<sub.vertexCount; ++v )
            WriteVertex( m_setFirst[ i ] + v, vertexData + (size_t) v * VertexStride );
        Ogre::VertexBufferPacked* vertexBuffer = vaoManager->createVertexBuffer( declaration, sub.vertexCount, Ogre::BT_DEFAULT, vertexData, true );
        vertexGuard.ptr = GUCEF_NULL;   // the buffer keeps the data as its shadow copy

        const bool wide = sub.vertexCount > 0xFFFF;
        const size_t indexBytes = sub.indices.size() * ( wide ? 4 : 2 );
        UInt8* indexData = static_cast< UInt8* >( OGRE_MALLOC_SIMD( indexBytes, Ogre::MEMCATEGORY_GEOMETRY ) );
        Ogre::FreeOnDestructor indexGuard( indexData );
        for ( size_t n=0; n<sub.indices.size(); ++n )
        {
            if ( wide )
                ::memcpy( indexData + n * 4, &sub.indices[ n ], 4 );
            else
            {
                const UInt16 narrow = (UInt16) sub.indices[ n ];
                ::memcpy( indexData + n * 2, &narrow, 2 );
            }
        }
        Ogre::IndexBufferPacked* indexBuffer = GUCEF_NULL;
        try
        {
            indexBuffer = vaoManager->createIndexBuffer( wide ? Ogre::IndexBufferPacked::IT_32BIT : Ogre::IndexBufferPacked::IT_16BIT, sub.indices.size(), Ogre::BT_IMMUTABLE, indexData, false );
        }
        catch ( ... )
        {
            vaoManager->destroyVertexBuffer( vertexBuffer );
            throw;
        }
        Ogre::VertexBufferPackedVec vertexBuffers( 1, vertexBuffer );
        Ogre::VertexArrayObject* vao = vaoManager->createVertexArrayObject( vertexBuffers, indexBuffer, Ogre::OT_TRIANGLE_LIST );
        subMesh->mVao[ Ogre::VpNormal ].push_back( vao );
        subMesh->mVao[ Ogre::VpShadow ].push_back( vao );
        m_setBuffer.push_back( vertexBuffer );
    }
    m_setDirtyFirst.assign( subMeshCount, 0 );
    m_setDirtyLast.assign( subMeshCount, 0 );
    m_setDirty.assign( subMeshCount, 0 );

    m_mesh->_setBounds( sourceMesh->getAabb(), false );
    m_mesh->_setBoundingSphereRadius( sourceMesh->getBoundingSphereRadius() );
    m_item = m_sceneManager->createItem( m_mesh, Ogre::SCENE_DYNAMIC );
    m_node->attachObject( m_item );
    for ( size_t i=0; i<m_item->getNumSubItems(); ++i )
        m_item->getSubItem( i )->setDatablock( datablock );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkinWeightDisplay::DestroyStandIn( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
    {
        try
        {
            PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
            if ( GUCEF_NULL != m_item )
            {
                if ( GUCEF_NULL != m_node )
                    m_node->detachObject( m_item );
                if ( GUCEF_NULL != m_sceneManager )
                    m_sceneManager->destroyItem( m_item );
            }
            if ( m_mesh )
                Ogre::MeshManager::getSingleton().remove( m_mesh );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSkinWeightDisplay: The stand in cannot be taken away: " << e.getDescription() );
        }
    }
    m_item = GUCEF_NULL;
    m_boneMatrices.clear();
    m_mesh.reset();
    m_setBuffer.clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkinWeightDisplay::Detach( void )
{GUCEF_TRACE;

    DestroyStandIn();
    m_sceneManager = GUCEF_NULL;
    m_node = GUCEF_NULL;
    m_setFirst.clear();
    m_setCount.clear();
    m_setDirtyFirst.clear();
    m_setDirtyLast.clear();
    m_setDirty.clear();
    m_positions.clear();
    m_bones.clear();
    m_weights.clear();
    m_dirtyVertex.clear();
    m_dirtyList.clear();
    m_dirtyCount = 0;
    m_upload.clear();
    m_boneNames.clear();
    m_shownBone.clear();
    m_highlighted.clear();
    m_highlightedCount = 0;
    m_bound = false;
    m_jointBones.clear();
    m_sceneStart.clear();
    m_sceneVertices.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkinWeightDisplay::IsAttached( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_item;
}

/*-------------------------------------------------------------------------*/

Ogre::Item*
COgreNextSkinWeightDisplay::GetItem( void ) const
{GUCEF_TRACE;

    return m_item;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkinWeightDisplay::SetBoneMatrices( const GUCEF::vector< MATH::CTMatrix4D< Float32 > >& matrices )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item || matrices.size() != m_boneNames.size() )
        return false;
    m_boneMatrices = matrices;
    MarkAllDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSkinWeightDisplay::GetBoneCount( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL == m_item ? 0 : (UInt32) m_boneNames.size();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkinWeightDisplay::SetDominantBoneColours( bool dominant )
{GUCEF_TRACE;

    if ( dominant == m_dominantColours )
        return;
    m_dominantColours = dominant;
    MarkAllDirty();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkinWeightDisplay::AreDominantBoneColoursShown( void ) const
{GUCEF_TRACE;

    return m_dominantColours;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkinWeightDisplay::ReadVertexColour( UInt32 vertex, UInt8* rgba ) const
{GUCEF_TRACE;

    if ( !IsAttached() || vertex >= GetVertexCount() )
        return false;
    const UInt32 set = GetSetOf( vertex );
    const UInt8* shadow = static_cast< const UInt8* >( m_setBuffer[ set ]->getShadowCopy() );
    if ( GUCEF_NULL == shadow )
        return false;
    ::memcpy( rgba, shadow + (size_t) ( vertex - m_setFirst[ set ] ) * VertexStride + ColourOffset, 4 );
    for ( UInt32 c=0; c<3; ++c )
        rgba[ c ] = ToByte( MATH::LinearToSrgb( (Float32) rgba[ c ] / 255.0f ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkinWeightDisplay::ReadVertexBlend( UInt32 vertex, UInt8* indices, Float32* weights ) const
{GUCEF_TRACE;

    if ( !IsAttached() || vertex >= GetVertexCount() )
        return false;
    const UInt32 set = GetSetOf( vertex );
    const UInt8* shadow = static_cast< const UInt8* >( m_setBuffer[ set ]->getShadowCopy() );
    if ( GUCEF_NULL == shadow )
        return false;
    const UInt8* record = shadow + (size_t) ( vertex - m_setFirst[ set ] ) * VertexStride;
    ::memcpy( indices, record + BlendIndexOffset, 4 );
    ::memcpy( weights, record + BlendWeightOffset, 4 * sizeof( Float32 ) );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSkinWeightDisplay::GetVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_dirtyVertex.size();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSkinWeightDisplay::GetSetOf( UInt32 vertex ) const
{GUCEF_TRACE;

    UInt32 set = 0;
    while ( set + 1 < (UInt32) m_setFirst.size() && vertex >= m_setFirst[ set + 1 ] )
        ++set;
    return set;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkinWeightDisplay::MarkDirty( UInt32 vertex )
{GUCEF_TRACE;

    if ( 0 != m_dirtyVertex[ vertex ] )
        return;
    m_dirtyVertex[ vertex ] = 1;
    m_dirtyList[ m_dirtyCount++ ] = vertex;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkinWeightDisplay::MarkAllDirty( void )
{GUCEF_TRACE;

    for ( UInt32 v=0; v<(UInt32) m_dirtyVertex.size(); ++v )
        MarkDirty( v );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkinWeightDisplay::WriteVertex( UInt32 vertex, UInt8* record ) const
{GUCEF_TRACE;

    const size_t at = (size_t) vertex * Influences;
    const Float32* bind = &m_positions[ (size_t) vertex * 3 ];
    if ( m_boneMatrices.empty() )
    {
        ::memcpy( record, bind, 3 * sizeof( Float32 ) );
    }
    else
    {
        // the weighted sum of the bind position moved by each bone; a vertex without weights follows the first bone
        const MATH::CTMatrix4D< Float32 >::TPoint point( bind[ 0 ], bind[ 1 ], bind[ 2 ] );
        Float32 skinned[ 3 ] = { 0.0f, 0.0f, 0.0f };
        Float32 total = 0.0f;
        for ( UInt32 k=0; k<(UInt32) Influences; ++k )
        {
            const Float32 weight = m_weights[ at + k ];
            if ( !( weight > 0.0f ) || m_bones[ at + k ] >= m_boneMatrices.size() )
                continue;
            const MATH::CTMatrix4D< Float32 >::TPoint moved = m_boneMatrices[ m_bones[ at + k ] ] * point;
            skinned[ 0 ] += moved.x * weight;
            skinned[ 1 ] += moved.y * weight;
            skinned[ 2 ] += moved.z * weight;
            total += weight;
        }
        if ( !( total > 0.0f ) )
            ::memcpy( skinned, bind, 3 * sizeof( Float32 ) );
        else if ( total != 1.0f )
        {
            skinned[ 0 ] /= total; skinned[ 1 ] /= total; skinned[ 2 ] /= total;
        }
        ::memcpy( record, skinned, 3 * sizeof( Float32 ) );
    }

    UInt32 strongest = 0;
    Float32 shown = 0.0f;
    UInt8 indices[ Influences ];
    Float32 weights[ Influences ];
    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
    {
        weights[ k ] = m_weights[ at + k ];
        // an unused slot names the first bone of the vertex: its weight is 0
        indices[ k ] = (UInt8) ( weights[ k ] > 0.0f ? m_bones[ at + k ] : m_bones[ at ] );
        if ( weights[ k ] > m_weights[ at + strongest ] )
            strongest = k;
        if ( weights[ k ] > 0.0f && m_bones[ at + k ] < m_shownBone.size() && 0 != m_shownBone[ m_bones[ at + k ] ] )
            shown += weights[ k ];
    }
    if ( !( weights[ strongest ] > 0.0f ) )
    {
        // a vertex without weights follows the first bone: nothing collapses
        for ( UInt32 k=0; k<(UInt32) Influences; ++k )
            indices[ k ] = 0;
        weights[ 0 ] = 1.0f;
    }

    Float32 r = 0.3f, g = 0.3f, b = 0.3f;
    if ( m_dominantColours )
    {
        if ( m_weights[ at + strongest ] > 0.0f )
            GetBoneColour( m_bones[ at + strongest ], r, g, b );
    }
    else
    {
        if ( m_highlightsShown )
            shown = 0 != m_highlighted[ vertex ] ? 1.0f : 0.0f;
        GetHeatColour( shown > 1.0f ? 1.0f : shown, r, g, b );
    }
    // the surface of the stage encodes what the shader writes
    record[ ColourOffset ] = ToByte( MATH::SrgbToLinear( r ) );
    record[ ColourOffset + 1 ] = ToByte( MATH::SrgbToLinear( g ) );
    record[ ColourOffset + 2 ] = ToByte( MATH::SrgbToLinear( b ) );
    record[ ColourOffset + 3 ] = 255;
    ::memcpy( record + BlendIndexOffset, indices, Influences );
    ::memcpy( record + BlendWeightOffset, weights, sizeof( weights ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkinWeightDisplay::SetInfluences( UInt32 vertex, const UInt16* bones, const Float32* weights )
{GUCEF_TRACE;

    if ( vertex >= (UInt32) m_dirtyVertex.size() )
        return;
    const size_t at = (size_t) vertex * Influences;
    bool differs = false;
    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
        differs = differs || m_bones[ at + k ] != bones[ k ] || m_weights[ at + k ] != weights[ k ];
    if ( !differs )
        return;
    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
    {
        m_bones[ at + k ] = bones[ k ];
        m_weights[ at + k ] = weights[ k ];
    }
    MarkDirty( vertex );
}

/*-------------------------------------------------------------------------*/

const UInt16*
COgreNextSkinWeightDisplay::GetBones( UInt32 vertex ) const
{GUCEF_TRACE;

    return vertex < (UInt32) m_dirtyVertex.size() ? &m_bones[ (size_t) vertex * Influences ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const Float32*
COgreNextSkinWeightDisplay::GetWeights( UInt32 vertex ) const
{GUCEF_TRACE;

    return vertex < (UInt32) m_dirtyVertex.size() ? &m_weights[ (size_t) vertex * Influences ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextSkinWeightDisplay::GetShownWeight( UInt32 vertex ) const
{GUCEF_TRACE;

    if ( vertex >= GetVertexCount() )
        return 0.0f;
    const size_t at = (size_t) vertex * Influences;
    Float32 weight = 0.0f;
    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
        if ( m_weights[ at + k ] > 0.0f && m_bones[ at + k ] < m_shownBone.size() && 0 != m_shownBone[ m_bones[ at + k ] ] )
            weight += m_weights[ at + k ];
    return weight > 1.0f ? 1.0f : weight;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextSkinWeightDisplay::GetHeat( UInt32 vertex ) const
{GUCEF_TRACE;

    if ( vertex >= (UInt32) m_highlighted.size() )
        return 0.0f;
    if ( m_highlightsShown )
        return 0 != m_highlighted[ vertex ] ? 1.0f : 0.0f;
    return GetShownWeight( vertex );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkinWeightDisplay::SetHighlighted( UInt32 vertex, bool highlighted )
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
COgreNextSkinWeightDisplay::IsHighlighted( UInt32 vertex ) const
{GUCEF_TRACE;

    return vertex < (UInt32) m_highlighted.size() && 0 != m_highlighted[ vertex ];
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkinWeightDisplay::SetSceneVertexHighlighted( UInt32 sceneVertex, bool highlighted )
{GUCEF_TRACE;

    if ( !m_bound || (size_t) sceneVertex + 1 >= m_sceneStart.size() )
        return;
    for ( UInt32 i=m_sceneStart[ sceneVertex ]; i<m_sceneStart[ sceneVertex + 1 ]; ++i )
        SetHighlighted( m_sceneVertices[ i ], highlighted );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkinWeightDisplay::ClearHighlights( void )
{GUCEF_TRACE;

    for ( UInt32 v=0; v<(UInt32) m_highlighted.size() && m_highlightedCount > 0; ++v )
        SetHighlighted( v, false );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSkinWeightDisplay::GetHighlightedCount( void ) const
{GUCEF_TRACE;

    return m_highlightedCount;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkinWeightDisplay::SetHighlightsShown( bool shown )
{GUCEF_TRACE;

    if ( shown == m_highlightsShown )
        return;
    m_highlightsShown = shown;
    MarkAllDirty();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkinWeightDisplay::AreHighlightsShown( void ) const
{GUCEF_TRACE;

    return m_highlightsShown;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkinWeightDisplay::FindNearestVertex( Float32 x, Float32 y, Float32 z, UInt32& vertex ) const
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
COgreNextSkinWeightDisplay::SetShownBones( const CORE::CString::StringVector& names )
{GUCEF_TRACE;

    m_shownNames = names;
    if ( !IsAttached() )
        return;
    GUCEF::vector< UInt8 > shown( m_boneNames.size(), 0 );
    for ( size_t i=0; i<names.size(); ++i )
        for ( size_t b=0; b<m_boneNames.size(); ++b )
            if ( m_boneNames[ b ] == names[ i ] )
                shown[ b ] = 1;
    if ( shown == m_shownBone )
        return;
    m_shownBone = shown;
    MarkAllDirty();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
COgreNextSkinWeightDisplay::GetShownBones( void ) const
{GUCEF_TRACE;

    return m_shownNames;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSkinWeightDisplay::Flush( void )
{GUCEF_TRACE;

    if ( 0 == m_dirtyCount || !IsAttached() )
        return 0;
    // the range of every set of vertices that changed
    for ( size_t s=0; s<m_setDirty.size(); ++s )
        m_setDirty[ s ] = 0;
    for ( UInt32 i=0; i<m_dirtyCount; ++i )
    {
        const UInt32 v = m_dirtyList[ i ];
        const UInt32 set = GetSetOf( v );
        const UInt32 local = v - m_setFirst[ set ];
        if ( 0 == m_setDirty[ set ] )
        {
            m_setDirty[ set ] = 1;
            m_setDirtyFirst[ set ] = local;
            m_setDirtyLast[ set ] = local;
        }
        else
        if ( local < m_setDirtyFirst[ set ] )
            m_setDirtyFirst[ set ] = local;
        else
        if ( local > m_setDirtyLast[ set ] )
            m_setDirtyLast[ set ] = local;
    }
    try
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
        for ( size_t s=0; s<m_setDirty.size(); ++s )
        {
            if ( 0 == m_setDirty[ s ] )
                continue;
            const UInt32 from = m_setDirtyFirst[ s ];
            const UInt32 length = m_setDirtyLast[ s ] - from + 1;
            for ( UInt32 local=0; local<length; ++local )
                WriteVertex( m_setFirst[ s ] + from + local, &m_upload[ (size_t) local * VertexStride ] );
            m_setBuffer[ s ]->upload( &m_upload[ 0 ], from, length );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSkinWeightDisplay: The skin weights cannot be written: " << e.getDescription() );
    }
    const UInt32 written = m_dirtyCount;
    for ( UInt32 i=0; i<m_dirtyCount; ++i )
        m_dirtyVertex[ m_dirtyList[ i ] ] = 0;
    m_dirtyCount = 0;
    return written;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkinWeightDisplay::BindScene( const ASSETCONVERTER::CAssetScene& scene, UInt32 mesh, UInt32 skin, CORE::CString& problem )
{GUCEF_TRACE;

    m_bound = false;
    if ( !IsAttached() || mesh >= (UInt32) scene.meshes.size() || skin >= (UInt32) scene.skins.size() )
    {
        problem = "the scene does not have the mesh that is shown";
        return false;
    }
    // the joints of the skin to the bones by name
    const ASSETCONVERTER::CAssetSkin& source = scene.skins[ skin ];
    m_jointBones.assign( source.joints.size(), 0 );
    for ( size_t j=0; j<source.joints.size(); ++j )
    {
        bool found = false;
        if ( source.joints[ j ] < scene.nodes.size() )
        {
            const CORE::CString& name = scene.nodes[ source.joints[ j ] ].name;
            for ( size_t b=0; b<m_boneNames.size() && !found; ++b )
            {
                if ( m_boneNames[ b ] == name )
                {
                    m_jointBones[ j ] = (UInt16) b;
                    found = true;
                }
            }
        }
        if ( !found && j < m_boneNames.size() )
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
    GUCEF::vector< UInt32 > sceneOf( displayCount, NoVertex );
    GUCEF::vector< UInt8 > used( meshSource.subMeshes.size(), 0 );
    GUCEF::map< CPositionKey, UInt32 > byPosition;
    for ( size_t set=0; set<m_setFirst.size(); ++set )
    {
        UInt32 offset = 0;
        while ( offset < m_setCount[ set ] )
        {
            const UInt32 at = m_setFirst[ set ] + offset;
            bool found = false;
            for ( size_t s=0; s<meshSource.subMeshes.size() && !found; ++s )
            {
                const ASSETCONVERTER::CAssetSubMesh& subMesh = meshSource.subMeshes[ s ];
                const UInt32 count = subMesh.GetVertexCount();
                if ( 0 != used[ s ] || 0 == count || count > m_setCount[ set ] - offset )
                    continue;
                if ( 0 != ::memcmp( &subMesh.positions[ 0 ], &m_positions[ (size_t) at * 3 ], (size_t) count * 3 * sizeof( Float32 ) ) )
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
        for ( ; offset<m_setCount[ set ]; ++offset )
        {
            if ( byPosition.empty() )
            {
                for ( size_t s=0; s<meshSource.subMeshes.size(); ++s )
                    for ( UInt32 v=0; v<meshSource.subMeshes[ s ].GetVertexCount(); ++v )
                        byPosition[ CPositionKey( &meshSource.subMeshes[ s ].positions[ (size_t) v * 3 ] ) ] = starts[ s ] + v;
            }
            const UInt32 at = m_setFirst[ set ] + offset;
            GUCEF::map< CPositionKey, UInt32 >::const_iterator i = byPosition.find( CPositionKey( &m_positions[ (size_t) at * 3 ] ) );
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
COgreNextSkinWeightDisplay::IsBound( void ) const
{GUCEF_TRACE;

    return m_bound;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkinWeightDisplay::SetSceneVertex( UInt32 sceneVertex, const UInt16* joints, const Float32* weights )
{GUCEF_TRACE;

    if ( !m_bound || (size_t) sceneVertex + 1 >= m_sceneStart.size() )
        return;
    UInt16 bones[ Influences ];
    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
        bones[ k ] = weights[ k ] > 0.0f && joints[ k ] < m_jointBones.size() ? m_jointBones[ joints[ k ] ] : 0;
    for ( UInt32 i=m_sceneStart[ sceneVertex ]; i<m_sceneStart[ sceneVertex + 1 ]; ++i )
        SetInfluences( m_sceneVertices[ i ], bones, weights );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkinWeightDisplay::ReadSceneVertex( const ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 vertex, UInt16* bones, Float32* weights ) const
{GUCEF_TRACE;

    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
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
        for ( UInt32 k=0; k<(UInt32) Influences; ++k )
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
    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
        sum += weights[ k ];
    if ( sum > 0.0f && ( sum < 0.999999f || sum > 1.000001f ) )
        for ( UInt32 k=0; k<(UInt32) Influences; ++k )
            weights[ k ] /= sum;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSkinWeightDisplay::SyncFromScene( const ASSETCONVERTER::CAssetScene& scene )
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

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
