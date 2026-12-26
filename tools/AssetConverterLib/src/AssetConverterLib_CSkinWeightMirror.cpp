/*
 *  AssetConverterLib: mirrors the skin weights of one side of a rig onto the other by the positions of the vertices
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetConverterLib_CSkinWeightMirror.h"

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

typedef GUCEF::vector< UInt32 > TUInt32List;
typedef GUCEF::vector< Float64 > TFloat64List;
typedef GUCEF::map< CORE::CString, UInt32 > TNameIndexMap;

bool
HasInfluences( const CAssetSubMesh& subMesh )
{
    const size_t count = (size_t) subMesh.GetVertexCount() * subMesh.m_influencesPerVertex;
    return subMesh.IsSkinned() && count > 0 && subMesh.m_joints.size() >= count && subMesh.m_weights.size() >= count;
}

/** The weights of one vertex, gathered per joint; kept between vertices so it allocates only once */
struct SVertexWeights
{
    TFloat64List weights;       /**< per joint of the skin */
    TUInt32List touched;

    void Add( UInt32 joint, Float64 weight )
    {
        if ( weight <= 0.0 )
            return;
        if ( 0.0 == weights[ joint ] )
            touched.push_back( joint );
        weights[ joint ] += weight;
    }

    void Reset( void )
    {
        for ( size_t i=0; i<touched.size(); ++i )
            weights[ touched[ i ] ] = 0.0;
        touched.clear();
    }
};

/**
 *  The strongest 'maxInfluences' joints, normalised (ties: the lower joint). A joint and its partner of equal weight
 *  are taken together or not at all, so that a symmetric vertex stays symmetric. Appends to joints and weights.
 */
UInt32
PickStrongest( SVertexWeights& vertex, const TUInt32List& partners, UInt32 maxInfluences, TUInt32List& joints, TFloat64List& weights )
{
    const size_t first = joints.size();
    Float64 sum = 0.0;
    while ( joints.size() - first < maxInfluences )
    {
        Int32 best = -1;
        for ( size_t t=0; t<vertex.touched.size(); ++t )
        {
            const UInt32 joint = vertex.touched[ t ];
            const Float64 w = vertex.weights[ joint ];
            if ( w > 0.0 && ( best < 0 || w > vertex.weights[ best ] || ( w == vertex.weights[ best ] && joint < (UInt32) best ) ) )
                best = (Int32) joint;
        }
        if ( best < 0 )
            break;
        const UInt32 partner = partners[ best ];
        const Float64 w = vertex.weights[ best ];
        const bool pair = maxInfluences > 1 && partner != (UInt32) best && vertex.weights[ partner ] == w;
        vertex.weights[ best ] = -1.0;      // taken
        if ( pair )
        {
            vertex.weights[ partner ] = -1.0;
            if ( joints.size() - first + 2 > maxInfluences )
                continue;
            joints.push_back( (UInt32) best );
            weights.push_back( w );
            joints.push_back( partner );
            weights.push_back( w );
            sum += 2.0 * w;
        }
        else
        {
            joints.push_back( (UInt32) best );
            weights.push_back( w );
            sum += w;
        }
    }
    for ( size_t i=first; i<weights.size(); ++i )
        weights[ i ] /= sum;
    return (UInt32) ( joints.size() - first );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/


CSkinWeightMirror::SSettings::SSettings( void )
    : tolerance( 0.0 )
    , planeBand( 0.0 )
    , maxInfluences( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CSkinWeightMirror::SStatistics::SStatistics( void )
    : mirroredCount( 0 )
    , symmetrisedCount( 0 )
    , unmatchedSourceCount( 0 )
    , unmatchedTargetCount( 0 )
    , tolerance( 0.0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CSkinWeightMirror::CSkinWeightMirror( void )
    : m_transfer()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CSkinWeightMirror::GetSkinnedMeshes( const CAssetScene& scene, Int32 skin, TUInt32Vector& meshes )
{GUCEF_TRACE;

    meshes.clear();
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        const CAssetNode& node = scene.m_nodes[ n ];
        if ( node.skin != skin || node.mesh < 0 || (size_t) node.mesh >= scene.m_meshes.size() )
            continue;
        bool seen = false;
        for ( size_t i=0; i<meshes.size() && !seen; ++i )
            seen = meshes[ i ] == (UInt32) node.mesh;
        if ( !seen )
            meshes.push_back( (UInt32) node.mesh );
    }
}

/*-------------------------------------------------------------------------*/

Float64
CSkinWeightMirror::GetDefaultTolerance( const CAssetScene& scene, Int32 skin )
{GUCEF_TRACE;

    TUInt32Vector meshes;
    GetSkinnedMeshes( scene, skin, meshes );
    Float64 lo[ 3 ] = { 0.0, 0.0, 0.0 }, hi[ 3 ] = { 0.0, 0.0, 0.0 };
    bool any = false;
    const CSkinWeightTransfer::TMatrix identity = CSkinWeightTransfer::TMatrix::Identity();
    for ( size_t m=0; m<meshes.size(); ++m )
    {
        const CAssetMesh& mesh = scene.m_meshes[ meshes[ m ] ];
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            Float64 subLo[ 3 ], subHi[ 3 ];
            if ( !CSkinWeightTransfer::GetBounds( mesh.subMeshes[ s ], identity, subLo, subHi ) )
                continue;
            for ( UInt32 i=0; i<3; ++i )
            {
                if ( !any || subLo[ i ] < lo[ i ] ) lo[ i ] = subLo[ i ];
                if ( !any || subHi[ i ] > hi[ i ] ) hi[ i ] = subHi[ i ];
            }
            any = true;
        }
    }
    Float64 diagonal = 0.0;
    for ( UInt32 i=0; i<3; ++i )
        diagonal += ( hi[ i ] - lo[ i ] ) * ( hi[ i ] - lo[ i ] );
    return diagonal > 0.0 ? 0.005 * sqrt( diagonal ) : 0.001;
}

/*-------------------------------------------------------------------------*/

Float64
CSkinWeightMirror::GetPlaneBand( const SSettings& settings, Float64 tolerance )
{GUCEF_TRACE;

    return settings.planeBand > 0.0 ? settings.planeBand : tolerance / 50.0;
}

/*-------------------------------------------------------------------------*/

bool
CSkinWeightMirror::Mirror( const CAssetScene& scene, Int32 skin, const CRigMirrorPlane& plane, Int32 sourceSide,
                           const TUInt32Vector& sources, const TUInt32Vector& partners, const CORE::CString::StringVector& jointNames,
                           const SSettings& settings, TWeightSetVector& result, SStatistics& statistics, CORE::CString& problem )
{GUCEF_TRACE;

    result.clear();
    statistics = SStatistics();
    m_transfer.Clear();
    if ( skin < 0 || (size_t) skin >= scene.m_skins.size() )
    {
        problem = "the scene has no skin " + CORE::Int32ToString( skin );
        return false;
    }
    const UInt32 jointCount = (UInt32) scene.m_skins[ skin ].joints.size();
    if ( 0 == jointCount || jointNames.size() != jointCount || partners.size() != jointCount || 0 == sourceSide || plane.axis > 2 )
    {
        problem = "the mirror needs a name and a partner for every joint of the skin, and a side";
        return false;
    }
    TNameIndexMap jointOfName;
    CORE::CString::StringVector mirroredNames;
    for ( UInt32 j=0; j<jointCount; ++j )
    {
        if ( partners[ j ] >= jointCount || partners[ partners[ j ] ] != j )
        {
            problem = "the partners of the joints do not come in pairs";
            return false;
        }
        if ( !jointOfName.insert( TNameIndexMap::value_type( jointNames[ j ], j ) ).second )
        {
            problem = "two joints are named \"" + jointNames[ j ] + "\"";
            return false;
        }
        mirroredNames.push_back( jointNames[ partners[ j ] ] );
    }
    GUCEF::vector< UInt8 > isSource( jointCount, 0 );
    GUCEF::vector< UInt8 > isDestination( jointCount, 0 );
    for ( size_t i=0; i<sources.size(); ++i )
    {
        if ( sources[ i ] >= jointCount )
        {
            problem = "a source joint is not a joint of the skin";
            return false;
        }
        if ( partners[ sources[ i ] ] != sources[ i ] )
        {
            isSource[ sources[ i ] ] = 1;
            isDestination[ partners[ sources[ i ] ] ] = 1;
        }
    }

    const Float64 tolerance = settings.tolerance > 0.0 ? settings.tolerance : GetDefaultTolerance( scene, skin );
    const Float64 band = GetPlaneBand( settings, tolerance );
    statistics.tolerance = tolerance;

    // the mirror surfaces: every submesh of the skin, its joints already replaced by their partners
    TUInt32Vector meshes;
    GetSkinnedMeshes( scene, skin, meshes );
    UInt32 surfaces = 0;
    UInt32 width = 4;
    for ( size_t m=0; m<meshes.size(); ++m )
    {
        const CAssetMesh& mesh = scene.m_meshes[ meshes[ m ] ];
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
            if ( !HasInfluences( subMesh ) || subMesh.m_indices.size() < 3 )
                continue;
            if ( !m_transfer.AddSourceSubMesh( subMesh, mirroredNames, CSkinWeightTransfer::TMatrix::Identity(), problem ) )
                return false;
            if ( subMesh.m_influencesPerVertex > width )
                width = subMesh.m_influencesPerVertex;
            ++surfaces;
        }
    }
    if ( 0 == surfaces )
    {
        problem = "no submesh of the skin has influences and triangles";
        return false;
    }
    if ( !m_transfer.Build( problem ) )
        return false;

    CSkinWeightTransfer::SSettings transferSettings;
    transferSettings.maxDistance = tolerance;
    transferSettings.maxInfluences = width;
    transferSettings.minWeight = 0.00001;
    transferSettings.capturePositions = false;
    const CRigMirrorPlane::TMatrix reflection = plane.GetReflection();

    SVertexWeights gathered;
    gathered.weights.assign( jointCount, 0.0 );
    gathered.touched.reserve( jointCount );
    for ( size_t m=0; m<meshes.size(); ++m )
    {
        const CAssetMesh& mesh = scene.m_meshes[ meshes[ m ] ];
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
            if ( !HasInfluences( subMesh ) )
                continue;
            CRigEditWeightSet matched;
            CSkinWeightTransfer::SStatistics transferStatistics;
            if ( !m_transfer.Transfer( subMesh, meshes[ m ], (UInt32) s, reflection, transferSettings, matched, transferStatistics, problem ) )
                return false;
            TUInt32Vector tableJoint( matched.boneTable.size(), 0 );
            for ( size_t b=0; b<matched.boneTable.size(); ++b )
                tableJoint[ b ] = jointOfName[ matched.boneTable[ b ] ];

            const UInt32 influences = subMesh.m_influencesPerVertex;
            const UInt32 maxInfluences = settings.maxInfluences > 0 ? settings.maxInfluences : ( influences > 4 ? influences : 4 );
            TUInt32Vector vertices;
            TUInt32List pickedJoints;
            TFloat64List pickedWeights;
            TUInt32Vector firsts;
            UInt32 widest = 0;
            size_t row = 0;
            const UInt32 vertexCount = subMesh.GetVertexCount();
            for ( UInt32 v=0; v<vertexCount; ++v )
            {
                while ( row < matched.vertices.size() && matched.vertices[ row ] < v )
                    ++row;
                const bool isMatched = row < matched.vertices.size() && matched.vertices[ row ] == v;
                bool onSource = false;
                bool onDestination = false;
                for ( UInt32 k=0; k<influences; ++k )
                {
                    const size_t i = (size_t) v * influences + k;
                    if ( subMesh.m_weights[ i ] <= 0.0f || subMesh.m_joints[ i ] >= jointCount )
                        continue;
                    onSource = onSource || 0 != isSource[ subMesh.m_joints[ i ] ];
                    onDestination = onDestination || 0 != isDestination[ subMesh.m_joints[ i ] ];
                }
                const Float64 distance = plane.GetSignedDistance( &subMesh.m_positions[ (size_t) v * 3 ] );
                if ( distance <= band && distance >= -band )
                {
                    if ( !onSource && !onDestination )
                        continue;
                    for ( UInt32 k=0; k<influences; ++k )
                    {
                        const size_t i = (size_t) v * influences + k;
                        if ( subMesh.m_weights[ i ] <= 0.0f || subMesh.m_joints[ i ] >= jointCount )
                            continue;
                        gathered.Add( subMesh.m_joints[ i ], 0.5 * subMesh.m_weights[ i ] );
                        gathered.Add( partners[ subMesh.m_joints[ i ] ], 0.5 * subMesh.m_weights[ i ] );
                    }
                    ++statistics.symmetrisedCount;
                }
                else
                if ( distance * sourceSide > 0.0 )
                {
                    if ( onSource && !isMatched )
                        ++statistics.unmatchedSourceCount;
                    continue;
                }
                else
                {
                    if ( !isMatched )
                    {
                        if ( onDestination )
                            ++statistics.unmatchedTargetCount;
                        continue;
                    }
                    bool reaches = false;
                    for ( UInt32 k=0; k<matched.influences; ++k )
                    {
                        const size_t i = row * matched.influences + k;
                        if ( matched.weights[ i ] <= 0.0f )
                            continue;
                        const UInt32 joint = tableJoint[ matched.joints[ i ] ];
                        reaches = reaches || 0 != isDestination[ joint ];
                        gathered.Add( joint, matched.weights[ i ] );
                    }
                    if ( !reaches && !onDestination )
                    {
                        gathered.Reset();
                        continue;
                    }
                    ++statistics.mirroredCount;
                }
                firsts.push_back( (UInt32) pickedJoints.size() );
                const UInt32 picked = PickStrongest( gathered, partners, maxInfluences, pickedJoints, pickedWeights );
                gathered.Reset();
                if ( picked > widest )
                    widest = picked;
                vertices.push_back( v );
            }
            if ( vertices.empty() || 0 == widest )
                continue;

            CRigEditWeightSet set;
            set.mesh = meshes[ m ];
            set.subMesh = (UInt32) s;
            set.influences = widest;
            set.vertices = vertices;
            GUCEF::vector< Int32 > tableOf( jointCount, -1 );
            firsts.push_back( (UInt32) pickedJoints.size() );
            for ( size_t i=0; i<vertices.size(); ++i )
            {
                for ( UInt32 k=0; k<widest; ++k )
                {
                    const size_t at = (size_t) firsts[ i ] + k;
                    if ( at >= firsts[ i+1 ] )
                    {
                        set.joints.push_back( 0 );
                        set.weights.push_back( 0.0f );
                        continue;
                    }
                    const UInt32 joint = pickedJoints[ at ];
                    if ( tableOf[ joint ] < 0 )
                    {
                        tableOf[ joint ] = (Int32) set.boneTable.size();
                        set.boneTable.push_back( jointNames[ joint ] );
                    }
                    set.joints.push_back( (UInt16) tableOf[ joint ] );
                    set.weights.push_back( (Float32) pickedWeights[ at ] );
                }
            }
            result.push_back( set );
        }
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "CSkinWeightMirror: " ) << statistics.mirroredCount << " vertices mirrored, "
        << statistics.symmetrisedCount << " made symmetric, without a mirror: " << statistics.unmatchedSourceCount << " of the source side and "
        << statistics.unmatchedTargetCount << " of the other (tolerance " << tolerance << ")" );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
