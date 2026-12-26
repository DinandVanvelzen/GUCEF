/*
 *  AssetConverterLib: from where a mesh is looked at, in the poses it is shown in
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

#include <algorithm>
#include <math.h>

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H
#include "AssetConverterLib_CNodeAnimationSampler.h"
#define ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H
#endif /* ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#include "AssetConverterLib_CMeshViewSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CMeshViewSet::TVector3 TVector3;

const Float32 Pi = 3.14159265f;

/** The degrees between rings on average, and how much closer they are at the lowest elevation */
const Float32 RingDistance = 7.5f;
const Float32 RingPower = 1.5f;

/** The directions of a ring at the horizon */
const UInt32 DirectionsPerRing = 24;

/** Whether the matrix keeps angles: the columns are at right angles and equally long */
bool
IsConformal( const TVector3 columns[ 3 ] )
{GUCEF_TRACE;

    const Float32 size = columns[ 0 ].Dot( columns[ 0 ] );
    for ( UInt32 c=0; c<3; ++c )
        if ( fabsf( columns[ c ].Dot( columns[ c ] ) - size ) > 1.0e-3f * size || fabsf( columns[ c ].Dot( columns[ ( c + 1 ) % 3 ] ) ) > 1.0e-3f * size )
            return false;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMeshViewSet::CMeshViewSet( void )
    : m_mesh( GUCEF_NULL )
    , m_poses()
    , m_directions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMeshViewSet::~CMeshViewSet()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CAssetMesh&
CMeshViewSet::GetPose( UInt32 pose ) const
{GUCEF_TRACE;

    return pose < m_poses.size() ? m_poses[ pose ] : *m_mesh;
}

/*-------------------------------------------------------------------------*/

void
CMeshViewSet::GetDirections( Float32 lowestElevation, TVector3Vector& directions )
{GUCEF_TRACE;

    directions.clear();
    const Float32 lowest = std::max( -90.0f, std::min( 90.0f, lowestElevation ) );
    const UInt32 rings = std::max( 1u, (UInt32) ceilf( ( 90.0f - lowest ) / RingDistance ) );
    for ( UInt32 r=0; r<=rings; ++r )
    {
        const Float32 elevation = ( lowest + ( 90.0f - lowest ) * powf( (Float32) r / (Float32) rings, RingPower ) ) * Pi / 180.0f;
        const UInt32 count = std::max( 1u, (UInt32) ( (Float32) DirectionsPerRing * cosf( elevation ) + 0.5f ) );
        for ( UInt32 a=0; a<count; ++a )
        {
            // every other ring is turned by half a step
            const Float32 turn = 2.0f * Pi * ( (Float32) a + ( 0 == r % 2 ? 0.0f : 0.5f ) ) / (Float32) count;
            directions.push_back( TVector3( cosf( elevation ) * cosf( turn ), sinf( elevation ), cosf( elevation ) * sinf( turn ) ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshViewSet::AddPose( const CAssetScene& scene, UInt32 skinIndex, Int32 animation, Float32 time )
{GUCEF_TRACE;

    // the matrices of the joints with the nodes where the clip has them
    const CAssetSkin& skin = scene.m_skins[ skinIndex ];
    GUCEF::vector< MATH::TFloat32Matrix4D > locals( scene.m_nodes.size() );
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        locals[ n ] = CSceneMath::ToMatrix( animation >= 0 ? CNodeAnimationSampler( scene, scene.m_animations[ (size_t) animation ], (UInt32) n ).Sample( time ) : scene.m_nodes[ n ].transform );
    GUCEF::vector< MATH::TFloat32Matrix4D > matrices( skin.joints.size() );
    for ( size_t j=0; j<skin.joints.size(); ++j )
    {
        if ( j < skin.inverseBindMatrices.size() )
            matrices[ j ] = skin.inverseBindMatrices[ j ];
        Int32 node = (Int32) skin.joints[ j ];
        for ( size_t step=0; node >= 0 && (size_t) node < scene.m_nodes.size() && step<scene.m_nodes.size(); ++step )
        {
            matrices[ j ] = CSceneMath::Multiply( locals[ (size_t) node ], matrices[ j ] );
            node = scene.m_nodes[ (size_t) node ].parent;
        }
    }

    m_poses.push_back( CAssetMesh() );
    CAssetMesh& pose = m_poses.back();
    for ( size_t s=0; s<m_mesh->subMeshes.size(); ++s )
    {
        const CAssetSubMesh& from = m_mesh->subMeshes[ s ];
        pose.subMeshes.push_back( CAssetSubMesh() );
        CAssetSubMesh& to = pose.subMeshes.back();
        to.m_indices = from.m_indices;
        to.m_materialIndex = from.m_materialIndex;
        to.m_hiddenBy = from.m_hiddenBy;
        to.m_positions = from.m_positions;
        const UInt32 influences = from.m_influencesPerVertex;
        if ( 0 == influences )
            continue;
        const size_t vertexCount = std::min( from.m_positions.size() / 3, std::min( from.m_joints.size(), from.m_weights.size() ) / influences );
        for ( size_t v=0; v<vertexCount; ++v )
        {
            const Float32* const p = &from.m_positions[ v*3 ];
            Float32 sum[ 3 ] = { 0.0f, 0.0f, 0.0f }, weights = 0.0f;
            for ( UInt32 i=0; i<influences; ++i )
            {
                const UInt32 joint = from.m_joints[ v*influences+i ];
                const Float32 weight = from.m_weights[ v*influences+i ];
                if ( !( weight > 0.0f ) || joint >= matrices.size() )
                    continue;
                const MATH::TFloat32Matrix4D& m = matrices[ joint ];
                for ( UInt32 c=0; c<3; ++c )
                    sum[ c ] += weight * ( m( c, 0 ) * p[ 0 ] + m( c, 1 ) * p[ 1 ] + m( c, 2 ) * p[ 2 ] + m( c, 3 ) );
                weights += weight;
            }
            for ( UInt32 c=0; c<3 && weights > 0.0f; ++c )
                to.m_positions[ v*3+c ] = sum[ c ] / weights;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CMeshViewSet::Build( const CAssetScene& scene, UInt32 mesh, Float32 lowestElevation )
{GUCEF_TRACE;

    m_mesh = GUCEF_NULL;
    m_poses.clear();
    m_directions.clear();
    if ( mesh >= scene.m_meshes.size() )
        return false;
    m_mesh = &scene.m_meshes[ mesh ];
    TVector3Vector directions;
    GetDirections( lowestElevation, directions );

    // a skin gives the vertices their place, not the node
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        const CAssetNode& node = scene.m_nodes[ n ];
        if ( node.mesh != (Int32) mesh || node.skin < 0 || (size_t) node.skin >= scene.m_skins.size() )
            continue;
        AddPose( scene, (UInt32) node.skin, -1, 0.0f );
        const UInt32 poses = scene.m_animations.empty() ? 0 : MostClipPoses;
        for ( UInt32 p=0; p<poses; ++p )
        {
            // at times that are spread over the clips and through each
            const Float32 place = ( (Float32) p + 0.5f ) / (Float32) poses * (Float32) scene.m_animations.size();
            const Int32 clip = std::min( (Int32) place, (Int32) scene.m_animations.size() - 1 );
            const Float32 part = scene.m_animations.size() < MostClipPoses ? place - (Float32) clip : 0.5f;
            AddPose( scene, (UInt32) node.skin, clip, part * scene.m_animations[ (size_t) clip ].GetDuration() );
        }
        m_directions.assign( m_poses.size(), directions );
        return true;
    }

    m_directions.push_back( TVector3Vector() );
    GUCEF::vector< TVector3 > known;    // per place its vertical axis, and the columns of a matrix that does not keep angles
    UInt32 places = 0;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        if ( scene.m_nodes[ n ].mesh != (Int32) mesh )
            continue;
        const MATH::TFloat32Matrix4D world = scene.GetWorldMatrix( (UInt32) n );
        const MATH::TFloat32Matrix4D inverse = CSceneMath::Inverse( world );
        TVector3 up( inverse( 0, 1 ), inverse( 1, 1 ), inverse( 2, 1 ) );
        if ( !up.IsFinite() || !up.TryNormalize( up, 1.0e-20f ) )
            continue;   // scaled to nothing
        TVector3 columns[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
            columns[ c ] = TVector3( world( 0, c ), world( 1, c ), world( 2, c ) );
        const bool isConformal = IsConformal( columns );
        const Float32 scale = isConformal ? 0.0f : 1.0f / std::max( columns[ 0 ].GetLength(), std::max( columns[ 1 ].GetLength(), columns[ 2 ].GetLength() ) );
        bool isKnown = false;
        for ( size_t k=0; k<known.size() && !isKnown; k+=4 )
        {
            isKnown = ( known[ k ] - up ).GetLength() < 1.0e-3f;
            for ( UInt32 c=0; c<3 && isKnown; ++c )
                isKnown = ( known[ k+1+c ] - columns[ c ] * scale ).GetLength() < 1.0e-3f;
        }
        if ( isKnown )
            continue;
        if ( ++places > MostPlaces )
            return false;
        known.push_back( up );
        for ( UInt32 c=0; c<3; ++c )
            known.push_back( columns[ c ] * scale );
        for ( size_t d=0; d<directions.size(); ++d )
        {
            const TVector3& w = directions[ d ];
            TVector3 local( inverse( 0, 0 ) * w.x + inverse( 0, 1 ) * w.y + inverse( 0, 2 ) * w.z, inverse( 1, 0 ) * w.x + inverse( 1, 1 ) * w.y + inverse( 1, 2 ) * w.z,
                            inverse( 2, 0 ) * w.x + inverse( 2, 1 ) * w.y + inverse( 2, 2 ) * w.z );
            if ( local.TryNormalize( local, 1.0e-20f ) )
                m_directions[ 0 ].push_back( local );
        }
    }
    return places > 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
