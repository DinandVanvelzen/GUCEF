/*
 *  assetcookerOGRECOMMON: the generated levels of detail that a source describes, as reductions of a mesh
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#include "AssetConverterLib_CSurfaceDeviation.h"
#define ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#endif /* ASSETCONVERTERLIB_CSURFACEDEVIATION_H ? */

#include "assetcookerOGRECOMMON_CLodReductionPlan.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CLodReductionPlan::MaxPasses = 8;

/** The part of the target that a measured share may be off by */
static const Float32 ShareTolerance = 0.05f;

/** What a height that does not fall is held to, as a part of the height before it */
static const Float32 FallingHeight = 0.999f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
HasLowerLodIndex( const ASSETCONVERTER::CAssetLodGroup::SGeneratedLevel& a, const ASSETCONVERTER::CAssetLodGroup::SGeneratedLevel& b )
{GUCEF_TRACE;

    return a.lodIndex < b.lodIndex;
}

/*-------------------------------------------------------------------------*/

/** The vertices that the triangles of a level use, and its triangles */
static void
CountLevel( const CIReducibleMesh& mesh, UInt32 level, UInt32& vertices, UInt32& triangles )
{GUCEF_TRACE;

    vertices = 0;
    triangles = 0;
    CIReducibleMesh::TFloatVector positions;
    CIReducibleMesh::TUInt32Vector indices;
    if ( !mesh.CollectLevel( level, positions, indices ) )
        return;
    vertices = (UInt32) ( positions.size() / 3 );
    triangles = (UInt32) ( indices.size() / 3 );
}

/*-------------------------------------------------------------------------*/

/** The deviation of a level from the vertices of the mesh in the units of the mesh, below 0 when it cannot be measured */
static Float32
MeasureDeviation( const CIReducibleMesh& mesh, UInt32 level )
{GUCEF_TRACE;

    CIReducibleMesh::TFloatVector basePositions, positions;
    CIReducibleMesh::TUInt32Vector baseIndices, indices;
    if ( !mesh.CollectLevel( 0, basePositions, baseIndices ) || !mesh.CollectLevel( level, positions, indices ) || basePositions.empty() || indices.empty() )
        return -1.0f;
    return ASSETCONVERTER::CSurfaceDeviation::Compute( &basePositions[ 0 ], (UInt32) ( basePositions.size() / 3 ), &positions[ 0 ], (UInt32) ( positions.size() / 3 ), &indices[ 0 ], (UInt32) indices.size() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLodReductionPlan::CLodReductionPlan( void )
    : m_levels()
    , m_lodBias( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLodReductionPlan::~CLodReductionPlan()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLodReductionPlan::Build( const ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated, Float32 lodBias,
                          const CORE::CString& reportSource, const CORE::CString& subject, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    typedef std::pair< Float32, Float32 > TShares;     // the shares of the triangles and of the vertices of the mesh
    typedef GUCEF::map< UInt32, TShares > TShareMap;

    m_levels.clear();
    m_lodBias = lodBias;

    // the share of the mesh that each level keeps, by the chain of base levels
    ASSETCONVERTER::CAssetLodGroup::TGeneratedVector sorted( generated );
    std::stable_sort( sorted.begin(), sorted.end(), HasLowerLodIndex );
    TShareMap shares;
    shares[ 0 ] = TShares( 1.0f, 1.0f );
    for ( size_t g=0; g<sorted.size(); ++g )
    {
        const ASSETCONVERTER::CAssetLodGroup::SGeneratedLevel& source = sorted[ g ];
        const CORE::CString name = "LOD " + CORE::UInt32ToString( source.lodIndex );
        TShareMap::const_iterator base = shares.find( source.baseLevel );
        if ( base == shares.end() )
        {
            report.AddSkipped( reportSource, subject, name + " is generated from LOD " + CORE::UInt32ToString( source.baseLevel ) + ", which this mesh does not make: the level is not made" );
            continue;
        }
        const bool trianglesReduce = source.percentTriangles < 1.0f;
        const bool verticesReduce = source.percentVertices < 1.0f;
        const bool useTriangles = source.criterion.Equals( "vertices", false ) ? false : trianglesReduce;
        const bool useVertices = source.criterion.Equals( "triangles", false ) ? false : verticesReduce;
        if ( !useTriangles && !useVertices )
        {
            if ( source.maxDeviation > 0.0f )
                report.AddSkipped( reportSource, subject, name + " is reduced to a maximum deviation of " + CORE::FloatToString( source.maxDeviation ) + " alone, with no share of triangles or vertices that stays (criterion " + source.criterion + "): a deviation target is not reachable with the edge collapse of the cooker, the level is not made" );
            else
                report.AddInfo( reportSource, subject, name + " keeps all triangles and vertices of its base level: no level is made" );
            continue;
        }
        const TShares baseShares = (*base).second;
        const Float32 triangleShare = source.percentTriangles * baseShares.first;
        const Float32 vertexShare = source.percentVertices * baseShares.second;
        CLodReductionLevel level;
        level.SetLodIndex( source.lodIndex );
        // 'any' ends the reduction when either share is met: the share of the smaller reduction
        level.SetMeasuresVertices( useTriangles && useVertices ? vertexShare > triangleShare : useVertices );
        level.SetTarget( level.MeasuresVertices() ? vertexShare : triangleShare );
        level.SetRemaining( level.GetTarget() );
        level.SetPixelError( source.pixelError );
        level.SetMaxDeviation( source.maxDeviation );
        level.SetWeights( source.weights );
        // a source that computes the heights again stores what it computed when it saved the mesh
        level.SetHeightStated( source.screenRelativeHeight > 0.0f );
        // a height that is not stated follows from the deviation of the generated level; until then it falls with the levels
        level.SetHeight( level.IsHeightStated() ? source.screenRelativeHeight : (Float32) ( 0.5 / ( (Float64) m_levels.size() + 1.0 ) ) );
        m_levels.push_back( level );
        shares[ source.lodIndex ] = TShares( useTriangles ? triangleShare : baseShares.first * source.percentVertices, useVertices ? vertexShare : baseShares.second );
    }
    for ( size_t l=1; l<m_levels.size(); ++l )
        if ( m_levels[ l ].GetHeight() >= m_levels[ l-1 ].GetHeight() )
            m_levels[ l ].SetHeight( m_levels[ l-1 ].GetHeight() * FallingHeight );
    return !m_levels.empty();
}

/*-------------------------------------------------------------------------*/

bool
CLodReductionPlan::Apply( CIReducibleMesh& mesh, Float32 unitsToCentimetres, Float32 radius,
                          const CORE::CString& reportSource, const CORE::CString& subject, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    UInt32 baseVertices = 0, baseTriangles = 0;
    CountLevel( mesh, 0, baseVertices, baseTriangles );
    if ( 0 == baseTriangles )
        return false;
    const UInt32 planned = (UInt32) m_levels.size();
    bool hasWeights = false;
    for ( UInt32 l=0; l<planned; ++l )
        hasWeights = hasWeights || !m_levels[ l ].GetWeights().IsEmpty();
    if ( hasWeights && !mesh.UsesWeights() )
        report.AddApproximation( reportSource, subject, "the weights of the levels of detail are for the simplifier: the generator of the engine makes the levels without them" );

    // the reductions that keep the wanted shares, found by measuring the levels that they make
    for ( UInt32 pass=0; pass<MaxPasses; ++pass )
    {
        if ( !mesh.GenerateLevels( *this ) )
            return false;
        CLodTable::TFloatVector values;
        mesh.GetStrategyValues( values );
        MatchLevels( values );
        bool corrected = false;
        for ( UInt32 l=0; l<planned; ++l )
        {
            if ( 0 == m_levels[ l ].GetMeshLevel() )
                continue;
            UInt32 vertices = 0, triangles = 0;
            CountLevel( mesh, m_levels[ l ].GetMeshLevel(), vertices, triangles );
            corrected = CorrectReduction( l, baseVertices, baseTriangles, vertices, triangles ) || corrected;
        }
        if ( !corrected )
            break;
    }

    // the heights from the deviation, for the levels that state none
    CLodTable::TFloatVector deviations( planned, -1.0f );
    for ( UInt32 l=0; l<planned; ++l )
        if ( NeedsDeviation( l ) )
            deviations[ l ] = MeasureDeviation( mesh, m_levels[ l ].GetMeshLevel() ) * unitsToCentimetres;
    if ( UpdateHeights( deviations, radius * unitsToCentimetres, reportSource, subject, report ) && !mesh.GenerateLevels( *this ) )
        return false;

    // what is not as the source states it
    for ( UInt32 l=0; l<planned; ++l )
    {
        const CLodReductionLevel& level = m_levels[ l ];
        UInt32 vertices = 0, triangles = 0;
        Float32 deviation = 0.0f;
        if ( level.GetMeshLevel() > 0 )
        {
            CountLevel( mesh, level.GetMeshLevel(), vertices, triangles );
            if ( level.GetMaxDeviation() > 0.0f )
                deviation = MeasureDeviation( mesh, level.GetMeshLevel() ) * unitsToCentimetres;
        }
        ReportLevel( l, baseVertices, baseTriangles, vertices, triangles, deviation, reportSource, subject, report );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CLodReductionPlan::TReductionLevelVector&
CLodReductionPlan::GetLevels( void ) const
{GUCEF_TRACE;

    return m_levels;
}

/*-------------------------------------------------------------------------*/

Float32
CLodReductionPlan::GetStrategyValue( UInt32 level ) const
{GUCEF_TRACE;

    return CLodTable::ToStrategyValue( m_levels[ level ].GetHeight(), m_lodBias );
}

/*-------------------------------------------------------------------------*/

Float32
CLodReductionPlan::GetReduction( UInt32 level ) const
{GUCEF_TRACE;

    return 1.0f - m_levels[ level ].GetRemaining();
}

/*-------------------------------------------------------------------------*/

void
CLodReductionPlan::MatchLevels( const CLodTable::TFloatVector& strategyValues )
{GUCEF_TRACE;

    CLodTable::TFloatVector expected;
    for ( size_t l=0; l<m_levels.size(); ++l )
    {
        expected.push_back( GetStrategyValue( (UInt32) l ) );
        m_levels[ l ].SetMeshLevel( 0 );
    }
    CLodTable::TUInt32Vector matches;
    CLodTable::MatchValues( strategyValues, expected, matches );
    for ( size_t v=0; v<matches.size(); ++v )
        if ( matches[ v ] < m_levels.size() )
            m_levels[ matches[ v ] ].SetMeshLevel( (UInt32) v + 1 );
}

/*-------------------------------------------------------------------------*/

Float32
CLodReductionPlan::GetMeasuredPart( const CLodReductionLevel& level, UInt32 baseVertices, UInt32 baseTriangles, UInt32 vertices, UInt32 triangles )
{GUCEF_TRACE;

    const UInt32 count = level.MeasuresVertices() ? vertices : triangles;
    const UInt32 base = level.MeasuresVertices() ? baseVertices : baseTriangles;
    return base > 0 ? (Float32) count / (Float32) base : 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CLodReductionPlan::CorrectReduction( UInt32 level, UInt32 baseVertices, UInt32 baseTriangles, UInt32 vertices, UInt32 triangles )
{GUCEF_TRACE;

    CLodReductionLevel& plan = m_levels[ level ];
    const Float32 measured = GetMeasuredPart( plan, baseVertices, baseTriangles, vertices, triangles );
    if ( !( measured > 0.0f ) || !( fabs( measured - plan.GetTarget() ) > ShareTolerance * std::max( plan.GetTarget(), 0.05f ) ) )
        return false;
    const Float32 next = std::min( 0.999f, std::max( 0.005f, plan.GetRemaining() * plan.GetTarget() / measured ) );
    if ( !( fabs( next - plan.GetRemaining() ) > 1.0e-4f ) )
        return false;
    plan.SetRemaining( next );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLodReductionPlan::NeedsDeviation( UInt32 level ) const
{GUCEF_TRACE;

    return !m_levels[ level ].IsHeightStated() && m_levels[ level ].GetMeshLevel() > 0;
}

/*-------------------------------------------------------------------------*/

bool
CLodReductionPlan::UpdateHeights( const CLodTable::TFloatVector& deviations, Float32 radius, const CORE::CString& reportSource, const CORE::CString& subject, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    bool changed = false;
    Float32 previous = 1.0f;
    for ( size_t l=0; l<m_levels.size(); ++l )
    {
        CLodReductionLevel& level = m_levels[ l ];
        Float32 height = level.GetHeight();
        if ( NeedsDeviation( (UInt32) l ) )
        {
            if ( l < deviations.size() && deviations[ l ] >= 0.0f )
                height = CLodTable::UnrealAutoScreenSize( deviations[ l ], level.GetPixelError(), radius );
            else
                report.AddWarning( reportSource, subject, "LOD " + CORE::UInt32ToString( level.GetLodIndex() ) + ": the deviation of the level cannot be measured, the level keeps a placeholder screen size" );
        }
        if ( height >= previous )
            height = previous * FallingHeight;
        if ( fabs( height - level.GetHeight() ) > 1.0e-6f )
            changed = true;
        level.SetHeight( height );
        previous = height;
    }
    return changed;
}

/*-------------------------------------------------------------------------*/

void
CLodReductionPlan::ReportLevel( UInt32 level, UInt32 baseVertices, UInt32 baseTriangles, UInt32 vertices, UInt32 triangles, Float32 deviation,
                                const CORE::CString& reportSource, const CORE::CString& subject, ASSETCONVERTER::CConversionReport& report ) const
{GUCEF_TRACE;

    const CLodReductionLevel& plan = m_levels[ level ];
    const CORE::CString name = "LOD " + CORE::UInt32ToString( plan.GetLodIndex() );
    if ( 0 == plan.GetMeshLevel() )
    {
        report.AddInfo( reportSource, subject, name + " would not have fewer vertices: no level is made" );
        return;
    }
    const Float32 measured = GetMeasuredPart( plan, baseVertices, baseTriangles, vertices, triangles );
    if ( fabs( measured - plan.GetTarget() ) > 2.0f * ShareTolerance * std::max( plan.GetTarget(), 0.05f ) )
        report.AddApproximation( reportSource, subject, name + " keeps " + CORE::FloatToString( measured * 100.0f ) + " percent of the " + ( plan.MeasuresVertices() ? "vertices" : "triangles" ) + " instead of " + CORE::FloatToString( plan.GetTarget() * 100.0f ) + ": the edge collapse has no further candidates" );
    if ( plan.GetMaxDeviation() > 0.0f && deviation > plan.GetMaxDeviation() )
        report.AddApproximation( reportSource, subject, name + " deviates " + CORE::FloatToString( deviation ) + " from LOD 0 where the source limits it to " + CORE::FloatToString( plan.GetMaxDeviation() ) + ": the share of the triangles is met, the limit of the deviation is not" );
}

/*-------------------------------------------------------------------------*/

void
CLodReductionPlan::GetTable( CLodTable::TLevelVector& levels ) const
{GUCEF_TRACE;

    levels.clear();
    for ( size_t l=0; l<m_levels.size(); ++l )
    {
        CLodLevel level;
        level.SetScreenRelativeHeight( m_levels[ l ].GetHeight() );
        level.SetReduction( GetReduction( (UInt32) l ) );
        levels.push_back( level );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
