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

#include "gucefDRN_CDRNGridRunCodec.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Precisions beyond this are written in full */
static const Int32 MaxQuantisedPrecision = 9;

/** Scaled values beyond this do not become an Int64 */
static const Float64 MaxScaled = 9.2e18;

/*-------------------------------------------------------------------------*/

static Float64
GetScale( const CDRNQuantisation& quantisation )
{GUCEF_TRACE;

    Float64 scale = 1.0;
    for ( Int32 i=0; i<quantisation.floatPrecision; ++i )
        scale *= 10.0;
    return scale;
}

/*-------------------------------------------------------------------------*/

/** False for what is no number as well */
static bool
FitsScaled( Float64 scaled )
{GUCEF_TRACE;

    return scaled > -MaxScaled && scaled < MaxScaled;
}

/*-------------------------------------------------------------------------*/

bool
CDRNGridRunCodec::IsTypeKnown( CORE::TDataTableLogicalType type )
{GUCEF_TRACE;

    switch ( type )
    {
        case CORE::DATATABLE_TYPE_BOOL:
        case CORE::DATATABLE_TYPE_INT8:
        case CORE::DATATABLE_TYPE_UINT8:
        case CORE::DATATABLE_TYPE_INT16:
        case CORE::DATATABLE_TYPE_UINT16:
        case CORE::DATATABLE_TYPE_DATE:
        case CORE::DATATABLE_TYPE_INT32:
        case CORE::DATATABLE_TYPE_UINT32:
        case CORE::DATATABLE_TYPE_TIMESTAMP:
        case CORE::DATATABLE_TYPE_INT64:
        case CORE::DATATABLE_TYPE_UINT64:
        case CORE::DATATABLE_TYPE_FLOAT32:
        case CORE::DATATABLE_TYPE_FLOAT64: return true;
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

UInt8
CDRNGridRunCodec::TypeToTag( CORE::TDataTableLogicalType type )
{GUCEF_TRACE;

    switch ( type )
    {
        case CORE::DATATABLE_TYPE_BOOL: return GUCEF_DATATYPE_BOOLEAN_INT32;
        case CORE::DATATABLE_TYPE_INT8: return GUCEF_DATATYPE_INT8;
        case CORE::DATATABLE_TYPE_UINT8: return GUCEF_DATATYPE_UINT8;
        case CORE::DATATABLE_TYPE_INT16: return GUCEF_DATATYPE_LE_INT16;
        case CORE::DATATABLE_TYPE_UINT16: return GUCEF_DATATYPE_LE_UINT16;
        case CORE::DATATABLE_TYPE_INT32: return GUCEF_DATATYPE_LE_INT32;
        case CORE::DATATABLE_TYPE_UINT32: return GUCEF_DATATYPE_LE_UINT32;
        case CORE::DATATABLE_TYPE_INT64: return GUCEF_DATATYPE_LE_INT64;
        case CORE::DATATABLE_TYPE_UINT64: return GUCEF_DATATYPE_LE_UINT64;
        case CORE::DATATABLE_TYPE_FLOAT32: return GUCEF_DATATYPE_LE_FLOAT32;
        case CORE::DATATABLE_TYPE_FLOAT64: return GUCEF_DATATYPE_LE_FLOAT64;
        default: return 0;
    }
}

/*-------------------------------------------------------------------------*/

CORE::TDataTableLogicalType
CDRNGridRunCodec::TagToType( UInt8 tag )
{GUCEF_TRACE;

    static const CORE::TDataTableLogicalType types[] =
    {
        CORE::DATATABLE_TYPE_BOOL,
        CORE::DATATABLE_TYPE_INT8,
        CORE::DATATABLE_TYPE_UINT8,
        CORE::DATATABLE_TYPE_INT16,
        CORE::DATATABLE_TYPE_UINT16,
        CORE::DATATABLE_TYPE_INT32,
        CORE::DATATABLE_TYPE_UINT32,
        CORE::DATATABLE_TYPE_INT64,
        CORE::DATATABLE_TYPE_UINT64,
        CORE::DATATABLE_TYPE_FLOAT32,
        CORE::DATATABLE_TYPE_FLOAT64
    };
    for ( size_t i=0; i<sizeof( types ) / sizeof( types[ 0 ] ); ++i )
        if ( TypeToTag( types[ i ] ) == tag )
            return types[ i ];
    return CORE::DATATABLE_TYPE_UNSUPPORTED;
}

/*-------------------------------------------------------------------------*/

bool
CDRNGridRunCodec::IsQuantised( const CDRNQuantisation& quantisation )
{GUCEF_TRACE;

    return quantisation.floatPrecision >= 0 && quantisation.floatPrecision <= MaxQuantisedPrecision;
}

/*-------------------------------------------------------------------------*/

void
CDRNGridRunCodec::WriteVariant( CDRNWireWriter& writer, const CORE::CVariant& value, const CDRNQuantisation& quantisation )
{GUCEF_TRACE;

    bool isFull = quantisation.IsFull() || ( quantisation.floatPrecision >= 0 && value.IsFloat() && !FitsScaled( value.AsFloat64() * GetScale( quantisation ) ) );
    CDRNVariantCodec::Write( writer, value, isFull ? GUCEF_NULL : &quantisation );
}

/*-------------------------------------------------------------------------*/

void
CDRNGridRunCodec::WriteRun( CDRNWireWriter& writer, UInt32& position, UInt32 firstIndex, UInt32 length, TDRNGridRunKind kind )
{GUCEF_TRACE;

    writer.WriteVarUInt32( firstIndex - position );
    writer.WriteVarUInt32( ( length << 2 ) | (UInt32) kind );
    position = firstIndex + length;
}

/*-------------------------------------------------------------------------*/

bool
CDRNGridRunCodec::ReadRun( CDRNWireReader& reader, UInt32& position, UInt32& firstIndex, UInt32& length, TDRNGridRunKind& kind )
{GUCEF_TRACE;

    UInt32 gap = 0;
    UInt32 lengthAndKind = 0;
    if ( !reader.ReadVarUInt32( gap ) || !reader.ReadVarUInt32( lengthAndKind ) )
        return false;
    length = lengthAndKind >> 2;
    if ( 0 == length || ( lengthAndKind & 3 ) >= DRN_GRIDRUN_COUNT || gap > GUCEF_UINT32MAX - position || length > GUCEF_UINT32MAX - position - gap )
        return false;
    kind = (TDRNGridRunKind) ( lengthAndKind & 3 );
    firstIndex = position + gap;
    position = firstIndex + length;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNGridRunCodec::WriteValue( CDRNWireWriter& writer, CORE::TDataTableLogicalType type, const CORE::CVariant& value, const CDRNQuantisation& quantisation )
{GUCEF_TRACE;

    switch ( type )
    {
        case CORE::DATATABLE_TYPE_BOOL: writer.WriteBool( value.AsBool() ); return;
        case CORE::DATATABLE_TYPE_INT8: writer.WriteUInt8( (UInt8) value.AsInt8() ); return;
        case CORE::DATATABLE_TYPE_UINT8: writer.WriteUInt8( value.AsUInt8() ); return;
        case CORE::DATATABLE_TYPE_INT16: writer.WriteUInt16( (UInt16) value.AsInt16() ); return;
        case CORE::DATATABLE_TYPE_UINT16: writer.WriteUInt16( value.AsUInt16() ); return;
        case CORE::DATATABLE_TYPE_DATE:
        case CORE::DATATABLE_TYPE_INT32: writer.WriteUInt32( (UInt32) value.AsInt32() ); return;
        case CORE::DATATABLE_TYPE_UINT32: writer.WriteUInt32( value.AsUInt32() ); return;
        case CORE::DATATABLE_TYPE_TIMESTAMP:
        case CORE::DATATABLE_TYPE_INT64: writer.WriteUInt64( (UInt64) value.AsInt64() ); return;
        case CORE::DATATABLE_TYPE_UINT64: writer.WriteUInt64( value.AsUInt64() ); return;
        case CORE::DATATABLE_TYPE_FLOAT32:
        case CORE::DATATABLE_TYPE_FLOAT64:
        {
            if ( IsQuantised( quantisation ) )
            {
                Float64 scaled = value.AsFloat64() * GetScale( quantisation );
                if ( FitsScaled( scaled ) )
                {
                    writer.WriteVarInt64( (Int64) ( scaled < 0.0 ? scaled - 0.5 : scaled + 0.5 ) );
                    return;
                }
                writer.WriteVarInt64( GUCEF_INT64MIN );
            }
            if ( CORE::DATATABLE_TYPE_FLOAT32 == type )
                writer.WriteFloat32( value.AsFloat32() );
            else
                writer.WriteFloat64( value.AsFloat64() );
            return;
        }
        default: WriteVariant( writer, value, quantisation ); return;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNGridRunCodec::ReadValue( CDRNWireReader& reader, CORE::TDataTableLogicalType type, CORE::CVariant& value, const CDRNQuantisation& quantisation )
{GUCEF_TRACE;

    UInt8 u8 = 0;
    UInt16 u16 = 0;
    UInt32 u32 = 0;
    UInt64 u64 = 0;
    switch ( type )
    {
        case CORE::DATATABLE_TYPE_BOOL:
        {
            if ( !reader.ReadUInt8( u8 ) || u8 > 1 )
                return false;
            value = ( 0 != u8 );
            return true;
        }
        case CORE::DATATABLE_TYPE_INT8:
        case CORE::DATATABLE_TYPE_UINT8:
        {
            if ( !reader.ReadUInt8( u8 ) )
                return false;
            if ( CORE::DATATABLE_TYPE_INT8 == type )
                value = (Int8) u8;
            else
                value = u8;
            return true;
        }
        case CORE::DATATABLE_TYPE_INT16:
        case CORE::DATATABLE_TYPE_UINT16:
        {
            if ( !reader.ReadUInt16( u16 ) )
                return false;
            if ( CORE::DATATABLE_TYPE_INT16 == type )
                value = (Int16) u16;
            else
                value = u16;
            return true;
        }
        case CORE::DATATABLE_TYPE_DATE:
        case CORE::DATATABLE_TYPE_INT32:
        case CORE::DATATABLE_TYPE_UINT32:
        {
            if ( !reader.ReadUInt32( u32 ) )
                return false;
            if ( CORE::DATATABLE_TYPE_UINT32 == type )
                value = u32;
            else
                value = (Int32) u32;
            return true;
        }
        case CORE::DATATABLE_TYPE_TIMESTAMP:
        case CORE::DATATABLE_TYPE_INT64:
        case CORE::DATATABLE_TYPE_UINT64:
        {
            if ( !reader.ReadUInt64( u64 ) )
                return false;
            if ( CORE::DATATABLE_TYPE_UINT64 == type )
                value = u64;
            else
                value = (Int64) u64;
            return true;
        }
        case CORE::DATATABLE_TYPE_FLOAT32:
        case CORE::DATATABLE_TYPE_FLOAT64:
        {
            Float64 f64 = 0.0;
            if ( IsQuantised( quantisation ) )
            {
                Int64 scaled = 0;
                if ( !reader.ReadVarInt64( scaled ) )
                    return false;
                if ( GUCEF_INT64MIN != scaled )
                {
                    f64 = (Float64) scaled / GetScale( quantisation );
                    if ( CORE::DATATABLE_TYPE_FLOAT32 == type )
                        value = (Float32) f64;
                    else
                        value = f64;
                    return true;
                }
            }
            if ( CORE::DATATABLE_TYPE_FLOAT32 == type )
            {
                Float32 f32 = 0.0f;
                if ( !reader.ReadFloat32( f32 ) )
                    return false;
                value = f32;
                return true;
            }
            if ( !reader.ReadFloat64( f64 ) )
                return false;
            value = f64;
            return true;
        }
        default:
        {
            bool removed = false;
            return CDRNVariantCodec::Read( reader, value, &removed ) && !removed;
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
