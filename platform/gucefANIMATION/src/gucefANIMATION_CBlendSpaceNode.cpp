/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#include "gucefANIMATION_CAnimationGraphInstance.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H ? */

#ifndef GUCEF_ANIMATION_CPOSEBLENDER_H
#include "gucefANIMATION_CPoseBlender.h"
#define GUCEF_ANIMATION_CPOSEBLENDER_H
#endif /* GUCEF_ANIMATION_CPOSEBLENDER_H ? */

#ifndef GUCEF_ANIMATION_CPOSESTACK_H
#include "gucefANIMATION_CPoseStack.h"
#define GUCEF_ANIMATION_CPOSESTACK_H
#endif /* GUCEF_ANIMATION_CPOSESTACK_H ? */

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#include "gucefANIMATION_CBlendSpaceNode.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CBlendSpaceNode::KindName1D = "blendSpace1D";
const char* const CBlendSpaceNode::KindName2D = "blendSpace2D";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CBlendSpaceNode::ReadSamples( const CAnimationGraphNodeDefinition& definition ,
                              bool twoDimensions                              ,
                              CORE::CString::StringVector& clips              ,
                              TFloat32Vector& coordinates                     ,
                              TFloat32Vector& speeds                          ,
                              CORE::CString& problem                          )
{GUCEF_TRACE;

    const CORE::CDataNode* samples = definition.GetChild( "samples" );
    UInt32 index = 0;
    if ( GUCEF_NULL != samples )
    {
        CORE::CDataNode::const_iterator i = samples->ConstBegin();
        while ( i != samples->ConstEnd() )
        {
            const CORE::CDataNode& sample = *(*i);
            const CORE::CString where = "samples[" + CORE::ToString( index ) + "]";
            const CORE::CString clip = ReadStringMember( sample, "clip" );
            if ( clip.IsNULLOrEmpty() )
            {
                problem = where + ": a clip path is required";
                return false;
            }
            Float32 at[ 2 ] = { 0.0f, 0.0f };
            if ( twoDimensions )
            {
                const CORE::CDataNode* atNode = sample.FindChild( "at" );
                if ( GUCEF_NULL == atNode || !ReadFloat32Array( *atNode, at, 2 ) )
                {
                    problem = where + ": \"at\" must be an array of two numbers";
                    return false;
                }
            }
            else
            {
                const CORE::CVariant& value = sample.GetAttributeValueOrChildValueByName( "at" );
                const Float64 number = value.IsNULLOrEmpty() ? 1.0e300 : value.AsFloat64( 1.0e300, true );
                if ( !( fabs( number ) <= 3.0e38 ) )
                {
                    problem = where + ": \"at\" must be a number";
                    return false;
                }
                at[ 0 ] = static_cast< Float32 >( number );
            }
            Float32 sampleSpeed = 1.0f;
            const CORE::CVariant& speedValue = sample.GetAttributeValueOrChildValueByName( "speed" );
            if ( !speedValue.IsNULLOrEmpty() )
            {
                const Float64 number = speedValue.AsFloat64( 1.0e300, true );
                if ( !( number > 0.0 && number <= 3.0e38 ) )
                {
                    problem = where + ": \"speed\" must be a number above 0";
                    return false;
                }
                sampleSpeed = static_cast< Float32 >( number );
            }
            clips.push_back( clip );
            speeds.push_back( sampleSpeed );
            coordinates.push_back( at[ 0 ] );
            if ( twoDimensions )
                coordinates.push_back( at[ 1 ] );
            ++index;
            ++i;
        }
    }
    if ( 0 == index )
    {
        problem = "samples: at least one sample is required";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CBlendSpaceNode::SSpaceSettings::SSpaceSettings( void )
    : triangles()
    , hasGrid( false )
    , gridSamples()
    , gridWeights()
{GUCEF_TRACE;

    gridDivisions[ 0 ] = gridDivisions[ 1 ] = 0;
    gridMinimum[ 0 ] = gridMinimum[ 1 ] = 0.0f;
    gridMaximum[ 0 ] = gridMaximum[ 1 ] = 0.0f;
    hasRange[ 0 ] = hasRange[ 1 ] = false;
    rangeMinimum[ 0 ] = rangeMinimum[ 1 ] = 0.0f;
    rangeMaximum[ 0 ] = rangeMaximum[ 1 ] = 0.0f;
    wrap[ 0 ] = wrap[ 1 ] = false;
    smoothingType[ 0 ] = smoothingType[ 1 ] = CBlendSpaceInputFilter::TYPE_NONE;
    smoothingTime[ 0 ] = smoothingTime[ 1 ] = 0.0f;
    smoothingDamping[ 0 ] = smoothingDamping[ 1 ] = 1.0f;
    smoothingMaxSpeed[ 0 ] = smoothingMaxSpeed[ 1 ] = 0.0f;
    weightSpeed = 0.0f;
    weightEaseInOut = true;
}

/*-------------------------------------------------------------------------*/

/** The numbers of an array node: false for a child that is not a finite number */
static bool
ReadNumberList( const CORE::CDataNode& arrayNode, GUCEF::vector< Float32 >& numbers )
{GUCEF_TRACE;

    numbers.clear();
    CORE::CDataNode::const_iterator i = arrayNode.ConstBegin();
    while ( i != arrayNode.ConstEnd() )
    {
        const Float64 value = (*i)->GetValue().AsFloat64( 1.0e300, true );
        if ( !( fabs( value ) <= 3.0e38 ) )
            return false;
        numbers.push_back( static_cast< Float32 >( value ) );
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Reads the range member 'name' ( [ min, max ] ) of an axis and its wrap flag 'wrapName' */
static bool
ReadAxisRange( const CAnimationGraphNodeDefinition& definition ,
               const char* name                                ,
               const char* wrapName                            ,
               bool& hasRange                                  ,
               Float32& minimum                                ,
               Float32& maximum                                ,
               bool& wrap                                      ,
               CORE::CString& problem                          )
{GUCEF_TRACE;

    wrap = definition.GetBool( wrapName, false );
    const CORE::CDataNode* node = definition.GetChild( name );
    hasRange = false;
    if ( GUCEF_NULL != node )
    {
        Float32 values[ 2 ];
        if ( !ReadFloat32Array( *node, values, 2 ) || !( values[ 1 ] > values[ 0 ] ) )
        {
            problem = CORE::CString( name ) + ": must be an array of two numbers, the second above the first";
            return false;
        }
        hasRange = true;
        minimum = values[ 0 ];
        maximum = values[ 1 ];
    }
    if ( wrap && !hasRange )
    {
        problem = CORE::CString( wrapName ) + ": wrapping needs \"" + name + "\"";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpaceNode::ReadSpaceSettings( const CAnimationGraphNodeDefinition& definition ,
                                    bool twoDimensions                              ,
                                    UInt32 sampleCount                              ,
                                    SSpaceSettings& settings                        ,
                                    CORE::CString& problem                          )
{GUCEF_TRACE;

    settings = SSpaceSettings();
    const UInt32 axes = twoDimensions ? 2 : 1;

    if ( twoDimensions )
    {
        if ( !ReadAxisRange( definition, "rangeX", "wrapX", settings.hasRange[ 0 ], settings.rangeMinimum[ 0 ], settings.rangeMaximum[ 0 ], settings.wrap[ 0 ], problem ) ||
             !ReadAxisRange( definition, "rangeY", "wrapY", settings.hasRange[ 1 ], settings.rangeMinimum[ 1 ], settings.rangeMaximum[ 1 ], settings.wrap[ 1 ], problem ) )
            return false;
    }
    else
    {
        if ( !ReadAxisRange( definition, "range", "wrap", settings.hasRange[ 0 ], settings.rangeMinimum[ 0 ], settings.rangeMaximum[ 0 ], settings.wrap[ 0 ], problem ) )
            return false;
    }

    const CORE::CDataNode* smoothing = definition.GetChild( "smoothing" );
    if ( GUCEF_NULL != smoothing )
    {
        UInt32 axis = 0;
        CORE::CDataNode::const_iterator i = smoothing->ConstBegin();
        while ( i != smoothing->ConstEnd() )
        {
            if ( axis >= axes )
            {
                problem = "smoothing: " + CORE::ToString( axes ) + " entry(ies) expected, one per axis";
                return false;
            }
            const CORE::CDataNode& entry = *(*i);
            const CORE::CString typeName = entry.GetAttributeValueOrChildValueByName( "type" ).AsString();
            if ( !typeName.IsNULLOrEmpty() && !CBlendSpaceInputFilter::FromString( typeName, settings.smoothingType[ axis ] ) )
            {
                problem = "smoothing[" + CORE::ToString( axis ) + "].type: unknown type \"" + typeName + "\" (none, average, linear, cubic, easeInOut, exponential, springDamper)";
                return false;
            }
            const Float64 time = entry.GetAttributeValueOrChildValueByName( "time" ).AsFloat64( 0.0, true );
            const Float64 damping = entry.GetAttributeValueOrChildValueByName( "dampingRatio" ).AsFloat64( 1.0, true );
            const Float64 maxSpeed = entry.GetAttributeValueOrChildValueByName( "maxSpeed" ).AsFloat64( 0.0, true );
            if ( !( time >= 0.0 && time <= 3.0e38 ) || !( damping >= 0.0 && damping <= 3.0e38 ) || !( maxSpeed >= 0.0 && maxSpeed <= 3.0e38 ) )
            {
                problem = "smoothing[" + CORE::ToString( axis ) + "]: time, dampingRatio and maxSpeed must be numbers of 0 or more";
                return false;
            }
            settings.smoothingTime[ axis ] = static_cast< Float32 >( time );
            settings.smoothingDamping[ axis ] = static_cast< Float32 >( damping );
            settings.smoothingMaxSpeed[ axis ] = static_cast< Float32 >( maxSpeed );
            ++axis;
            ++i;
        }
    }
    if ( !definition.GetFloat( "weightSpeed", 0.0f, settings.weightSpeed ) || !( settings.weightSpeed >= 0.0f ) )
    {
        problem = "weightSpeed: must be a number of 0 or more";
        return false;
    }
    settings.weightEaseInOut = definition.GetBool( "weightEaseInOut", true );

    const CORE::CDataNode* triangles = definition.GetChild( "triangles" );
    const CORE::CDataNode* grid = definition.GetChild( "grid" );
    if ( GUCEF_NULL != triangles && GUCEF_NULL != grid )
    {
        problem = "triangles and grid: only one of them can be given";
        return false;
    }

    if ( GUCEF_NULL != triangles )
    {
        if ( !twoDimensions )
        {
            problem = "triangles: only a 2D blend space has triangles";
            return false;
        }
        if ( definition.GetString( "mode" ) == "directional" )
        {
            problem = "triangles: not available in the directional mode";
            return false;
        }
        UInt32 position = 0;
        CORE::CDataNode::const_iterator i = triangles->ConstBegin();
        while ( i != triangles->ConstEnd() )
        {
            GUCEF::vector< Float32 > corners;
            if ( !ReadNumberList( *(*i), corners ) || 3 != corners.size() )
            {
                problem = "triangles[" + CORE::ToString( position ) + "]: must be an array of three sample indices";
                return false;
            }
            for ( UInt32 k=0; k<3; ++k )
            {
                if ( !( corners[ k ] >= 0.0f && corners[ k ] < static_cast< Float32 >( sampleCount ) ) || corners[ k ] != floorf( corners[ k ] ) )
                {
                    problem = "triangles[" + CORE::ToString( position ) + "]: sample index " + CORE::ToString( static_cast< Int32 >( corners[ k ] ) ) + " is not a sample";
                    return false;
                }
                settings.triangles.push_back( static_cast< UInt32 >( corners[ k ] ) );
            }
            ++position;
            ++i;
        }
        if ( 0 == position )
        {
            problem = "triangles: at least one triangle is required";
            return false;
        }
    }

    if ( GUCEF_NULL != grid )
    {
        settings.hasGrid = true;
        GUCEF::vector< Float32 > numbers;
        const CORE::CDataNode* divisions = grid->FindChild( "divisions" );
        if ( GUCEF_NULL == divisions || !ReadNumberList( *divisions, numbers ) || axes != numbers.size() )
        {
            problem = "grid.divisions: must be an array of " + CORE::ToString( axes ) + " whole number(s) of 1 or more";
            return false;
        }
        UInt64 points = 1;
        for ( UInt32 a=0; a<axes; ++a )
        {
            if ( !( numbers[ a ] >= 1.0f && numbers[ a ] <= 65535.0f ) || numbers[ a ] != floorf( numbers[ a ] ) )
            {
                problem = "grid.divisions: must be an array of " + CORE::ToString( axes ) + " whole number(s) of 1 or more";
                return false;
            }
            settings.gridDivisions[ a ] = static_cast< UInt32 >( numbers[ a ] );
            points *= settings.gridDivisions[ a ] + 1;
        }
        const char* const boundNames[ 2 ] = { "min", "max" };
        for ( UInt32 b=0; b<2; ++b )
        {
            const CORE::CDataNode* bound = grid->FindChild( boundNames[ b ] );
            if ( GUCEF_NULL == bound || !ReadNumberList( *bound, numbers ) || axes != numbers.size() )
            {
                problem = CORE::CString( "grid." ) + boundNames[ b ] + ": must be an array of " + CORE::ToString( axes ) + " number(s)";
                return false;
            }
            for ( UInt32 a=0; a<axes; ++a )
                ( 0 == b ? settings.gridMinimum : settings.gridMaximum )[ a ] = numbers[ a ];
        }
        for ( UInt32 a=0; a<axes; ++a )
        {
            if ( !( settings.gridMaximum[ a ] > settings.gridMinimum[ a ] ) )
            {
                problem = "grid: max must be above min";
                return false;
            }
        }

        settings.gridSamples.assign( static_cast< size_t >( 3 * points ), -1 );
        settings.gridWeights.assign( static_cast< size_t >( 3 * points ), 0.0f );
        const CORE::CDataNode* elements = grid->FindChild( "elements" );
        UInt64 element = 0;
        if ( GUCEF_NULL != elements )
        {
            CORE::CDataNode::const_iterator i = elements->ConstBegin();
            while ( i != elements->ConstEnd() )
            {
                if ( element >= points )
                {
                    problem = "grid.elements: more than the " + CORE::ToString( (UInt32) points ) + " grid points";
                    return false;
                }
                UInt32 entry = 0;
                CORE::CDataNode::const_iterator e = (*i)->ConstBegin();
                while ( e != (*i)->ConstEnd() )
                {
                    Float32 pair[ 2 ];
                    if ( entry >= 3 || !ReadFloat32Array( *(*e), pair, 2 ) ||
                         !( pair[ 0 ] >= 0.0f && pair[ 0 ] < static_cast< Float32 >( sampleCount ) ) || pair[ 0 ] != floorf( pair[ 0 ] ) || !( pair[ 1 ] >= 0.0f ) )
                    {
                        problem = "grid.elements[" + CORE::ToString( (UInt32) element ) + "]: at most 3 [ sampleIndex, weight ] pairs of an existing sample and a weight of 0 or more";
                        return false;
                    }
                    settings.gridSamples[ static_cast< size_t >( 3 * element + entry ) ] = static_cast< Int32 >( pair[ 0 ] );
                    settings.gridWeights[ static_cast< size_t >( 3 * element + entry ) ] = pair[ 1 ];
                    ++entry;
                    ++e;
                }
                ++element;
                ++i;
            }
        }
        if ( element != points )
        {
            problem = "grid.elements: " + CORE::ToString( (UInt32) points ) + " grid point(s) need an element each, found " + CORE::ToString( (UInt32) element );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpaceNode::BuildSpace( bool twoDimensions                  ,
                             TBlendSpace2DMode mode              ,
                             const TFloat32Vector& coordinates   ,
                             UInt32 count                        ,
                             const SSpaceSettings& settings      ,
                             CBlendSpace1D* space1D              ,
                             CBlendSpace2D* space2D              ,
                             CORE::CString& problem              )
{GUCEF_TRACE;

    if ( twoDimensions )
    {
        if ( settings.hasGrid )
        {
            if ( !space2D->BuildGrid( count, settings.gridMinimum, settings.gridMaximum, settings.gridDivisions, &settings.gridSamples[ 0 ], &settings.gridWeights[ 0 ] ) )
            {
                problem = "grid: the grid cannot be used";
                return false;
            }
            return true;
        }
        if ( !settings.triangles.empty() )
        {
            if ( !space2D->BuildWithTriangles( &coordinates[ 0 ], count, &settings.triangles[ 0 ], static_cast< UInt32 >( settings.triangles.size() / 3 ) ) )
            {
                problem = "triangles: a triangle has no area or the positions are not usable";
                return false;
            }
            return true;
        }
        if ( !space2D->Build( &coordinates[ 0 ], count, mode ) )
        {
            problem = "samples: the positions cannot be triangulated";
            return false;
        }
        return true;
    }
    if ( settings.hasGrid )
    {
        if ( !space1D->BuildGrid( count, settings.gridMinimum[ 0 ], settings.gridMaximum[ 0 ], settings.gridDivisions[ 0 ] + 1, &settings.gridSamples[ 0 ], &settings.gridWeights[ 0 ] ) )
        {
            problem = "grid: the grid cannot be used";
            return false;
        }
        return true;
    }
    if ( !space1D->Build( &coordinates[ 0 ], count ) )
    {
        problem = "samples: the positions are not usable";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendSpaceNode::ConditionInput( UInt32 axis, Float32 value ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !m_space.hasRange[ axis ] )
        return value;
    const Float32 low = m_space.rangeMinimum[ axis ];
    const Float32 high = m_space.rangeMaximum[ axis ];
    if ( !( value == value ) )
        return low;
    if ( m_space.wrap[ axis ] )
    {
        const Float32 span = high - low;
        Float32 wrapped = fmodf( value - low, span );
        if ( wrapped < 0.0f )
            wrapped += span;
        return low + wrapped;
    }
    return value < low ? low : ( value > high ? high : value );
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpaceNode::ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                     const CAnimationParameterBlock& parameters      ,
                                     CORE::CString::StringVector& /*inputs*/         ,
                                     CORE::CString& problem                          )
{GUCEF_TRACE;

    const bool twoDimensions = definition.kind == KindName2D;
    CORE::CString::StringVector clips;
    TFloat32Vector coordinates;
    TFloat32Vector speeds;
    if ( !ReadSamples( definition, twoDimensions, clips, coordinates, speeds, problem ) )
        return false;
    SSpaceSettings spaceSettings;
    if ( !ReadSpaceSettings( definition, twoDimensions, static_cast< UInt32 >( clips.size() ), spaceSettings, problem ) )
        return false;
    SPlaybackSettings settings;
    if ( !ReadPlaybackSettings( definition, parameters, settings, problem ) )
        return false;
    CAnimationParameterBlock::SReference reference;
    if ( twoDimensions )
    {
        if ( !ReadNumberParameter( definition, "parameterX", parameters, true, reference, problem ) ||
             !ReadNumberParameter( definition, "parameterY", parameters, true, reference, problem ) )
            return false;
        TBlendSpace2DMode mode = BLENDSPACE2DMODE_TRIANGULATED;
        const CORE::CString modeName = definition.GetString( "mode" );
        if ( !modeName.IsNULLOrEmpty() && !FromString( modeName, mode ) )
        {
            problem = "mode: unknown mode \"" + modeName + "\" (triangulated, directional)";
            return false;
        }
        CBlendSpace2D space;
        return BuildSpace( true, mode, coordinates, static_cast< UInt32 >( clips.size() ), spaceSettings, GUCEF_NULL, &space, problem );
    }
    if ( !ReadNumberParameter( definition, "parameter", parameters, true, reference, problem ) )
        return false;
    CBlendSpace1D space;
    return BuildSpace( false, BLENDSPACE2DMODE_TRIANGULATED, coordinates, static_cast< UInt32 >( clips.size() ), spaceSettings, &space, GUCEF_NULL, problem );
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::CollectClipPaths( const CAnimationGraphNodeDefinition& definition, CORE::CString::StringSet& paths )
{GUCEF_TRACE;

    CORE::CString::StringVector clips;
    TFloat32Vector coordinates;
    TFloat32Vector speeds;
    CORE::CString problem;
    ReadSamples( definition, definition.kind == KindName2D, clips, coordinates, speeds, problem );
    for ( size_t i=0; i<clips.size(); ++i )
        paths.insert( clips[ i ] );
}

/*-------------------------------------------------------------------------*/

CBlendSpaceNode::CBlendSpaceNode( void )
    : CIAnimationGraphNode()
    , m_sources()
    , m_space1D()
    , m_space2D()
    , m_twoDimensions( false )
    , m_x()
    , m_y()
    , m_settings()
    , m_space()
    , m_sampleSpeeds()
    , m_weights()
    , m_targets()
    , m_filters()
    , m_primed( false )
    , m_activeWeights()
    , m_activePoses()
    , m_group()
    , m_syncGroup( -1 )
    , m_maximumActive( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlendSpaceNode::~CBlendSpaceNode()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::Release( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sources.size(); ++i )
        GUCEF_DELETE m_sources[ i ];
    m_sources.clear();
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpaceNode::ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& parameters      ,
                                   CORE::CString::StringVector& inputs             ,
                                   CORE::CString& problem                          ) const
{GUCEF_TRACE;

    return ValidateDefinition( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::GetClipPaths( const CAnimationGraphNodeDefinition& definition, CORE::CString::StringSet& paths ) const
{GUCEF_TRACE;

    CollectClipPaths( definition, paths );
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpaceNode::Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 nodeIndex, SInstantiateContext& context )
{GUCEF_TRACE;

    Release();
    const CAnimationParameterBlock& parameters = context.graph->GetParameters();
    CORE::CString::StringVector inputs;
    if ( !ValidateDefinition( definition, parameters, inputs, context.problem ) ||
         !ReadPlaybackSettings( definition, parameters, m_settings, context.problem ) )
        return false;

    m_twoDimensions = definition.kind == KindName2D;
    CORE::CString::StringVector clips;
    TFloat32Vector coordinates;
    if ( !ReadSamples( definition, m_twoDimensions, clips, coordinates, m_sampleSpeeds, context.problem ) )
        return false;
    const UInt32 count = static_cast< UInt32 >( clips.size() );
    if ( !ReadSpaceSettings( definition, m_twoDimensions, count, m_space, context.problem ) )
        return false;
    if ( m_twoDimensions )
    {
        TBlendSpace2DMode mode = BLENDSPACE2DMODE_TRIANGULATED;
        FromString( definition.GetString( "mode" ), mode );
        ReadNumberParameter( definition, "parameterX", parameters, true, m_x, context.problem );
        ReadNumberParameter( definition, "parameterY", parameters, true, m_y, context.problem );
        if ( !BuildSpace( true, mode, coordinates, count, m_space, GUCEF_NULL, &m_space2D, context.problem ) )
            return false;
        m_maximumActive = m_space2D.GetMaximumActiveSamples();
        if ( m_space2D.IsGrid() && m_maximumActive > 12 )
            m_maximumActive = 12;
    }
    else
    {
        ReadNumberParameter( definition, "parameter", parameters, true, m_x, context.problem );
        if ( !BuildSpace( false, BLENDSPACE2DMODE_TRIANGULATED, coordinates, count, m_space, &m_space1D, GUCEF_NULL, context.problem ) )
            return false;
        m_maximumActive = count < 2 ? count : 2;
        if ( m_space1D.IsGrid() )
            m_maximumActive = count < 6 ? count : 6;
    }

    for ( UInt32 s=0; s<count; ++s )
    {
        CAnimationGraphClipSource* source = GUCEF_NEW CAnimationGraphClipSource();
        m_sources.push_back( source );
        if ( !source->Bind( clips[ s ], m_settings, nodeIndex, context ) )
        {
            context.problem = "samples[" + CORE::ToString( s ) + "]: " + context.problem;
            return false;
        }
    }

    m_weights.assign( count, 0.0f );
    m_targets.assign( count, 0.0f );
    for ( UInt32 a=0; a<2; ++a )
        m_filters[ a ].Setup( m_space.smoothingType[ a ], m_space.smoothingTime[ a ], m_space.smoothingDamping[ a ], m_space.smoothingMaxSpeed[ a ] );
    m_primed = false;
    m_activeWeights.assign( count, 0.0f );
    m_activePoses.assign( count, GUCEF_NULL );
    m_group.Reserve( count );
    m_group.SetUseSyncMarkers( definition.GetBool( "syncMarkers", true ) );
    m_syncGroup = m_settings.syncGroup.IsNULLOrEmpty() ? -1 : context.graph->FindSyncGroup( m_settings.syncGroup );
    if ( m_syncGroup >= 0 && !context.instance->ReserveSyncMembers( static_cast< UInt32 >( m_syncGroup ), count ) )
    {
        context.problem = "sync: the group \"" + m_settings.syncGroup + "\" cannot be reserved";
        return false;
    }
    ComputeWeights( parameters, 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::Reset( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sources.size(); ++i )
        m_sources[ i ]->GetPlayer().Restart();
    m_primed = false;
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::ComputeWeights( const CAnimationParameterBlock& parameters, Float32 dt ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_weights.empty() )
        return;

    Float32 x = ConditionInput( 0, parameters.GetValue( m_x ) );
    Float32 y = m_twoDimensions ? ConditionInput( 1, parameters.GetValue( m_y ) ) : 0.0f;
    const bool primed = m_primed && dt > 0.0f;
    if ( m_filters[ 0 ].IsActive() || m_filters[ 1 ].IsActive() )
    {
        if ( !primed )
        {
            m_filters[ 0 ].Reset( x );
            m_filters[ 1 ].Reset( y );
        }
        else
        {
            x = m_filters[ 0 ].Update( x, dt );
            if ( m_twoDimensions )
                y = m_filters[ 1 ].Update( y, dt );
        }
    }
    const UInt32 count = static_cast< UInt32 >( m_weights.size() );
    if ( m_twoDimensions )
        m_space2D.ComputeWeights( x, y, &m_targets[ 0 ] );
    else
        m_space1D.ComputeWeights( x, &m_targets[ 0 ] );

    const Float32 speed = m_space.weightSpeed;
    if ( !primed || !( speed > 0.0f ) )
    {
        for ( UInt32 s=0; s<count; ++s )
            m_weights[ s ] = m_targets[ s ];
        return;
    }

    const Float32 step = speed * dt;
    Float32 sum = 0.0f;
    for ( UInt32 s=0; s<count; ++s )
    {
        Float32 w = m_weights[ s ];
        const Float32 target = m_targets[ s ];
        if ( m_space.weightEaseInOut )
        {
            w += ( target - w ) * ( step < 1.0f ? step : 1.0f );
        }
        else
        {
            const Float32 difference = target - w;
            w = fabsf( difference ) <= step ? target : w + ( difference > 0.0f ? step : -step );
        }
        if ( w < 1.0e-5f )
            w = 0.0f;
        m_weights[ s ] = w;
        sum += w;
    }
    if ( sum > 0.0f )
    {
        for ( UInt32 s=0; s<count; ++s )
            m_weights[ s ] /= sum;
    }
    else
    {
        for ( UInt32 s=0; s<count; ++s )
            m_weights[ s ] = m_targets[ s ];
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    ComputeWeights( *context.parameters, context.dt );
    m_primed = true;
    const UInt32 count = static_cast< UInt32 >( m_sources.size() );
    for ( UInt32 s=0; s<count; ++s )
    {
        m_sources[ s ]->ApplySpeed( m_settings, *context.parameters );
        if ( 1.0f != m_sampleSpeeds[ s ] )
        {
            CAnimationPlayer& player = m_sources[ s ]->GetPlayer();
            player.SetSpeed( player.GetSpeed() * m_sampleSpeeds[ s ] );
        }
    }

    if ( m_syncGroup >= 0 )
    {
        CAnimationSyncGroup* group = context.instance->GetSyncGroup( static_cast< UInt32 >( m_syncGroup ) );
        if ( GUCEF_NULL != group )
        {
            // every sample joins, those of weight 0 too: they follow the phase without playing
            for ( UInt32 s=0; s<count; ++s )
                group->AddMember( m_sources[ s ]->GetPlayer(), weight * m_weights[ s ] );
            return;
        }
    }
    m_group.Clear();
    for ( UInt32 s=0; s<count; ++s )
        m_group.AddMember( m_sources[ s ]->GetPlayer(), m_weights[ s ] );
    m_group.Advance( context.dt, context.events, context.rootMotion, weight );
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpaceNode::Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = static_cast< UInt32 >( m_sources.size() );
    UInt32 active = 0;
    UInt32 single = 0;
    for ( UInt32 s=0; s<count; ++s )
    {
        if ( m_weights[ s ] > 0.0f )
        {
            ++active;
            single = s;
        }
    }
    if ( 0 == active )
        return false;
    if ( 1 == active )
        return m_sources[ single ]->Evaluate( out );

    UInt32 pushed = 0;
    bool ok = true;
    for ( UInt32 s=0; s<count && ok; ++s )
    {
        if ( !( m_weights[ s ] > 0.0f ) )
            continue;
        CPose* pose = context.poses->Push();
        if ( GUCEF_NULL == pose )
        {
            ok = false;
            break;
        }
        m_activePoses[ pushed ] = pose;
        m_activeWeights[ pushed ] = m_weights[ s ];
        ++pushed;
        ok = m_sources[ s ]->Evaluate( *pose );
    }
    if ( ok )
        ok = CPoseBlender::BlendN( &m_activePoses[ 0 ], &m_activeWeights[ 0 ], pushed, out );
    for ( UInt32 p=0; p<pushed; ++p )
        context.poses->Pop();
    return ok;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSpaceNode::GetPoseStackDepth( void ) const
{GUCEF_TRACE;

    return m_maximumActive > 1 ? m_maximumActive : 0;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendSpaceNode::GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = static_cast< UInt32 >( m_sources.size() );
    if ( 0 == count )
        return 0.0f;
    UInt32 leader = 0;
    for ( UInt32 s=1; s<count; ++s )
    {
        if ( m_weights[ s ] > m_weights[ leader ] )
            leader = s;
    }
    return m_sources[ leader ]->GetPlayer().GetNormalizedTime();
}

/*-------------------------------------------------------------------------*/

Float32
CBlendSpaceNode::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = static_cast< UInt32 >( m_sources.size() );
    if ( 0 == count )
        return 0.0f;
    UInt32 leader = 0;
    for ( UInt32 s=1; s<count; ++s )
    {
        if ( m_weights[ s ] > m_weights[ leader ] )
            leader = s;
    }
    const CAnimationPlayer& player = m_sources[ leader ]->GetPlayer();
    return 0.0f != player.GetSpeed() ? ( player.GetRangeEnd() - player.GetRangeStart() ) / fabsf( player.GetSpeed() ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::SetNormalizedTime( Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t s=0; s<m_sources.size(); ++s )
    {
        CAnimationPlayer& player = m_sources[ s ]->GetPlayer();
        const Float32 start = player.GetRangeStart();
        player.SetTime( static_cast< Float64 >( start ) + static_cast< Float64 >( time ) * ( static_cast< Float64 >( player.GetRangeEnd() ) - start ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::SetRootMotionMode( TRootMotionMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t s=0; s<m_sources.size(); ++s )
        m_sources[ s ]->GetPlayer().SetRootMotionMode( mode );
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSpaceNode::GetSampleCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_sources.size() );
}

/*-------------------------------------------------------------------------*/

Float32
CBlendSpaceNode::GetSampleWeight( UInt32 sample ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return sample < m_weights.size() ? m_weights[ sample ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

CAnimationPlayer&
CBlendSpaceNode::GetSamplePlayer( UInt32 sample ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( sample < m_sources.size() );
    return m_sources[ sample ]->GetPlayer();
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::ReleaseOwnerThread( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t i=0; i<m_sources.size(); ++i )
        m_sources[ i ]->GetPlayer().ReleaseOwnerThread();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
