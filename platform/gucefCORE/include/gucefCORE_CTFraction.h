/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *
 *  Copyright (C) 1998 - 2020.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_CTFRACTION_H
#define GUCEF_CORE_CTFRACTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <iostream>
#include <stdexcept>

#include <algorithm>
#include <math.h>

#ifndef GUCEF_EXCEPTIONS_H
#include "gucef_exceptions.h"
#define GUCEF_EXCEPTIONS_H
#endif /* GUCEF_EXCEPTIONS_H ? */

#ifndef GUCEF_SFINAE_H
#include "gucef_SFINAE.h"
#define GUCEF_SFINAE_H
#endif /* GUCEF_SFINAE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_C_VARIANTDATA_H
#include "gucefCORE_c_variantdata.h"
#define GUCEF_CORE_C_VARIANTDATA_H
#endif /* GUCEF_CORE_C_VARIANTDATA_H ? */

#ifndef GUCEF_CORE_EXCEPTIONTHROWMACROS_H
#include "ExceptionThrowMacros.h"
#define GUCEF_CORE_EXCEPTIONTHROWMACROS_H
#endif /* GUCEF_CORE_EXCEPTIONTHROWMACROS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDECIMAL_H
#include "gucefCORE_CDecimal.h"
#define GUCEF_CORE_CDECIMAL_H
#endif /* GUCEF_CORE_CDECIMAL_H ? */

#ifndef GUCEF_CORE_CTFRACTIONINTEGEROPS_H
#include "gucefCORE_CTFractionIntegerOps.h"
#define GUCEF_CORE_CTFRACTIONINTEGEROPS_H
#endif /* GUCEF_CORE_CTFRACTIONINTEGEROPS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Templated fraction class that supports basic arithmetic operations.
 *
 *  A fraction is always in lowest terms with a positive denominator, and every result is exact. What the numerator and
 *  denominator types cannot hold is no fraction:
 *  - the constructor with a numerator and a denominator, the operators and FromMixedFraction() throw: std::overflow_error,
 *    or GUCEF::invalid_argument for a zero denominator or divisor. The operand is then unchanged
 *  - TrySet(), the other Try functions, FromString() and FromDecimal() return false and leave the fraction unchanged
 *  - the constructors from a C structure give 0/1: such data can come from elsewhere, use TrySet() to know whether it is valid
 *  - a float becomes the nearest value within the range of the types that the precision allows, and 0/1 when it is not a number
 *  Values that come from outside the program go through the functions that do not throw.
 */
template < typename NumeratorType, typename DenominatorType >
class GUCEF_CORE_TEMPLATE_PUBLIC CTFraction
{
    public:

    typedef NumeratorType   TNumeratorType;
    typedef DenominatorType TDenominatorType;
    typedef CTFractionIntegerOps< NumeratorType, DenominatorType > TIntegerOps;


    CTFraction( NumeratorType numerator = 0, DenominatorType denominator = 1 );
    CTFraction( TInt32T2Fraction int32t2_data );
    CTFraction( TUInt32T2Fraction uint32t2_data );
    CTFraction( const TInt64T2Fraction& int64_int32_data );
    CTFraction( const TUInt64T2Fraction& uint64_uint32_data );
    CTFraction( const TInt64WInt32Fraction& int64_int32_data );
    CTFraction( const TUInt64WUInt32Fraction& uint64_uint32_data );

    /** The reduced fraction, false when the denominator is 0 or the types cannot hold the reduced fraction */
    bool TrySet( NumeratorType numerator, DenominatorType denominator );

    NumeratorType GetNumerator( void) const;
    DenominatorType GetDenominator( void ) const;

    bool ToMixedFraction( NumeratorType& wholePart, CTFraction< NumeratorType, DenominatorType >& fractionalPart ) const;
    void FromMixedFraction( NumeratorType wholePart, const CTFraction< NumeratorType, DenominatorType>& fractionalPart );

    Float32 ToFloat32( void ) const;
    CTFraction< NumeratorType, DenominatorType >& FromFloat32( Float32 value, Float32 precision = 1000000 );
    static CTFraction< NumeratorType, DenominatorType > ConvertFloat32ToFraction( Float32 value, Float32 precision = 1000000 );

    Float64 ToFloat64( void ) const;
    CTFraction< NumeratorType, DenominatorType >& FromFloat64( Float64 value, Float64 precision = 1000000 );
    static CTFraction< NumeratorType, DenominatorType > ConvertFloat64ToFraction( Float64 value, Float64 precision = 1000000 );

    CTFraction< NumeratorType, DenominatorType >& operator+=( const CTFraction< NumeratorType, DenominatorType >& other );
    CTFraction< NumeratorType, DenominatorType >& operator-=( const CTFraction< NumeratorType, DenominatorType >& other );
    CTFraction< NumeratorType, DenominatorType >& operator*=( const CTFraction< NumeratorType, DenominatorType >& other );
    CTFraction< NumeratorType, DenominatorType >& operator/=( const CTFraction< NumeratorType, DenominatorType >& other );

    CTFraction< NumeratorType, DenominatorType >& operator+=( NumeratorType value );
    CTFraction< NumeratorType, DenominatorType >& operator-=( NumeratorType value );
    CTFraction< NumeratorType, DenominatorType >& operator*=( NumeratorType value );
    CTFraction< NumeratorType, DenominatorType >& operator/=( NumeratorType value );

    /**
     *  Non throwing arithmetic: returns false when the exact result does not fit the numerator and denominator
     *  types, the result is then unchanged.
     *  A zero divisor in TryDivide returns false as well.
     */
    bool TryAdd( const CTFraction< NumeratorType, DenominatorType >& other, CTFraction< NumeratorType, DenominatorType >& result ) const;
    bool TrySubtract( const CTFraction< NumeratorType, DenominatorType >& other, CTFraction< NumeratorType, DenominatorType >& result ) const;
    bool TryMultiply( const CTFraction< NumeratorType, DenominatorType >& other, CTFraction< NumeratorType, DenominatorType >& result ) const;
    bool TryDivide( const CTFraction< NumeratorType, DenominatorType >& other, CTFraction< NumeratorType, DenominatorType >& result ) const;

    /** One rounding: numerator / denominator rounded as the context states. Returns the status of the division */
    TDecimalStatus ToDecimal( const CDecimalContext& context, CDecimal& result ) const;

    /** Exact: unscaled / 10^scale in lowest terms. false when the value does not fit the numerator and denominator types */
    bool FromDecimal( const CDecimal& value );

    CString ToString( void ) const;

    /**
     *  Reads "numerator/denominator". false without a '/', with a zero denominator and when a part or the reduced
     *  fraction does not fit the types; the fraction is then unchanged. Never throws for the built-in integer types
     */
    bool FromString( const CString& str );

    friend CTFraction< NumeratorType, DenominatorType > operator+( CTFraction< NumeratorType, DenominatorType > lhs, const CTFraction< NumeratorType, DenominatorType >& rhs )
    {GUCEF_TRACE;

        lhs += rhs;
        return lhs;
    }

    friend CTFraction< NumeratorType, DenominatorType > operator-( CTFraction< NumeratorType, DenominatorType > lhs, const CTFraction< NumeratorType, DenominatorType >& rhs )
    {GUCEF_TRACE;
        lhs -= rhs;
        return lhs;
    }

    friend CTFraction< NumeratorType, DenominatorType > operator*( CTFraction< NumeratorType, DenominatorType > lhs, const CTFraction< NumeratorType, DenominatorType >& rhs )
    {GUCEF_TRACE;

        lhs *= rhs;
        return lhs;
    }

    friend CTFraction< NumeratorType, DenominatorType > operator/( CTFraction< NumeratorType, DenominatorType > lhs, const CTFraction< NumeratorType, DenominatorType >& rhs )
    {GUCEF_TRACE;

        lhs /= rhs;
        return lhs;
    }

    friend CTFraction< NumeratorType, DenominatorType > operator+( CTFraction< NumeratorType, DenominatorType > lhs, NumeratorType rhs )
    {GUCEF_TRACE;

        lhs += rhs;
        return lhs;
    }

    friend CTFraction< NumeratorType, DenominatorType > operator-( CTFraction< NumeratorType, DenominatorType > lhs, NumeratorType rhs )
    {GUCEF_TRACE;

        lhs -= rhs;
        return lhs;
    }

    friend CTFraction< NumeratorType, DenominatorType > operator*( CTFraction< NumeratorType, DenominatorType > lhs, NumeratorType rhs )
    {GUCEF_TRACE;

        lhs *= rhs;
        return lhs;
    }

    friend CTFraction< NumeratorType, DenominatorType > operator/( CTFraction< NumeratorType, DenominatorType > lhs, NumeratorType rhs )
    {GUCEF_TRACE;

        lhs /= rhs;
        return lhs;
    }

    friend bool operator==( const CTFraction< NumeratorType, DenominatorType >& lhs, const CTFraction< NumeratorType, DenominatorType >& rhs )
    {GUCEF_TRACE;

        return lhs.m_numerator == rhs.m_numerator && lhs.m_denominator == rhs.m_denominator;
    }

    friend bool operator!=( const CTFraction< NumeratorType, DenominatorType >& lhs, const CTFraction< NumeratorType, DenominatorType >& rhs )
    {GUCEF_TRACE;

        return !(lhs == rhs);
    }

    friend bool operator<( const CTFraction< NumeratorType, DenominatorType >& lhs, const CTFraction< NumeratorType, DenominatorType >& rhs )
    {GUCEF_TRACE;

        return TIntegerOps::Compare( lhs.m_numerator, lhs.m_denominator, rhs.m_numerator, rhs.m_denominator ) < 0;
    }

    friend bool operator<=( const CTFraction< NumeratorType, DenominatorType >& lhs, const CTFraction< NumeratorType, DenominatorType >& rhs )
    {GUCEF_TRACE;

        return TIntegerOps::Compare( lhs.m_numerator, lhs.m_denominator, rhs.m_numerator, rhs.m_denominator ) <= 0;
    }

    friend bool operator>( const CTFraction< NumeratorType, DenominatorType >& lhs, const CTFraction< NumeratorType, DenominatorType >& rhs )
    {GUCEF_TRACE;

        return TIntegerOps::Compare( lhs.m_numerator, lhs.m_denominator, rhs.m_numerator, rhs.m_denominator ) > 0;
    }

    friend bool operator>=( const CTFraction< NumeratorType, DenominatorType >& lhs, const CTFraction< NumeratorType, DenominatorType >& rhs )
    {GUCEF_TRACE;

        return TIntegerOps::Compare( lhs.m_numerator, lhs.m_denominator, rhs.m_numerator, rhs.m_denominator ) >= 0;
    }

    friend std::ostream& operator<<( std::ostream& os, const CTFraction< NumeratorType, DenominatorType >& fraction )
    {GUCEF_TRACE;

        os << fraction.m_numerator << '/' << fraction.m_denominator;
        return os;
    }

    /** Euclid, kept for source compatibility. Normalization itself goes through the integer operations policy */
    template< typename T >
    inline T gcd( T a, T b )
    {
        T c;
        const T minusOne = static_cast< T >( T( 0 ) - T( 1 ) );
        while (b)
        {
            c = b;
            // the remainder of a division by -1 is 0, but the division itself overflows for the lowest value
            b = ( b == minusOne && minusOne < T( 1 ) ) ? T( 0 ) : static_cast< T >( a % b );
            a = c;
        }
        return a;
    }

    private:

    void Normalize( void );

    /** Throws std::overflow_error when the exact result does not fit */
    static void ThrowOnOverflow( bool fits );

    /** From a C structure: 0/1 when its values are no fraction of these types */
    template < typename SourceNumeratorType, typename SourceDenominatorType >
    void SetFromData( SourceNumeratorType numerator, SourceDenominatorType denominator );

    template < typename FloatType >
    static CTFraction< NumeratorType, DenominatorType > ConvertFloatToFraction( FloatType value, FloatType precision );

    private:

    NumeratorType m_numerator;
    DenominatorType m_denominator;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >::CTFraction( NumeratorType numerator, DenominatorType denominator )
    : m_numerator( numerator )
    , m_denominator( denominator )
{GUCEF_TRACE;

    if ( m_denominator == 0 )
    {
        GUCEF_EMSGTHROW( GUCEF::invalid_argument, "Denominator cannot be zero" );
    }
    Normalize();
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >::CTFraction( TInt32T2Fraction int32t2_data )
    : m_numerator( 0 )
    , m_denominator( 1 )
{GUCEF_TRACE;

    SetFromData( int32t2_data.numerator, int32t2_data.denominator );
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >::CTFraction( TUInt32T2Fraction uint32t2_data )
    : m_numerator( 0 )
    , m_denominator( 1 )
{GUCEF_TRACE;

    SetFromData( uint32t2_data.numerator, uint32t2_data.denominator );
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >::CTFraction( const TInt64T2Fraction& int64_int32_data )
    : m_numerator( 0 )
    , m_denominator( 1 )
{GUCEF_TRACE;

    SetFromData( int64_int32_data.numerator, int64_int32_data.denominator );
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >::CTFraction( const TUInt64T2Fraction& uint64_uint32_data )
    : m_numerator( 0 )
    , m_denominator( 1 )
{GUCEF_TRACE;

    SetFromData( uint64_uint32_data.numerator, uint64_uint32_data.denominator );
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >::CTFraction( const TInt64WInt32Fraction& int64_int32_data )
    : m_numerator( 0 )
    , m_denominator( 1 )
{GUCEF_TRACE;

    SetFromData( int64_int32_data.numerator, int64_int32_data.denominator );
}


/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >::CTFraction( const TUInt64WUInt32Fraction& uint64_uint32_data )
    : m_numerator( 0 )
    , m_denominator( 1 )
{GUCEF_TRACE;

    SetFromData( uint64_uint32_data.numerator, uint64_uint32_data.denominator );
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
template < typename SourceNumeratorType, typename SourceDenominatorType >
void
CTFraction< NumeratorType, DenominatorType >::SetFromData( SourceNumeratorType numerator, SourceDenominatorType denominator )
{GUCEF_TRACE;

    typedef CTFractionPart< SourceNumeratorType > TSourceNumeratorPart;
    typedef CTFractionPart< SourceDenominatorType > TSourceDenominatorPart;
    TIntegerOps::Reduce( TSourceNumeratorPart::IsNegative( numerator ) != TSourceDenominatorPart::IsNegative( denominator ),
                         TSourceNumeratorPart::GetMagnitude( numerator ), TSourceDenominatorPart::GetMagnitude( denominator ), m_numerator, m_denominator );
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
bool
CTFraction< NumeratorType, DenominatorType >::TrySet( NumeratorType numerator, DenominatorType denominator )
{GUCEF_TRACE;

    if ( denominator == 0 || !TIntegerOps::Normalize( numerator, denominator ) )
        return false;
    m_numerator = numerator;
    m_denominator = denominator;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
NumeratorType
CTFraction< NumeratorType, DenominatorType >::GetNumerator( void ) const
{GUCEF_TRACE;

    return m_numerator;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
DenominatorType
CTFraction< NumeratorType, DenominatorType >::GetDenominator( void ) const
{GUCEF_TRACE;

    return m_denominator;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >& CTFraction< NumeratorType, DenominatorType >::operator+=( const CTFraction< NumeratorType, DenominatorType >& other )
{GUCEF_TRACE;

    ThrowOnOverflow( TIntegerOps::Add( m_numerator, m_denominator, other.m_numerator, other.m_denominator ) );
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >& CTFraction< NumeratorType, DenominatorType >::operator-=( const CTFraction< NumeratorType, DenominatorType >& other )
{GUCEF_TRACE;

    ThrowOnOverflow( TIntegerOps::Subtract( m_numerator, m_denominator, other.m_numerator, other.m_denominator ) );
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >& CTFraction< NumeratorType, DenominatorType >::operator*=( const CTFraction< NumeratorType, DenominatorType >& other )
{GUCEF_TRACE;

    ThrowOnOverflow( TIntegerOps::Multiply( m_numerator, m_denominator, other.m_numerator, other.m_denominator ) );
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >& CTFraction< NumeratorType, DenominatorType >::operator/=( const CTFraction< NumeratorType, DenominatorType >& other )
{GUCEF_TRACE;

    if ( other.m_numerator == 0 )
    {
        GUCEF_EMSGTHROW( GUCEF::invalid_argument, "Division by zero" );
    }
    ThrowOnOverflow( TIntegerOps::Divide( m_numerator, m_denominator, other.m_numerator, other.m_denominator ) );
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >& CTFraction< NumeratorType, DenominatorType >::operator+=( NumeratorType value )
{GUCEF_TRACE;

    ThrowOnOverflow( TIntegerOps::AddScalar( m_numerator, m_denominator, value ) );
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >& CTFraction< NumeratorType, DenominatorType >::operator-=( NumeratorType value )
{GUCEF_TRACE;

    ThrowOnOverflow( TIntegerOps::SubtractScalar( m_numerator, m_denominator, value ) );
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >& CTFraction< NumeratorType, DenominatorType >::operator*=( NumeratorType value )
{GUCEF_TRACE;

    ThrowOnOverflow( TIntegerOps::MultiplyScalar( m_numerator, m_denominator, value ) );
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >& CTFraction< NumeratorType, DenominatorType >::operator/=( NumeratorType value )
{GUCEF_TRACE;

    if ( value == 0 )
    {
        GUCEF_EMSGTHROW( GUCEF::invalid_argument, "Division by zero" );
    }
    ThrowOnOverflow( TIntegerOps::DivideScalar( m_numerator, m_denominator, value ) );
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
bool
CTFraction< NumeratorType, DenominatorType >::ToMixedFraction( NumeratorType& wholePart, CTFraction< NumeratorType, DenominatorType >& fractionalPart ) const
{GUCEF_TRACE;

    wholePart = m_numerator / m_denominator;
    NumeratorType newNumerator = m_numerator % m_denominator;
    fractionalPart = CTFraction< NumeratorType, DenominatorType >( newNumerator, m_denominator );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
void
CTFraction< NumeratorType, DenominatorType >::FromMixedFraction( NumeratorType wholePart, const CTFraction< NumeratorType, DenominatorType >& fractionalPart )
{GUCEF_TRACE;

    NumeratorType numerator = m_numerator;
    DenominatorType denominator = m_denominator;
    ThrowOnOverflow( TIntegerOps::FromMixed( numerator, denominator, wholePart, fractionalPart.m_numerator, fractionalPart.m_denominator ) );
    m_numerator = numerator;
    m_denominator = denominator;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
void
CTFraction< NumeratorType, DenominatorType >::ThrowOnOverflow( bool fits )
{GUCEF_TRACE;

    if ( !fits )
    {
        throw std::overflow_error( "CTFraction: the exact result does not fit the numerator and denominator types" );
    }
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
void
CTFraction< NumeratorType, DenominatorType >::Normalize( void )
{GUCEF_TRACE;

    ThrowOnOverflow( TIntegerOps::Normalize( m_numerator, m_denominator ) );
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
bool
CTFraction< NumeratorType, DenominatorType >::TryAdd( const CTFraction< NumeratorType, DenominatorType >& other, CTFraction< NumeratorType, DenominatorType >& result ) const
{GUCEF_TRACE;

    NumeratorType n = m_numerator;
    DenominatorType d = m_denominator;
    if ( !TIntegerOps::Add( n, d, other.m_numerator, other.m_denominator ) )
        return false;
    result.m_numerator = n;
    result.m_denominator = d;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
bool
CTFraction< NumeratorType, DenominatorType >::TrySubtract( const CTFraction< NumeratorType, DenominatorType >& other, CTFraction< NumeratorType, DenominatorType >& result ) const
{GUCEF_TRACE;

    NumeratorType n = m_numerator;
    DenominatorType d = m_denominator;
    if ( !TIntegerOps::Subtract( n, d, other.m_numerator, other.m_denominator ) )
        return false;
    result.m_numerator = n;
    result.m_denominator = d;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
bool
CTFraction< NumeratorType, DenominatorType >::TryMultiply( const CTFraction< NumeratorType, DenominatorType >& other, CTFraction< NumeratorType, DenominatorType >& result ) const
{GUCEF_TRACE;

    NumeratorType n = m_numerator;
    DenominatorType d = m_denominator;
    if ( !TIntegerOps::Multiply( n, d, other.m_numerator, other.m_denominator ) )
        return false;
    result.m_numerator = n;
    result.m_denominator = d;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
bool
CTFraction< NumeratorType, DenominatorType >::TryDivide( const CTFraction< NumeratorType, DenominatorType >& other, CTFraction< NumeratorType, DenominatorType >& result ) const
{GUCEF_TRACE;

    if ( other.m_numerator == 0 )
        return false;
    NumeratorType n = m_numerator;
    DenominatorType d = m_denominator;
    if ( !TIntegerOps::Divide( n, d, other.m_numerator, other.m_denominator ) )
        return false;
    result.m_numerator = n;
    result.m_denominator = d;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
TDecimalStatus
CTFraction< NumeratorType, DenominatorType >::ToDecimal( const CDecimalContext& context, CDecimal& result ) const
{GUCEF_TRACE;

    return TIntegerOps::ToDecimal( m_numerator, m_denominator, context, result );
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
bool
CTFraction< NumeratorType, DenominatorType >::FromDecimal( const CDecimal& value )
{GUCEF_TRACE;

    NumeratorType n = m_numerator;
    DenominatorType d = m_denominator;
    if ( !TIntegerOps::FromDecimal( value, n, d ) )
        return false;
    if ( !TIntegerOps::Normalize( n, d ) )
        return false;
    m_numerator = n;
    m_denominator = d;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
template < typename FloatType >
CTFraction< NumeratorType, DenominatorType >
CTFraction< NumeratorType, DenominatorType >::ConvertFloatToFraction( FloatType value, FloatType precision )
{GUCEF_TRACE;

    typedef CTFractionPart< NumeratorType > TNumeratorPart;
    typedef CTFractionPart< DenominatorType > TDenominatorPart;

    if ( !( precision >= 1 ) || precision - precision != 0 )
    {
        GUCEF_EMSGTHROW( GUCEF::invalid_argument, "The precision has to be a number of at least 1" );
    }
    if ( value != value )
        return CTFraction< NumeratorType, DenominatorType >();

    // the first powers of two the types cannot hold, exact in every float type
    const FloatType numeratorLimit = static_cast< FloatType >( TNumeratorPart::GetMaxMagnitude( false ) / 2 + 1 ) * 2;
    const FloatType denominatorLimit = static_cast< FloatType >( TDenominatorPart::GetMaxMagnitude( false ) / 2 + 1 ) * 2;
    for ( ;; )
    {
        const FloatType scaled = value * precision;
        if ( precision < denominatorLimit && scaled < numeratorLimit && ( TNumeratorPart::IsSigned() ? scaled >= -numeratorLimit : scaled > -1 ) )
            return CTFraction< NumeratorType, DenominatorType >( static_cast< NumeratorType >( scaled ), static_cast< DenominatorType >( precision ) );
        if ( precision <= 1 )
            break;
        precision = precision < 10 ? 1 : static_cast< FloatType >( floor( static_cast< Float64 >( precision / 10 ) ) );
    }

    // outside of the range: the value closest to it
    CTFraction< NumeratorType, DenominatorType > result;
    TNumeratorPart::FromMagnitude( value < 0, TNumeratorPart::GetMaxMagnitude( value < 0 ), result.m_numerator );
    return result;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
Float32
CTFraction< NumeratorType, DenominatorType >::ToFloat32( void ) const
{GUCEF_TRACE;

    return TIntegerOps::ToFloat32( m_numerator, m_denominator );
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >&
CTFraction< NumeratorType, DenominatorType >::FromFloat32( Float32 value, Float32 precision )
{GUCEF_TRACE;

    *this = ConvertFloat32ToFraction( value, precision );
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >
CTFraction< NumeratorType, DenominatorType >::ConvertFloat32ToFraction( Float32 value, Float32 precision )
{GUCEF_TRACE;

    return ConvertFloatToFraction< Float32 >( value, precision );
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
Float64
CTFraction< NumeratorType, DenominatorType >::ToFloat64( void ) const
{GUCEF_TRACE;

    return TIntegerOps::ToFloat64( m_numerator, m_denominator );
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >&
CTFraction< NumeratorType, DenominatorType >::FromFloat64( Float64 value, Float64 precision )
{GUCEF_TRACE;

    *this = ConvertFloat64ToFraction( value, precision );
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CTFraction< NumeratorType, DenominatorType >
CTFraction< NumeratorType, DenominatorType >::ConvertFloat64ToFraction( Float64 value, Float64 precision )
{GUCEF_TRACE;

    return ConvertFloatToFraction< Float64 >( value, precision );
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
CString
CTFraction< NumeratorType, DenominatorType >::ToString( void ) const
{GUCEF_TRACE;

    return TIntegerOps::ToString( m_numerator, m_denominator );
}

/*-------------------------------------------------------------------------*/

template < typename NumeratorType, typename DenominatorType >
bool
CTFraction< NumeratorType, DenominatorType >::FromString( const CString& str )
{GUCEF_TRACE;

    Int32 slashPos = str.HasChar( '/' );
    if ( slashPos < 0 )
        return false;

    CString numStr = str.SubstrToIndex( slashPos, true );
    CString denStr = str.SubstrToIndex( slashPos+1, false );

    NumeratorType numerator = m_numerator;
    DenominatorType denominator = m_denominator;
    return TIntegerOps::FromString( numStr, denStr, numerator, denominator ) && TrySet( numerator, denominator );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CTFraction< Int8, Int8 >        TInt8Fraction;
typedef CTFraction< UInt8, UInt8 >      TUInt8Fraction;
typedef CTFraction< Int16, Int16 >      TInt16Fraction;
typedef CTFraction< UInt16, UInt16 >    TUInt16Fraction;
typedef CTFraction< Int32, Int32 >      TInt32Fraction;
typedef CTFraction< UInt32, UInt32 >    TUInt32Fraction;
typedef CTFraction< Int64, Int32 >      TInt64Int32Fraction;
typedef CTFraction< UInt64, UInt32 >    TUInt64UInt32Fraction;
typedef CTFraction< Int64, Int64 >      TInt64Fraction;
typedef CTFraction< UInt64, UInt64 >    TUInt64Fraction;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

inline CString ToString( const TInt8Fraction& fraction ) {GUCEF_TRACE; return fraction.ToString(); }
inline CString ToString( const TUInt8Fraction& fraction ) {GUCEF_TRACE; return fraction.ToString(); }
inline CString ToString( const TInt16Fraction& fraction ) {GUCEF_TRACE; return fraction.ToString(); }
inline CString ToString( const TUInt16Fraction& fraction ) {GUCEF_TRACE; return fraction.ToString(); }
inline CString ToString( const TInt32Fraction& fraction ) {GUCEF_TRACE; return fraction.ToString(); }
inline CString ToString( const TUInt32Fraction& fraction ) {GUCEF_TRACE; return fraction.ToString(); }
inline CString ToString( const TInt64Int32Fraction& fraction ) {GUCEF_TRACE; return fraction.ToString(); }
inline CString ToString( const TUInt64UInt32Fraction& fraction ) {GUCEF_TRACE; return fraction.ToString(); }
inline CString ToString( const TInt64Fraction& fraction ) {GUCEF_TRACE; return fraction.ToString(); }
inline CString ToString( const TUInt64Fraction& fraction ) {GUCEF_TRACE; return fraction.ToString(); }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CTFRACTION_H  ? */
