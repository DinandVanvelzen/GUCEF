/*
 *  AssetConverterLib: checks of the rig and the skin weights of a scene, with the vertices found grouped into regions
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
#include <algorithm>

#ifndef GUCEF_CORE_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_ESSENTIALS_H
#endif /* GUCEF_CORE_ESSENTIALS_H ? */

#ifndef ASSETCONVERTERLIB_CSKINWEIGHTSOLVER_H
#include "AssetConverterLib_CSkinWeightSolver.h"
#define ASSETCONVERTERLIB_CSKINWEIGHTSOLVER_H
#endif /* ASSETCONVERTERLIB_CSKINWEIGHTSOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CBONENAMEMIRROR_H
#include "AssetConverterLib_CBoneNameMirror.h"
#define ASSETCONVERTERLIB_CBONENAMEMIRROR_H
#endif /* ASSETCONVERTERLIB_CBONENAMEMIRROR_H ? */

#include "AssetConverterLib_CRigQualityAnalyzer.h"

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

typedef CRigQualityAnalyzer::TUInt32Vector TUInt32Vector;
typedef GUCEF::vector< Float64 > TFloat64Vector;
typedef GUCEF::vector< Float32 > TFloat32Vector;
typedef GUCEF::vector< Int32 > TInt32Vector;

/** A submesh a skin deforms */
struct SUnit
{
    UInt32 mesh;
    UInt32 subMesh;
    UInt32 skinSlot;            /**< into the skins of the analysis */
    const CAssetSubMesh* data;
};
typedef GUCEF::vector< SUnit > TUnitVector;

/** The number of vertices beside a bone that its thickness needs */
const size_t MinThicknessSamples = 8;

/** A skin of the analysis: its bones as segments and the joints of the other side */
struct SSkinData
{
    Int32 skin;
    SSkinWeightProblem::TBoneVector bones;
    TInt32Vector partner;
    TInt32Vector parentJoint;
    TFloat64Vector thickness;   /**< of the body around every bone, empty when not measured */
};
typedef GUCEF::vector< SSkinData > TSkinDataVector;

Float64
Distance( const Float64* a, const Float64* b )
{
    const Float64 dx = a[ 0 ] - b[ 0 ], dy = a[ 1 ] - b[ 1 ], dz = a[ 2 ] - b[ 2 ];
    return sqrt( dx * dx + dy * dy + dz * dz );
}

Float64
SegmentDistance( const Float64* p, const Float64* a, const Float64* b )
{
    Float64 ab[ 3 ], ap[ 3 ];
    Float64 lengthSquared = 0.0, dot = 0.0;
    for ( UInt32 i=0; i<3; ++i )
    {
        ab[ i ] = b[ i ] - a[ i ];
        ap[ i ] = p[ i ] - a[ i ];
        lengthSquared += ab[ i ] * ab[ i ];
        dot += ab[ i ] * ap[ i ];
    }
    Float64 t = lengthSquared > 0.0 ? dot / lengthSquared : 0.0;
    if ( t < 0.0 ) t = 0.0;
    if ( t > 1.0 ) t = 1.0;
    Float64 q[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
        q[ i ] = a[ i ] + t * ab[ i ];
    return Distance( p, q );
}

/** True when the point lies beside the segment: its foot on the line is between the ends */
bool
IsBesideSegment( const Float64* p, const Float64* a, const Float64* b )
{
    Float64 lengthSquared = 0.0, dot = 0.0;
    for ( UInt32 i=0; i<3; ++i )
    {
        lengthSquared += ( b[ i ] - a[ i ] ) * ( b[ i ] - a[ i ] );
        dot += ( b[ i ] - a[ i ] ) * ( p[ i ] - a[ i ] );
    }
    return dot > 0.0 && dot < lengthSquared;
}

/** The nearest bone of a point; -1 without bones */
Int32
NearestBone( const SSkinData& skin, const Float64* p, Float64& distance )
{
    Int32 best = -1;
    distance = 0.0;
    for ( size_t b=0; b<skin.bones.size(); ++b )
    {
        const Float64 d = SegmentDistance( p, skin.bones[ b ].head, skin.bones[ b ].tail );
        if ( best < 0 || d < distance )
        {
            best = (Int32) b;
            distance = d;
        }
    }
    return best;
}

void
GetPosition( const CAssetSubMesh& subMesh, UInt32 vertex, Float64* p )
{
    p[ 0 ] = subMesh.m_positions[ vertex * 3 ];
    p[ 1 ] = subMesh.m_positions[ vertex * 3 + 1 ];
    p[ 2 ] = subMesh.m_positions[ vertex * 3 + 2 ];
}

/** The key of a quantised position: 21 bits per axis */
UInt64
CellKey( Int64 x, Int64 y, Int64 z )
{
    const Int64 bias = (Int64) 1 << 20;
    const UInt64 mask = ( (UInt64) 1 << 21 ) - 1;
    return ( ( (UInt64) ( x + bias ) & mask ) << 42 ) | ( ( (UInt64) ( y + bias ) & mask ) << 21 ) | ( (UInt64) ( z + bias ) & mask );
}

Int64
Quantise( Float64 value, Float64 cell )
{
    return (Int64) floor( value / cell );
}

/** Union find over the vertices of a submesh */
class CUnionFind
{
    public:

    explicit CUnionFind( UInt32 count ) : m_parent( count )
    {
        for ( UInt32 i=0; i<count; ++i )
            m_parent[ i ] = i;
    }

    UInt32 Find( UInt32 v )
    {
        while ( m_parent[ v ] != v )
        {
            m_parent[ v ] = m_parent[ m_parent[ v ] ];
            v = m_parent[ v ];
        }
        return v;
    }

    void Join( UInt32 a, UInt32 b )
    {
        a = Find( a );
        b = Find( b );
        if ( a != b )
            m_parent[ b ] = a;
    }

    private:

    TUInt32Vector m_parent;
};

bool
LargerRegion( const CRigQualityAnalyzer::SRegion& a, const CRigQualityAnalyzer::SRegion& b )
{
    return a.vertexCount > b.vertexCount;
}

/** Where a region lies in the bounds, in words, with the glTF conventions: +Y up, +Z front, +X the left of the model */
CORE::CString
DescribePlace( const CRigQualityAnalyzer::SRegion& region, const Float64* boundsMin, const Float64* boundsMax )
{
    static const char* const positiveNames[ 3 ] = { "left", "top", "front" };
    static const char* const negativeNames[ 3 ] = { "right", "bottom", "rear" };
    static const char* const axisNames[ 3 ] = { "X", "Y", "Z" };
    UInt32 axis = 0;
    Float64 best = -1.0;
    Float64 offset[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
    {
        const Float64 half = ( boundsMax[ i ] - boundsMin[ i ] ) * 0.5;
        offset[ i ] = half > 0.0 ? ( region.centroid[ i ] - ( boundsMin[ i ] + half ) ) / half : 0.0;
        if ( fabs( offset[ i ] ) > best )
        {
            best = fabs( offset[ i ] );
            axis = i;
        }
    }
    const bool positive = offset[ axis ] >= 0.0;
    const Float64 extent = boundsMax[ axis ] - boundsMin[ axis ];
    const Float64 span = extent > 0.0 ? ( region.boundsMax[ axis ] - region.boundsMin[ axis ] ) / extent : 0.0;
    const Float64 gap = extent > 0.0 ? ( positive ? boundsMax[ axis ] - region.boundsMax[ axis ] : region.boundsMin[ axis ] - boundsMin[ axis ] ) / extent : 1.0;
    CORE::CString text = positive ? positiveNames[ axis ] : negativeNames[ axis ];
    if ( best < 0.2 )
        text = "middle";
    text += gap <= 0.05 ? " end along " : " part along ";
    text += CORE::CString( positive ? "+" : "-" ) + axisNames[ axis ] + ", " + CORE::UInt32ToString( (UInt32) ( span * 100.0 + 0.5 ) ) + " % of length";
    return text;
}

/**
 *  The regions of the flagged vertices of the units: values below 0 are not flagged. 'weldCell' joins vertices at the same
 *  position. Adds every region to 'regions'; returns the number of flagged vertices
 */
UInt32
BuildRegions( const TUnitVector& units, const GUCEF::vector< TFloat32Vector >& values, const TSkinDataVector& skins,
              Float64 weldCell, const Float64* boundsMin, const Float64* boundsMax, CRigQualityAnalyzer::TRegionVector& regions )
{
    UInt32 flaggedTotal = 0;
    for ( size_t u=0; u<units.size(); ++u )
    {
        const SUnit& unit = units[ u ];
        const CAssetSubMesh& subMesh = *unit.data;
        const TFloat32Vector& value = values[ u ];
        const UInt32 vertexCount = subMesh.GetVertexCount();
        UInt32 flagged = 0;
        for ( UInt32 v=0; v<vertexCount; ++v )
            if ( value[ v ] >= 0.0f )
                ++flagged;
        if ( 0 == flagged )
            continue;
        flaggedTotal += flagged;
        CUnionFind sets( vertexCount );
        for ( size_t t=0; t+2<subMesh.m_indices.size(); t+=3 )
        {
            for ( UInt32 e=0; e<3; ++e )
            {
                const UInt32 a = subMesh.m_indices[ t + e ];
                const UInt32 b = subMesh.m_indices[ t + ( e + 1 ) % 3 ];
                if ( a < vertexCount && b < vertexCount && value[ a ] >= 0.0f && value[ b ] >= 0.0f )
                    sets.Join( a, b );
            }
        }
        GUCEF::map< UInt64, UInt32 > welded;
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            if ( value[ v ] < 0.0f )
                continue;
            Float64 p[ 3 ];
            GetPosition( subMesh, v, p );
            const UInt64 key = CellKey( Quantise( p[ 0 ], weldCell ), Quantise( p[ 1 ], weldCell ), Quantise( p[ 2 ], weldCell ) );
            GUCEF::map< UInt64, UInt32 >::iterator w = welded.find( key );
            if ( w == welded.end() )
                welded[ key ] = v;
            else
                sets.Join( (*w).second, v );
        }
        GUCEF::map< UInt32, UInt32 > regionOfRoot;
        const size_t first = regions.size();
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            if ( value[ v ] < 0.0f )
                continue;
            const UInt32 root = sets.Find( v );
            GUCEF::map< UInt32, UInt32 >::iterator r = regionOfRoot.find( root );
            UInt32 index = 0;
            if ( r == regionOfRoot.end() )
            {
                index = (UInt32) regions.size();
                regionOfRoot[ root ] = index;
                CRigQualityAnalyzer::SRegion region;
                region.mesh = unit.mesh;
                region.subMesh = unit.subMesh;
                for ( UInt32 i=0; i<3; ++i )
                {
                    region.boundsMin[ i ] = subMesh.m_positions[ v * 3 + i ];
                    region.boundsMax[ i ] = subMesh.m_positions[ v * 3 + i ];
                }
                regions.push_back( region );
            }
            else
            {
                index = (*r).second;
            }
            CRigQualityAnalyzer::SRegion& region = regions[ index ];
            Float64 p[ 3 ];
            GetPosition( subMesh, v, p );
            for ( UInt32 i=0; i<3; ++i )
            {
                region.centroid[ i ] += p[ i ];
                if ( p[ i ] < region.boundsMin[ i ] ) region.boundsMin[ i ] = p[ i ];
                if ( p[ i ] > region.boundsMax[ i ] ) region.boundsMax[ i ] = p[ i ];
            }
            if ( value[ v ] > region.worstValue )
                region.worstValue = value[ v ];
            region.vertices.push_back( v );
            ++region.vertexCount;
        }
        const SSkinData& skin = skins[ unit.skinSlot ];
        for ( size_t r=first; r<regions.size(); ++r )
        {
            CRigQualityAnalyzer::SRegion& region = regions[ r ];
            for ( UInt32 i=0; i<3; ++i )
                region.centroid[ i ] /= (Float64) region.vertexCount;
            const Int32 bone = NearestBone( skin, region.centroid, region.distanceToNearestBone );
            if ( bone >= 0 )
            {
                region.nearestBone = skin.bones[ bone ].name;
                if ( (size_t) bone < skin.thickness.size() )
                    region.thickness = skin.thickness[ bone ];
                Float64 furthest = -1.0;
                for ( size_t i=0; i<region.vertices.size(); ++i )
                {
                    Float64 p[ 3 ];
                    GetPosition( subMesh, region.vertices[ i ], p );
                    const Float64 d = Distance( p, skin.bones[ bone ].head );
                    if ( d > furthest )
                    {
                        furthest = d;
                        for ( UInt32 k=0; k<3; ++k )
                            region.farPoint[ k ] = p[ k ];
                    }
                }
            }
            region.relative = DescribePlace( region, boundsMin, boundsMax );
        }
    }
    return flaggedTotal;
}

/** Makes the finding of a check from its values; nothing when no vertex was flagged */
void
AddRegionFinding( CRigQualityAnalyzer::ECheck check, const char* severity, const TUnitVector& units,
                  const GUCEF::vector< TFloat32Vector >& values, const TSkinDataVector& skins, Float64 weldCell,
                  UInt32 maxRegions, CRigQualityAnalyzer::SResult& result )
{
    CRigQualityAnalyzer::SFinding finding;
    finding.check = check;
    finding.code = CRigQualityAnalyzer::GetCheckCode( check );
    finding.severity = severity;
    finding.vertexCount = BuildRegions( units, values, skins, weldCell, result.boundsMin, result.boundsMax, finding.regions );
    if ( 0 == finding.vertexCount )
        return;
    finding.regionCount = (UInt32) finding.regions.size();
    std::stable_sort( finding.regions.begin(), finding.regions.end(), LargerRegion );
    for ( size_t r=0; r<finding.regions.size(); ++r )
        if ( finding.regions[ r ].worstValue > finding.worstValue )
            finding.worstValue = finding.regions[ r ].worstValue;
    if ( finding.regions.size() > maxRegions )
        finding.regions.resize( maxRegions );
    CORE::CString::StringSet seen;
    for ( size_t r=0; r<finding.regions.size(); ++r )
    {
        const CORE::CString& bone = finding.regions[ r ].nearestBone;
        if ( !bone.IsNULLOrEmpty() && seen.insert( bone ).second )
            finding.bones.push_back( bone );
    }
    result.findings.push_back( finding );
}

/** The skins and the submeshes they deform; false with the reason when there is none */
bool
CollectUnits( const CAssetScene& scene, TSkinDataVector& skins, TUnitVector& units, CORE::CString& problem )
{
    GUCEF::map< Int32, UInt32 > slotOfSkin;
    CORE::CString::StringSet seen;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        const CAssetNode& node = scene.m_nodes[ n ];
        if ( node.mesh < 0 || node.skin < 0 || (size_t) node.mesh >= scene.m_meshes.size() || (size_t) node.skin >= scene.m_skins.size() )
            continue;
        const CORE::CString key = CORE::Int32ToString( node.mesh ) + "/" + CORE::Int32ToString( node.skin );
        if ( !seen.insert( key ).second )
            continue;
        const CAssetMesh& mesh = scene.m_meshes[ node.mesh ];
        for ( UInt32 s=0; s<(UInt32) mesh.subMeshes.size(); ++s )
        {
            if ( 0 == mesh.subMeshes[ s ].GetVertexCount() )
                continue;
            GUCEF::map< Int32, UInt32 >::iterator slot = slotOfSkin.find( node.skin );
            if ( slot == slotOfSkin.end() )
            {
                SSkinData data;
                data.skin = node.skin;
                SSkinWeightProblem problemOfSkin;
                CORE::CString why;
                if ( !CSkinWeightSolver::BuildProblem( scene, node.skin, (UInt32) node.mesh, s, CORE::CString::StringVector(), CORE::CString::Empty, problemOfSkin, why ) )
                {
                    problem = why;
                    return false;
                }
                data.bones = problemOfSkin.bones;
                const CAssetSkin& skin = scene.m_skins[ node.skin ];
                data.partner.resize( data.bones.size(), -1 );
                data.parentJoint.resize( data.bones.size(), -1 );
                for ( size_t j=0; j<data.bones.size(); ++j )
                {
                    data.partner[ j ] = (Int32) j;
                    CORE::CString mirrored;
                    if ( CBoneNameMirror::Mirror( data.bones[ j ].name, BONENAMERULE_AUTO, mirrored ) )
                    {
                        for ( size_t k=0; k<data.bones.size(); ++k )
                            if ( data.bones[ k ].name == mirrored )
                                data.partner[ j ] = (Int32) k;
                    }
                    const UInt32 jointNode = skin.joints[ j ];
                    const Int32 parentNode = jointNode < scene.m_nodes.size() ? scene.m_nodes[ jointNode ].parent : -1;
                    for ( size_t k=0; parentNode >= 0 && k<skin.joints.size(); ++k )
                        if ( (Int32) skin.joints[ k ] == parentNode )
                            data.parentJoint[ j ] = (Int32) k;
                }
                slotOfSkin[ node.skin ] = (UInt32) skins.size();
                skins.push_back( data );
                slot = slotOfSkin.find( node.skin );
            }
            SUnit unit;
            unit.mesh = (UInt32) node.mesh;
            unit.subMesh = s;
            unit.skinSlot = (*slot).second;
            unit.data = &mesh.subMeshes[ s ];
            units.push_back( unit );
        }
    }
    if ( units.empty() )
    {
        problem = "the scene has no skinned mesh";
        return false;
    }
    return true;
}

void
ComputeBounds( const TUnitVector& units, CRigQualityAnalyzer::SResult& result )
{
    bool first = true;
    result.vertexCount = 0;
    for ( size_t u=0; u<units.size(); ++u )
    {
        const CAssetSubMesh& subMesh = *units[ u ].data;
        const UInt32 count = subMesh.GetVertexCount();
        result.vertexCount += count;
        for ( UInt32 v=0; v<count; ++v )
        {
            for ( UInt32 i=0; i<3; ++i )
            {
                const Float64 c = subMesh.m_positions[ v * 3 + i ];
                if ( first || c < result.boundsMin[ i ] ) result.boundsMin[ i ] = c;
                if ( first || c > result.boundsMax[ i ] ) result.boundsMax[ i ] = c;
            }
            first = false;
        }
    }
    result.diagonal = Distance( result.boundsMin, result.boundsMax );
}

Float64
WeightOf( const CAssetSubMesh& subMesh, UInt32 vertex, Int32 joint )
{
    const UInt32 count = subMesh.m_influencesPerVertex;
    Float64 sum = 0.0;
    for ( UInt32 i=0; i<count; ++i )
    {
        const size_t at = (size_t) vertex * count + i;
        if ( at < subMesh.m_joints.size() && at < subMesh.m_weights.size() && (Int32) subMesh.m_joints[ at ] == joint )
            sum += subMesh.m_weights[ at ];
    }
    return sum;
}

/** A point turned and moved by a 3x4 transform (rows) */
void
Transform( const Float64* m, const Float64* p, Float64* out )
{
    for ( UInt32 r=0; r<3; ++r )
        out[ r ] = m[ r * 4 ] * p[ 0 ] + m[ r * 4 + 1 ] * p[ 1 ] + m[ r * 4 + 2 ] * p[ 2 ] + m[ r * 4 + 3 ];
}

/** The thickness of the body around every bone of every skin, as the class documents */
void
MeasureThickness( const TUnitVector& units, TSkinDataVector& skins )
{
    GUCEF::vector< GUCEF::vector< TFloat32Vector > > samples( skins.size() );
    for ( size_t s=0; s<skins.size(); ++s )
        samples[ s ].resize( skins[ s ].bones.size() );
    for ( size_t u=0; u<units.size(); ++u )
    {
        const CAssetSubMesh& subMesh = *units[ u ].data;
        const SSkinData& skin = skins[ units[ u ].skinSlot ];
        const UInt32 vertexCount = subMesh.GetVertexCount();
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            Float64 p[ 3 ];
            GetPosition( subMesh, v, p );
            Float64 distance = 0.0;
            const Int32 bone = NearestBone( skin, p, distance );
            if ( bone >= 0 && IsBesideSegment( p, skin.bones[ bone ].head, skin.bones[ bone ].tail ) )
                samples[ units[ u ].skinSlot ][ bone ].push_back( (Float32) distance );
        }
    }
    for ( size_t s=0; s<skins.size(); ++s )
    {
        SSkinData& skin = skins[ s ];
        TFloat64Vector own( skin.bones.size(), 0.0 );
        for ( size_t b=0; b<skin.bones.size(); ++b )
        {
            TFloat32Vector& distances = samples[ s ][ b ];
            if ( distances.size() < MinThicknessSamples )
                continue;
            std::sort( distances.begin(), distances.end() );
            own[ b ] = distances[ distances.size() / 2 ];
        }
        skin.thickness = own;
        for ( size_t b=0; b<skin.bones.size(); ++b )
        {
            if ( samples[ s ][ b ].size() >= MinThicknessSamples )
                continue;
            for ( size_t k=0; k<skin.bones.size(); ++k )
            {
                if ( ( skin.parentJoint[ k ] == (Int32) b || skin.parentJoint[ b ] == (Int32) k ) && own[ k ] > skin.thickness[ b ] )
                    skin.thickness[ b ] = own[ k ];
            }
        }
    }
}

/** True when the point is within the reach of one of the bones: 'least', or 'factor' times the thickness around the bone */
bool
IsWithinReach( const SSkinData& skin, const Float64* p, Float64 least, Float64 factor )
{
    for ( size_t b=0; b<skin.bones.size(); ++b )
    {
        const Float64 around = b < skin.thickness.size() ? factor * skin.thickness[ b ] : 0.0;
        if ( SegmentDistance( p, skin.bones[ b ].head, skin.bones[ b ].tail ) <= ( around > least ? around : least ) )
            return true;
    }
    return false;
}

/** The vertices of the units, with the unit of each */
struct SVertexRef
{
    UInt32 unit;
    UInt32 vertex;
};
typedef GUCEF::vector< SVertexRef > TVertexRefVector;

void
GetVertexRefs( const TUnitVector& units, TVertexRefVector& refs )
{
    refs.clear();
    for ( size_t u=0; u<units.size(); ++u )
    {
        const UInt32 count = units[ u ].data->GetVertexCount();
        for ( UInt32 v=0; v<count; ++v )
        {
            SVertexRef ref;
            ref.unit = (UInt32) u;
            ref.vertex = v;
            refs.push_back( ref );
        }
    }
}

bool
FurtherFromBone( const CRigQualityAnalyzer::SSurfacePoint& a, const CRigQualityAnalyzer::SSurfacePoint& b )
{
    return a.distanceToNearestBone > b.distanceToNearestBone;
}

/** The surface point of a vertex: its nearest bone and its place in the bounds */
void
DescribeVertex( const TUnitVector& units, const TSkinDataVector& skins, const SVertexRef& ref, const Float64* boundsMin, const Float64* boundsMax,
                CRigQualityAnalyzer::SSurfacePoint& result )
{
    const SUnit& unit = units[ ref.unit ];
    GetPosition( *unit.data, ref.vertex, result.point );
    const SSkinData& skin = skins[ unit.skinSlot ];
    const Int32 bone = NearestBone( skin, result.point, result.distanceToNearestBone );
    if ( bone >= 0 )
        result.nearestBone = skin.bones[ bone ].name;
    CRigQualityAnalyzer::SRegion place;
    for ( UInt32 i=0; i<3; ++i )
    {
        place.centroid[ i ] = result.point[ i ];
        place.boundsMin[ i ] = result.point[ i ];
        place.boundsMax[ i ] = result.point[ i ];
    }
    result.relative = DescribePlace( place, boundsMin, boundsMax );
    // a single point spans nothing of the bounds: the share is left out
    const Int32 comma = result.relative.HasChar( ',' );
    if ( comma > 0 )
        result.relative = result.relative.SubstrToIndex( (UInt32) comma, true );
}

/** a = b * a, both 3x4 */
void
PreMultiply( const Float64* b, Float64* a )
{
    Float64 out[ 12 ];
    for ( UInt32 r=0; r<3; ++r )
    {
        for ( UInt32 c=0; c<4; ++c )
        {
            out[ r * 4 + c ] = b[ r * 4 ] * a[ c ] + b[ r * 4 + 1 ] * a[ 4 + c ] + b[ r * 4 + 2 ] * a[ 8 + c ];
            if ( 3 == c )
                out[ r * 4 + c ] += b[ r * 4 + 3 ];
        }
    }
    for ( UInt32 i=0; i<12; ++i )
        a[ i ] = out[ i ];
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
CRigQualityAnalyzer::GetCheckCode( ECheck check )
{GUCEF_TRACE;

    switch ( check )
    {
        case CHECK_INFLUENCES: return "influences-over-limit";
        case CHECK_UNWEIGHTED: return "unweighted";
        case CHECK_FAR_FROM_BONE: return "far-from-bone";
        case CHECK_NOT_NORMALISED: return "not-normalised";
        case CHECK_ASYMMETRY: return "asymmetry";
        case CHECK_ZERO_LENGTH_BONE: return "zero-length-bone";
        case CHECK_STATIC_UNDER_MOTION: return "static-under-motion";
        case CHECK_STRETCH: return "stretch";
        default: return "";
    }
}

/*-------------------------------------------------------------------------*/

bool
CRigQualityAnalyzer::ParseCheckCode( const CORE::CString& code, ECheck& check )
{GUCEF_TRACE;

    const ECheck all[ 8 ] = { CHECK_INFLUENCES, CHECK_UNWEIGHTED, CHECK_FAR_FROM_BONE, CHECK_NOT_NORMALISED, CHECK_ASYMMETRY,
                              CHECK_ZERO_LENGTH_BONE, CHECK_STATIC_UNDER_MOTION, CHECK_STRETCH };
    for ( UInt32 i=0; i<8; ++i )
    {
        if ( code == GetCheckCode( all[ i ] ) )
        {
            check = all[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CRigQualityAnalyzer::SSettings::SSettings( void )
    : checks( CHECK_ALL_STATIC )
    , maxInfluences( 4 )
    , farFromBoneRelative( 0.06 )
    , farFromBoneThickness( 2.0 )
    , normalisationTolerance( 0.001 )
    , asymmetryTolerance( 0.05 )
    , mirrorAxis( 0 )
    , weightEpsilon( 0.0001 )
    , zeroLengthRelative( 0.0001 )
    , maxRegions( 16 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigQualityAnalyzer::SRegion::SRegion( void )
    : mesh( 0 )
    , subMesh( 0 )
    , vertexCount( 0 )
    , nearestBone()
    , distanceToNearestBone( 0.0 )
    , thickness( 0.0 )
    , relative()
    , worstValue( 0.0 )
    , vertices()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        centroid[ i ] = 0.0;
        boundsMin[ i ] = 0.0;
        boundsMax[ i ] = 0.0;
        farPoint[ i ] = 0.0;
    }
}

/*-------------------------------------------------------------------------*/

CRigQualityAnalyzer::SFinding::SFinding( void )
    : check( CHECK_UNWEIGHTED )
    , code()
    , severity()
    , vertexCount( 0 )
    , regionCount( 0 )
    , regions()
    , bones()
    , worstValue( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigQualityAnalyzer::SJoint::SJoint( void )
    : name()
    , parent()
    , skin( -1 )
    , childCount( 0 )
    , length( 0.0 )
    , weightedVertices( 0 )
    , weightSum( 0.0 )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        head[ i ] = 0.0;
        tail[ i ] = 0.0;
    }
}

/*-------------------------------------------------------------------------*/

CRigQualityAnalyzer::SResult::SResult( void )
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CRigQualityAnalyzer::SResult::Clear( void )
{GUCEF_TRACE;

    findings.clear();
    joints.clear();
    for ( UInt32 i=0; i<6; ++i )
        influenceHistogram[ i ] = 0;
    skinnedMeshCount = 0;
    vertexCount = 0;
    for ( UInt32 i=0; i<3; ++i )
    {
        boundsMin[ i ] = 0.0;
        boundsMax[ i ] = 0.0;
    }
    diagonal = 0.0;
    mirrorMatchedFraction = -1.0;
    problem.Clear();
}

/*-------------------------------------------------------------------------*/

const CRigQualityAnalyzer::SFinding*
CRigQualityAnalyzer::SResult::FindFinding( ECheck check ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<findings.size(); ++i )
        if ( findings[ i ].check == check )
            return &findings[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CRigQualityAnalyzer::SJointTurn::SJointTurn( void )
    : joint()
    , degrees( 0.0 )
{GUCEF_TRACE;

    axis[ 0 ] = 1.0;
    axis[ 1 ] = 0.0;
    axis[ 2 ] = 0.0;
}

/*-------------------------------------------------------------------------*/

CRigQualityAnalyzer::SDeformationSettings::SDeformationSettings( void )
    : staticFraction( 0.25 )
    , minMovementRelative( 0.01 )
    , stretchRatio( 1.5 )
    , maxRegions( 16 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigQualityAnalyzer::CRigQualityAnalyzer( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigQualityAnalyzer::SSurfacePoint::SSurfacePoint( void )
    : nearestBone()
    , distanceToNearestBone( 0.0 )
    , relative()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        point[ i ] = 0.0;
}

/*-------------------------------------------------------------------------*/

bool
CRigQualityAnalyzer::FindExtremities( const CAssetScene& scene, UInt32 count, TSurfacePointVector& points, Float64* boundsMin, Float64* boundsMax,
                                      CORE::CString& problem )
{GUCEF_TRACE;

    points.clear();
    TSkinDataVector skins;
    TUnitVector units;
    if ( !CollectUnits( scene, skins, units, problem ) )
        return false;
    SResult bounds;
    ComputeBounds( units, bounds );
    for ( UInt32 i=0; i<3; ++i )
    {
        boundsMin[ i ] = bounds.boundsMin[ i ];
        boundsMax[ i ] = bounds.boundsMax[ i ];
    }
    TVertexRefVector refs;
    GetVertexRefs( units, refs );
    if ( refs.empty() )
        return true;
    Float64 middle[ 3 ] = { 0.0, 0.0, 0.0 };
    for ( size_t r=0; r<refs.size(); ++r )
    {
        Float64 p[ 3 ];
        GetPosition( *units[ refs[ r ].unit ].data, refs[ r ].vertex, p );
        for ( UInt32 i=0; i<3; ++i )
            middle[ i ] += p[ i ];
    }
    for ( UInt32 i=0; i<3; ++i )
        middle[ i ] /= (Float64) refs.size();
    // the distance of every vertex to the middle and the points taken
    TFloat64Vector reach( refs.size(), 0.0 );
    for ( size_t r=0; r<refs.size(); ++r )
    {
        Float64 p[ 3 ];
        GetPosition( *units[ refs[ r ].unit ].data, refs[ r ].vertex, p );
        reach[ r ] = Distance( p, middle );
    }
    const Float64 least = bounds.diagonal * 0.02;
    while ( points.size() < (size_t) count )
    {
        size_t best = 0;
        for ( size_t r=1; r<refs.size(); ++r )
            if ( reach[ r ] > reach[ best ] )
                best = r;
        if ( reach[ best ] <= least )
            break;
        SSurfacePoint point;
        DescribeVertex( units, skins, refs[ best ], bounds.boundsMin, bounds.boundsMax, point );
        points.push_back( point );
        for ( size_t r=0; r<refs.size(); ++r )
        {
            Float64 p[ 3 ];
            GetPosition( *units[ refs[ r ].unit ].data, refs[ r ].vertex, p );
            const Float64 d = Distance( p, point.point );
            if ( d < reach[ r ] )
                reach[ r ] = d;
        }
    }
    // what is furthest from the skeleton first: where a bone is most likely missing
    std::stable_sort( points.begin(), points.end(), FurtherFromBone );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigQualityAnalyzer::FindFurthest( const CAssetScene& scene, const Float64* direction, SSurfacePoint& result, CORE::CString& problem )
{GUCEF_TRACE;

    result = SSurfacePoint();
    if ( 0.0 == direction[ 0 ] && 0.0 == direction[ 1 ] && 0.0 == direction[ 2 ] )
    {
        problem = "the direction has no length";
        return false;
    }
    TSkinDataVector skins;
    TUnitVector units;
    if ( !CollectUnits( scene, skins, units, problem ) )
        return false;
    SResult bounds;
    ComputeBounds( units, bounds );
    TVertexRefVector refs;
    GetVertexRefs( units, refs );
    size_t best = 0;
    Float64 bestAlong = 0.0;
    for ( size_t r=0; r<refs.size(); ++r )
    {
        Float64 p[ 3 ];
        GetPosition( *units[ refs[ r ].unit ].data, refs[ r ].vertex, p );
        const Float64 along = p[ 0 ] * direction[ 0 ] + p[ 1 ] * direction[ 1 ] + p[ 2 ] * direction[ 2 ];
        if ( 0 == r || along > bestAlong )
        {
            best = r;
            bestAlong = along;
        }
    }
    if ( !refs.empty() )
        DescribeVertex( units, skins, refs[ best ], bounds.boundsMin, bounds.boundsMax, result );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigQualityAnalyzer::FindNearest( const CAssetScene& scene, const Float64* place, SSurfacePoint& result, CORE::CString& problem )
{GUCEF_TRACE;

    result = SSurfacePoint();
    TSkinDataVector skins;
    TUnitVector units;
    if ( !CollectUnits( scene, skins, units, problem ) )
        return false;
    SResult bounds;
    ComputeBounds( units, bounds );
    TVertexRefVector refs;
    GetVertexRefs( units, refs );
    size_t best = 0;
    Float64 bestDistance = 0.0;
    for ( size_t r=0; r<refs.size(); ++r )
    {
        Float64 p[ 3 ];
        GetPosition( *units[ refs[ r ].unit ].data, refs[ r ].vertex, p );
        const Float64 d = Distance( p, place );
        if ( 0 == r || d < bestDistance )
        {
            best = r;
            bestDistance = d;
        }
    }
    if ( !refs.empty() )
        DescribeVertex( units, skins, refs[ best ], bounds.boundsMin, bounds.boundsMax, result );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigQualityAnalyzer::Analyze( const CAssetScene& scene, const SSettings& settings, SResult& result )
{GUCEF_TRACE;

    result.Clear();
    TSkinDataVector skins;
    TUnitVector units;
    if ( !CollectUnits( scene, skins, units, result.problem ) )
        return false;
    ComputeBounds( units, result );
    {
        CORE::CString::StringSet meshes;
        for ( size_t u=0; u<units.size(); ++u )
            meshes.insert( CORE::UInt32ToString( units[ u ].mesh ) );
        result.skinnedMeshCount = (UInt32) meshes.size();
    }
    const Float64 diagonal = result.diagonal > 0.0 ? result.diagonal : 1.0;
    const Float64 weldCell = diagonal * 1e-5;
    const Float64 epsilon = settings.weightEpsilon;
    const Float64 farLimit = settings.farFromBoneRelative * diagonal;

    if ( 0 != ( settings.checks & CHECK_FAR_FROM_BONE ) && settings.farFromBoneThickness > 0.0 )
        MeasureThickness( units, skins );

    // the joints and their statistics, in skin order
    GUCEF::vector< UInt32 > firstJointOfSkin;
    for ( size_t s=0; s<skins.size(); ++s )
    {
        firstJointOfSkin.push_back( (UInt32) result.joints.size() );
        const SSkinData& skin = skins[ s ];
        for ( size_t j=0; j<skin.bones.size(); ++j )
        {
            SJoint joint;
            joint.name = skin.bones[ j ].name;
            joint.skin = skin.skin;
            if ( skin.parentJoint[ j ] >= 0 )
                joint.parent = skin.bones[ skin.parentJoint[ j ] ].name;
            for ( UInt32 i=0; i<3; ++i )
            {
                joint.head[ i ] = skin.bones[ j ].head[ i ];
                joint.tail[ i ] = skin.bones[ j ].tail[ i ];
            }
            joint.length = Distance( joint.head, joint.tail );
            for ( size_t k=0; k<skin.bones.size(); ++k )
                if ( skin.parentJoint[ k ] == (Int32) j )
                    ++joint.childCount;
            result.joints.push_back( joint );
        }
    }

    const UInt32 checkCount = 5;
    const ECheck vertexChecks[ checkCount ] = { CHECK_INFLUENCES, CHECK_UNWEIGHTED, CHECK_FAR_FROM_BONE, CHECK_NOT_NORMALISED, CHECK_ASYMMETRY };
    GUCEF::vector< GUCEF::vector< TFloat32Vector > > values( checkCount );
    for ( UInt32 c=0; c<checkCount; ++c )
    {
        values[ c ].resize( units.size() );
        for ( size_t u=0; u<units.size(); ++u )
            values[ c ][ u ].assign( units[ u ].data->GetVertexCount(), -1.0f );
    }

    for ( size_t u=0; u<units.size(); ++u )
    {
        const SUnit& unit = units[ u ];
        const CAssetSubMesh& subMesh = *unit.data;
        const SSkinData& skin = skins[ unit.skinSlot ];
        const UInt32 vertexCount = subMesh.GetVertexCount();
        const UInt32 perVertex = subMesh.m_influencesPerVertex;
        const bool hasWeights = perVertex > 0 && subMesh.m_weights.size() >= (size_t) vertexCount * perVertex && subMesh.m_joints.size() >= (size_t) vertexCount * perVertex;
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            UInt32 influences = 0;
            Float64 sum = 0.0;
            if ( hasWeights )
            {
                for ( UInt32 i=0; i<perVertex; ++i )
                {
                    const Float64 w = subMesh.m_weights[ (size_t) v * perVertex + i ];
                    sum += w;
                    if ( w > epsilon )
                    {
                        ++influences;
                        const UInt32 joint = subMesh.m_joints[ (size_t) v * perVertex + i ];
                        if ( joint < skin.bones.size() )
                        {
                            SJoint& stats = result.joints[ firstJointOfSkin[ unit.skinSlot ] + joint ];
                            ++stats.weightedVertices;
                            stats.weightSum += w;
                        }
                    }
                }
            }
            ++result.influenceHistogram[ influences > 4 ? 5 : influences ];
            if ( 0 != ( settings.checks & CHECK_INFLUENCES ) && influences > settings.maxInfluences )
                values[ 0 ][ u ][ v ] = (Float32) influences;
            if ( 0 != ( settings.checks & CHECK_UNWEIGHTED ) && sum <= epsilon )
                values[ 1 ][ u ][ v ] = 1.0f;
            if ( 0 != ( settings.checks & CHECK_NOT_NORMALISED ) && sum > epsilon && fabs( sum - 1.0 ) > settings.normalisationTolerance )
                values[ 3 ][ u ][ v ] = (Float32) fabs( sum - 1.0 );
            if ( 0 != ( settings.checks & CHECK_FAR_FROM_BONE ) )
            {
                Float64 p[ 3 ];
                GetPosition( subMesh, v, p );
                Float64 distance = 0.0;
                if ( NearestBone( skin, p, distance ) >= 0 && distance > farLimit &&
                     !IsWithinReach( skin, p, farLimit, settings.farFromBoneThickness ) )
                    values[ 2 ][ u ][ v ] = (Float32) distance;
            }
        }
    }

    // asymmetry: the vertices on the positive side against their mirror vertex, over every submesh of the skin
    if ( 0 != ( settings.checks & CHECK_ASYMMETRY ) && settings.mirrorAxis < 3 )
    {
        const UInt32 axis = settings.mirrorAxis;
        const Float64 plane = ( result.boundsMin[ axis ] + result.boundsMax[ axis ] ) * 0.5;
        const Float64 tolerance = 0.005 * diagonal;
        GUCEF::map< UInt64, GUCEF::vector< UInt64 > > grid;      // cell to (unit << 32 | vertex)
        for ( size_t u=0; u<units.size(); ++u )
        {
            const CAssetSubMesh& subMesh = *units[ u ].data;
            for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
            {
                Float64 p[ 3 ];
                GetPosition( subMesh, v, p );
                if ( p[ axis ] - plane < -tolerance )
                    grid[ CellKey( Quantise( p[ 0 ], tolerance ), Quantise( p[ 1 ], tolerance ), Quantise( p[ 2 ], tolerance ) ) ].push_back( ( (UInt64) u << 32 ) | v );
            }
        }
        // the joint of the other side: by its side name across x, else the joint at the mirror image of its bind position
        GUCEF::vector< TInt32Vector > partners( skins.size() );
        const Float64 jointTolerance = 0.02 * diagonal;
        for ( size_t s=0; s<skins.size(); ++s )
        {
            const SSkinData& skin = skins[ s ];
            partners[ s ].resize( skin.bones.size(), -1 );
            for ( size_t j=0; j<skin.bones.size(); ++j )
            {
                if ( 0 == axis && skin.partner[ j ] != (Int32) j )
                {
                    partners[ s ][ j ] = skin.partner[ j ];
                    continue;
                }
                Float64 mirrored[ 3 ] = { skin.bones[ j ].head[ 0 ], skin.bones[ j ].head[ 1 ], skin.bones[ j ].head[ 2 ] };
                mirrored[ axis ] = 2.0 * plane - mirrored[ axis ];
                Float64 best = jointTolerance;
                partners[ s ][ j ] = (Int32) j;
                for ( size_t k=0; k<skin.bones.size(); ++k )
                {
                    const Float64 d = Distance( mirrored, skin.bones[ k ].head );
                    if ( d <= best )
                    {
                        best = d;
                        partners[ s ][ j ] = (Int32) k;
                    }
                }
            }
        }
        UInt32 offPlane = 0, matched = 0;
        for ( size_t u=0; u<units.size(); ++u )
        {
            const CAssetSubMesh& subMesh = *units[ u ].data;
            const SSkinData& skin = skins[ units[ u ].skinSlot ];
            for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
            {
                Float64 p[ 3 ];
                GetPosition( subMesh, v, p );
                if ( p[ axis ] - plane <= tolerance )
                    continue;
                ++offPlane;
                Float64 m[ 3 ] = { p[ 0 ], p[ 1 ], p[ 2 ] };
                m[ axis ] = 2.0 * plane - p[ axis ];
                const Int64 cx = Quantise( m[ 0 ], tolerance ), cy = Quantise( m[ 1 ], tolerance ), cz = Quantise( m[ 2 ], tolerance );
                Float64 best = tolerance;
                Int64 found = -1;
                for ( Int64 dx=-1; dx<=1; ++dx )
                    for ( Int64 dy=-1; dy<=1; ++dy )
                        for ( Int64 dz=-1; dz<=1; ++dz )
                        {
                            GUCEF::map< UInt64, GUCEF::vector< UInt64 > >::const_iterator cell = grid.find( CellKey( cx + dx, cy + dy, cz + dz ) );
                            if ( cell == grid.end() )
                                continue;
                            for ( size_t i=0; i<(*cell).second.size(); ++i )
                            {
                                const UInt64 entry = (*cell).second[ i ];
                                const SUnit& other = units[ (size_t) ( entry >> 32 ) ];
                                if ( other.skinSlot != units[ u ].skinSlot )
                                    continue;
                                Float64 q[ 3 ];
                                GetPosition( *other.data, (UInt32) ( entry & 0xFFFFFFFF ), q );
                                const Float64 d = Distance( m, q );
                                if ( d <= best )
                                {
                                    best = d;
                                    found = (Int64) entry;
                                }
                            }
                        }
                if ( found < 0 )
                    continue;
                ++matched;
                const CAssetSubMesh& otherMesh = *units[ (size_t) ( (UInt64) found >> 32 ) ].data;
                const UInt32 otherVertex = (UInt32) ( (UInt64) found & 0xFFFFFFFF );
                Float64 difference = 0.0;
                for ( size_t j=0; j<skin.bones.size(); ++j )
                {
                    const Float64 a = WeightOf( subMesh, v, (Int32) j );
                    const Float64 b = WeightOf( otherMesh, otherVertex, partners[ units[ u ].skinSlot ][ j ] );
                    difference += fabs( a - b );
                }
                difference *= 0.5;
                if ( difference > settings.asymmetryTolerance )
                    values[ 4 ][ u ][ v ] = (Float32) difference;
            }
        }
        result.mirrorMatchedFraction = 0 == offPlane ? 0.0 : (Float64) matched / (Float64) offPlane;
        // a model that is not symmetric about the plane has no asymmetry to find
        if ( result.mirrorMatchedFraction < 0.5 )
        {
            for ( size_t u=0; u<units.size(); ++u )
                values[ 4 ][ u ].assign( values[ 4 ][ u ].size(), -1.0f );
        }
    }

    const char* const severities[ checkCount ] = { "error", "error", "info", "warning", "warning" };
    for ( UInt32 c=0; c<checkCount; ++c )
    {
        if ( 0 != ( settings.checks & vertexChecks[ c ] ) )
            AddRegionFinding( vertexChecks[ c ], severities[ c ], units, values[ c ], skins, weldCell, settings.maxRegions, result );
    }

    if ( 0 != ( settings.checks & CHECK_ZERO_LENGTH_BONE ) )
    {
        SFinding finding;
        finding.check = CHECK_ZERO_LENGTH_BONE;
        finding.code = GetCheckCode( CHECK_ZERO_LENGTH_BONE );
        finding.severity = "warning";
        const Float64 limit = settings.zeroLengthRelative * diagonal;
        for ( size_t s=0; s<skins.size(); ++s )
        {
            const SSkinData& skin = skins[ s ];
            for ( size_t j=0; j<skin.bones.size(); ++j )
            {
                const Int32 parent = skin.parentJoint[ j ];
                if ( parent >= 0 && Distance( skin.bones[ j ].head, skin.bones[ parent ].head ) <= limit )
                    finding.bones.push_back( skin.bones[ j ].name );
            }
        }
        if ( !finding.bones.empty() )
            result.findings.push_back( finding );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigQualityAnalyzer::AnalyzeDeformation( const CAssetScene& scene, const TJointTurnVector& turns, const SDeformationSettings& settings,
                                         SResult& result, Float64& maxMovement )
{GUCEF_TRACE;

    result.Clear();
    maxMovement = 0.0;
    TSkinDataVector skins;
    TUnitVector units;
    if ( !CollectUnits( scene, skins, units, result.problem ) )
        return false;
    ComputeBounds( units, result );
    const Float64 diagonal = result.diagonal > 0.0 ? result.diagonal : 1.0;

    // per skin, per joint: the transform of the pose (3x4), the turns applied in their order
    GUCEF::vector< TFloat64Vector > transforms( skins.size() );
    for ( size_t s=0; s<skins.size(); ++s )
    {
        transforms[ s ].assign( skins[ s ].bones.size() * 12, 0.0 );
        for ( size_t j=0; j<skins[ s ].bones.size(); ++j )
        {
            transforms[ s ][ j * 12 ] = 1.0;
            transforms[ s ][ j * 12 + 5 ] = 1.0;
            transforms[ s ][ j * 12 + 10 ] = 1.0;
        }
    }
    for ( size_t t=0; t<turns.size(); ++t )
    {
        const SJointTurn& turn = turns[ t ];
        bool known = false;
        for ( size_t s=0; s<skins.size(); ++s )
        {
            const SSkinData& skin = skins[ s ];
            Int32 index = -1;
            for ( size_t j=0; j<skin.bones.size(); ++j )
                if ( skin.bones[ j ].name == turn.joint )
                    index = (Int32) j;
            if ( index < 0 )
                continue;
            known = true;
            Float64 pivot[ 3 ];
            Transform( &transforms[ s ][ (size_t) index * 12 ], skin.bones[ index ].head, pivot );
            Float64 axis[ 3 ] = { turn.axis[ 0 ], turn.axis[ 1 ], turn.axis[ 2 ] };
            const Float64 length = sqrt( axis[ 0 ] * axis[ 0 ] + axis[ 1 ] * axis[ 1 ] + axis[ 2 ] * axis[ 2 ] );
            if ( length <= 0.0 )
                continue;
            for ( UInt32 i=0; i<3; ++i )
                axis[ i ] /= length;
            const Float64 angle = turn.degrees * 3.14159265358979323846 / 180.0;
            const Float64 c = cos( angle ), sn = sin( angle ), k = 1.0 - c;
            const Float64 x = axis[ 0 ], y = axis[ 1 ], z = axis[ 2 ];
            Float64 rotation[ 12 ] = { c + x * x * k,     x * y * k - z * sn, x * z * k + y * sn, 0.0,
                                       y * x * k + z * sn, c + y * y * k,     y * z * k - x * sn, 0.0,
                                       z * x * k - y * sn, z * y * k + x * sn, c + z * z * k,     0.0 };
            // about the pivot: p' = R ( p - pivot ) + pivot
            for ( UInt32 r=0; r<3; ++r )
                rotation[ r * 4 + 3 ] = pivot[ r ] - ( rotation[ r * 4 ] * pivot[ 0 ] + rotation[ r * 4 + 1 ] * pivot[ 1 ] + rotation[ r * 4 + 2 ] * pivot[ 2 ] );
            // the joint and every joint below it
            for ( size_t j=0; j<skin.bones.size(); ++j )
            {
                Int32 walk = (Int32) j;
                bool below = false;
                for ( UInt32 guard=0; walk >= 0 && guard<1024; ++guard )
                {
                    if ( walk == index )
                    {
                        below = true;
                        break;
                    }
                    walk = skin.parentJoint[ walk ];
                }
                if ( below )
                    PreMultiply( rotation, &transforms[ s ][ j * 12 ] );
            }
        }
        if ( !known )
        {
            result.problem = "the skin has no joint " + turn.joint;
            return false;
        }
    }

    const Float64 minMovement = settings.minMovementRelative * diagonal;
    GUCEF::vector< TFloat32Vector > staticValues( units.size() ), stretchValues( units.size() );
    for ( size_t u=0; u<units.size(); ++u )
    {
        const SUnit& unit = units[ u ];
        const CAssetSubMesh& subMesh = *unit.data;
        const SSkinData& skin = skins[ unit.skinSlot ];
        const TFloat64Vector& pose = transforms[ unit.skinSlot ];
        const UInt32 vertexCount = subMesh.GetVertexCount();
        const UInt32 perVertex = subMesh.m_influencesPerVertex;
        staticValues[ u ].assign( vertexCount, -1.0f );
        stretchValues[ u ].assign( vertexCount, -1.0f );
        TFloat64Vector deformed( (size_t) vertexCount * 3, 0.0 );
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            Float64 p[ 3 ];
            GetPosition( subMesh, v, p );
            Float64 sum = 0.0, q[ 3 ] = { 0.0, 0.0, 0.0 };
            for ( UInt32 i=0; i<perVertex; ++i )
            {
                const size_t at = (size_t) v * perVertex + i;
                if ( at >= subMesh.m_weights.size() || at >= subMesh.m_joints.size() )
                    break;
                const Float64 w = subMesh.m_weights[ at ];
                const UInt32 joint = subMesh.m_joints[ at ];
                if ( w <= 0.0 || joint >= skin.bones.size() )
                    continue;
                Float64 moved[ 3 ];
                Transform( &pose[ (size_t) joint * 12 ], p, moved );
                for ( UInt32 k=0; k<3; ++k )
                    q[ k ] += w * moved[ k ];
                sum += w;
            }
            for ( UInt32 k=0; k<3; ++k )
                deformed[ (size_t) v * 3 + k ] = sum > 0.0 ? q[ k ] / sum : p[ k ];
            const Float64 movement = Distance( p, &deformed[ (size_t) v * 3 ] );
            if ( movement > maxMovement )
                maxMovement = movement;
            // the bone the vertex lies at: how far it moves with it
            Float64 distance = 0.0;
            const Int32 bone = NearestBone( skin, p, distance );
            if ( bone >= 0 )
            {
                Float64 rigid[ 3 ];
                Transform( &pose[ (size_t) bone * 12 ], p, rigid );
                const Float64 expected = Distance( p, rigid );
                if ( expected > minMovement && movement < settings.staticFraction * expected )
                    staticValues[ u ][ v ] = (Float32) ( expected - movement );
            }
        }
        for ( size_t t=0; t+2<subMesh.m_indices.size(); t+=3 )
        {
            for ( UInt32 e=0; e<3; ++e )
            {
                const UInt32 a = subMesh.m_indices[ t + e ];
                const UInt32 b = subMesh.m_indices[ t + ( e + 1 ) % 3 ];
                if ( a >= vertexCount || b >= vertexCount )
                    continue;
                Float64 pa[ 3 ], pb[ 3 ];
                GetPosition( subMesh, a, pa );
                GetPosition( subMesh, b, pb );
                const Float64 rest = Distance( pa, pb );
                if ( rest <= diagonal * 1e-6 )
                    continue;
                const Float64 ratio = Distance( &deformed[ (size_t) a * 3 ], &deformed[ (size_t) b * 3 ] ) / rest;
                const Float64 strain = ratio >= 1.0 ? ratio : ( ratio > 0.0 ? 1.0 / ratio : 1e9 );
                if ( strain > settings.stretchRatio )
                {
                    if ( strain > stretchValues[ u ][ a ] ) stretchValues[ u ][ a ] = (Float32) strain;
                    if ( strain > stretchValues[ u ][ b ] ) stretchValues[ u ][ b ] = (Float32) strain;
                }
            }
        }
    }
    const Float64 weldCell = diagonal * 1e-5;
    AddRegionFinding( CHECK_STATIC_UNDER_MOTION, "error", units, staticValues, skins, weldCell, settings.maxRegions, result );
    AddRegionFinding( CHECK_STRETCH, "warning", units, stretchValues, skins, weldCell, settings.maxRegions, result );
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
