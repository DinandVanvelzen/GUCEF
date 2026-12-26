/*
 *  assetcookerOGRECOMMON: the levels of detail that the simplifier of the asset converter makes of a mesh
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#include "AssetConverterLib_CSurfaceDeviation.h"
#define ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#endif /* ASSETCONVERTERLIB_CSURFACEDEVIATION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H
#include "assetcookerOGRECOMMON_CLodReductionPlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSIMPLIFIEDLEVELS_H
#include "assetcookerOGRECOMMON_CSimplifiedLevels.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSIMPLIFIEDLEVELS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSIMPLIFIEDLEVELS_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Half the diagonal of the box around the vertices */
static Float32
GetRadius( const ASSETCONVERTER::CAssetMesh& mesh )
{GUCEF_TRACE;

    Float32 low[ 3 ] = { 0.0f, 0.0f, 0.0f }, high[ 3 ] = { 0.0f, 0.0f, 0.0f };
    bool isFirst = true;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh::TFloatVector& positions = mesh.subMeshes[ s ].m_positions;
        for ( size_t p=0; p+2<positions.size(); p+=3 )
        {
            for ( UInt32 a=0; a<3; ++a )
            {
                if ( isFirst || positions[ p+a ] < low[ a ] )
                    low[ a ] = positions[ p+a ];
                if ( isFirst || positions[ p+a ] > high[ a ] )
                    high[ a ] = positions[ p+a ];
            }
            isFirst = false;
        }
    }
    Float32 squared = 0.0f;
    for ( UInt32 a=0; a<3; ++a )
        squared += ( high[ a ] - low[ a ] ) * ( high[ a ] - low[ a ] );
    return 0.5f * sqrtf( squared );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSimplifiedLevels::CSimplifiedLevels( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetMesh& mesh, const CLodGeneratorSettings& settings,
                                      const CORE::CString& reportSource, const CORE::CString& subject, ASSETCONVERTER::CConversionReport& report )
    : CIReducibleMesh()
    , m_scene( scene )
    , m_settings( settings )
    , m_reportSource( reportSource )
    , m_subject( subject )
    , m_report( report )
    , m_source( mesh )
    , m_mesh( mesh )
    , m_weights()
    , m_simplifiers()
    , m_made()
    , m_targets()
    , m_values()
    , m_levels()
    , m_triangles( mesh.GetTriangleCount() )
{GUCEF_TRACE;

    if ( !m_settings.GetProblem().IsNULLOrEmpty() )
        m_report.AddWarning( m_reportSource, m_subject, "the settings of the generator of the levels of detail: " + m_settings.GetProblem() );
}
/*-------------------------------------------------------------------------*/
CSimplifiedLevels::~CSimplifiedLevels()
{GUCEF_TRACE;

    DeleteSimplifiers();
}
/*-------------------------------------------------------------------------*/
void
CSimplifiedLevels::DeleteSimplifiers( void )
{GUCEF_TRACE;

    for ( size_t w=0; w<m_simplifiers.size(); ++w )
        GUCEF_DELETE m_simplifiers[ w ];
    m_simplifiers.clear();
}
/*-------------------------------------------------------------------------*/
void
CSimplifiedLevels::StartSimplifiers( void )
{GUCEF_TRACE;

    // each of them reads the mesh as it is without the vertices of the levels
    if ( !m_simplifiers.empty() )
    {
        DeleteSimplifiers();
        m_mesh = m_source;
        m_made.clear();
    }
    for ( size_t w=0; w<m_weights.size(); ++w )
    {
        ASSETCONVERTER::CMeshSimplifySettings settings( m_settings.GetSimplifySettings() );
        m_weights[ w ].ApplyTo( settings );
        m_simplifiers.push_back( GUCEF_NEW ASSETCONVERTER::CMeshSimplifier( m_scene, m_mesh, settings ) );
    }
}
/*-------------------------------------------------------------------------*/
void
CSimplifiedLevels::UseWeights( const TWeightsVector& weights )
{GUCEF_TRACE;

    if ( m_weights == weights )
        return;
    m_weights = weights;
    StartSimplifiers();
}
/*-------------------------------------------------------------------------*/
const ASSETCONVERTER::CMeshSimplifyLevel&
CSimplifiedLevels::GetMade( const TMadeKey& key )
{GUCEF_TRACE;

    TMadeLevelMap::iterator found = m_made.find( key );
    if ( found != m_made.end() )
        return (*found).second;
    ASSETCONVERTER::CMeshSimplifyLevel& level = m_made[ key ];
    m_simplifiers[ key.first ]->MakeLevel( key.second, level );
    return level;
}
/*-------------------------------------------------------------------------*/
UInt32
CSimplifiedLevels::ToTarget( Float32 reduction ) const
{GUCEF_TRACE;

    const Float64 kept = ( 1.0 - (Float64) reduction ) * m_triangles + 0.5;
    return kept < 1.0 ? 1 : (UInt32) kept;
}
/*-------------------------------------------------------------------------*/
bool
CSimplifiedLevels::GenerateLevels( const CLodReductionPlan& plan )
{GUCEF_TRACE;

    m_targets.clear();
    m_values.clear();
    TWeightsVector weights;
    TUInt32Vector simplifiers;
    for ( UInt32 l=0; l<plan.GetLevels().size(); ++l )
    {
        const TWeightsVector::iterator used = std::find( weights.begin(), weights.end(), plan.GetLevels()[ l ].GetWeights() );
        simplifiers.push_back( (UInt32) ( used - weights.begin() ) );
        if ( used == weights.end() )
            weights.push_back( plan.GetLevels()[ l ].GetWeights() );
    }
    UseWeights( weights );
    UInt32 triangles = m_triangles;
    for ( UInt32 l=0; l<plan.GetLevels().size(); ++l )
    {
        const TMadeKey target( simplifiers[ l ], ToTarget( plan.GetReduction( l ) ) );
        const ASSETCONVERTER::CMeshSimplifyLevel& level = GetMade( target );
        if ( level.m_triangles >= triangles || 0 == level.m_triangles )
            continue;
        triangles = level.m_triangles;
        m_targets.push_back( target );
        m_values.push_back( plan.GetStrategyValue( l ) );
    }
    return true;
}
/*-------------------------------------------------------------------------*/
void
CSimplifiedLevels::GetStrategyValues( TFloatVector& values ) const
{GUCEF_TRACE;

    values = m_values;
}
/*-------------------------------------------------------------------------*/
bool
CSimplifiedLevels::CollectLevel( UInt32 level, TFloatVector& positions, TUInt32Vector& indices ) const
{GUCEF_TRACE;

    positions.clear();
    indices.clear();
    if ( level > m_targets.size() )
        return false;
    const ASSETCONVERTER::CMeshSimplifyLevel* made = 0 == level ? GUCEF_NULL : &(*m_made.find( m_targets[ level - 1 ] )).second;
    for ( size_t s=0; s<m_mesh.subMeshes.size(); ++s )
    {
        const TUInt32Vector& part = GUCEF_NULL == made ? m_mesh.subMeshes[ s ].m_indices : made->m_indices[ s ];
        if ( !part.empty() )
            ASSETCONVERTER::CSurfaceDeviation::AppendPart( m_mesh.subMeshes[ s ].m_positions, part, positions, indices );
    }
    return !indices.empty();
}
/*-------------------------------------------------------------------------*/
UInt32
CSimplifiedLevels::MakeTable( const CLodTable::TLevelVector& sourceLevels, Float32 lodBias )
{GUCEF_TRACE;

    m_targets.clear();
    m_values.clear();
    UseWeights( TWeightsVector( 1 ) );
    CLodTable::TLevelVector levels( sourceLevels ), made, kept;
    CLodTable::SortByHeight( levels );
    CLodTable::TUInt32Vector triangles( 1, m_triangles );
    for ( size_t l=0; l<levels.size(); ++l )
    {
        const ASSETCONVERTER::CMeshSimplifyLevel& level = GetMade( TMadeKey( 0, ToTarget( levels[ l ].GetReduction() ) ) );
        if ( level.m_triangles >= triangles.back() || 0 == level.m_triangles )
            continue;
        triangles.push_back( level.m_triangles );
        made.push_back( levels[ l ] );
    }
    if ( made.size() < levels.size() )
        m_report.AddInfo( m_reportSource, m_subject, CORE::UInt32ToString( (UInt32) ( levels.size() - made.size() ) ) + " generated level(s) skipped: they would not have fewer triangles" );
    m_settings.SelectLevels( made, triangles, kept );
    if ( kept.size() < made.size() )
        m_report.AddInfo( m_reportSource, m_subject, CORE::UInt32ToString( (UInt32) ( made.size() - kept.size() ) ) + " generated level(s) left out: they save less than " +
                                                     CORE::UInt32ToString( (UInt32) ( m_settings.GetMinimumSaving() * 100.0f + 0.5f ) ) + " percent of the triangles of the level before (minimumSaving)" );
    for ( size_t l=0; l<kept.size(); ++l )
    {
        m_targets.push_back( TMadeKey( 0, ToTarget( kept[ l ].GetReduction() ) ) );
        m_values.push_back( CLodTable::ToStrategyValue( kept[ l ].GetScreenRelativeHeight(), lodBias ) );
    }
    return Finish();
}
/*-------------------------------------------------------------------------*/
UInt32
CSimplifiedLevels::MakeGenerated( const ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated, Float32 unitsToCentimetres, Float32 lodBias, CLodTable::TLevelVector& levels )
{GUCEF_TRACE;

    levels.clear();
    m_targets.clear();
    m_values.clear();
    CLodReductionPlan plan;
    if ( generated.empty() || !plan.Build( generated, lodBias, m_reportSource, m_subject, m_report ) ||
         !plan.Apply( *this, unitsToCentimetres, GetRadius( m_source ), m_reportSource, m_subject, m_report ) )
    {
        m_targets.clear();
        m_values.clear();
        return 0;
    }
    plan.GetTable( levels );
    return Finish();
}
/*-------------------------------------------------------------------------*/
UInt32
CSimplifiedLevels::Finish( void )
{GUCEF_TRACE;

    // levels that were made while the plan was fitted can have left vertices that no level uses
    bool hasSpare = false;
    for ( TMadeLevelMap::const_iterator m=m_made.begin(); m!=m_made.end(); ++m )
        hasSpare = hasSpare || ( (*m).second.m_addedVertices > 0 && std::find( m_targets.begin(), m_targets.end(), (*m).first ) == m_targets.end() );
    if ( hasSpare )
        StartSimplifiers();

    m_levels.clear();
    m_levels.resize( m_mesh.subMeshes.size() );
    for ( size_t l=0; l<m_targets.size(); ++l )
    {
        ASSETCONVERTER::CMeshSimplifyLevel level( GetMade( m_targets[ l ] ) );
        m_simplifiers[ m_targets[ l ].first ]->MeasureDeviation( level );
        for ( size_t s=0; s<m_levels.size(); ++s )
            m_levels[ s ].push_back( level.m_indices[ s ].empty() ? TUInt32Vector( 3, 0 ) : level.m_indices[ s ] );
        m_report.AddInfo( m_reportSource, m_subject, "level of detail " + CORE::UInt32ToString( (UInt32) l + 1 ) + ": " + level.ToString() );
    }
    return (UInt32) m_targets.size();
}
/*-------------------------------------------------------------------------*/
bool
CSimplifiedLevels::UsesWeights( void ) const
{GUCEF_TRACE;

    return true;
}
/*-------------------------------------------------------------------------*/
const ASSETCONVERTER::CAssetMesh&
CSimplifiedLevels::GetMesh( void ) const
{GUCEF_TRACE;

    return m_mesh;
}
/*-------------------------------------------------------------------------*/
const GUCEF::vector< CSimplifiedLevels::TIndicesVector >&
CSimplifiedLevels::GetLevels( void ) const
{GUCEF_TRACE;

    return m_levels;
}
/*-------------------------------------------------------------------------*/
const CSimplifiedLevels::TFloatVector&
CSimplifiedLevels::GetValues( void ) const
{GUCEF_TRACE;

    return m_values;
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
