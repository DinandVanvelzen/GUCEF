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

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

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

UInt32
NextDisplaySerial( void )
{
    static UInt32 serial = 0;
    return ++serial;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextSkinWeightDisplay::COgreNextSkinWeightDisplay( void )
    : CStageSkinWeightDisplay()
    , m_sceneManager( GUCEF_NULL )
    , m_node( GUCEF_NULL )
    , m_item( GUCEF_NULL )
    , m_boneMatrices()
    , m_mesh()
    , m_setBuffer()
    , m_upload()
    , m_dominantColours( false )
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
    SetShownBones( CORE::CString::StringVector( GetShownBones() ) );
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
    CORE::CString::StringVector boneNames;
    for ( UInt32 b=0; b<boneCount; ++b )
        boneNames.push_back( CORE::CString( bones[ b ].name.c_str() ) );

    // what the vertices hold, per sub mesh
    const UInt32 subMeshCount = (UInt32) sourceMesh->getNumSubMeshes();
    GUCEF::vector< SSubMeshGeometry > geometry( subMeshCount );
    GUCEF::vector< CStageBoneAssignments > assignments( subMeshCount );
    bool anySkin = false;
    for ( UInt32 i=0; i<subMeshCount; ++i )
    {
        if ( !COgreNextMeshInspector::ReadSubMesh( sourceMesh, i, geometry[ i ] ) || 0 == geometry[ i ].vertexCount )
        {
            problem = "the geometry of the sub mesh " + CORE::UInt32ToString( i ) + " cannot be read";
            return false;
        }
        anySkin = COgreNextMeshInspector::ReadBoneAssignments( sourceMesh, i, assignments[ i ] ) || anySkin;
    }
    if ( !anySkin )
    {
        problem = "the model has no skin weights";
        return false;
    }

    SetBoneNames( boneNames );
    UInt32 maxCount = 0;
    for ( UInt32 i=0; i<subMeshCount; ++i )
    {
        const SSubMeshGeometry& sub = geometry[ i ];
        const UInt32 first = AddVertexRange( &sub.positions[ 0 ], sub.vertexCount );
        maxCount = sub.vertexCount > maxCount ? sub.vertexCount : maxCount;

        const CStageBoneAssignments& skin = assignments[ i ];
        for ( UInt32 v=0; v<sub.vertexCount && v<skin.GetVertexCount(); ++v )
            for ( UInt32 k=0; k<skin.GetInfluencesPerVertex(); ++k )
                AddInfluence( first + v, skin.GetJoint( v, k ), skin.GetWeight( v, k ) );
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
    m_upload.clear();
    ClearVertices();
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
        rgba[ c ] = MATH::NormalizedToByte( MATH::LinearToSrgb( (Float32) rgba[ c ] / 255.0f ) );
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

    UInt16 bones[ Influences ];
    Float32 weights[ Influences ];
    const UInt32 strongest = GetDrawnInfluences( vertex, bones, weights );
    Float32 r = 0.3f, g = 0.3f, b = 0.3f;
    if ( m_dominantColours )
    {
        if ( NoBone != strongest )
            GetBoneColour( strongest, r, g, b );
    }
    else
    {
        GetHeatColour( GetHeat( vertex ), r, g, b );
    }
    // the surface of the stage encodes what the shader writes
    record[ ColourOffset ] = MATH::NormalizedToByte( MATH::SrgbToLinear( r ) );
    record[ ColourOffset + 1 ] = MATH::NormalizedToByte( MATH::SrgbToLinear( g ) );
    record[ ColourOffset + 2 ] = MATH::NormalizedToByte( MATH::SrgbToLinear( b ) );
    record[ ColourOffset + 3 ] = 255;
    for ( UInt32 k=0; k<(UInt32) Influences; ++k )
        record[ BlendIndexOffset + k ] = (UInt8) bones[ k ];
    ::memcpy( record + BlendWeightOffset, weights, sizeof( weights ) );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSkinWeightDisplay::Flush( void )
{GUCEF_TRACE;

    if ( !IsAttached() || !FindDirtyRanges() )
        return 0;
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
    return ClearDirty();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
