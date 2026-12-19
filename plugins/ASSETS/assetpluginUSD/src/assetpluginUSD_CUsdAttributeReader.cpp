/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#include "assetpluginUSD_CUsdAttributeReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUsdAttributeReader::GetReal( const CUsdPrim& prim, const CORE::CString& name, Float64& out )
{GUCEF_TRACE;

    CUsdValue value;
    if ( !prim.GetAttribute( name, value ) || CUsdValue::KIND_NUMERIC != value.GetKind() || value.GetNumberCount() < 1 )
        return false;
    out = value.GetReal( 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdAttributeReader::GetInt( const CUsdPrim& prim, const CORE::CString& name, Int64& out )
{GUCEF_TRACE;

    CUsdValue value;
    if ( !prim.GetAttribute( name, value ) || CUsdValue::KIND_NUMERIC != value.GetKind() || value.GetNumberCount() < 1 )
        return false;
    out = value.GetInt( 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdAttributeReader::GetBool( const CUsdPrim& prim, const CORE::CString& name, bool& out )
{GUCEF_TRACE;

    Int64 number = 0;
    if ( !GetInt( prim, name, number ) )
        return false;
    out = 0 != number;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdAttributeReader::GetText( const CUsdPrim& prim, const CORE::CString& name, CORE::CString& out )
{GUCEF_TRACE;

    CUsdValue value;
    if ( !prim.GetAttribute( name, value ) )
        return false;
    if ( CUsdValue::KIND_TOKEN != value.GetKind() && CUsdValue::KIND_STRING != value.GetKind() && CUsdValue::KIND_ASSET_PATH != value.GetKind() && CUsdValue::KIND_PATH != value.GetKind() )
        return false;
    out = value.GetString();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdAttributeReader::GetAsset( const CUsdPrim& prim, const CORE::CString& name, CORE::CString& assetPath, CORE::CString& layerIdentifier )
{GUCEF_TRACE;

    CUsdValue value;
    if ( !prim.GetAttributeWithLayer( name, value, layerIdentifier ) || CUsdValue::KIND_ASSET_PATH != value.GetKind() )
        return false;
    assetPath = value.GetString();
    return !assetPath.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CUsdAttributeReader::GetVector( const CUsdPrim& prim, const CORE::CString& name, UInt32 count, Float64* out )
{GUCEF_TRACE;

    CUsdValue value;
    if ( !prim.GetAttribute( name, value ) || CUsdValue::KIND_NUMERIC != value.GetKind() || value.GetNumberCount() < count )
        return false;
    for ( UInt32 i=0; i<count; ++i )
        out[ i ] = value.GetReal( i );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUsdAttributeReader::GetValueNumbers( const CUsdValue& value, GUCEF::vector< Float64 >& out )
{GUCEF_TRACE;

    out.clear();
    if ( CUsdValue::KIND_NUMERIC != value.GetKind() )
        return;
    const UInt32 count = value.GetNumberCount();
    out.reserve( count );
    for ( UInt32 i=0; i<count; ++i )
        out.push_back( value.GetReal( i ) );
}

/*-------------------------------------------------------------------------*/

bool
CUsdAttributeReader::GetNumbers( const CUsdPrim& prim, const CORE::CString& name, GUCEF::vector< Float64 >& out )
{GUCEF_TRACE;

    CUsdValue value;
    if ( !prim.GetAttribute( name, value ) || CUsdValue::KIND_NUMERIC != value.GetKind() )
        return false;
    GetValueNumbers( value, out );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdAttributeReader::GetIntegers( const CUsdPrim& prim, const CORE::CString& name, GUCEF::vector< Int64 >& out )
{GUCEF_TRACE;

    CUsdValue value;
    out.clear();
    if ( !prim.GetAttribute( name, value ) || CUsdValue::KIND_NUMERIC != value.GetKind() )
        return false;
    const UInt32 count = value.GetNumberCount();
    out.reserve( count );
    for ( UInt32 i=0; i<count; ++i )
        out.push_back( value.GetInt( i ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdAttributeReader::GetTexts( const CUsdPrim& prim, const CORE::CString& name, CORE::CString::StringVector& out )
{GUCEF_TRACE;

    CUsdValue value;
    out.clear();
    if ( !prim.GetAttribute( name, value ) || ( CUsdValue::KIND_TOKEN != value.GetKind() && CUsdValue::KIND_STRING != value.GetKind() ) )
        return false;
    for ( UInt32 i=0; i<value.GetElementCount(); ++i )
        out.push_back( value.GetString( i ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdAttributeReader::InterpolateSamples( const CUsdValue& samples, Float64 time, CUsdValue& out )
{GUCEF_TRACE;

    const UInt32 count = samples.GetTimeSampleCount();
    if ( 0 == count )
        return false;
    if ( time <= samples.GetTimeSampleTime( 0 ) )
    {
        out = samples.GetTimeSampleValue( 0 );
        return true;
    }
    if ( time >= samples.GetTimeSampleTime( count - 1 ) )
    {
        out = samples.GetTimeSampleValue( count - 1 );
        return true;
    }
    UInt32 next = 1;
    while ( next < count - 1 && samples.GetTimeSampleTime( next ) < time )
        ++next;
    const CUsdValue& a = samples.GetTimeSampleValue( next - 1 );
    const CUsdValue& b = samples.GetTimeSampleValue( next );
    const Float64 t0 = samples.GetTimeSampleTime( next - 1 );
    const Float64 t1 = samples.GetTimeSampleTime( next );
    const Float64 t = t1 > t0 ? ( time - t0 ) / ( t1 - t0 ) : 0.0;
    if ( CUsdValue::KIND_NUMERIC != a.GetKind() || CUsdValue::KIND_NUMERIC != b.GetKind() || a.GetNumberCount() != b.GetNumberCount() || a.HasIntegerStorage() || b.HasIntegerStorage() ||
         a.GetShape() != b.GetShape() )
    {
        out = a;
        return true;
    }
    CUsdValue result;
    result.SetNumeric( CUsdValue::SCALAR_DOUBLE, a.GetShape(), a.GetDimension(), a.IsArray() );
    const UInt32 tuple = a.GetTupleSize();
    const UInt32 total = a.GetNumberCount();
    const bool isQuaternion = CUsdValue::SHAPE_QUATERNION == a.GetShape();
    for ( UInt32 first=0; first<total; first+=tuple )
    {
        Float64 sign = 1;
        if ( isQuaternion )
        {
            Float64 dot = 0;
            for ( UInt32 c=0; c<4; ++c )
                dot += a.GetReal( first + c ) * b.GetReal( first + c );
            sign = dot < 0 ? -1.0 : 1.0;
        }
        Float64 values[ 16 ];
        Float64 lengthSquared = 0;
        for ( UInt32 c=0; c<tuple; ++c )
        {
            const Float64 from = a.GetReal( first + c );
            const Float64 to = sign * b.GetReal( first + c );
            values[ c ] = from + ( to - from ) * t;
            lengthSquared += values[ c ] * values[ c ];
        }
        const Float64 length = isQuaternion && lengthSquared > 0 ? sqrt( lengthSquared ) : 1.0;
        for ( UInt32 c=0; c<tuple; ++c )
            result.AppendReal( values[ c ] / length );
    }
    out = result;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdAttributeReader::GetValueAt( const CUsdPrim& prim, const CORE::CString& name, Float64 time, CUsdValue& out )
{GUCEF_TRACE;

    CUsdValue samples;
    if ( prim.GetTimeSamples( name, samples ) && InterpolateSamples( samples, time, out ) )
        return true;
    return prim.GetAttribute( name, out );
}

/*-------------------------------------------------------------------------*/

void
CUsdAttributeReader::MergeTimes( const GUCEF::vector< Float64 >& times, GUCEF::vector< Float64 >& merged )
{GUCEF_TRACE;

    for ( size_t i=0; i<times.size(); ++i )
    {
        size_t at = 0;
        while ( at < merged.size() && merged[ at ] < times[ i ] )
            ++at;
        if ( at == merged.size() || merged[ at ] != times[ i ] )
            merged.insert( merged.begin() + at, times[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CUsdAttributeReader::GetSampleTimes( const CUsdPrim& prim, const CORE::CString& name, GUCEF::vector< Float64 >& times )
{GUCEF_TRACE;

    times.clear();
    CUsdValue samples;
    if ( !prim.GetTimeSamples( name, samples ) )
        return;
    for ( UInt32 i=0; i<samples.GetTimeSampleCount(); ++i )
        times.push_back( samples.GetTimeSampleTime( i ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
