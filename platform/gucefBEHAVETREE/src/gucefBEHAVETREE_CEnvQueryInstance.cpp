/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_MATH_CTPOLARCOORDINATES_H
#include "gucefMATH_CTPolarCoordinates.h"
#define GUCEF_MATH_CTPOLARCOORDINATES_H
#endif /* GUCEF_MATH_CTPOLARCOORDINATES_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */


#include "gucefBEHAVETREE_CEnvQueryInstance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
IsHigherScore( const CEnvQueryItem& a, const CEnvQueryItem& b )
{GUCEF_TRACE;

    return a.GetScore() > b.GetScore();
}

/*-------------------------------------------------------------------------*/

CEnvQueryInstance::CEnvQueryInstance( const CEnvQueryDefinition& definition, const CIEnvQueryWorld& world, const UInt64 randomSeed )
    : m_definition( definition )
    , m_world( &world )
    , m_querierLocation()
    , m_parameters( definition.GetParameters() )
    , m_random( MATH::CPcg32( randomSeed, 7 ) )
    , m_results()
    , m_selectedOption( -1 )
    , m_generatedItemCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEnvQueryInstance::~CEnvQueryInstance()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CEnvQueryInstance::SetQuerierLocation( const MATH::TFloat32Vector3D& location )
{GUCEF_TRACE;

    m_querierLocation = location;
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Vector3D&
CEnvQueryInstance::GetQuerierLocation( void ) const
{GUCEF_TRACE;

    return m_querierLocation;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryInstance::SetParameter( const CString& name, const Float32 value )
{GUCEF_TRACE;

    m_parameters[ name ] = value;
}

/*-------------------------------------------------------------------------*/

const TEnvQueryItemVector&
CEnvQueryInstance::GetResults( void ) const
{GUCEF_TRACE;

    return m_results;
}

/*-------------------------------------------------------------------------*/

const CEnvQueryItem*
CEnvQueryInstance::GetBestItem( void ) const
{GUCEF_TRACE;

    const CEnvQueryItem* best = GUCEF_NULL;
    for ( size_t i=0; i<m_results.size(); ++i )
        if ( GUCEF_NULL == best || m_results[ i ].GetScore() > best->GetScore() )
            best = &m_results[ i ];
    return best;
}

/*-------------------------------------------------------------------------*/

Int32
CEnvQueryInstance::GetSelectedOption( void ) const
{GUCEF_TRACE;

    return m_selectedOption;
}

/*-------------------------------------------------------------------------*/

UInt32
CEnvQueryInstance::GetGeneratedItemCount( void ) const
{GUCEF_TRACE;

    return m_generatedItemCount;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CEnvQueryInstance::GetContextLocation( const TEnvQueryContextType context, const MATH::TFloat32Vector3D& location ) const
{GUCEF_TRACE;

    return ENVQUERYCONTEXT_QUERIER == context ? m_querierLocation : location;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryInstance::GenerateGrid( const MATH::TFloat32Vector3D& center, const Float32 halfSize, const Float32 space, TEnvQueryItemVector& items ) const
{GUCEF_TRACE;

    if ( space <= 0.0f || halfSize < 0.0f )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EnvQueryInstance: a grid needs a space between points above 0 and a size of at least 0" );
        return;
    }
    const Int32 countPerSide = (Int32) ( (Float64) halfSize * 2.0 / (Float64) space + 1.0 );
    for ( Int32 x=0; x<countPerSide; ++x )
    {
        for ( Int32 y=0; y<countPerSide; ++y )
        {
            const MATH::TFloat32Vector3D offset( -halfSize + (Float32) x * space, -halfSize + (Float32) y * space, 0.0f );
            items.push_back( CEnvQueryItem( center + offset, 0 ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryInstance::GenerateRing( const MATH::TFloat32Vector3D& center, const Float32 radius, const Int32 pointCount, const Float32 arcDirection, const Float32 arcAngle, const Float32 offsetDegrees, TEnvQueryItemVector& items ) const
{GUCEF_TRACE;

    const bool isFullCircle = arcAngle >= 360.0f;
    for ( Int32 p=0; p<pointCount; ++p )
    {
        Float32 degrees = 0.0f;
        if ( isFullCircle )
            degrees = arcDirection + offsetDegrees + 360.0f * (Float32) p / (Float32) pointCount;
        else if ( 1 == pointCount )
            degrees = arcDirection;
        else
            degrees = arcDirection - arcAngle * 0.5f + offsetDegrees + arcAngle * (Float32) p / (Float32) ( pointCount - 1 );

        const MATH::TFloat32PolarCoordinates polar( radius, MATH::TFloat32Radian( MATH::TFloat32Degree( degrees ) ) );
        const MATH::TFloat32Vector2D planar = polar.ToCartesian();
        items.push_back( CEnvQueryItem( center + MATH::TFloat32Vector3D( planar.x, planar.y, 0.0f ), 0 ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryInstance::GenerateItems( const CEnvQueryGeneratorDefinition& generator, TEnvQueryItemVector& items ) const
{GUCEF_TRACE;

    const MATH::TFloat32Vector3D center = GetContextLocation( generator.GetCenterContext(), generator.GetCenterLocation() );
    switch ( generator.GetGeneratorType() )
    {
        case ENVQUERYGENERATOR_DONUT:
        {
            const Float32 inner = generator.GetInnerRadius().Resolve( m_parameters );
            const Float32 outer = generator.GetOuterRadius().Resolve( m_parameters );
            const Int32 rings = generator.GetRingCount();
            const Int32 points = generator.GetPointsPerRing();
            const bool isFullCircle = generator.GetArcAngle() >= 360.0f;
            const Float32 step = isFullCircle ? 360.0f / (Float32) ( points > 0 ? points : 1 ) :
                                                generator.GetArcAngle() / (Float32) ( points > 1 ? points - 1 : 1 );
            for ( Int32 ring=0; ring<rings; ++ring )
            {
                const Float32 radius = 1 == rings ? inner : inner + ( outer - inner ) * (Float32) ring / (Float32) ( rings - 1 );
                const Float32 offset = generator.IsSpiralPatternUsed() ? step * (Float32) ring / (Float32) rings : 0.0f;
                GenerateRing( center, radius, points, generator.GetArcDirection(), generator.GetArcAngle(), offset, items );
            }
            break;
        }
        case ENVQUERYGENERATOR_SIMPLE_GRID:
        {
            GenerateGrid( center, generator.GetGridSize().Resolve( m_parameters ), generator.GetSpaceBetween().Resolve( m_parameters ), items );
            break;
        }
        case ENVQUERYGENERATOR_ON_CIRCLE:
        {
            const Float32 radius = generator.GetCircleRadius().Resolve( m_parameters );
            const Float32 space = generator.GetSpaceBetween().Resolve( m_parameters );
            Int32 points = generator.GetNumberOfPoints();
            if ( points <= 0 && space > 0.0f )
            {
                const bool isFullCircle = generator.GetArcAngle() >= 360.0f;
                const Float32 arcRadians = isFullCircle ? MATH::CTMathConstants< Float32 >::TwoPi() : generator.GetArcAngle() * MATH::CTMathConstants< Float32 >::RadiansPerDegree();
                points = (Int32) ( radius * arcRadians / space ) + ( isFullCircle ? 0 : 1 );
            }
            GenerateRing( center, radius, points, generator.GetArcDirection(), generator.GetArcAngle(), 0.0f, items );
            break;
        }
        case ENVQUERYGENERATOR_PATHING_GRID:
        {
            TEnvQueryItemVector grid;
            GenerateGrid( center, generator.GetGridSize().Resolve( m_parameters ), generator.GetSpaceBetween().Resolve( m_parameters ), grid );
            const Float32 maxPath = generator.GetPathDistance().Resolve( m_parameters );
            for ( size_t i=0; i<grid.size(); ++i )
            {
                Float32 length = 0.0f;
                if ( !m_world->PathLength( center, grid[ i ].GetLocation(), length ) )
                    continue;
                if ( maxPath > 0.0f && length > maxPath )
                    continue;
                items.push_back( grid[ i ] );
            }
            break;
        }
        case ENVQUERYGENERATOR_ACTORS_OF_CLASS:
        {
            m_world->GetObjectsOfClass( generator.GetClassName(), items );
            break;
        }
        case ENVQUERYGENERATOR_CURRENT_LOCATION:
        {
            items.push_back( CEnvQueryItem( m_querierLocation, 0 ) );
            break;
        }
        default:
        {
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryInstance::ApplyTest( const CEnvQueryTestDefinition& test, TEnvQueryItemVector& items ) const
{GUCEF_TRACE;

    const bool isBoolean = ENVQUERYTEST_TRACE == test.GetTestType() || ( ENVQUERYTEST_PATHFINDING == test.GetTestType() && ENVQUERYPATH_EXISTS == test.GetPathMode() );
    const bool isFilter = ENVQUERYPURPOSE_SCORE != test.GetPurpose();
    const bool isScore = ENVQUERYPURPOSE_FILTER != test.GetPurpose();
    const MATH::TFloat32Vector3D reference = GetContextLocation( test.GetContextType(), test.GetContextLocation() );
    const MATH::TFloat32Vector3D lift( 0.0f, 0.0f, test.GetHeightOffset() );

    GUCEF::vector< Float32 > values( items.size(), 0.0f );
    GUCEF::vector< UInt8 > hasValue( items.size(), 0 );
    for ( size_t i=0; i<items.size(); ++i )
    {
        if ( !items[ i ].IsValid() )
            continue;
        const MATH::TFloat32Vector3D& location = items[ i ].GetLocation();
        const MATH::TFloat32Vector3D delta = location - reference;
        hasValue[ i ] = 1;
        switch ( test.GetTestType() )
        {
            case ENVQUERYTEST_DISTANCE:
            {
                switch ( test.GetDistanceMode() )
                {
                    case ENVQUERYDISTANCE_2D: values[ i ] = MATH::TFloat32Vector2D( delta.x, delta.y ).GetLength(); break;
                    case ENVQUERYDISTANCE_Z: values[ i ] = delta.z; break;
                    case ENVQUERYDISTANCE_ABSOLUTE_Z: values[ i ] = delta.z < 0.0f ? -delta.z : delta.z; break;
                    default: values[ i ] = delta.GetLength(); break;
                }
                break;
            }
            case ENVQUERYTEST_DOT:
            {
                MATH::TFloat32Vector3D toItem;
                MATH::TFloat32Vector3D direction;
                if ( delta.TryNormalize( toItem, 0.0f ) && test.GetDirection().TryNormalize( direction, 0.0f ) )
                {
                    const Float32 product = toItem.Dot( direction );
                    values[ i ] = test.IsDotAbsolute() && product < 0.0f ? -product : product;
                }
                break;
            }
            case ENVQUERYTEST_TRACE:
            {
                values[ i ] = m_world->Trace( reference + lift, location + lift, test.GetParameters() ) ? 1.0f : 0.0f;
                break;
            }
            case ENVQUERYTEST_PATHFINDING:
            {
                if ( ENVQUERYPATH_EXISTS == test.GetPathMode() )
                {
                    values[ i ] = m_world->PathExists( reference, location ) ? 1.0f : 0.0f;
                }
                else
                {
                    Float32 length = 0.0f;
                    hasValue[ i ] = m_world->PathLength( reference, location, length ) ? 1 : 0;
                    values[ i ] = length;
                }
                break;
            }
            default:
            {
                hasValue[ i ] = 0;
                break;
            }
        }
    }

    const Float32 minimum = test.GetMinValue().Resolve( m_parameters );
    const Float32 maximum = test.GetMaxValue().Resolve( m_parameters );
    if ( isFilter )
    {
        for ( size_t i=0; i<items.size(); ++i )
        {
            if ( !items[ i ].IsValid() )
                continue;
            bool isPassing = 0 != hasValue[ i ];
            if ( isPassing )
            {
                if ( isBoolean )
                {
                    isPassing = ( 0.0f != values[ i ] ) == test.IsMatchValue();
                }
                else
                {
                    const TEnvQueryFilterType filterType = test.GetFilterType();
                    if ( ENVQUERYFILTER_MINIMUM == filterType || ENVQUERYFILTER_RANGE == filterType )
                        isPassing = isPassing && values[ i ] >= minimum;
                    if ( ENVQUERYFILTER_MAXIMUM == filterType || ENVQUERYFILTER_RANGE == filterType )
                        isPassing = isPassing && values[ i ] <= maximum;
                }
            }
            if ( !isPassing )
                items[ i ].SetValid( false );
        }
    }

    if ( !isScore )
        return;

    Float32 lowest = 0.0f;
    Float32 highest = 0.0f;
    bool isRangeKnown = false;
    for ( size_t i=0; i<items.size(); ++i )
    {
        if ( !items[ i ].IsValid() || 0 == hasValue[ i ] )
            continue;
        if ( !isRangeKnown )
        {
            lowest = highest = values[ i ];
            isRangeKnown = true;
        }
        else
        {
            if ( values[ i ] < lowest ) lowest = values[ i ];
            if ( values[ i ] > highest ) highest = values[ i ];
        }
    }
    if ( ENVQUERYCLAMP_SPECIFIED == test.GetClampMinType() )
        lowest = test.GetClampMin();
    else if ( ENVQUERYCLAMP_FILTER_THRESHOLD == test.GetClampMinType() && isFilter && ( ENVQUERYFILTER_MINIMUM == test.GetFilterType() || ENVQUERYFILTER_RANGE == test.GetFilterType() ) )
        lowest = minimum;
    if ( ENVQUERYCLAMP_SPECIFIED == test.GetClampMaxType() )
        highest = test.GetClampMax();
    else if ( ENVQUERYCLAMP_FILTER_THRESHOLD == test.GetClampMaxType() && isFilter && ( ENVQUERYFILTER_MAXIMUM == test.GetFilterType() || ENVQUERYFILTER_RANGE == test.GetFilterType() ) )
        highest = maximum;

    for ( size_t i=0; i<items.size(); ++i )
    {
        if ( !items[ i ].IsValid() )
            continue;

        Float32 normalized = 0.0f;
        if ( isBoolean )
            normalized = ( 0.0f != values[ i ] ) == test.IsMatchValue() ? 1.0f : 0.0f;
        else if ( 0 != hasValue[ i ] && highest > lowest )
            normalized = MATH::Clamp01( ( values[ i ] - lowest ) / ( highest - lowest ) );

        Float32 equation = normalized;
        switch ( test.GetScoringEquation() )
        {
            case ENVQUERYSCORING_INVERSE_LINEAR: equation = 1.0f - normalized; break;
            case ENVQUERYSCORING_SQUARE: equation = normalized * normalized; break;
            case ENVQUERYSCORING_CONSTANT: equation = 1.0f; break;
            default: break;
        }
        items[ i ].SetScore( items[ i ].GetScore() + equation * test.GetScoringFactor() );
    }
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryInstance::SelectResults( TEnvQueryItemVector& items )
{GUCEF_TRACE;

    TEnvQueryItemVector valid;
    for ( size_t i=0; i<items.size(); ++i )
        if ( items[ i ].IsValid() )
            valid.push_back( items[ i ] );
    std::stable_sort( valid.begin(), valid.end(), IsHigherScore );

    m_results.clear();
    if ( valid.empty() )
        return;

    switch ( m_definition.GetRunMode() )
    {
        case ENVQUERYRUN_SINGLE_BEST_ITEM:
        {
            m_results.push_back( valid[ 0 ] );
            break;
        }
        case ENVQUERYRUN_SINGLE_RANDOM_ITEM:
        {
            m_results.push_back( valid[ m_random.Below( (UInt32) valid.size() ) ] );
            break;
        }
        case ENVQUERYRUN_RANDOM_BEST_5_PERCENT:
        case ENVQUERYRUN_RANDOM_BEST_25_PERCENT:
        {
            const Float32 share = ENVQUERYRUN_RANDOM_BEST_5_PERCENT == m_definition.GetRunMode() ? 0.05f : 0.25f;
            const Float32 best = valid[ 0 ].GetScore();
            const Float32 threshold = best - ( best < 0.0f ? -best : best ) * share;
            UInt32 candidates = 0;
            while ( candidates < valid.size() && valid[ candidates ].GetScore() >= threshold )
                ++candidates;
            m_results.push_back( valid[ m_random.Below( candidates ) ] );
            break;
        }
        default:
        {
            m_results = valid;
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryInstance::Run( void )
{GUCEF_TRACE;

    m_results.clear();
    m_selectedOption = -1;
    m_generatedItemCount = 0;

    const CEnvQueryDefinition::TOptionVector& options = m_definition.GetOptions();
    for ( size_t o=0; o<options.size(); ++o )
    {
        TEnvQueryItemVector items;
        GenerateItems( options[ o ].GetGenerator(), items );
        const UInt32 generatedCount = (UInt32) items.size();

        const CEnvQueryOptionDefinition::TTestVector& tests = options[ o ].GetTests();
        for ( size_t t=0; t<tests.size(); ++t )
            ApplyTest( tests[ t ], items );

        SelectResults( items );
        if ( !m_results.empty() )
        {
            m_selectedOption = (Int32) o;
            m_generatedItemCount = generatedCount;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
