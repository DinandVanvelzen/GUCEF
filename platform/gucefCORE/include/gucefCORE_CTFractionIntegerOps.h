/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_CORE_CTFRACTIONINTEGEROPS_H
#define GUCEF_CORE_CTFRACTIONINTEGEROPS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TYPES_H
#include "gucef_types.h"
#define GUCEF_TYPES_H
#endif /* GUCEF_TYPES_H ? */

#ifndef GUCEF_SFINAE_H
#include "gucef_SFINAE.h"
#define GUCEF_SFINAE_H
#endif /* GUCEF_SFINAE_H ? */

#ifndef GUCEF_CORE_CUINT128_H
#include "gucefCORE_CUInt128.h"
#define GUCEF_CORE_CUINT128_H
#endif /* GUCEF_CORE_CUINT128_H ? */

#ifndef GUCEF_CORE_CINT128_H
#include "gucefCORE_CInt128.h"
#define GUCEF_CORE_CINT128_H
#endif /* GUCEF_CORE_CINT128_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDECIMAL_H
#include "gucefCORE_CDecimal.h"
#define GUCEF_CORE_CDECIMAL_H
#endif /* GUCEF_CORE_CDECIMAL_H ? */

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
 *  Sign and magnitude of the built-in integer types. Every value has a magnitude, also the lowest one of a signed
 *  type, and the way back tells whether the type can hold the value: no calculation overflows
 */
template < typename T >
class CTFractionPart
{
    public:

    static bool IsSigned( void )
    {
        return static_cast< T >( -1 ) < static_cast< T >( 1 );
    }

    static bool IsNegative( T value )
    {
        return value < static_cast< T >( 1 ) && value != static_cast< T >( 0 );
    }

    static UInt64 GetMagnitude( T value )
    {
        return IsNegative( value ) ? 0 - static_cast< UInt64 >( value ) : static_cast< UInt64 >( value );
    }

    /** The largest magnitude the type can hold with that sign */
    static UInt64 GetMaxMagnitude( bool isNegative )
    {
        const UInt64 highestBit = static_cast< UInt64 >( 1 ) << ( sizeof( T ) * 8 - 1 );
        if ( IsSigned() )
            return isNegative ? highestBit : highestBit - 1;
        return isNegative ? 0 : highestBit + ( highestBit - 1 );
    }

    /** false when the type cannot hold the value, result is then left unchanged */
    static bool FromMagnitude( bool isNegative, UInt64 magnitude, T& result )
    {
        if ( magnitude > GetMaxMagnitude( isNegative ) )
            return false;
        result = isNegative ? static_cast< T >( static_cast< Int64 >( 0 - magnitude ) ) : static_cast< T >( magnitude );
        return true;
    }

    /**
     *  Reads a number the way sscanf does: leading white space, a sign, digits, and anything after that is ignored.
     *  Text that is not a number reads as 0 and a negative number wraps in an unsigned type.
     *  false when the number has a magnitude the type cannot hold
     */
    static bool FromString( const CString& text, T& result )
    {
        const char* c = text.IsNULLOrEmpty() ? "" : text.C_String();
        while ( ' ' == *c || ( '\t' <= *c && '\r' >= *c ) )
            ++c;
        const bool isNegative = '-' == *c;
        if ( isNegative || '+' == *c )
            ++c;
        const UInt64 maxMagnitude = GetMaxMagnitude( isNegative && IsSigned() );
        UInt64 magnitude = 0;
        for ( ; '0' <= *c && '9' >= *c; ++c )
        {
            const UInt64 digit = static_cast< UInt64 >( *c - '0' );
            if ( magnitude > ( maxMagnitude - digit ) / 10 )
                return false;
            magnitude = magnitude * 10 + digit;
        }
        result = isNegative ? static_cast< T >( static_cast< Int64 >( 0 - magnitude ) ) : static_cast< T >( magnitude );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  Text and decimal conversions of the CTFraction integer operations for the built-in integer types. The
 *  primary template inherits them; a specialization for a class type provides its own.
 */
template < typename NumeratorType, typename DenominatorType >
class CTFractionIntegerOpsDefaults
{
    public:

    /** Euclid on magnitudes, Gcd( 0, b ) = b */
    static UInt64 Gcd( UInt64 a, UInt64 b )
    {
        while ( 0 != b )
        {
            const UInt64 c = a % b;
            a = b;
            b = c;
        }
        return a;
    }

    static CString ToString( const NumeratorType& n, const DenominatorType& d )
    {
        return CORE::ToString( n ) + "/" + CORE::ToString( d );
    }

    /**
     *  Text that is not a number reads as 0. false for a zero denominator and for a number its type cannot hold, the
     *  outputs are then left unchanged
     */
    static bool FromString( const CString& numeratorText, const CString& denominatorText, NumeratorType& n, DenominatorType& d )
    {
        NumeratorType numerator = 0;
        DenominatorType denominator = 0;
        if ( !CTFractionPart< NumeratorType >::FromString( numeratorText, numerator ) ||
             !CTFractionPart< DenominatorType >::FromString( denominatorText, denominator ) || 0 == denominator )
            return false;
        n = numerator;
        d = denominator;
        return true;
    }

    /** n / d rounded once to the context */
    static TDecimalStatus ToDecimal( const NumeratorType& n, const DenominatorType& d, const CDecimalContext& context, CDecimal& result )
    {
        // an unsigned value above the Int64 range cannot be handed to the decimal
        Int64 numerator = 0;
        Int64 denominator = 0;
        if ( !CTFractionPart< Int64 >::FromMagnitude( CTFractionPart< NumeratorType >::IsNegative( n ), CTFractionPart< NumeratorType >::GetMagnitude( n ), numerator ) ||
             !CTFractionPart< Int64 >::FromMagnitude( CTFractionPart< DenominatorType >::IsNegative( d ), CTFractionPart< DenominatorType >::GetMagnitude( d ), denominator ) )
            return DECIMALSTATUS_OVERFLOW;

        CDecimal whole;
        TDecimalStatus status = CDecimal::FromInt64( numerator, 0, whole );
        if ( DECIMALSTATUS_OK != status )
            return status;
        return whole.Divide( denominator, context, result );
    }

    /** unscaled / 10^scale, not yet in lowest terms. false when the parts do not fit the types */
    static bool FromDecimal( const CDecimal& value, NumeratorType& n, DenominatorType& d )
    {
        Int64 unscaled = value.GetUnscaledValue();
        Int64 denominator = 1;
        for ( UInt8 i=0; i<value.GetScale(); ++i )
            denominator *= 10;      // scale <= 18: 10^18 < 2^63

        const UInt64 magnitude = CTFractionPart< Int64 >::GetMagnitude( unscaled );
        const UInt64 divisor = Gcd( magnitude, static_cast< UInt64 >( denominator ) );
        NumeratorType numerator = 0;
        DenominatorType scaledDenominator = 0;
        if ( !CTFractionPart< NumeratorType >::FromMagnitude( unscaled < 0, magnitude / divisor, numerator ) ||
             !CTFractionPart< DenominatorType >::FromMagnitude( false, static_cast< UInt64 >( denominator ) / divisor, scaledDenominator ) )
            return false;
        n = numerator;
        d = scaledDenominator;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  Integer operations policy of CTFraction.
 *
 *  Every function works on a numerator and a denominator by reference and returns false when the exact result
 *  does not fit the types (the outputs are then left unchanged). The results are exact and in lowest terms with a
 *  positive denominator: the calculation is done with a sign and unsigned magnitudes, products in 128 bits, so no
 *  input makes it overflow, wrap or trap. The fractions passed in are in lowest terms with a positive denominator, only
 *  Normalize takes any pair.
 */
template < typename NumeratorType, typename DenominatorType >
class CTFractionIntegerOps : public CTFractionIntegerOpsDefaults< NumeratorType, DenominatorType >
{
    public:

    typedef CTFractionPart< NumeratorType >   TNumeratorPart;
    typedef CTFractionPart< DenominatorType > TDenominatorPart;

    using CTFractionIntegerOpsDefaults< NumeratorType, DenominatorType >::Gcd;

    /** Makes the denominator positive and reduces to lowest terms. false for a denominator of 0 as well */
    static bool Normalize( NumeratorType& n, DenominatorType& d )
    {
        return Reduce( TNumeratorPart::IsNegative( n ) != TDenominatorPart::IsNegative( d ),
                       TNumeratorPart::GetMagnitude( n ), TDenominatorPart::GetMagnitude( d ), n, d );
    }

    /** The fraction of two magnitudes in lowest terms. false when it does not fit the types and for a denominator of 0 */
    static bool Reduce( bool isNegative, UInt64 numerator, UInt64 denominator, NumeratorType& n, DenominatorType& d )
    {
        if ( 0 == denominator )
            return false;
        const UInt64 divisor = Gcd( numerator, denominator );
        return Store( isNegative && 0 != numerator, CUInt128( numerator / divisor ), CUInt128( denominator / divisor ), n, d );
    }

    static bool Add( NumeratorType& n, DenominatorType& d, const NumeratorType& otherN, const DenominatorType& otherD )
    {
        return AddMagnitudes( n, d, TNumeratorPart::IsNegative( otherN ), TNumeratorPart::GetMagnitude( otherN ), TDenominatorPart::GetMagnitude( otherD ) );
    }

    static bool Subtract( NumeratorType& n, DenominatorType& d, const NumeratorType& otherN, const DenominatorType& otherD )
    {
        return AddMagnitudes( n, d, !TNumeratorPart::IsNegative( otherN ), TNumeratorPart::GetMagnitude( otherN ), TDenominatorPart::GetMagnitude( otherD ) );
    }

    static bool Multiply( NumeratorType& n, DenominatorType& d, const NumeratorType& otherN, const DenominatorType& otherD )
    {
        return MultiplyMagnitudes( n, d, TNumeratorPart::IsNegative( otherN ), TNumeratorPart::GetMagnitude( otherN ), TDenominatorPart::GetMagnitude( otherD ) );
    }

    /** false when otherN is 0 */
    static bool Divide( NumeratorType& n, DenominatorType& d, const NumeratorType& otherN, const DenominatorType& otherD )
    {
        return MultiplyMagnitudes( n, d, TNumeratorPart::IsNegative( otherN ), TDenominatorPart::GetMagnitude( otherD ), TNumeratorPart::GetMagnitude( otherN ) );
    }

    static bool AddScalar( NumeratorType& n, DenominatorType& d, NumeratorType value )
    {
        return AddMagnitudes( n, d, TNumeratorPart::IsNegative( value ), TNumeratorPart::GetMagnitude( value ), 1 );
    }

    static bool SubtractScalar( NumeratorType& n, DenominatorType& d, NumeratorType value )
    {
        return AddMagnitudes( n, d, !TNumeratorPart::IsNegative( value ), TNumeratorPart::GetMagnitude( value ), 1 );
    }

    static bool MultiplyScalar( NumeratorType& n, DenominatorType& d, NumeratorType value )
    {
        return MultiplyMagnitudes( n, d, TNumeratorPart::IsNegative( value ), TNumeratorPart::GetMagnitude( value ), 1 );
    }

    /** false when value is 0 */
    static bool DivideScalar( NumeratorType& n, DenominatorType& d, NumeratorType value )
    {
        return MultiplyMagnitudes( n, d, TNumeratorPart::IsNegative( value ), 1, TNumeratorPart::GetMagnitude( value ) );
    }

    /** n = whole + fractionN / fractionD */
    static bool FromMixed( NumeratorType& n, DenominatorType& d, NumeratorType whole, const NumeratorType& fractionN, const DenominatorType& fractionD )
    {
        NumeratorType resultN = fractionN;
        DenominatorType resultD = fractionD;
        if ( !AddScalar( resultN, resultD, whole ) )
            return false;
        n = resultN;
        d = resultD;
        return true;
    }

    /** Exact comparison of the cross products: -1, 0, 1 */
    static Int32 Compare( const NumeratorType& n1, const DenominatorType& d1, const NumeratorType& n2, const DenominatorType& d2 )
    {
        const bool isNegative = TNumeratorPart::IsNegative( n1 );
        if ( isNegative != TNumeratorPart::IsNegative( n2 ) )
            return isNegative ? -1 : 1;
        const Int32 order = CUInt128::Compare( CUInt128::Multiply( TNumeratorPart::GetMagnitude( n1 ), TDenominatorPart::GetMagnitude( d2 ) ),
                                               CUInt128::Multiply( TNumeratorPart::GetMagnitude( n2 ), TDenominatorPart::GetMagnitude( d1 ) ) );
        return isNegative ? -order : order;
    }

    static Float32 ToFloat32( const NumeratorType& n, const DenominatorType& d )
    {
        return static_cast< Float32 >( n ) / d;
    }

    static Float64 ToFloat64( const NumeratorType& n, const DenominatorType& d )
    {
        return static_cast< Float64 >( n ) / d;
    }

    private:

    static bool Store( bool isNegative, const CUInt128& numerator, const CUInt128& denominator, NumeratorType& n, DenominatorType& d )
    {
        if ( 0 != numerator.high || 0 != denominator.high || denominator.low > TDenominatorPart::GetMaxMagnitude( false ) )
            return false;
        return TNumeratorPart::FromMagnitude( isNegative, numerator.low, n ) && TDenominatorPart::FromMagnitude( false, denominator.low, d );
    }

    /** n/d plus a fraction in lowest terms, with the gcd of the denominators taken out first */
    static bool AddMagnitudes( NumeratorType& n, DenominatorType& d, bool isOtherNegative, UInt64 otherN, UInt64 otherD )
    {
        const UInt64 thisD = TDenominatorPart::GetMagnitude( d );
        const UInt64 divisor = Gcd( thisD, otherD );
        const CUInt128 a = CUInt128::Multiply( TNumeratorPart::GetMagnitude( n ), otherD / divisor );
        const CUInt128 b = CUInt128::Multiply( otherN, thisD / divisor );

        bool isNegative = TNumeratorPart::IsNegative( n );
        CUInt128 sum;
        if ( isNegative == isOtherNegative )
        {
            // a sum beyond 128 bits is only possible with a divisor of 1, nothing is left to reduce then
            if ( !CUInt128::AddChecked( a, b, sum ) )
                return false;
        }
        else
        if ( a >= b )
        {
            sum = CUInt128::Subtract( a, b );
        }
        else
        {
            sum = CUInt128::Subtract( b, a );
            isNegative = isOtherNegative;
        }

        // the sum has no other factors in common with the denominator than those of the divisor
        CUInt128 quotient;
        UInt64 remainder = 0;
        CUInt128::DivMod( sum, divisor, quotient, remainder );
        const UInt64 common = Gcd( divisor, remainder );
        CUInt128::DivMod( sum, common, quotient, remainder );
        return Store( isNegative && !sum.IsZero(), quotient, CUInt128::Multiply( thisD / divisor, otherD / common ), n, d );
    }

    /** n/d times a fraction in lowest terms, with the common factors taken out first. false for an otherD of 0 */
    static bool MultiplyMagnitudes( NumeratorType& n, DenominatorType& d, bool isOtherNegative, UInt64 otherN, UInt64 otherD )
    {
        if ( 0 == otherD )
            return false;
        const UInt64 thisN = TNumeratorPart::GetMagnitude( n );
        const UInt64 thisD = TDenominatorPart::GetMagnitude( d );
        if ( 0 == thisN || 0 == otherN )
            return Store( false, CUInt128(), CUInt128( 1 ), n, d );
        const UInt64 divisorA = Gcd( thisN, otherD );
        const UInt64 divisorB = Gcd( otherN, thisD );
        return Store( TNumeratorPart::IsNegative( n ) != isOtherNegative,
                      CUInt128::Multiply( thisN / divisorA, otherN / divisorB ),
                      CUInt128::Multiply( thisD / divisorB, otherD / divisorA ), n, d );
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CTFRACTIONINTEGEROPS_H ? */
