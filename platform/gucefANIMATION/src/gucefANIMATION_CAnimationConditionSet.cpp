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

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#include "gucefANIMATION_CAnimationConditionSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationConditionSet::SComparison::SComparison( void )
    : parameter()
    , comparison( ANIMATIONCOMPARISON_EQUAL )
    , value( 0.0f )
{

}

/*-------------------------------------------------------------------------*/

CAnimationConditionSet::CAnimationConditionSet( void )
    : m_comparisons()
    , m_groupStarts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAnimationConditionSet::Clear( void )
{GUCEF_TRACE;

    m_comparisons.clear();
    m_groupStarts.clear();
}

/*-------------------------------------------------------------------------*/

bool
CAnimationConditionSet::IsEmpty( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_groupStarts.empty();
}

/*-------------------------------------------------------------------------*/

void
CAnimationConditionSet::BeginGroup( void )
{GUCEF_TRACE;

    m_groupStarts.push_back( static_cast< UInt32 >( m_comparisons.size() ) );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationConditionSet::AddComparison( const SComparison& comparison )
{GUCEF_TRACE;

    if ( !comparison.parameter.IsValid() || comparison.comparison < 0 || comparison.comparison >= ANIMATIONCOMPARISON_COUNT ||
         !( fabsf( comparison.value ) <= 3.0e38f ) )
        return false;
    if ( m_groupStarts.empty() )
        BeginGroup();
    m_comparisons.push_back( comparison );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationConditionSet::GetGroupCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_groupStarts.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationConditionSet::GetComparisonCount( UInt32 group ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( group >= m_groupStarts.size() )
        return 0;
    const UInt32 end = group + 1 < m_groupStarts.size() ? m_groupStarts[ group + 1 ] : static_cast< UInt32 >( m_comparisons.size() );
    return end - m_groupStarts[ group ];
}

/*-------------------------------------------------------------------------*/

const CAnimationConditionSet::SComparison&
CAnimationConditionSet::GetComparison( UInt32 group, UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( group < m_groupStarts.size() && index < GetComparisonCount( group ) );
    return m_comparisons[ m_groupStarts[ group ] + index ];
}

/*-------------------------------------------------------------------------*/

bool
CAnimationConditionSet::Holds( const SComparison& comparison, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( ANIMATIONCOMPARISON_TRIGGER_SET == comparison.comparison )
        return parameters.IsTriggerSet( comparison.parameter.index );
    const Float32 value = parameters.GetValue( comparison.parameter );
    switch ( comparison.comparison )
    {
        case ANIMATIONCOMPARISON_LESS:          return value < comparison.value;
        case ANIMATIONCOMPARISON_LESS_EQUAL:    return value <= comparison.value;
        case ANIMATIONCOMPARISON_GREATER:       return value > comparison.value;
        case ANIMATIONCOMPARISON_GREATER_EQUAL: return value >= comparison.value;
        case ANIMATIONCOMPARISON_EQUAL:         return value == comparison.value;
        case ANIMATIONCOMPARISON_NOT_EQUAL:     return value != comparison.value;
        default:                                return false;
    }
}

/*-------------------------------------------------------------------------*/

Int32
CAnimationConditionSet::Evaluate( const CAnimationParameterBlock& parameters ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 groups = static_cast< UInt32 >( m_groupStarts.size() );
    for ( UInt32 g=0; g<groups; ++g )
    {
        const UInt32 begin = m_groupStarts[ g ];
        const UInt32 end = g + 1 < groups ? m_groupStarts[ g + 1 ] : static_cast< UInt32 >( m_comparisons.size() );
        bool holds = true;
        for ( UInt32 c=begin; c<end && holds; ++c )
            holds = Holds( m_comparisons[ c ], parameters );
        if ( holds )
            return static_cast< Int32 >( g );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CAnimationConditionSet::ConsumeTriggers( CAnimationParameterBlock& parameters, Int32 group ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( group < 0 || static_cast< UInt32 >( group ) >= m_groupStarts.size() )
        return;
    const UInt32 g = static_cast< UInt32 >( group );
    const UInt32 begin = m_groupStarts[ g ];
    const UInt32 end = g + 1 < m_groupStarts.size() ? m_groupStarts[ g + 1 ] : static_cast< UInt32 >( m_comparisons.size() );
    for ( UInt32 c=begin; c<end; ++c )
    {
        if ( ANIMATIONCOMPARISON_TRIGGER_SET == m_comparisons[ c ].comparison )
            parameters.ResetTrigger( m_comparisons[ c ].parameter.index );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAnimationConditionSet::Deserialize( const CORE::CDataNode& whenNode, const CAnimationParameterBlock& parameters, CORE::CString& problem )
{GUCEF_TRACE;

    CAnimationConditionSet parsed;
    UInt32 groupIndex = 0;
    CORE::CDataNode::const_iterator g = whenNode.ConstBegin();
    while ( g != whenNode.ConstEnd() )
    {
        const CORE::CDataNode& group = *(*g);
        parsed.BeginGroup();
        UInt32 comparisonIndex = 0;
        CORE::CDataNode::const_iterator c = group.ConstBegin();
        while ( c != group.ConstEnd() )
        {
            const CORE::CDataNode& entry = *(*c);
            const CORE::CString where = "when[" + CORE::ToString( groupIndex ) + "][" + CORE::ToString( comparisonIndex ) + "]";
            const CORE::CString name = ReadStringMember( entry, "param" );
            SComparison comparison;
            if ( !parameters.ResolveReference( name, comparison.parameter ) )
            {
                problem = where + ": unknown parameter \"" + name + "\"";
                return false;
            }
            const TAnimationParameterType type = parameters.GetType( comparison.parameter.index );
            const CORE::CString op = ReadStringMember( entry, "op" );
            const CORE::CVariant& value = entry.GetAttributeValueOrChildValueByName( "value" );
            if ( ANIMATIONPARAMETERTYPE_TRIGGER == type )
            {
                if ( !op.IsNULLOrEmpty() || !value.IsNULLOrEmpty() )
                {
                    problem = where + ": the trigger \"" + name + "\" takes no comparison";
                    return false;
                }
                comparison.comparison = ANIMATIONCOMPARISON_TRIGGER_SET;
            }
            else
            if ( ANIMATIONPARAMETERTYPE_BOOL == type )
            {
                if ( !op.IsNULLOrEmpty() && op != "==" && op != "!=" )
                {
                    problem = where + ": the bool \"" + name + "\" compares with == or != only";
                    return false;
                }
                const bool expected = value.IsNULLOrEmpty() ? true : value.AsBool( true, true );
                comparison.comparison = op == "!=" ? ANIMATIONCOMPARISON_NOT_EQUAL : ANIMATIONCOMPARISON_EQUAL;
                comparison.value = expected ? 1.0f : 0.0f;
            }
            else
            {
                if ( !FromString( op, comparison.comparison ) || ANIMATIONCOMPARISON_TRIGGER_SET == comparison.comparison || value.IsNULLOrEmpty() )
                {
                    problem = where + ": the number \"" + name + "\" needs an op ( <, <=, >, >=, ==, != ) and a value";
                    return false;
                }
                comparison.value = value.AsFloat32( 0.0f, true );
            }
            if ( !parsed.AddComparison( comparison ) )
            {
                problem = where + ": invalid comparison on \"" + name + "\"";
                return false;
            }
            ++comparisonIndex;
            ++c;
        }
        if ( 0 == comparisonIndex )
        {
            problem = "when[" + CORE::ToString( groupIndex ) + "]: an empty group";
            return false;
        }
        ++groupIndex;
        ++g;
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationConditionSet::Serialize( CORE::CDataNode& whenNode, const CAnimationParameterBlock& parameters ) const
{GUCEF_TRACE;

    for ( UInt32 g=0; g<GetGroupCount(); ++g )
    {
        CORE::CDataNode* group = whenNode.AddChild( CORE::CString( "group" ), GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == group )
            return false;
        for ( UInt32 c=0; c<GetComparisonCount( g ); ++c )
        {
            const SComparison& comparison = GetComparison( g, c );
            CORE::CDataNode* entry = group->AddChild( CORE::CString( "comparison" ), GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == entry || !entry->SetAttribute( "param", parameters.GetReferenceText( comparison.parameter ) ) )
                return false;
            const TAnimationParameterType type = parameters.GetType( comparison.parameter.index );
            if ( ANIMATIONPARAMETERTYPE_TRIGGER == type )
                continue;
            if ( ANIMATIONPARAMETERTYPE_BOOL == type )
            {
                if ( ANIMATIONCOMPARISON_NOT_EQUAL == comparison.comparison && !entry->SetAttribute( "op", CORE::CString( "!=" ) ) )
                    return false;
                if ( !entry->SetAttribute( "value", 0.0f != comparison.value ) )
                    return false;
                continue;
            }
            if ( !entry->SetAttribute( "op", CORE::CString( ToString( comparison.comparison ) ) ) ||
                 !entry->SetAttribute( "value", comparison.value ) )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
