/*
 *  assetpluginUNREAL: The distributions of Cascade particle modules as particle curves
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

#include <string.h>
#include <limits>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDISTRIBUTION_H
#include "assetpluginUNREAL_CUnrealDistribution.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDISTRIBUTION_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDISTRIBUTION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

enum ECurveLayout
{
    LAYOUT_FLOAT = 0,       /**< one float per point */
    LAYOUT_VECTOR2D,        /**< a Vector2D: x is the lower and y the upper value */
    LAYOUT_VECTOR,          /**< a Vector */
    LAYOUT_TWOVECTORS       /**< two Vectors: v1 is the lower and v2 the upper value */
};

enum EInterpMode
{
    CIM_LINEAR = 0,
    CIM_CURVEAUTO = 1,
    CIM_CONSTANT = 2,
    CIM_CURVEUSER = 3,
    CIM_CURVEBREAK = 4,
    CIM_CURVEAUTOCLAMPED = 5
};

enum ELockFlag
{
    LOCK_NONE = 0,
    LOCK_XY,
    LOCK_XZ,
    LOCK_YZ,
    LOCK_XYZ
};

static const UInt32 MaxComponents = 6;

struct SCurvePoint
{
    Float64 time;
    Float64 out[ MaxComponents ];
    Float64 arrive[ MaxComponents ];
    Float64 leave[ MaxComponents ];
    Int32 mode;

    SCurvePoint( void )
        : time( 0.0 )
        , mode( CIM_LINEAR )
    {GUCEF_TRACE;

        for ( UInt32 c=0; c<MaxComponents; ++c )
        {
            out[ c ] = 0.0;
            arrive[ c ] = 0.0;
            leave[ c ] = 0.0;
        }
    }
};

typedef GUCEF::vector< SCurvePoint > TCurvePointVector;

/*-------------------------------------------------------------------------*/

UInt32
GetComponentCount( ECurveLayout layout )
{GUCEF_TRACE;

    switch ( layout )
    {
        case LAYOUT_FLOAT: return 1;
        case LAYOUT_VECTOR2D: return 2;
        case LAYOUT_VECTOR: return 3;
        default: return 6;
    }
}

/*-------------------------------------------------------------------------*/

/** One component of a value (OutVal, ArriveTangent, LeaveTangent) of the point at 'base' */
Float64
ReadComponent( const CUnrealObjectProperties& props, const CORE::CString& base, const char* field, ECurveLayout layout, UInt32 component )
{GUCEF_TRACE;

    static const char* const axes[] = { "x", "y", "z" };
    const CORE::CString path = base + "/" + field;
    switch ( layout )
    {
        case LAYOUT_FLOAT: return props.GetDouble( path );
        case LAYOUT_VECTOR2D:
        case LAYOUT_VECTOR: return props.GetComponent( path, axes[ component % 3 ] );
        default: return props.GetComponent( path + ( component < 3 ? "/v1" : "/v2" ), axes[ component % 3 ] );
    }
}

/*-------------------------------------------------------------------------*/

Int32
ParseInterpMode( const CUnrealObjectProperties& props, const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CString text = props.GetString( path );
    if ( text.IsNULLOrEmpty() )
        return CIM_LINEAR;
    if ( text.HasSubstr( "AutoClamped" ) >= 0 ) return CIM_CURVEAUTOCLAMPED;
    if ( text.HasSubstr( "CurveAuto" ) >= 0 ) return CIM_CURVEAUTO;
    if ( text.HasSubstr( "Constant" ) >= 0 ) return CIM_CONSTANT;
    if ( text.HasSubstr( "CurveUser" ) >= 0 ) return CIM_CURVEUSER;
    if ( text.HasSubstr( "CurveBreak" ) >= 0 ) return CIM_CURVEBREAK;
    if ( text.HasSubstr( "Linear" ) >= 0 ) return CIM_LINEAR;
    return props.GetInt32( path, CIM_LINEAR );
}

/*-------------------------------------------------------------------------*/

ELockFlag
ParseLockFlag( const CUnrealObjectProperties& props, const CORE::CString& lockedPath, const CORE::CString& flagPath )
{GUCEF_TRACE;

    if ( !props.GetBool( lockedPath, false ) )
        return LOCK_NONE;
    const CORE::CString text = props.GetString( flagPath );
    if ( text.HasSubstr( "XYZ" ) >= 0 ) return LOCK_XYZ;
    if ( text.HasSubstr( "XY" ) >= 0 ) return LOCK_XY;
    if ( text.HasSubstr( "XZ" ) >= 0 ) return LOCK_XZ;
    if ( text.HasSubstr( "YZ" ) >= 0 ) return LOCK_YZ;
    return LOCK_NONE;
}

/*-------------------------------------------------------------------------*/

void
ApplyLock( ELockFlag lock, Float64 value[ 3 ] )
{GUCEF_TRACE;

    switch ( lock )
    {
        case LOCK_XY: value[ 1 ] = value[ 0 ]; break;
        case LOCK_XZ: value[ 2 ] = value[ 0 ]; break;
        case LOCK_YZ: value[ 2 ] = value[ 1 ]; break;
        case LOCK_XYZ: value[ 1 ] = value[ 0 ]; value[ 2 ] = value[ 0 ]; break;
        default: break;
    }
}

/*-------------------------------------------------------------------------*/

bool
ReadPoints( const CUnrealObjectProperties& props, const CORE::CString& pointsPath, ECurveLayout layout, TCurvePointVector& points )
{GUCEF_TRACE;

    points.clear();
    const UInt32 count = props.GetCount( pointsPath );
    const UInt32 components = GetComponentCount( layout );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString base = pointsPath + "/" + CORE::UInt32ToString( i );
        if ( !props.Has( base ) )
            return false;
        SCurvePoint point;
        point.time = props.GetDouble( base + "/InVal" );
        point.mode = ParseInterpMode( props, base + "/InterpMode" );
        for ( UInt32 c=0; c<components; ++c )
        {
            point.out[ c ] = ReadComponent( props, base, "OutVal", layout, c );
            point.arrive[ c ] = ReadComponent( props, base, "ArriveTangent", layout, c );
            point.leave[ c ] = ReadComponent( props, base, "LeaveTangent", layout, c );
        }
        points.push_back( point );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  The keys of one component. The interpolation of a segment is the mode of the key at its start: linear gives the slope
 *  between both keys, constant a step, the curve modes the stored tangents.
 */
void
BuildKeys( const TCurvePointVector& points, UInt32 component, ASSETCONVERTER::CAssetParticleCurve::TKeyVector& keys )
{GUCEF_TRACE;

    keys.clear();
    const Float32 step = std::numeric_limits< Float32 >::infinity();
    const size_t count = points.size();
    for ( size_t k=0; k<count; ++k )
    {
        const SCurvePoint& point = points[ k ];
        ASSETCONVERTER::CAssetParticleCurve::SKey key( (Float32) point.time, (Float32) point.out[ component ] );

        // the tangent that leaves the key
        if ( CIM_CONSTANT == point.mode )
            key.outTangent = step;
        else
        if ( CIM_LINEAR == point.mode )
        {
            if ( k+1 < count && points[ k+1 ].time > point.time )
                key.outTangent = (Float32) ( ( points[ k+1 ].out[ component ] - point.out[ component ] ) / ( points[ k+1 ].time - point.time ) );
        }
        else
            key.outTangent = (Float32) point.leave[ component ];

        // the tangent that arrives at the key, from the segment before it
        if ( 0 == k )
            key.inTangent = (Float32) point.arrive[ component ];
        else
        {
            const SCurvePoint& before = points[ k-1 ];
            if ( CIM_CONSTANT == before.mode )
                key.inTangent = step;
            else
            if ( CIM_LINEAR == before.mode )
            {
                if ( point.time > before.time )
                    key.inTangent = (Float32) ( ( point.out[ component ] - before.out[ component ] ) / ( point.time - before.time ) );
            }
            else
                key.inTangent = (Float32) point.arrive[ component ];
        }
        keys.push_back( key );
    }
}

/*-------------------------------------------------------------------------*/

/** A constant when the keys hold one value only, else the curve */
ASSETCONVERTER::CAssetParticleCurve
CurveOfKeys( const ASSETCONVERTER::CAssetParticleCurve::TKeyVector& keys )
{GUCEF_TRACE;

    if ( keys.empty() )
        return ASSETCONVERTER::CAssetParticleCurve( 0.0f );
    if ( 1 == keys.size() )
        return ASSETCONVERTER::CAssetParticleCurve( keys[ 0 ].value );
    return ASSETCONVERTER::CAssetParticleCurve::Curve( keys );
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CAssetParticleCurve
CurveOfRange( Float64 low, Float64 high )
{GUCEF_TRACE;

    if ( low == high )
        return ASSETCONVERTER::CAssetParticleCurve( (Float32) low );
    return ASSETCONVERTER::CAssetParticleCurve::RandomBetween( (Float32) low, (Float32) high );
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CAssetParticleCurve
CurveOfKeyRange( const ASSETCONVERTER::CAssetParticleCurve::TKeyVector& low, const ASSETCONVERTER::CAssetParticleCurve::TKeyVector& high )
{GUCEF_TRACE;

    if ( low.size() < 2 && high.size() < 2 )
        return CurveOfRange( low.empty() ? 0.0 : low[ 0 ].value, high.empty() ? 0.0 : high[ 0 ].value );
    return ASSETCONVERTER::CAssetParticleCurve::RandomBetweenCurves( low, high );
}

/*-------------------------------------------------------------------------*/

/** The numbers of an array property: the elements, or a packed block of single or double precision floats */
bool
ReadNumberArray( const CUnrealObjectProperties& props, const CORE::CString& path, GUCEF::vector< Float64 >& values )
{GUCEF_TRACE;

    values.clear();
    const CORE::CDataNode* node = props.Find( path );
    if ( GUCEF_NULL == node )
        return true;
    if ( node->GetAttributeValue( "packed" ).AsBool( false, true ) )
    {
        const CORE::CVariant& value = node->GetValue();
        const UInt8* data = static_cast< const UInt8* >( value.AsVoidPtr() );
        const UInt32 size = value.ByteSize( false );
        const UInt32 count = node->GetAttributeValue( "count" ).AsUInt32( 0, true );
        const UInt32 elementBytes = node->GetAttributeValue( "elementBytes" ).AsUInt32( 0, true );
        if ( GUCEF_NULL == data || 0 == count || ( 4 != elementBytes && 8 != elementBytes ) || (UInt64) count * elementBytes > size )
            return 0 == count;
        values.reserve( count );
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( 4 == elementBytes )
            {
                Float32 f = 0.0f;
                memcpy( &f, data + (size_t) i * 4, 4 );
                values.push_back( f );
            }
            else
            {
                Float64 d = 0.0;
                memcpy( &d, data + (size_t) i * 8, 8 );
                values.push_back( d );
            }
        }
        return true;
    }
    const UInt32 count = props.GetCount( path );
    for ( UInt32 i=0; i<count; ++i )
        values.push_back( props.GetDouble( path + "/" + CORE::UInt32ToString( i ) ) );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The lookup table of a raw distribution that has no distribution object, as keys of curves over the time of the table */
bool
ReadTable( const CUnrealObjectProperties& owner, const CORE::CString& rawPath, UInt32 dims, ASSETCONVERTER::CAssetParticleCurve out[ 3 ], CORE::CString& note )
{GUCEF_TRACE;

    const CORE::CString table = rawPath + "/Table";
    GUCEF::vector< Float64 > values;
    if ( !owner.Has( table ) || !ReadNumberArray( owner, table + "/Values", values ) || values.empty() )
    {
        note = "The distribution " + rawPath + " has no distribution object and no table values";
        return false;
    }

    const Int32 op = owner.GetInt32( table + "/Op", 0 );
    UInt32 stride = (UInt32) owner.GetInt32( table + "/EntryStride", 0 );
    const UInt32 subStride = (UInt32) owner.GetInt32( table + "/SubEntryStride", 0 );
    if ( 0 == stride )
        stride = dims;
    UInt32 entries = (UInt32) owner.GetInt32( table + "/EntryCount", 0 );
    if ( 0 == entries || (UInt64) entries * stride > values.size() )
        entries = (UInt32) ( values.size() / stride );
    if ( 0 == entries )
    {
        note = "The table of the distribution " + rawPath + " holds no complete entry";
        return false;
    }

    const bool range = op > 0 && subStride >= dims && stride >= 2 * subStride;
    const Float64 timeScale = owner.GetDouble( table + "/TimeScale", 0.0 );
    const Float64 timeBias = owner.GetDouble( table + "/TimeBias", 0.0 );

    for ( UInt32 c=0; c<dims; ++c )
    {
        ASSETCONVERTER::CAssetParticleCurve::TKeyVector low, high;
        for ( UInt32 e=0; e<entries; ++e )
        {
            Float64 time = timeBias;
            if ( timeScale > 0.0 )
                time += (Float64) e / timeScale;
            else
                time += entries > 1 ? (Float64) e / (Float64) ( entries - 1 ) : 0.0;
            const size_t at = (size_t) e * stride + c;
            low.push_back( ASSETCONVERTER::CAssetParticleCurve::SKey( (Float32) time, (Float32) values[ at ] ) );
            if ( range )
                high.push_back( ASSETCONVERTER::CAssetParticleCurve::SKey( (Float32) time, (Float32) values[ at + subStride ] ) );
        }

        // the keys are linear: the slope between neighbours
        for ( int pass=0; pass<( range ? 2 : 1 ); ++pass )
        {
            ASSETCONVERTER::CAssetParticleCurve::TKeyVector& keys = 0 == pass ? low : high;
            for ( size_t k=0; k+1<keys.size(); ++k )
            {
                const Float32 dt = keys[ k+1 ].time - keys[ k ].time;
                const Float32 slope = dt > 0.0f ? ( keys[ k+1 ].value - keys[ k ].value ) / dt : 0.0f;
                keys[ k ].outTangent = slope;
                keys[ k+1 ].inTangent = slope;
            }
        }
        out[ c ] = range ? CurveOfKeyRange( low, high ) : CurveOfKeys( low );
    }

    note = "The distribution " + rawPath + " is a lookup table of " + CORE::UInt32ToString( entries ) + " entries, read as linear keys";
    if ( op > 1 )
        note += "; the extreme mode of the table is read as random between the two values";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsFloatClass( const CORE::CString& className )
{GUCEF_TRACE;

    return className.HasSubstr( "DistributionFloat" ) == 0;
}

bool
IsVectorClass( const CORE::CString& className )
{GUCEF_TRACE;

    return className.HasSubstr( "DistributionVector" ) == 0;
}

/*-------------------------------------------------------------------------*/

/** Reads a raw distribution of floats (dims 1) or vectors (dims 3) into out[ 0 .. dims-1 ] */
bool
ReadDistribution( CUnrealPackage& package, CUnrealExportPropertyCache& cache, const CUnrealObjectProperties& owner, const CORE::CString& rawPath, UInt32 dims, ASSETCONVERTER::CAssetParticleCurve out[ 3 ], CORE::CString& note )
{GUCEF_TRACE;

    note.Clear();
    if ( !owner.Has( rawPath ) )
        return false;

    const Int32 reference = owner.GetInt32( rawPath + "/Distribution", 0 );
    if ( 0 == reference )
        return ReadTable( owner, rawPath, dims, out, note );
    if ( reference < 0 )
    {
        note = "The distribution " + rawPath + " refers to the imported object " + owner.GetString( rawPath + "/Distribution" ) + " that is not read";
        return false;
    }

    const Int32 exportIndex = reference - 1;
    const CORE::CDataNode* node = cache.Get( package, exportIndex );
    if ( GUCEF_NULL == node )
    {
        note = "The distribution object of " + rawPath + " cannot be read: " + cache.GetError();
        return false;
    }
    const CORE::CString className = package.GetClassName( package.GetExports()[ (size_t) exportIndex ] );
    const bool vector = 3 == dims;
    if ( vector ? !IsVectorClass( className ) : !IsFloatClass( className ) )
    {
        note = "The distribution " + rawPath + " is of the class " + className + ", which is not a " + ( vector ? "vector" : "float" ) + " distribution";
        return false;
    }
    const CUnrealObjectProperties dist( *node );

    if ( className.HasSubstr( "ParticleParameter" ) >= 0 )
    {
        if ( vector )
        {
            Float64 value[ 3 ] = { dist.GetComponent( "Constant", "x" ), dist.GetComponent( "Constant", "y" ), dist.GetComponent( "Constant", "z" ) };
            for ( UInt32 c=0; c<3; ++c )
                out[ c ] = ASSETCONVERTER::CAssetParticleCurve( (Float32) value[ c ] );
        }
        else
            out[ 0 ] = ASSETCONVERTER::CAssetParticleCurve( (Float32) dist.GetDouble( "Constant" ) );
        note = "The distribution " + rawPath + " is driven by the particle parameter '" + dist.GetString( "ParameterName" ) + "'; its default value is used";
        return true;
    }

    if ( className == "DistributionFloatConstant" )
    {
        out[ 0 ] = ASSETCONVERTER::CAssetParticleCurve( (Float32) dist.GetDouble( "Constant" ) );
        return true;
    }
    if ( className == "DistributionFloatUniform" )
    {
        out[ 0 ] = CurveOfRange( dist.GetDouble( "Min" ), dist.GetDouble( "Max" ) );
        return true;
    }
    if ( className == "DistributionVectorConstant" )
    {
        Float64 value[ 3 ] = { dist.GetComponent( "Constant", "x" ), dist.GetComponent( "Constant", "y" ), dist.GetComponent( "Constant", "z" ) };
        ApplyLock( ParseLockFlag( dist, "bLockAxes", "LockedAxes" ), value );
        for ( UInt32 c=0; c<3; ++c )
            out[ c ] = ASSETCONVERTER::CAssetParticleCurve( (Float32) value[ c ] );
        return true;
    }
    if ( className == "DistributionVectorUniform" )
    {
        Float64 low[ 3 ] = { dist.GetComponent( "Min", "x" ), dist.GetComponent( "Min", "y" ), dist.GetComponent( "Min", "z" ) };
        Float64 high[ 3 ] = { dist.GetComponent( "Max", "x" ), dist.GetComponent( "Max", "y" ), dist.GetComponent( "Max", "z" ) };
        const ELockFlag lock = ParseLockFlag( dist, "bLockAxes", "LockedAxes" );
        ApplyLock( lock, low );
        ApplyLock( lock, high );
        for ( UInt32 c=0; c<3; ++c )
            out[ c ] = CurveOfRange( low[ c ], high[ c ] );
        return true;
    }

    ECurveLayout layout = LAYOUT_FLOAT;
    bool uniform = false;
    if ( className == "DistributionFloatConstantCurve" ) layout = LAYOUT_FLOAT;
    else
    if ( className == "DistributionFloatUniformCurve" ) { layout = LAYOUT_VECTOR2D; uniform = true; }
    else
    if ( className == "DistributionVectorConstantCurve" ) layout = LAYOUT_VECTOR;
    else
    if ( className == "DistributionVectorUniformCurve" ) { layout = LAYOUT_TWOVECTORS; uniform = true; }
    else
    {
        note = "The distribution " + rawPath + " is of the class " + className + ", which is not known";
        return false;
    }

    TCurvePointVector points;
    if ( !ReadPoints( dist, "ConstantCurve/Points", layout, points ) )
    {
        note = "The points of the distribution " + rawPath + " cannot be read";
        return false;
    }
    if ( points.empty() )
        note = "The curve of the distribution " + rawPath + " has no points; its value is 0";
    else
    if ( points.front().time < 0.0 || points.back().time > 1.0 )
        note = "The keys of the distribution " + rawPath + " run from " + CORE::DoubleToString( points.front().time ) + " to " + CORE::DoubleToString( points.back().time ) + ", beyond the relative time 0..1 of a particle";

    for ( UInt32 c=0; c<dims; ++c )
    {
        ASSETCONVERTER::CAssetParticleCurve::TKeyVector low, high;
        if ( uniform )
        {
            // a Vector2D holds the lower value in x and the upper in y; two vectors hold them as v1 and v2
            BuildKeys( points, LAYOUT_VECTOR2D == layout ? 0 : c, low );
            BuildKeys( points, LAYOUT_VECTOR2D == layout ? 1 : 3 + c, high );
            out[ c ] = CurveOfKeyRange( low, high );
        }
        else
        {
            BuildKeys( points, c, low );
            out[ c ] = CurveOfKeys( low );
        }
    }
    return true;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

bool
CUnrealDistribution::ReadFloat( CUnrealPackage& package, CUnrealExportPropertyCache& cache, const CUnrealObjectProperties& owner, const CORE::CString& rawDistributionPath, ASSETCONVERTER::CAssetParticleCurve& out, CORE::CString& note )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetParticleCurve curves[ 3 ];
    if ( !ReadDistribution( package, cache, owner, rawDistributionPath, 1, curves, note ) )
        return false;
    out = curves[ 0 ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDistribution::ReadVector( CUnrealPackage& package, CUnrealExportPropertyCache& cache, const CUnrealObjectProperties& owner, const CORE::CString& rawDistributionPath, ASSETCONVERTER::CAssetParticleCurve out[ 3 ], CORE::CString& note )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetParticleCurve curves[ 3 ];
    if ( !ReadDistribution( package, cache, owner, rawDistributionPath, 3, curves, note ) )
        return false;
    for ( UInt32 c=0; c<3; ++c )
        out[ c ] = curves[ c ];
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
