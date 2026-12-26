/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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
#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CDRNVariantCodec.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float64
PowerOfTen( Int32 precision )
{GUCEF_TRACE;
    static const Float64 powers[] = { 1.0, 10.0, 100.0, 1000.0, 10000.0, 100000.0, 1000000.0, 10000000.0, 100000000.0, 1000000000.0 };
    if ( precision < 0 )
        return 1.0;
    if ( precision < 10 )
        return powers[ precision ];
    return pow( 10.0, (Float64) precision );
}

/*-------------------------------------------------------------------------*/

/**
 *  The value times the factor, rounded. False when that is no 64 bit integer (not a number, infinite, too large): such
 *  a value has no quantised form
 */
static bool
ScaleToInt64( Float64 value, Float64 factor, Int64& result )
{GUCEF_TRACE;
    static const Float64 limit = 9223372036854774784.0;     // the largest double below 2^63
    Float64 scaled = value * factor;
    if ( !( scaled >= -limit && scaled <= limit ) )
        return false;
    result = (Int64) ( scaled < 0 ? scaled - 0.5 : scaled + 0.5 );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether floats are quantised with this precision: it travels in one byte, a larger one means all of the value */
static bool
IsFloatPrecision( Int32 precision )
{GUCEF_TRACE;
    return precision >= 0 && precision <= 255;
}

/*-------------------------------------------------------------------------*/

/** The tag of integer and float type ids, 0 for other types: the little endian id, whatever the byte order of this machine or of the value */
static UInt8
NumericTag( UInt8 typeId )
{GUCEF_TRACE;
    switch ( typeId )
    {
        case GUCEF_DATATYPE_UINT8: return GUCEF_DATATYPE_UINT8;
        case GUCEF_DATATYPE_INT8: return GUCEF_DATATYPE_INT8;
        case GUCEF_DATATYPE_LE_UINT16: case GUCEF_DATATYPE_BE_UINT16: return GUCEF_DATATYPE_LE_UINT16;
        case GUCEF_DATATYPE_LE_INT16: case GUCEF_DATATYPE_BE_INT16: return GUCEF_DATATYPE_LE_INT16;
        case GUCEF_DATATYPE_LE_UINT32: case GUCEF_DATATYPE_BE_UINT32: return GUCEF_DATATYPE_LE_UINT32;
        case GUCEF_DATATYPE_LE_INT32: case GUCEF_DATATYPE_BE_INT32: return GUCEF_DATATYPE_LE_INT32;
        case GUCEF_DATATYPE_LE_UINT64: case GUCEF_DATATYPE_BE_UINT64: return GUCEF_DATATYPE_LE_UINT64;
        case GUCEF_DATATYPE_LE_INT64: case GUCEF_DATATYPE_BE_INT64: return GUCEF_DATATYPE_LE_INT64;
        case GUCEF_DATATYPE_LE_FLOAT32: case GUCEF_DATATYPE_BE_FLOAT32: return GUCEF_DATATYPE_LE_FLOAT32;
        case GUCEF_DATATYPE_LE_FLOAT64: case GUCEF_DATATYPE_BE_FLOAT64: return GUCEF_DATATYPE_LE_FLOAT64;
        default: return 0;
    }
}

/*-------------------------------------------------------------------------*/

/** The type ids other than numbers that exist per byte order: little endian, big endian */
static const UInt8 g_byteOrderTypeIds[][ 2 ] =
{
    { GUCEF_DATATYPE_LE_TIMESTAMP_IN_NANOS_SINCE_UNIX_EPOCH, GUCEF_DATATYPE_BE_TIMESTAMP_IN_NANOS_SINCE_UNIX_EPOCH },
    { GUCEF_DATATYPE_LE_TIMESTAMP_IN_SECS_SINCE_UNIX_EPOCH, GUCEF_DATATYPE_BE_TIMESTAMP_IN_SECS_SINCE_UNIX_EPOCH },
    { GUCEF_DATATYPE_LE_TIMESTAMP_IN_MS_SINCE_UNIX_EPOCH, GUCEF_DATATYPE_BE_TIMESTAMP_IN_MS_SINCE_UNIX_EPOCH },
    { GUCEF_DATATYPE_LE_TIMESTAMP_IN_MICROS_SINCE_UNIX_EPOCH, GUCEF_DATATYPE_BE_TIMESTAMP_IN_MICROS_SINCE_UNIX_EPOCH },
    { GUCEF_DATATYPE_LE_DATE_IN_DAYS_SINCE_UNIX_EPOCH, GUCEF_DATATYPE_BE_DATE_IN_DAYS_SINCE_UNIX_EPOCH },
    { GUCEF_DATATYPE_INT32T2_LE_FRACTION, GUCEF_DATATYPE_INT32T2_BE_FRACTION },
    { GUCEF_DATATYPE_UINT32T2_LE_FRACTION, GUCEF_DATATYPE_UINT32T2_BE_FRACTION },
    { GUCEF_DATATYPE_INT64T2_LE_FRACTION, GUCEF_DATATYPE_INT64T2_BE_FRACTION },
    { GUCEF_DATATYPE_UINT64T2_LE_FRACTION, GUCEF_DATATYPE_UINT64T2_BE_FRACTION },
    { GUCEF_DATATYPE_INT64_INT32_LE_FRACTION, GUCEF_DATATYPE_INT64_INT32_BE_FRACTION },
    { GUCEF_DATATYPE_UINT64_UINT32_LE_FRACTION, GUCEF_DATATYPE_UINT64_UINT32_BE_FRACTION },
    { GUCEF_DATATYPE_INT64_UINT8_LE_DECIMAL, GUCEF_DATATYPE_INT64_UINT8_BE_DECIMAL }
};

static const bool g_isLittleEndianMachine = GUCEF_DATATYPE_UINT16 == GUCEF_DATATYPE_LE_UINT16;

/*-------------------------------------------------------------------------*/

/** The id of the same type in the given byte order, the id itself for a type without a byte order */
static UInt8
TypeIdInByteOrder( UInt8 typeId, bool littleEndian )
{GUCEF_TRACE;
    for ( UInt32 i=0; i<sizeof( g_byteOrderTypeIds ) / sizeof( g_byteOrderTypeIds[ 0 ] ); ++i )
        if ( typeId == g_byteOrderTypeIds[ i ][ 0 ] || typeId == g_byteOrderTypeIds[ i ][ 1 ] )
            return g_byteOrderTypeIds[ i ][ littleEndian ? 0 : 1 ];
    return typeId;
}

/*-------------------------------------------------------------------------*/

/** Whether the value is held in the byte order this machine does not calculate in */
static bool
IsInOtherByteOrder( const CORE::CVariant& value )
{GUCEF_TRACE;
    return g_isLittleEndianMachine ? value.IsBigEndian() : value.IsLittleEndian();
}

/*-------------------------------------------------------------------------*/

static UInt64
MaskUnsigned( UInt64 value, UInt32 bits )
{GUCEF_TRACE;
    if ( 0 == bits || bits >= 64 )
        return value;
    return value & ( ( (UInt64) 1 << bits ) - 1 );
}

/*-------------------------------------------------------------------------*/

static Int64
ClampSigned( Int64 value, UInt32 bits )
{GUCEF_TRACE;
    if ( 0 == bits || bits >= 64 )
        return value;
    Int64 maxValue = ( (Int64) 1 << ( bits - 1 ) ) - 1;
    Int64 minValue = -maxValue - 1;
    return value > maxValue ? maxValue : ( value < minValue ? minValue : value );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNQuantisation::CDRNQuantisation( void )
    : floatPrecision( -1 )
    , intBits( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNQuantisation::CDRNQuantisation( Int32 precision, UInt32 bits )
    : floatPrecision( precision )
    , intBits( bits )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNQuantisation::IsFull( void ) const
{GUCEF_TRACE;

    return floatPrecision < 0 && 0 == intBits;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantCodec::WriteRemoved( CDRNWireWriter& writer )
{GUCEF_TRACE;

    writer.WriteUInt8( TagRemoved );
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantCodec::Write( CDRNWireWriter& writer, const CORE::CVariant& value, const CDRNQuantisation* quantisation )
{GUCEF_TRACE;

    if ( IsInOtherByteOrder( value ) && !value.IsString() )
    {
        CORE::CVariant native( value );
        native.ToNativeEndian();
        Write( writer, native, quantisation );
        return;
    }

    UInt8 typeId = value.GetTypeId();
    UInt8 numericTag = NumericTag( typeId );
    UInt32 intBits = GUCEF_NULL != quantisation ? quantisation->intBits : 0;
    Int32 floatPrecision = GUCEF_NULL != quantisation ? quantisation->floatPrecision : -1;

    switch ( numericTag )
    {
        case GUCEF_DATATYPE_UINT8:
        case GUCEF_DATATYPE_LE_UINT16:
        case GUCEF_DATATYPE_LE_UINT32:
        case GUCEF_DATATYPE_LE_UINT64:
        {
            writer.WriteUInt8( numericTag );
            writer.WriteVarUInt64( MaskUnsigned( value.AsUInt64(), intBits ) );
            return;
        }
        case GUCEF_DATATYPE_INT8:
        case GUCEF_DATATYPE_LE_INT16:
        case GUCEF_DATATYPE_LE_INT32:
        case GUCEF_DATATYPE_LE_INT64:
        {
            writer.WriteUInt8( numericTag );
            writer.WriteVarInt64( ClampSigned( value.AsInt64(), intBits ) );
            return;
        }
        case GUCEF_DATATYPE_LE_FLOAT32:
        {
            Int64 scaled = 0;
            if ( IsFloatPrecision( floatPrecision ) && ScaleToInt64( value.AsFloat32(), PowerOfTen( floatPrecision ), scaled ) )
            {
                writer.WriteUInt8( TagQuantisedFloat32 );
                writer.WriteUInt8( (UInt8) floatPrecision );
                writer.WriteVarInt64( scaled );
            }
            else
            {
                writer.WriteUInt8( numericTag );
                writer.WriteFloat32( value.AsFloat32() );
            }
            return;
        }
        case GUCEF_DATATYPE_LE_FLOAT64:
        {
            Int64 scaled = 0;
            if ( IsFloatPrecision( floatPrecision ) && ScaleToInt64( value.AsFloat64(), PowerOfTen( floatPrecision ), scaled ) )
            {
                writer.WriteUInt8( TagQuantisedFloat64 );
                writer.WriteUInt8( (UInt8) floatPrecision );
                writer.WriteVarInt64( scaled );
            }
            else
            {
                writer.WriteUInt8( numericTag );
                writer.WriteFloat64( value.AsFloat64() );
            }
            return;
        }
        default:
            break;
    }

    switch ( typeId )
    {
        case GUCEF_DATATYPE_UNKNOWN:
        case GUCEF_DATATYPE_NIL:
        case GUCEF_DATATYPE_NULL:
        case GUCEF_DATATYPE_VOID:
        {
            writer.WriteUInt8( typeId );
            return;
        }
        case GUCEF_DATATYPE_BOOLEAN_INT32:
        {
            writer.WriteUInt8( typeId );
            writer.WriteUInt8( value.AsBool() ? 1 : 0 );
            return;
        }
        case GUCEF_DATATYPE_ASCII_STRING:
        case GUCEF_DATATYPE_UTF8_STRING:
        {
            // the bytes of the string as they are, without conversion
            writer.WriteUInt8( typeId );
            UInt32 size = value.ByteSize( false );
            writer.WriteSizedBytes( value.AsVoidPtr(), size );
            return;
        }
        case GUCEF_DATATYPE_BINARY_BLOB:
        case GUCEF_DATATYPE_BINARY_BSOB:
        {
            writer.WriteUInt8( GUCEF_DATATYPE_BINARY_BLOB );
            writer.WriteSizedBytes( value.AsVoidPtr(), value.ByteSize( false ) );
            return;
        }
        default:
        {
            if ( value.IsString() )
            {
                CORE::CUtf8String utf8 = value.AsUtf8String();
                writer.WriteUInt8( GUCEF_DATATYPE_UTF8_STRING );
                writer.WriteSizedBytes( utf8.C_String(), utf8.ByteSize() > 0 ? utf8.ByteSize() - 1 : 0 );
                return;
            }
            // anything else travels in its string form
            writer.WriteUInt8( TagOther );
            writer.WriteUInt8( TypeIdInByteOrder( typeId, true ) );
            writer.WriteString( value.AsString() );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantCodec::Read( CDRNWireReader& reader, CORE::CVariant& value, bool* isRemoved )
{GUCEF_TRACE;

    if ( GUCEF_NULL != isRemoved )
        *isRemoved = false;

    UInt8 tag = 0;
    if ( !reader.ReadUInt8( tag ) )
        return false;

    switch ( tag )
    {
        case GUCEF_DATATYPE_UINT8:
        case GUCEF_DATATYPE_LE_UINT16:
        case GUCEF_DATATYPE_LE_UINT32:
        case GUCEF_DATATYPE_LE_UINT64:
        {
            UInt64 v = 0;
            if ( !reader.ReadVarUInt64( v ) )
                return false;
            if ( ( GUCEF_DATATYPE_UINT8 == tag && v > 0xFF ) || ( GUCEF_DATATYPE_LE_UINT16 == tag && v > 0xFFFF ) ||
                 ( GUCEF_DATATYPE_LE_UINT32 == tag && v > 0xFFFFFFFFu ) )
                return false;   // no value of the type it says to be
            switch ( tag )
            {
                case GUCEF_DATATYPE_UINT8: value = (UInt8) v; break;
                case GUCEF_DATATYPE_LE_UINT16: value = (UInt16) v; break;
                case GUCEF_DATATYPE_LE_UINT32: value = (UInt32) v; break;
                default: value = v; break;
            }
            return true;
        }
        case GUCEF_DATATYPE_INT8:
        case GUCEF_DATATYPE_LE_INT16:
        case GUCEF_DATATYPE_LE_INT32:
        case GUCEF_DATATYPE_LE_INT64:
        {
            Int64 v = 0;
            if ( !reader.ReadVarInt64( v ) )
                return false;
            UInt32 bits = GUCEF_DATATYPE_INT8 == tag ? 8 : ( GUCEF_DATATYPE_LE_INT16 == tag ? 16 : ( GUCEF_DATATYPE_LE_INT32 == tag ? 32 : 64 ) );
            if ( v != ClampSigned( v, bits ) )
                return false;   // no value of the type it says to be
            switch ( tag )
            {
                case GUCEF_DATATYPE_INT8: value = (Int8) v; break;
                case GUCEF_DATATYPE_LE_INT16: value = (Int16) v; break;
                case GUCEF_DATATYPE_LE_INT32: value = (Int32) v; break;
                default: value = v; break;
            }
            return true;
        }
        case GUCEF_DATATYPE_LE_FLOAT32:
        {
            Float32 v = 0;
            if ( !reader.ReadFloat32( v ) )
                return false;
            value = v;
            return true;
        }
        case GUCEF_DATATYPE_LE_FLOAT64:
        {
            Float64 v = 0;
            if ( !reader.ReadFloat64( v ) )
                return false;
            value = v;
            return true;
        }
        case TagQuantisedFloat32:
        case TagQuantisedFloat64:
        {
            UInt8 precision = 0;
            Int64 scaled = 0;
            if ( !reader.ReadUInt8( precision ) || !reader.ReadVarInt64( scaled ) )
                return false;
            Float64 v = (Float64) scaled / PowerOfTen( precision );
            if ( TagQuantisedFloat32 == tag )
                value = (Float32) v;
            else
                value = v;
            return true;
        }
        case GUCEF_DATATYPE_UNKNOWN:
        case GUCEF_DATATYPE_NIL:
        case GUCEF_DATATYPE_NULL:
        case GUCEF_DATATYPE_VOID:
        {
            value.Clear();
            if ( GUCEF_DATATYPE_VOID == tag )
                value.SetVoidType();
            return true;
        }
        case GUCEF_DATATYPE_BOOLEAN_INT32:
        {
            UInt8 b = 0;
            if ( !reader.ReadUInt8( b ) )
                return false;
            value = ( 0 != b );
            return true;
        }
        case GUCEF_DATATYPE_ASCII_STRING:
        case GUCEF_DATATYPE_UTF8_STRING:
        {
            const UInt8* data = GUCEF_NULL;
            UInt32 size = 0;
            if ( !reader.ReadSizedBytes( data, size ) )
                return false;
            if ( GUCEF_DATATYPE_ASCII_STRING == tag )
                value = CORE::CAsciiString( reinterpret_cast< const char* >( data ), size );
            else
                value = CORE::CUtf8String( reinterpret_cast< const char* >( data ), size );
            return true;
        }
        case GUCEF_DATATYPE_BINARY_BLOB:
        {
            const UInt8* data = GUCEF_NULL;
            UInt32 size = 0;
            if ( !reader.ReadSizedBytes( data, size ) )
                return false;
            value.Set( data, size, GUCEF_DATATYPE_BINARY_BLOB );
            return true;
        }
        case TagOther:
        {
            UInt8 typeId = 0;
            CORE::CString text;
            if ( !reader.ReadUInt8( typeId ) || !reader.ReadString( text ) )
                return false;
            // a type this node does not know or a text that is no value of it gives an empty value, what follows it is still good
            CORE::CVariant parsed;
            if ( parsed.SetFromString( TypeIdInByteOrder( typeId, g_isLittleEndianMachine ), text ) )
                value = parsed;
            else
                value.Clear();
            return true;
        }
        case TagRemoved:
        {
            value.Clear();
            if ( GUCEF_NULL != isRemoved )
                *isRemoved = true;
            return true;
        }
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantCodec::Quantise( CORE::CVariant& value, const CDRNQuantisation& quantisation )
{GUCEF_TRACE;

    UInt8 tag = NumericTag( value.GetTypeId() );
    if ( 0 != tag && IsInOtherByteOrder( value ) )
        value.ToNativeEndian();
    if ( IsFloatPrecision( quantisation.floatPrecision ) && ( GUCEF_DATATYPE_LE_FLOAT32 == tag || GUCEF_DATATYPE_LE_FLOAT64 == tag ) )
    {
        Float64 factor = PowerOfTen( quantisation.floatPrecision );
        Int64 scaled = 0;
        if ( !ScaleToInt64( value.AsFloat64(), factor, scaled ) )
            return;
        Float64 v = (Float64) scaled / factor;
        if ( GUCEF_DATATYPE_LE_FLOAT32 == tag )
            value = (Float32) v;
        else
            value = v;
    }
    else
    if ( 0 != quantisation.intBits )
    {
        switch ( tag )
        {
            case GUCEF_DATATYPE_UINT8: value = (UInt8) MaskUnsigned( value.AsUInt64(), quantisation.intBits ); break;
            case GUCEF_DATATYPE_LE_UINT16: value = (UInt16) MaskUnsigned( value.AsUInt64(), quantisation.intBits ); break;
            case GUCEF_DATATYPE_LE_UINT32: value = (UInt32) MaskUnsigned( value.AsUInt64(), quantisation.intBits ); break;
            case GUCEF_DATATYPE_LE_UINT64: value = MaskUnsigned( value.AsUInt64(), quantisation.intBits ); break;
            case GUCEF_DATATYPE_INT8: value = (Int8) ClampSigned( value.AsInt64(), quantisation.intBits ); break;
            case GUCEF_DATATYPE_LE_INT16: value = (Int16) ClampSigned( value.AsInt64(), quantisation.intBits ); break;
            case GUCEF_DATATYPE_LE_INT32: value = (Int32) ClampSigned( value.AsInt64(), quantisation.intBits ); break;
            case GUCEF_DATATYPE_LE_INT64: value = ClampSigned( value.AsInt64(), quantisation.intBits ); break;
            default: break;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantCodec::IsSame( const CORE::CVariant& a, const CORE::CVariant& b )
{GUCEF_TRACE;

    if ( a.GetTypeId() != b.GetTypeId() )
        return false;
    UInt8 tag = NumericTag( a.GetTypeId() );
    if ( 0 != tag && IsInOtherByteOrder( a ) )
    {
        CORE::CVariant nativeA( a );
        CORE::CVariant nativeB( b );
        return IsSame( nativeA.ToNativeEndian(), nativeB.ToNativeEndian() );
    }
    switch ( tag )
    {
        case GUCEF_DATATYPE_LE_FLOAT32: return a.AsFloat32() == b.AsFloat32();
        case GUCEF_DATATYPE_LE_FLOAT64: return a.AsFloat64() == b.AsFloat64();
        case GUCEF_DATATYPE_INT8: case GUCEF_DATATYPE_LE_INT16: case GUCEF_DATATYPE_LE_INT32: case GUCEF_DATATYPE_LE_INT64:
            return a.AsInt64() == b.AsInt64();
        case GUCEF_DATATYPE_UINT8: case GUCEF_DATATYPE_LE_UINT16: case GUCEF_DATATYPE_LE_UINT32: case GUCEF_DATATYPE_LE_UINT64:
            return a.AsUInt64() == b.AsUInt64();
        default:
        {
            if ( a.IsFraction() )
            {
                // by numerator and denominator: a denominator of 0 has no value to compare
                const UInt32 size = a.ByteSize();
                return size == b.ByteSize() && 0 == memcmp( a.AsVoidPtr(), b.AsVoidPtr(), size );
            }
            return a == b;
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
