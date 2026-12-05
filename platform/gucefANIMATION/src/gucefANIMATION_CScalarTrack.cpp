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

#include "gucefANIMATION_CScalarTrack.h"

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

CScalarTrack::CScalarTrack( void )
    : CTAnimationValueTrack< Float32 >()
    , m_curve()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CScalarTrack::AreFiniteScalars( const Float32* values, UInt32 count )
{GUCEF_TRACE;

    if ( GUCEF_NULL == values || 0 == count )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( !( 0.0f == values[ i ] - values[ i ] ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CScalarTrack::SetConstant( Float32 value )
{GUCEF_TRACE;

    if ( !AreFiniteScalars( &value, 1 ) )
        return false;
    AssignConstant( value );
    m_curve.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CScalarTrack::SetUniform( Float32 frameRate, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    if ( !AreFiniteScalars( values, count ) || !AssignUniform( frameRate, values, count ) )
        return false;
    m_curve.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CScalarTrack::SetKeyedLinear( const Float32* times, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    if ( !AreFiniteScalars( values, count ) || !AssignKeyed( ANIMATIONTRACKENCODING_KEYED_LINEAR, times, values, count ) )
        return false;
    m_curve.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CScalarTrack::SetKeyedStep( const Float32* times, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    if ( !AreFiniteScalars( values, count ) || !AssignKeyed( ANIMATIONTRACKENCODING_KEYED_STEP, times, values, count ) )
        return false;
    m_curve.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CScalarTrack::SetKeyedCubic( const Float32* times, const Float32* inTangents, const Float32* values, const Float32* outTangents, UInt32 count )
{GUCEF_TRACE;

    if ( !AreValidTimes( times, count ) || !AreFiniteScalars( values, count ) ||
         !AreFiniteScalars( inTangents, count ) || !AreFiniteScalars( outTangents, count ) )
        return false;
    TCurve curve;
    for ( UInt32 i=0; i<count; ++i )
        curve.AddKey( times[ i ], values[ i ], inTangents[ i ], outTangents[ i ] );
    return SetCurve( curve );
}

/*-------------------------------------------------------------------------*/

bool
CScalarTrack::SetCurve( const TCurve& curve )
{GUCEF_TRACE;

    if ( 0 == curve.GetKeyCount() || !( curve.GetStartTime() >= 0.0f ) )
        return false;
    const TCurve copy( curve );
    Reset();
    m_encoding = ANIMATIONTRACKENCODING_KEYED_CUBIC;
    m_curve = copy;
    return true;
}

/*-------------------------------------------------------------------------*/

const CScalarTrack::TCurve&
CScalarTrack::GetCurve( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_curve;
}

/*-------------------------------------------------------------------------*/

UInt32
CScalarTrack::GetKeyCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( ANIMATIONTRACKENCODING_KEYED_CUBIC == m_encoding )
        return m_curve.GetKeyCount();
    return CTAnimationValueTrack< Float32 >::GetKeyCount();
}

/*-------------------------------------------------------------------------*/

Float32
CScalarTrack::GetStartTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( ANIMATIONTRACKENCODING_KEYED_CUBIC == m_encoding )
        return m_curve.GetStartTime();
    return CTAnimationValueTrack< Float32 >::GetStartTime();
}

/*-------------------------------------------------------------------------*/

Float32
CScalarTrack::GetEndTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( ANIMATIONTRACKENCODING_KEYED_CUBIC == m_encoding )
        return m_curve.GetEndTime();
    return CTAnimationValueTrack< Float32 >::GetEndTime();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
