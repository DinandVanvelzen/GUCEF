/*
 *  assetpluginBLEND: One animation curve of an action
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
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#include "assetpluginBLEND_CBlendFile.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H ? */

#include "assetpluginBLEND_CBlendFCurve.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** BezTriple.ipo: the constant, linear and Bezier modes; the others are easing modes */
static const Int64 BezierModeConstant = 0;
static const Int64 BezierModeLinear = 1;
static const Int64 BezierModeBezier = 2;

/** How near to a third of the segment the handles have to be, as a fraction of the segment */
static const Float32 ThirdTolerance = 0.002f;

Float32
Cubic( Float32 a, Float32 b, Float32 c, Float32 d, Float32 t )
{
    const Float32 u = 1.0f - t;
    return u * u * u * a + 3.0f * u * u * t * b + 3.0f * u * t * t * c + t * t * t * d;
}

}

/*-------------------------------------------------------------------------*/

CBlendFCurve::CKey::CKey( void )
    : m_frame( 0.0f )
    , m_value( 0.0f )
    , m_leftFrame( 0.0f )
    , m_leftValue( 0.0f )
    , m_rightFrame( 0.0f )
    , m_rightValue( 0.0f )
    , m_interpolation( INTERPOLATION_LINEAR )
{GUCEF_TRACE;

}

CBlendFCurve::CKey::CKey( Float32 frame, Float32 value, Float32 leftFrame, Float32 leftValue, Float32 rightFrame, Float32 rightValue, EInterpolation interpolation )
    : m_frame( frame )
    , m_value( value )
    , m_leftFrame( leftFrame )
    , m_leftValue( leftValue )
    , m_rightFrame( rightFrame )
    , m_rightValue( rightValue )
    , m_interpolation( interpolation )
{GUCEF_TRACE;

}

Float32 CBlendFCurve::CKey::GetFrame( void ) const { return m_frame; }
Float32 CBlendFCurve::CKey::GetValue( void ) const { return m_value; }
Float32 CBlendFCurve::CKey::GetLeftFrame( void ) const { return m_leftFrame; }
Float32 CBlendFCurve::CKey::GetLeftValue( void ) const { return m_leftValue; }
Float32 CBlendFCurve::CKey::GetRightFrame( void ) const { return m_rightFrame; }
Float32 CBlendFCurve::CKey::GetRightValue( void ) const { return m_rightValue; }
CBlendFCurve::EInterpolation CBlendFCurve::CKey::GetInterpolation( void ) const { return m_interpolation; }

/*-------------------------------------------------------------------------*/

CBlendFCurve::CBlendFCurve( void )
    : m_dataPath()
    , m_arrayIndex( 0 )
    , m_groupName()
    , m_keys()
    , m_isLinearExtrapolated( false )
    , m_cycleBefore( CYCLE_NONE )
    , m_cycleAfter( CYCLE_NONE )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString& CBlendFCurve::GetDataPath( void ) const { return m_dataPath; }
Int32 CBlendFCurve::GetArrayIndex( void ) const { return m_arrayIndex; }
const CORE::CString& CBlendFCurve::GetGroupName( void ) const { return m_groupName; }
UInt32 CBlendFCurve::GetKeyCount( void ) const { return (UInt32) m_keys.size(); }
const CBlendFCurve::CKey& CBlendFCurve::GetKey( UInt32 index ) const { return m_keys[ index < m_keys.size() ? index : m_keys.size() - 1 ]; }
Float32 CBlendFCurve::GetFirstFrame( void ) const { return m_keys.empty() ? 0.0f : m_keys.front().GetFrame(); }
Float32 CBlendFCurve::GetLastFrame( void ) const { return m_keys.empty() ? 0.0f : m_keys.back().GetFrame(); }
bool CBlendFCurve::IsLinearExtrapolated( void ) const { return m_isLinearExtrapolated; }
CBlendFCurve::ECycleMode CBlendFCurve::GetCycleBefore( void ) const { return m_cycleBefore; }
CBlendFCurve::ECycleMode CBlendFCurve::GetCycleAfter( void ) const { return m_cycleAfter; }
bool CBlendFCurve::IsRepeating( void ) const { return CYCLE_NONE != m_cycleBefore && CYCLE_NONE != m_cycleAfter; }

/*-------------------------------------------------------------------------*/

bool
CBlendFCurve::Read( const CBlendStructView& fcurve )
{GUCEF_TRACE;

    m_keys.clear();
    m_cycleBefore = m_cycleAfter = CYCLE_NONE;
    m_arrayIndex = (Int32) fcurve.GetInt( "array_index" );
    m_isLinearExtrapolated = 1 == fcurve.GetInt( "extend" );
    m_dataPath = CORE::CString::Empty;
    const CBlendFile* file = fcurve.GetFile();
    const UInt64 pathAddress = fcurve.GetPointer( "rna_path" );
    UInt64 pathOffset = 0, pathBytes = 0;
    if ( fcurve.GetData( "rna_path", pathOffset, pathBytes ) && pathBytes > 0 )
    {
        const UInt8* bytes = file->GetBytes( pathOffset, pathBytes );
        UInt64 length = 0;
        while ( GUCEF_NULL != bytes && length < pathBytes && 0 != bytes[ length ] )
            ++length;
        if ( GUCEF_NULL != bytes )
            m_dataPath = CORE::CString( reinterpret_cast< const char* >( bytes ), (UInt32) length );
    }
    (void) pathAddress;
    m_groupName = fcurve.Deref( "grp" ).GetString( "name" );

    const Int64 count = fcurve.GetInt( "totvert" );
    if ( count <= 0 || count > 0x1000000 )
        return false;
    const CBlendStructView bezier = fcurve.Deref( "bezt" );
    if ( bezier.IsValid() )
    {
        for ( Int64 k=0; k<count; ++k )
        {
            const CBlendStructView triple = bezier.Element( (UInt32) k );
            Float32 vec[ 9 ] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
            if ( !triple.IsValid() || 9 != triple.GetFloats( "vec", vec, 9 ) )
                break;
            const Int64 mode = triple.GetInt( "ipo" );
            EInterpolation interpolation = INTERPOLATION_EASING;
            if ( BezierModeConstant == mode )
                interpolation = INTERPOLATION_CONSTANT;
            else
            if ( BezierModeLinear == mode )
                interpolation = INTERPOLATION_LINEAR;
            else
            if ( BezierModeBezier == mode )
                interpolation = INTERPOLATION_BEZIER;
            m_keys.push_back( CKey( vec[ 3 ], vec[ 4 ], vec[ 0 ], vec[ 1 ], vec[ 6 ], vec[ 7 ], interpolation ) );
        }
    }
    else
    {
        // baked points: a frame and a value each, linearly interpolated
        const CBlendStructView points = fcurve.Deref( "fpt" );
        for ( Int64 k=0; points.IsValid() && k<count; ++k )
        {
            const CBlendStructView point = points.Element( (UInt32) k );
            Float32 vec[ 2 ] = { 0, 0 };
            if ( !point.IsValid() || 2 != point.GetFloats( "vec", vec, 2 ) )
                break;
            m_keys.push_back( CKey( vec[ 0 ], vec[ 1 ], vec[ 0 ], vec[ 1 ], vec[ 0 ], vec[ 1 ], INTERPOLATION_LINEAR ) );
        }
    }
    // keys that do not go forward in time are damage: the curve is as long as the ordered keys
    for ( size_t k=1; k<m_keys.size(); ++k )
        if ( !( m_keys[ k ].GetFrame() > m_keys[ k - 1 ].GetFrame() ) )
        {
            m_keys.resize( k );
            break;
        }

    // a Cycles modifier repeats the keys; its data is a struct of its own
    CBlendStructView::TViewVector modifiers;
    if ( fcurve.GetList( "modifiers", modifiers ) )
        for ( size_t m=0; m<modifiers.size(); ++m )
        {
            const CBlendStructView data = modifiers[ m ].Deref( "data" );
            if ( data.IsValid() && "FMod_Cycles" == data.GetStructName() )
            {
                m_cycleBefore = (ECycleMode) data.GetInt( "before_mode" );
                m_cycleAfter = (ECycleMode) data.GetInt( "after_mode" );
                if ( m_cycleBefore > CYCLE_MIRROR || m_cycleBefore < CYCLE_NONE )
                    m_cycleBefore = CYCLE_NONE;
                if ( m_cycleAfter > CYCLE_MIRROR || m_cycleAfter < CYCLE_NONE )
                    m_cycleAfter = CYCLE_NONE;
            }
        }
    return !m_keys.empty();
}

/*-------------------------------------------------------------------------*/

CBlendFCurve::EInterpolation
CBlendFCurve::GetCommonInterpolation( void ) const
{GUCEF_TRACE;

    if ( m_keys.size() < 2 )
        return INTERPOLATION_CONSTANT;
    const EInterpolation first = m_keys.front().GetInterpolation();
    for ( size_t k=1; k+1<m_keys.size(); ++k )
        if ( m_keys[ k ].GetInterpolation() != first )
            return INTERPOLATION_EASING;
    return first;
}

/*-------------------------------------------------------------------------*/

bool
CBlendFCurve::HasThirdTimeHandles( void ) const
{GUCEF_TRACE;

    for ( size_t k=0; k+1<m_keys.size(); ++k )
    {
        if ( INTERPOLATION_BEZIER != m_keys[ k ].GetInterpolation() )
            continue;
        const Float32 length = m_keys[ k + 1 ].GetFrame() - m_keys[ k ].GetFrame();
        const Float32 out = m_keys[ k ].GetRightFrame() - m_keys[ k ].GetFrame();
        const Float32 in = m_keys[ k + 1 ].GetFrame() - m_keys[ k + 1 ].GetLeftFrame();
        if ( fabsf( out - length / 3.0f ) > ThirdTolerance * length || fabsf( in - length / 3.0f ) > ThirdTolerance * length )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendFCurve::GetInSlope( UInt32 key ) const
{GUCEF_TRACE;

    const CKey& item = GetKey( key );
    const Float32 run = item.GetFrame() - item.GetLeftFrame();
    return run > 0.0f ? ( item.GetValue() - item.GetLeftValue() ) / run : 0.0f;
}

Float32
CBlendFCurve::GetOutSlope( UInt32 key ) const
{GUCEF_TRACE;

    const CKey& item = GetKey( key );
    const Float32 run = item.GetRightFrame() - item.GetFrame();
    return run > 0.0f ? ( item.GetRightValue() - item.GetValue() ) / run : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendFCurve::EvaluateSegment( UInt32 key, Float32 frame ) const
{GUCEF_TRACE;

    const CKey& a = m_keys[ key ];
    const CKey& b = m_keys[ key + 1 ];
    if ( INTERPOLATION_CONSTANT == a.GetInterpolation() )
        return a.GetValue();
    const Float32 length = b.GetFrame() - a.GetFrame();
    if ( INTERPOLATION_BEZIER != a.GetInterpolation() )
        return a.GetValue() + ( b.GetValue() - a.GetValue() ) * ( frame - a.GetFrame() ) / length;

    // the handles of a segment do not reach past each other in time
    Float32 out = a.GetRightFrame() - a.GetFrame();
    Float32 in = b.GetFrame() - b.GetLeftFrame();
    if ( out + in > length && out + in > 0.0f )
    {
        const Float32 factor = length / ( out + in );
        out *= factor;
        in *= factor;
    }
    const Float32 x1 = a.GetFrame() + out;
    const Float32 x2 = b.GetFrame() - in;
    // the parameter where the curve is at the frame: the time of a Bezier segment is monotonic
    Float32 low = 0.0f, high = 1.0f, t = ( frame - a.GetFrame() ) / length;
    for ( UInt32 i=0; i<40; ++i )
    {
        const Float32 x = Cubic( a.GetFrame(), x1, x2, b.GetFrame(), t );
        if ( x < frame )
            low = t;
        else
            high = t;
        t = 0.5f * ( low + high );
    }
    const Float32 y1 = a.GetRightValue();
    const Float32 y2 = b.GetLeftValue();
    return Cubic( a.GetValue(), y1, y2, b.GetValue(), t );
}

/*-------------------------------------------------------------------------*/

Float32
CBlendFCurve::EvaluateInside( Float32 frame ) const
{GUCEF_TRACE;

    // the last segment that starts at or before the frame
    size_t low = 0, high = m_keys.size() - 1;
    while ( high - low > 1 )
    {
        const size_t middle = ( low + high ) / 2;
        if ( m_keys[ middle ].GetFrame() <= frame )
            low = middle;
        else
            high = middle;
    }
    return EvaluateSegment( (UInt32) low, frame );
}

/*-------------------------------------------------------------------------*/

Float32
CBlendFCurve::Evaluate( Float32 frame ) const
{GUCEF_TRACE;

    if ( m_keys.empty() )
        return 0.0f;
    if ( 1 == m_keys.size() )
        return m_keys.front().GetValue();
    const Float32 first = m_keys.front().GetFrame(), last = m_keys.back().GetFrame();
    if ( frame >= first && frame <= last )
        return EvaluateInside( frame );

    const bool isBefore = frame < first;
    const ECycleMode mode = isBefore ? m_cycleBefore : m_cycleAfter;
    if ( CYCLE_NONE != mode )
    {
        const Float32 period = last - first;
        const Float32 turns = floorf( ( frame - first ) / period );
        Float32 inside = frame - turns * period;
        Float32 offset = 0.0f;
        if ( CYCLE_REPEAT_OFFSET == mode )
            offset = turns * ( m_keys.back().GetValue() - m_keys.front().GetValue() );
        else
        if ( CYCLE_MIRROR == mode && 0 != ( ( (Int64) turns ) & 1 ) )
            inside = last - ( inside - first );
        if ( inside < first ) inside = first;
        if ( inside > last ) inside = last;
        return EvaluateInside( inside ) + offset;
    }
    if ( m_isLinearExtrapolated )
    {
        // along the slope of the end that the frame is beyond
        const size_t end = m_keys.size() - 1;
        if ( isBefore )
        {
            const Float32 slope = INTERPOLATION_BEZIER == m_keys[ 0 ].GetInterpolation() ? GetOutSlope( 0 ) : ( m_keys[ 1 ].GetValue() - m_keys[ 0 ].GetValue() ) / ( m_keys[ 1 ].GetFrame() - m_keys[ 0 ].GetFrame() );
            return m_keys.front().GetValue() + slope * ( frame - first );
        }
        const Float32 slope = INTERPOLATION_BEZIER == m_keys[ end - 1 ].GetInterpolation() ? GetInSlope( (UInt32) end ) : ( m_keys[ end ].GetValue() - m_keys[ end - 1 ].GetValue() ) / ( m_keys[ end ].GetFrame() - m_keys[ end - 1 ].GetFrame() );
        return m_keys.back().GetValue() + slope * ( frame - last );
    }
    return isBefore ? m_keys.front().GetValue() : m_keys.back().GetValue();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
