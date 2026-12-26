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

#ifndef GUCEF_DRN_CTDRNTYPEDGRIDSTORE_H
#define GUCEF_DRN_CTDRNTYPEDGRIDSTORE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNGRIDKEYORDER_H
#include "gucefDRN_CDRNGridKeyOrder.h"
#define GUCEF_DRN_CDRNGRIDKEYORDER_H
#endif /* GUCEF_DRN_CDRNGRIDKEYORDER_H ? */

#ifndef GUCEF_DRN_CDRNVARIANTGRIDSTORE_H
#include "gucefDRN_CDRNVariantGridStore.h"
#define GUCEF_DRN_CDRNVARIANTGRIDSTORE_H
#endif /* GUCEF_DRN_CDRNVARIANTGRIDSTORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The grid store for values that all have the C++ type ValueType: bool, an integer of 8 to 64 bits, Float32 or Float64.
 *  Behaves as CDRNVariantGridStore and converts every value to the type when it is written.
 *  CDRNGridStoreSelector picks it by the type of the plan.
 *
 *  The values lie one after the other as they go over the wire, so that a run of keys is copied into a delta in one
 *  piece, for every subscriber the same bytes. Only quantised keys are encoded apart.
 */
template< typename ValueType >
class CTDRNTypedGridStore : public CDRNVariantGridStore
{
    public:

    explicit CTDRNTypedGridStore( const CDRNGridPlan& plan );

    virtual ~CTDRNTypedGridStore();

    /** False as well for a number that the type does not hold, and for what is no number */
    virtual bool SetValue( UInt32 index, const CORE::CVariant& value, UInt32 writer ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetValue( UInt32 index, CORE::CVariant& value ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CanHold( const CORE::CVariant& value ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Without the detour over a variant */
    bool SetTypedValue( UInt32 index, ValueType value, UInt32 writer );

    /** Same. @return false when the key has no value */
    bool GetTypedValue( UInt32 index, ValueType& value ) const;

    /** @return false when the type cannot hold the value: a fraction is cut off, anything else that is lost refuses it */
    static bool Convert( const CORE::CVariant& value, ValueType& result );

    /** As Convert(), but refuses as well what CIDRNGridStore::SetOtherValue() does */
    static bool ConvertExact( const CORE::CVariant& value, ValueType& result );

    protected:

    virtual CDRNVariantGridStore::TPutResult PutValue( UInt32 index, const CORE::CVariant& value ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void ResizeValues( UInt32 count ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt8* GetPackedValues( UInt32& valueSize ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void EncodeValue( UInt32 index, TDRNGridFormat format, CDRNWireWriter& writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool DecodeValue( CDRNWireReader& reader, TDRNGridFormat format, UInt32 index, bool keep, bool& removed ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnQuantisationSet( UInt32 index, const CDRNQuantisation& before ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    static CORE::TDataTableLogicalType TypeOf( bool ) { return CORE::DATATABLE_TYPE_BOOL; }
    static CORE::TDataTableLogicalType TypeOf( Int8 ) { return CORE::DATATABLE_TYPE_INT8; }
    static CORE::TDataTableLogicalType TypeOf( UInt8 ) { return CORE::DATATABLE_TYPE_UINT8; }
    static CORE::TDataTableLogicalType TypeOf( Int16 ) { return CORE::DATATABLE_TYPE_INT16; }
    static CORE::TDataTableLogicalType TypeOf( UInt16 ) { return CORE::DATATABLE_TYPE_UINT16; }
    static CORE::TDataTableLogicalType TypeOf( Int32 ) { return CORE::DATATABLE_TYPE_INT32; }
    static CORE::TDataTableLogicalType TypeOf( UInt32 ) { return CORE::DATATABLE_TYPE_UINT32; }
    static CORE::TDataTableLogicalType TypeOf( Int64 ) { return CORE::DATATABLE_TYPE_INT64; }
    static CORE::TDataTableLogicalType TypeOf( UInt64 ) { return CORE::DATATABLE_TYPE_UINT64; }
    static CORE::TDataTableLogicalType TypeOf( Float32 ) { return CORE::DATATABLE_TYPE_FLOAT32; }
    static CORE::TDataTableLogicalType TypeOf( Float64 ) { return CORE::DATATABLE_TYPE_FLOAT64; }

    /** Of a variant that holds the type as it is */
    static UInt8 GetTypeId( CORE::TDataTableLogicalType type );

    static CDRNGridPlan WithType( const CDRNGridPlan& plan );
    static bool IsFloatType( void );

    void Store( UInt32 index, ValueType value );
    ValueType Load( UInt32 index ) const;
    bool IsQuantised( const CDRNQuantisation& quantisation ) const;

    GUCEF::vector< UInt8 > m_packedValues;      /**< little endian, sizeof( ValueType ) bytes per key */
    UInt32 m_quantisedCount;                    /**< keys whose value has a size of its own */
};

/*-------------------------------------------------------------------------*/

template< typename ValueType >
UInt8
CTDRNTypedGridStore< ValueType >::GetTypeId( CORE::TDataTableLogicalType type )
{GUCEF_TRACE;

    switch ( type )
    {
        case CORE::DATATABLE_TYPE_BOOL: return GUCEF_DATATYPE_BOOLEAN_INT32;
        case CORE::DATATABLE_TYPE_INT8: return GUCEF_DATATYPE_INT8;
        case CORE::DATATABLE_TYPE_UINT8: return GUCEF_DATATYPE_UINT8;
        case CORE::DATATABLE_TYPE_INT16: return GUCEF_DATATYPE_INT16;
        case CORE::DATATABLE_TYPE_UINT16: return GUCEF_DATATYPE_UINT16;
        case CORE::DATATABLE_TYPE_INT32: return GUCEF_DATATYPE_INT32;
        case CORE::DATATABLE_TYPE_UINT32: return GUCEF_DATATYPE_UINT32;
        case CORE::DATATABLE_TYPE_INT64: return GUCEF_DATATYPE_INT64;
        case CORE::DATATABLE_TYPE_UINT64: return GUCEF_DATATYPE_UINT64;
        case CORE::DATATABLE_TYPE_FLOAT32: return GUCEF_DATATYPE_FLOAT32;
        default: return GUCEF_DATATYPE_FLOAT64;
    }
}

/*-------------------------------------------------------------------------*/

/** The type of the plan names the numbers of a date and a time as well, and is taken over then */
template< typename ValueType >
CDRNGridPlan
CTDRNTypedGridStore< ValueType >::WithType( const CDRNGridPlan& plan )
{GUCEF_TRACE;

    CDRNGridPlan result( plan );
    CORE::TDataTableLogicalType type = TypeOf( ValueType() );
    if ( !( CORE::DATATABLE_TYPE_DATE == plan.m_valueType && CORE::DATATABLE_TYPE_INT32 == type ) &&
         !( CORE::DATATABLE_TYPE_TIMESTAMP == plan.m_valueType && CORE::DATATABLE_TYPE_INT64 == type ) )
        result.m_valueType = type;
    return result;
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
bool
CTDRNTypedGridStore< ValueType >::IsFloatType( void )
{GUCEF_TRACE;

    CORE::TDataTableLogicalType type = TypeOf( ValueType() );
    return CORE::DATATABLE_TYPE_FLOAT32 == type || CORE::DATATABLE_TYPE_FLOAT64 == type;
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
CTDRNTypedGridStore< ValueType >::CTDRNTypedGridStore( const CDRNGridPlan& plan )
    : CDRNVariantGridStore( WithType( plan ) )
    , m_packedValues()
    , m_quantisedCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
CTDRNTypedGridStore< ValueType >::~CTDRNTypedGridStore()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
bool
CTDRNTypedGridStore< ValueType >::IsQuantised( const CDRNQuantisation& quantisation ) const
{GUCEF_TRACE;

    return IsFloatType() && CDRNGridRunCodec::IsQuantised( quantisation );
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
void
CTDRNTypedGridStore< ValueType >::ResizeValues( UInt32 count )
{GUCEF_TRACE;

    m_packedValues.reserve( (size_t) ( count > m_plan.m_capacity ? count : m_plan.m_capacity ) * sizeof( ValueType ) );
    if ( IsQuantised( m_plan.m_quantisation ) )
        m_quantisedCount += count - (UInt32) ( m_packedValues.size() / sizeof( ValueType ) );
    m_packedValues.resize( (size_t) count * sizeof( ValueType ), 0 );
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
void
CTDRNTypedGridStore< ValueType >::OnQuantisationSet( UInt32 index, const CDRNQuantisation& before )
{GUCEF_TRACE;

    if ( IsQuantised( before ) )
        --m_quantisedCount;
    if ( IsQuantised( GetQuantisation( index ) ) )
        ++m_quantisedCount;
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
UInt8*
CTDRNTypedGridStore< ValueType >::GetPackedValues( UInt32& valueSize )
{GUCEF_TRACE;

    valueSize = (UInt32) sizeof( ValueType );
    return 0 == m_quantisedCount && !m_packedValues.empty() ? &m_packedValues[ 0 ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
void
CTDRNTypedGridStore< ValueType >::Store( UInt32 index, ValueType value )
{GUCEF_TRACE;

    UInt8* dest = &m_packedValues[ (size_t) index * sizeof( ValueType ) ];
    #if ( GUCEF_BYTEORDER_ENDIAN_COMPILE_TIME == GUCEF_BYTEORDER_LITTLE_ENDIAN )
    memcpy( dest, &value, sizeof( ValueType ) );
    #else
    switch ( sizeof( ValueType ) )
    {
        case 1:
        {
            memcpy( dest, &value, sizeof( ValueType ) );
            return;
        }
        case 2:
        {
            UInt16 bits = 0;
            memcpy( &bits, &value, sizeof( ValueType ) );
            dest[ 0 ] = (UInt8) bits;
            dest[ 1 ] = (UInt8) ( bits >> 8 );
            return;
        }
        case 4:
        {
            UInt32 bits = 0;
            memcpy( &bits, &value, sizeof( ValueType ) );
            dest[ 0 ] = (UInt8) bits;
            dest[ 1 ] = (UInt8) ( bits >> 8 );
            dest[ 2 ] = (UInt8) ( bits >> 16 );
            dest[ 3 ] = (UInt8) ( bits >> 24 );
            return;
        }
        default:
        {
            UInt64 bits = 0;
            memcpy( &bits, &value, sizeof( ValueType ) );
            for ( UInt32 i=0; i<8; ++i )
            {
                dest[ i ] = (UInt8) bits;
                bits >>= 8;
            }
            return;
        }
    }
    #endif
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
ValueType
CTDRNTypedGridStore< ValueType >::Load( UInt32 index ) const
{GUCEF_TRACE;

    const UInt8* src = &m_packedValues[ (size_t) index * sizeof( ValueType ) ];
    ValueType value = ValueType();
    #if ( GUCEF_BYTEORDER_ENDIAN_COMPILE_TIME == GUCEF_BYTEORDER_LITTLE_ENDIAN )
    memcpy( &value, src, sizeof( ValueType ) );
    #else
    switch ( sizeof( ValueType ) )
    {
        case 1:
        {
            memcpy( &value, src, sizeof( ValueType ) );
            break;
        }
        case 2:
        {
            UInt16 bits = (UInt16) ( (UInt16) src[ 0 ] | ( (UInt16) src[ 1 ] << 8 ) );
            memcpy( &value, &bits, sizeof( ValueType ) );
            break;
        }
        case 4:
        {
            UInt32 bits = (UInt32) src[ 0 ] | ( (UInt32) src[ 1 ] << 8 ) | ( (UInt32) src[ 2 ] << 16 ) | ( (UInt32) src[ 3 ] << 24 );
            memcpy( &value, &bits, sizeof( ValueType ) );
            break;
        }
        default:
        {
            UInt64 bits = 0;
            for ( Int32 i=7; i>=0; --i )
                bits = ( bits << 8 ) | src[ i ];
            memcpy( &value, &bits, sizeof( ValueType ) );
            break;
        }
    }
    #endif
    return value;
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
bool
CTDRNTypedGridStore< ValueType >::Convert( const CORE::CVariant& value, ValueType& result )
{GUCEF_TRACE;

    CORE::TDataTableLogicalType type = TypeOf( ValueType() );
    if ( value.GetTypeId() == GetTypeId( type ) )
    {
        result = value.AsTValue< ValueType >();
        return true;
    }
    if ( !value.IsInitialized() || value.IsBinary() || value.IsString() || value.IsNULL() || value.IsNIL() || value.IsVoid() || value.IsMemoryAddress() )
        return false;
    if ( value.IsFraction() && !CDRNGridKeyOrder::IsUsable( value ) )
        return false;       // the denominator is 0
    bool isSigned = CORE::DATATABLE_TYPE_INT8 == type || CORE::DATATABLE_TYPE_INT16 == type || CORE::DATATABLE_TYPE_INT32 == type || CORE::DATATABLE_TYPE_INT64 == type;

    if ( value.IsFloat() || value.IsFraction() || value.IsDecimal() )
    {
        Float64 number = value.AsFloat64();
        if ( CORE::DATATABLE_TYPE_FLOAT64 == type )
        {
            result = (ValueType) number;
            return true;
        }
        if ( CORE::DATATABLE_TYPE_FLOAT32 == type )
        {
            // what is no number and the infinities are values of the type, a finite number beyond its range is not
            Float64 limit = (Float64) GUCEF_FLOAT32MAX;
            if ( ( number > limit || number < -limit ) && 0.0 == number - number )
                return false;
            result = (ValueType) number;
            return true;
        }
        if ( number != number )
            return false;
        if ( CORE::DATATABLE_TYPE_BOOL == type )
        {
            result = (ValueType) ( 0.0 != number );
            return true;
        }
        Float64 beyond = 1.0;       // the first power of two that the type does not hold
        for ( UInt32 i=isSigned ? 1 : 0; i<sizeof( ValueType ) * 8; ++i )
            beyond *= 2.0;
        if ( number >= beyond || number < ( isSigned ? -beyond : 0.0 ) )
            return false;
        result = (ValueType) number;
        return true;
    }

    if ( GUCEF_DATATYPE_UINT64 == value.GetTypeId() )
    {
        UInt64 number = value.AsUInt64();
        result = (ValueType) ( CORE::DATATABLE_TYPE_BOOL == type ? ( 0 != number ? 1 : 0 ) : number );
        return CORE::DATATABLE_TYPE_BOOL == type || IsFloatType() || ( (UInt64) result == number && ( !isSigned || number <= (UInt64) GUCEF_INT64MAX ) );
    }
    Int64 number = value.IsBoolean() ? ( value.AsBool() ? 1 : 0 ) : value.AsInt64();
    result = (ValueType) ( CORE::DATATABLE_TYPE_BOOL == type ? ( 0 != number ? 1 : 0 ) : number );
    return CORE::DATATABLE_TYPE_BOOL == type || IsFloatType() || ( (Int64) result == number && ( isSigned || number >= 0 ) );
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
bool
CTDRNTypedGridStore< ValueType >::ConvertExact( const CORE::CVariant& value, ValueType& result )
{GUCEF_TRACE;

    CORE::TDataTableLogicalType type = TypeOf( ValueType() );
    if ( value.GetTypeId() == GetTypeId( type ) )
    {
        result = value.AsTValue< ValueType >();
        return true;
    }
    if ( ( CORE::DATATABLE_TYPE_BOOL == type ) != value.IsBoolean() || !Convert( value, result ) )
        return false;
    if ( CORE::DATATABLE_TYPE_BOOL == type )
        return true;
    if ( value.IsFloat() || value.IsFraction() || value.IsDecimal() )
        return IsFloatType() || (Float64) result == value.AsFloat64();
    return true;    // a floating point type rounds a whole number as it does any other
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
CDRNVariantGridStore::TPutResult
CTDRNTypedGridStore< ValueType >::PutValue( UInt32 index, const CORE::CVariant& value )
{GUCEF_TRACE;

    ValueType converted = ValueType();
    if ( !ConvertExact( value, converted ) )
        return CDRNVariantGridStore::PUT_REFUSED;
    if ( CDRNVariantGridStore::HasValue( index ) )
    {
        // of what is no number the same bits are the same value
        ValueType kept = Load( index );
        if ( kept == converted || 0 == memcmp( &kept, &converted, sizeof( ValueType ) ) )
            return CDRNVariantGridStore::PUT_SAME;
    }
    Store( index, converted );
    return CDRNVariantGridStore::PUT_OTHER;
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
bool
CTDRNTypedGridStore< ValueType >::SetValue( UInt32 index, const CORE::CVariant& value, UInt32 writer )
{GUCEF_TRACE;

    ValueType converted = ValueType();
    return Convert( value, converted ) && SetTypedValue( index, converted, writer );
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
bool
CTDRNTypedGridStore< ValueType >::SetTypedValue( UInt32 index, ValueType value, UInt32 writer )
{GUCEF_TRACE;

    if ( index >= CDRNVariantGridStore::GetKeyCount() )
        return false;
    Store( index, value );
    OnValueSet( index, writer );
    return true;
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
bool
CTDRNTypedGridStore< ValueType >::GetTypedValue( UInt32 index, ValueType& value ) const
{GUCEF_TRACE;

    if ( !CDRNVariantGridStore::HasValue( index ) )
        return false;
    value = Load( index );
    return true;
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
bool
CTDRNTypedGridStore< ValueType >::GetValue( UInt32 index, CORE::CVariant& value ) const
{GUCEF_TRACE;

    ValueType typed = ValueType();
    if ( !GetTypedValue( index, typed ) )
        return false;
    value = CORE::CVariant( typed );
    return true;
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
bool
CTDRNTypedGridStore< ValueType >::CanHold( const CORE::CVariant& value ) const
{GUCEF_TRACE;

    ValueType converted = ValueType();
    return ConvertExact( value, converted );
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
void
CTDRNTypedGridStore< ValueType >::EncodeValue( UInt32 index, TDRNGridFormat format, CDRNWireWriter& writer )
{GUCEF_TRACE;

    if ( DRN_GRIDFORMAT_RUNS == format )
        CDRNGridRunCodec::WriteValue( writer, m_plan.m_valueType, CORE::CVariant( Load( index ) ), GetQuantisation( index ) );
    else
        CDRNGridRunCodec::WriteVariant( writer, CORE::CVariant( Load( index ) ), GetQuantisation( index ) );
}

/*-------------------------------------------------------------------------*/

template< typename ValueType >
bool
CTDRNTypedGridStore< ValueType >::DecodeValue( CDRNWireReader& reader, TDRNGridFormat format, UInt32 index, bool keep, bool& removed )
{GUCEF_TRACE;

    if ( DRN_GRIDFORMAT_RUNS == format )
    {
        if ( !CDRNGridRunCodec::ReadValue( reader, m_readType, m_scratch, GetQuantisation( index ) ) )
            return false;
    }
    else
    {
        if ( !CDRNVariantCodec::Read( reader, m_scratch, &removed ) )
            return false;
        if ( removed )
            return true;
    }
    // the publisher has a store of any type when it sends another type. Rounded here, its value would be another one
    ValueType value = ValueType();
    if ( !ConvertExact( m_scratch, value ) ||
         ( IsFloatType() && m_scratch.GetTypeId() != GetTypeId( TypeOf( ValueType() ) ) && CDRNGridKeyOrder::IsUsable( m_scratch ) && !CDRNGridKeyOrder::IsSameKey( CORE::CVariant( value ), m_scratch ) ) )
    {
        m_hasRefusedValue = true;
        return false;
    }
    if ( keep )
        Store( index, value );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CTDRNTYPEDGRIDSTORE_H ? */
