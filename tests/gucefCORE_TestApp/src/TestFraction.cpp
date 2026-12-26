/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTFRACTION_H
#include "gucefCORE_CTFraction.h"
#define GUCEF_CORE_CTFRACTION_H
#endif /* GUCEF_CORE_CTFRACTION_H ? */

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_TESTAPP_TESTDECIMALREFERENCE_H
#include "TestDecimalReference.h"
#define GUCEF_CORE_TESTAPP_TESTDECIMALREFERENCE_H
#endif /* GUCEF_CORE_TESTAPP_TESTDECIMALREFERENCE_H ? */

#ifndef GUCEF_CORE_CBIGINTEGER_H
#include "gucefCORE_CBigInteger.h"
#define GUCEF_CORE_CBIGINTEGER_H
#endif /* GUCEF_CORE_CBIGINTEGER_H ? */

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

#ifndef GUCEF_CORE_TESTAPP_TESTALLOCATIONCOUNTER_H
#include "TestAllocationCounter.h"
#define GUCEF_CORE_TESTAPP_TESTALLOCATIONCOUNTER_H
#endif /* GUCEF_CORE_TESTAPP_TESTALLOCATIONCOUNTER_H ? */

#include "TestFraction.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace TestDecimalReference;

/*-------------------------------------------------------------------------*/

static const UInt64 g_testSeedFraction = 0x5EED0F4AC71ULL;
static const Int64 g_fractionInt64Min = -9223372036854775807LL - 1;
static const Int64 g_fractionInt64Max = 9223372036854775807LL;

/*-------------------------------------------------------------------------*/

/** Exact rational reference: numerator and positive denominator in lowest terms, built on the base 10^9 reference integer */
struct SRefFraction
{
    CRefInt n;
    CRefInt d;
};

/*-------------------------------------------------------------------------*/

static CRefInt
RefGcd( CRefInt a, CRefInt b )
{
    a = CRefInt::Abs( a );
    b = CRefInt::Abs( b );
    while ( !b.IsZero() )
    {
        CRefInt q, r;
        CRefInt::DivMod( a, b, q, r );
        a = b;
        b = r;
    }
    return a;
}

/*-------------------------------------------------------------------------*/

static SRefFraction
RefReduce( const CRefInt& n, const CRefInt& d )
{
    SRefFraction result;
    bool negative = ( n.negative != d.negative ) && !n.IsZero();
    CRefInt g = RefGcd( n, d );
    CRefInt q, r;
    CRefInt::DivMod( CRefInt::Abs( n ), g, q, r );
    result.n = q;
    result.n.negative = negative && !q.IsZero();
    CRefInt::DivMod( CRefInt::Abs( d ), g, q, r );
    result.d = q;
    return result;
}

/*-------------------------------------------------------------------------*/

/** 0 add, 1 subtract, 2 multiply, 3 divide of two Int64 fractions, exact */
static SRefFraction
RefOperation( UInt32 op, const CORE::TInt64Fraction& a, const CORE::TInt64Fraction& b )
{
    CRefInt an = CRefInt::FromInt64( a.GetNumerator() );
    CRefInt ad = CRefInt::FromInt64( a.GetDenominator() );
    CRefInt bn = CRefInt::FromInt64( b.GetNumerator() );
    CRefInt bd = CRefInt::FromInt64( b.GetDenominator() );
    switch ( op )
    {
        case 0: return RefReduce( CRefInt::Add( CRefInt::Multiply( an, bd ), CRefInt::Multiply( bn, ad ) ), CRefInt::Multiply( ad, bd ) );
        case 1: return RefReduce( CRefInt::Subtract( CRefInt::Multiply( an, bd ), CRefInt::Multiply( bn, ad ) ), CRefInt::Multiply( ad, bd ) );
        case 2: return RefReduce( CRefInt::Multiply( an, bn ), CRefInt::Multiply( ad, bd ) );
        default: return RefReduce( CRefInt::Multiply( an, bd ), CRefInt::Multiply( ad, bn ) );
    }
}

/*-------------------------------------------------------------------------*/

/** Fits the Int64 range -2^63 .. 2^63 - 1 */
static bool
RefFitsInt64( const CRefInt& value )
{
    CRefInt limit = CRefInt::PowerOfTwo( 63 );
    Int32 c = CRefInt::CompareMagnitude( value, limit );
    if ( c < 0 )
        return true;
    return 0 == c && value.negative;
}

/*-------------------------------------------------------------------------*/

static UInt64
FractionRandomWord( CSplitMix64& rng )
{
    UInt32 bits = (UInt32) rng.Below( 65 );
    if ( 0 == bits )
        return 0;
    UInt64 value = rng.Next();
    if ( bits < 64 )
        value &= ( 1ULL << bits ) - 1;
    if ( 0 == rng.Below( 8 ) )
        value |= 1ULL << ( bits - 1 );
    return value;
}

/*-------------------------------------------------------------------------*/

/** Random Int64 fraction, a share of them close to 2^62 so that cross products and sums overflow 64 bit often */
static CORE::TInt64Fraction
RandomInt64Fraction( CSplitMix64& rng )
{
    UInt64 nMagnitude = 0;
    UInt64 dMagnitude = 0;
    if ( 0 == rng.Below( 4 ) )
    {
        nMagnitude = ( 1ULL << 62 ) + rng.Below( 1ULL << 20 );
        dMagnitude = ( 1ULL << 62 ) + rng.Below( 1ULL << 20 );
    }
    else
    {
        nMagnitude = FractionRandomWord( rng );
        dMagnitude = FractionRandomWord( rng ) & 0x7FFFFFFFFFFFFFFFULL;
    }
    if ( 0 == dMagnitude )
        dMagnitude = 1;
    Int64 n = 0 == rng.Below( 2 ) ? (Int64) ( nMagnitude & 0x7FFFFFFFFFFFFFFFULL ) : -(Int64) ( nMagnitude & 0x7FFFFFFFFFFFFFFFULL );
    return CORE::TInt64Fraction( n, (Int64) dMagnitude );
}

/*-------------------------------------------------------------------------*/

/** Test local plain Euclid oracle for the normalisation of CTFraction< T, T >: 10000 seeded pairs */
template < typename T >
static bool
CheckNormalizeAgainstOracle( UInt64 seed )
{
    CSplitMix64 rng( seed );
    const UInt32 bits = (UInt32) sizeof( T ) * 8;
    const bool isSigned = ( (T) -1 ) < ( (T) 0 );
    for ( UInt32 i=0; i<10000; ++i )
    {
        T n = (T) FractionRandomWord( rng );
        T d = (T) FractionRandomWord( rng );
        if ( 0 == d )
            continue;
        UInt64 nMagnitude = n;
        UInt64 dMagnitude = d;
        bool nNegative = false;
        bool dNegative = false;
        if ( isSigned )
        {
            nNegative = n < (T) 0;
            dNegative = d < (T) 0;
            nMagnitude = nNegative ? 0 - (UInt64) (Int64) n : (UInt64) (Int64) n;
            dMagnitude = dNegative ? 0 - (UInt64) (Int64) d : (UInt64) (Int64) d;
            // the type minimum has no representable negation: not a defined input of the reference
            if ( nNegative && nMagnitude == 1ULL << ( bits - 1 ) )
                continue;
            if ( dNegative && dMagnitude == 1ULL << ( bits - 1 ) )
                continue;
        }
        UInt64 a = nMagnitude;
        UInt64 b = dMagnitude;
        while ( 0 != b )
        {
            UInt64 t = a % b;
            a = b;
            b = t;
        }
        UInt64 expectedN = nMagnitude / a;
        UInt64 expectedD = dMagnitude / a;
        bool expectedNegative = ( nNegative != dNegative ) && 0 != expectedN;
        CORE::CTFraction< T, T > f( n, d );
        UInt64 gotN = f.GetNumerator();
        UInt64 gotD = f.GetDenominator();
        bool gotNegative = false;
        if ( isSigned )
        {
            gotNegative = f.GetNumerator() < (T) 0;
            gotN = gotNegative ? 0 - (UInt64) (Int64) f.GetNumerator() : (UInt64) (Int64) f.GetNumerator();
            gotD = (UInt64) (Int64) f.GetDenominator();
        }
        if ( 0 == expectedN )
            expectedD = 1;
        if ( gotN != expectedN || gotD != expectedD || gotNegative != expectedNegative )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Normalize oracle mismatch at iteration " << i << " seed " << seed << " bits " << bits );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

typedef CORE::TBigIntegerFraction TBigFraction;

/*-------------------------------------------------------------------------*/

static CORE::CBigInteger
BigOf( Int64 value )
{
    return CORE::CBigInteger( value );
}

/*-------------------------------------------------------------------------*/

/** Same value: the big fraction holds exactly the Int64 fraction's numerator and denominator (both are in lowest terms) */
static bool
SameFraction( const TBigFraction& big, const CORE::TInt64Fraction& small )
{
    return big.GetNumerator() == BigOf( small.GetNumerator() ) && big.GetDenominator() == BigOf( small.GetDenominator() );
}

/*-------------------------------------------------------------------------*/

/**
 *  Checks of CTFraction at the limits of its types: every result is that of the big integer fractions when the types can
 *  hold it, and is refused otherwise
 */
template < typename N, typename D >
class CFractionLimits
{
    public:

    typedef CORE::CTFraction< N, D > TFraction;
    typedef GUCEF::vector< TFraction > TFractionVector;

    /** The lowest and highest values, those around 0 and around the powers of two */
    template < typename T >
    static void GetExtremes( GUCEF::vector< T >& values )
    {
        values.clear();
        for ( Int32 i=-3; i<=3; ++i )
            values.push_back( static_cast< T >( i ) );
        for ( UInt32 bit=2; bit<sizeof( T ) * 8; bit += ( sizeof( T ) > 1 ? 7 : 1 ) )
            AddAround( values, static_cast< UInt64 >( 1 ) << bit );
        AddAround( values, static_cast< UInt64 >( 1 ) << ( sizeof( T ) * 8 - 1 ) );
        AddAround( values, static_cast< UInt64 >( 1 ) << ( sizeof( T ) * 8 - 2 ) );
    }

    template < typename T >
    static void AddAround( GUCEF::vector< T >& values, UInt64 value )
    {
        for ( UInt64 i=0; i<3; ++i )
        {
            values.push_back( static_cast< T >( value + i - 1 ) );
            values.push_back( static_cast< T >( 0 - ( value + i - 1 ) ) );
        }
    }

    template < typename T >
    static bool Fits( const CORE::CBigInteger& value )
    {
        const bool isSigned = static_cast< T >( -1 ) < static_cast< T >( 1 );
        CORE::CBigInteger limit( static_cast< UInt64 >( 1 ) << ( sizeof( T ) * 8 - 1 ) );
        if ( !isSigned )
            return value >= CORE::CBigInteger( 0 ) && value < limit + limit;
        return value >= CORE::CBigInteger( 0 ) - limit && value < limit;
    }

    static bool Fits( const TBigFraction& value )
    {
        return Fits< N >( value.GetNumerator() ) && Fits< D >( value.GetDenominator() );
    }

    static TBigFraction ToBig( const TFraction& value )
    {
        return TBigFraction( CORE::CBigInteger( value.GetNumerator() ), CORE::CBigInteger( value.GetDenominator() ) );
    }

    static bool IsSame( const TFraction& value, const TBigFraction& expected )
    {
        return CORE::CBigInteger( value.GetNumerator() ) == expected.GetNumerator() && CORE::CBigInteger( value.GetDenominator() ) == expected.GetDenominator();
    }

    /** A result of a Try function, or an operand after an operator that threw: 7/3 when it was refused */
    static bool IsRight( bool isDone, const TFraction& value, const TBigFraction& expected )
    {
        if ( isDone != Fits( expected ) )
            return false;
        return isDone ? IsSame( value, expected ) : ( static_cast< N >( 7 ) == value.GetNumerator() && static_cast< D >( 3 ) == value.GetDenominator() );
    }

    /** One pair of numbers through every way that makes a fraction of it */
    static bool CheckPair( N n, D d )
    {
        TFraction result( 7, 3 );
        const CORE::CString text = CORE::ToString( n ) + "/" + CORE::ToString( d );
        if ( static_cast< D >( 0 ) == d )
        {
            if ( result.TrySet( n, d ) || result.FromString( text ) || !IsKept( result ) || 0 != Construct( n, d, result ) )
                return false;
            return true;
        }
        const TBigFraction expected( ( CORE::CBigInteger( n ) ), CORE::CBigInteger( d ) );
        if ( !IsRight( result.TrySet( n, d ), result, expected ) )
            return false;
        result = TFraction( 7, 3 );
        if ( !IsRight( result.FromString( text ), result, expected ) )
            return false;
        result = TFraction( 7, 3 );
        return IsRight( 1 == Construct( n, d, result ), result, expected );
    }

    static bool IsKept( const TFraction& value )
    {
        return static_cast< N >( 7 ) == value.GetNumerator() && static_cast< D >( 3 ) == value.GetDenominator();
    }

    /** 1: constructed, 0: refused with an exception for a zero denominator, 2: for a value that does not fit, 3: anything else */
    static UInt32 Construct( N n, D d, TFraction& result )
    {
        try
        {
            result = TFraction( n, d );
            return 1;
        }
        catch ( const GUCEF::invalid_argument& ) { return 0; }
        catch ( const std::overflow_error& ) { return 2; }
        catch ( ... ) { return 3; }
    }

    static bool CheckOperations( const TFraction& a, const TFraction& b )
    {
        const TBigFraction bigA = ToBig( a );
        const TBigFraction bigB = ToBig( b );
        const TFraction kept( 7, 3 );

        TFraction result = kept;
        if ( !IsRight( a.TryAdd( b, result ), result, bigA + bigB ) )
            return false;
        result = kept;
        if ( !IsRight( a.TrySubtract( b, result ), result, bigA - bigB ) )
            return false;
        result = kept;
        if ( !IsRight( a.TryMultiply( b, result ), result, bigA * bigB ) )
            return false;
        result = kept;
        if ( static_cast< N >( 0 ) == b.GetNumerator() )
        {
            if ( a.TryDivide( b, result ) || !IsKept( result ) )
                return false;
        }
        else
        {
            if ( !IsRight( a.TryDivide( b, result ), result, bigA / bigB ) )
                return false;
        }

        if ( ( a < b ) != ( bigA < bigB ) || ( a <= b ) != ( bigA <= bigB ) || ( a > b ) != ( bigA > bigB ) || ( a >= b ) != ( bigA >= bigB ) || ( a == b ) != ( bigA == bigB ) )
            return false;

        const N value = b.GetNumerator();
        const TBigFraction bigValue( ( CORE::CBigInteger( value ) ) );
        for ( UInt32 op=0; op<5; ++op )
        {
            if ( 3 == op && static_cast< N >( 0 ) == value )
                continue;
            const TBigFraction expected = 0 == op || 4 == op ? bigA + bigValue : ( 1 == op ? bigA - bigValue : ( 2 == op ? bigA * bigValue : bigA / bigValue ) );
            result = a;
            bool isDone = true;
            try
            {
                switch ( op )
                {
                    case 0: result += value; break;
                    case 1: result -= value; break;
                    case 2: result *= value; break;
                    case 3: result /= value; break;
                    default: result.FromMixedFraction( value, a ); break;
                }
            }
            catch ( const std::overflow_error& )
            {
                isDone = false;
            }
            if ( isDone != Fits( expected ) || !IsSame( result, isDone ? expected : bigA ) )
                return false;
        }

        N whole = 0;
        a.ToMixedFraction( whole, result );
        return TBigFraction( CORE::CBigInteger( whole ) ) + ToBig( result ) == bigA;
    }

    /** The conversions of one fraction, and an operand that is also the result */
    static bool CheckOne( const TFraction& a )
    {
        TFraction result( 7, 3 );
        if ( !result.FromString( a.ToString() ) || !( result == a ) || a.ToFloat64() != static_cast< Float64 >( a.GetNumerator() ) / static_cast< Float64 >( a.GetDenominator() ) )
            return false;
        a.ToFloat32();

        CORE::CDecimal decimal;
        const CORE::TDecimalStatus status = a.ToDecimal( CORE::CDecimalContext( 0, CORE::ROUNDINGMODE_TOWARD_ZERO ), decimal );
        if ( !CORE::DecimalStatusIsError( status ) )
        {
            TBigFraction whole;
            if ( !whole.FromDecimal( decimal ) || whole.GetNumerator() != CORE::CBigInteger( static_cast< N >( a.GetNumerator() / a.GetDenominator() ) ) )
                return false;
        }
        else
        if ( CORE::CBigInteger( a.GetNumerator() ) > CORE::CBigInteger( g_fractionInt64Min ) && CORE::CBigInteger( a.GetNumerator() ) <= CORE::CBigInteger( g_fractionInt64Max ) &&
             CORE::CBigInteger( a.GetDenominator() ) <= CORE::CBigInteger( g_fractionInt64Max ) )
        {
            return false;
        }

        result = a;
        try { result -= result; } catch ( const std::overflow_error& ) { return false; }
        if ( static_cast< N >( 0 ) != result.GetNumerator() || static_cast< D >( 1 ) != result.GetDenominator() )
            return false;
        if ( static_cast< N >( 0 ) == a.GetNumerator() )
            return true;
        const bool hasInverse = Fits( TBigFraction( 1 ) / ToBig( a ) );
        result = a;
        try { result /= result; } catch ( const std::overflow_error& ) { return false; }
        if ( static_cast< N >( 1 ) != result.GetNumerator() || static_cast< D >( 1 ) != result.GetDenominator() )
            return false;
        TFraction inverse( 7, 3 );
        return hasInverse == TFraction( 1 ).TryDivide( a, inverse );
    }

    static bool CheckAll( UInt64 seed )
    {
        GUCEF::vector< N > numerators;
        GUCEF::vector< D > denominators;
        GetExtremes( numerators );
        GetExtremes( denominators );
        CSplitMix64 rng( seed );
        TFractionVector fractions;
        for ( UInt32 n=0; n<numerators.size(); ++n )
        {
            for ( UInt32 d=0; d<denominators.size(); ++d )
            {
                if ( !CheckPair( numerators[ n ], denominators[ d ] ) )
                    return Fail( "pair", CORE::ToString( numerators[ n ] ) + "/" + CORE::ToString( denominators[ d ] ) );
                TFraction fraction;
                if ( fraction.TrySet( numerators[ n ], denominators[ d ] ) && ( 0 == rng.Below( 16 ) || n < 2 || d < 2 || n + 6 >= numerators.size() ) )
                    fractions.push_back( fraction );
            }
        }
        for ( UInt32 i=0; i<3000; ++i )
        {
            const N n = static_cast< N >( FractionRandomWord( rng ) );
            const D d = static_cast< D >( FractionRandomWord( rng ) );
            if ( !CheckPair( n, d ) )
                return Fail( "random pair", CORE::ToString( n ) + "/" + CORE::ToString( d ) );
            TFraction fraction;
            if ( i < 100 && fraction.TrySet( n, d ) )
                fractions.push_back( fraction );
        }
        for ( UInt32 i=0; i<fractions.size(); ++i )
            if ( !CheckOne( fractions[ i ] ) )
                return Fail( "conversion", fractions[ i ].ToString() );
        for ( UInt32 i=0; i<20000; ++i )
        {
            const TFraction& a = fractions[ (UInt32) rng.Below( fractions.size() ) ];
            const TFraction& b = fractions[ (UInt32) rng.Below( fractions.size() ) ];
            if ( !CheckOperations( a, b ) )
                return Fail( "operation", a.ToString() + " and " + b.ToString() );
        }
        return true;
    }

    static bool Fail( const char* what, const CORE::CString& values )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Fractions of " << (UInt32) sizeof( N ) * 8 << " and " << (UInt32) sizeof( D ) * 8 << " bits, " << what << ": " << values );
        return false;
    }

    /** Floats become a fraction of the range of the types, whatever they are */
    static bool CheckFloats( void )
    {
        const Float64 infinity = HUGE_VAL;
        const Float64 values[] = { 0.0, 0.5, -0.5, 1.0e300, -1.0e300, infinity, -infinity, infinity - infinity, 9223372036854775808.0, 18446744073709551616.0,
                                   -9223372036854775808.0, 2147483648.0, -2147483649.0, 128.0, 127.5, -128.5, 256.0, 1.0e-300, 4294967295.0 };
        const bool isSigned = static_cast< N >( -1 ) < static_cast< N >( 1 );
        for ( UInt32 i=0; i<sizeof( values ) / sizeof( values[ 0 ] ); ++i )
        {
            for ( UInt32 p=0; p<3; ++p )
            {
                const Float64 precision = 0 == p ? 1000000.0 : ( 1 == p ? 1.0 : 1.0e30 );
                const Float64 value = values[ i ];
                const Float64 result = TFraction::ConvertFloat64ToFraction( value, precision ).ToFloat64();
                const Float64 result32 = TFraction::ConvertFloat32ToFraction( static_cast< Float32 >( value ), static_cast< Float32 >( precision ) ).ToFloat64();
                const Float64 highest = static_cast< Float64 >( CORE::CTFractionPart< N >::GetMaxMagnitude( false ) );
                const Float64 lowest = isSigned ? -highest - 1.0 : 0.0;
                const Float64 expected = value != value ? 0.0 : ( value > highest ? highest : ( value < lowest ? lowest : value ) );
                const Float64 tolerance = 1.0 + fabs( expected ) * 1.0e-6;
                if ( !( fabs( result - expected ) <= tolerance && fabs( result32 - expected ) <= tolerance ) )
                    return Fail( "float", CORE::ToString( value ) + " with " + CORE::ToString( precision ) );
            }
        }
        return isSigned ? TFraction( 1, 2 ) == TFraction::ConvertFloat64ToFraction( 0.5 ) && TFraction( static_cast< N >( -1 ), 4 ) == TFraction::ConvertFloat32ToFraction( -0.25f ) :
                          TFraction( 1, 2 ) == TFraction::ConvertFloat64ToFraction( 0.5 );
    }
};

/*-------------------------------------------------------------------------*/

/** A C structure whose values are no fraction of the type gives 0/1 */
template < typename TFraction, typename TData, typename N, typename D >
static bool
CheckFractionData( N lowestNumerator, D lowestDenominator )
{
    TData data;
    data.numerator = 1;
    data.denominator = 0;
    if ( TFraction( data ) != TFraction( 0, 1 ) )
        return false;
    data.numerator = 0;
    if ( TFraction( data ) != TFraction( 0, 1 ) )
        return false;
    data.numerator = 1;
    data.denominator = lowestDenominator;
    TFraction expected;
    if ( !expected.TrySet( 1, lowestDenominator ) )
        expected = TFraction( 0, 1 );
    if ( TFraction( data ) != expected )
        return false;
    data.numerator = lowestNumerator;
    expected = TFraction( 0, 1 );
    expected.TrySet( lowestNumerator, lowestDenominator );
    return TFraction( data ) == expected;
}

/*-------------------------------------------------------------------------*/

/** Fractions at the limits of their types and from input that comes from outside */
static void
PerformFractionLimitsTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Fractions at the limits of every type: exact or refused, for every way to make one and every operation" )
        try
        {
            ASSERT_TRUE( ( CFractionLimits< Int8, Int8 >::CheckAll( 1 ) ) );
            ASSERT_TRUE( ( CFractionLimits< UInt8, UInt8 >::CheckAll( 2 ) ) );
            ASSERT_TRUE( ( CFractionLimits< Int16, Int16 >::CheckAll( 3 ) ) );
            ASSERT_TRUE( ( CFractionLimits< UInt16, UInt16 >::CheckAll( 4 ) ) );
            ASSERT_TRUE( ( CFractionLimits< Int32, Int32 >::CheckAll( 5 ) ) );
            ASSERT_TRUE( ( CFractionLimits< UInt32, UInt32 >::CheckAll( 6 ) ) );
            ASSERT_TRUE( ( CFractionLimits< Int64, Int32 >::CheckAll( 7 ) ) );
            ASSERT_TRUE( ( CFractionLimits< UInt64, UInt32 >::CheckAll( 8 ) ) );
            ASSERT_TRUE( ( CFractionLimits< Int64, Int64 >::CheckAll( 9 ) ) );
            ASSERT_TRUE( ( CFractionLimits< UInt64, UInt64 >::CheckAll( 10 ) ) );
            bool isRight = true;
            for ( Int32 n=-128; n<128 && isRight; ++n )
                for ( Int32 d=-128; d<128 && isRight; ++d )
                    isRight = CFractionLimits< Int8, Int8 >::CheckPair( (Int8) n, (Int8) d );
            ASSERT_TRUE( isRight );
            // volatile: calculated when the test runs and not by the compiler
            volatile Int64 lowest = g_fractionInt64Min;
            volatile Int64 minusOne = -1;
            CORE::TInt64Fraction f;
            ASSERT_TRUE( -1 == f.gcd< Int64 >( lowest, minusOne ) );
            const Int64 divisor = f.gcd< Int64 >( 3, lowest );
            ASSERT_TRUE( 1 == divisor || -1 == divisor );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fractions from floats and C structures that hold no fraction" )
        try
        {
            ASSERT_TRUE( ( CFractionLimits< Int8, Int8 >::CheckFloats() ) );
            ASSERT_TRUE( ( CFractionLimits< UInt8, UInt8 >::CheckFloats() ) );
            ASSERT_TRUE( ( CFractionLimits< Int16, Int16 >::CheckFloats() ) );
            ASSERT_TRUE( ( CFractionLimits< UInt16, UInt16 >::CheckFloats() ) );
            ASSERT_TRUE( ( CFractionLimits< Int32, Int32 >::CheckFloats() ) );
            ASSERT_TRUE( ( CFractionLimits< UInt32, UInt32 >::CheckFloats() ) );
            ASSERT_TRUE( ( CFractionLimits< Int64, Int32 >::CheckFloats() ) );
            ASSERT_TRUE( ( CFractionLimits< UInt64, UInt32 >::CheckFloats() ) );
            ASSERT_TRUE( ( CFractionLimits< Int64, Int64 >::CheckFloats() ) );
            ASSERT_TRUE( ( CFractionLimits< UInt64, UInt64 >::CheckFloats() ) );
            const Int32 lowest32 = -2147483647 - 1;
            ASSERT_TRUE( ( CheckFractionData< CORE::TInt32Fraction, CORE::TInt32T2Fraction >( lowest32, lowest32 ) ) );
            ASSERT_TRUE( ( CheckFractionData< CORE::TUInt32Fraction, CORE::TUInt32T2Fraction >( 0xFFFFFFFFu, 0xFFFFFFFFu ) ) );
            ASSERT_TRUE( ( CheckFractionData< CORE::TInt64Int32Fraction, CORE::TInt64WInt32Fraction >( g_fractionInt64Min, lowest32 ) ) );
            ASSERT_TRUE( ( CheckFractionData< CORE::TUInt64UInt32Fraction, CORE::TUInt64WUInt32Fraction >( (UInt64) 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFu ) ) );
            ASSERT_TRUE( ( CheckFractionData< CORE::TInt64Fraction, CORE::TInt64T2Fraction >( g_fractionInt64Min, g_fractionInt64Min ) ) );
            ASSERT_TRUE( ( CheckFractionData< CORE::TUInt64Fraction, CORE::TUInt64T2Fraction >( (UInt64) 0xFFFFFFFFFFFFFFFFULL, (UInt64) 0xFFFFFFFFFFFFFFFFULL ) ) );
            CORE::TInt64T2Fraction wide = { 4294967296LL, 8589934592LL };
            ASSERT_TRUE( CORE::TInt32Fraction( wide ) == CORE::TInt32Fraction( 1, 2 ) && CORE::TInt8Fraction( wide ) == CORE::TInt8Fraction( 1, 2 ) );
            wide.denominator = 4294967297LL;
            ASSERT_TRUE( CORE::TInt32Fraction( wide ) == CORE::TInt32Fraction( 0, 1 ) );
            ASSERT_TRUE( TBigFraction( wide ).ToString() == "4294967296/4294967297" );
            wide.denominator = 0;
            ASSERT_TRUE( TBigFraction( wide ).ToString() == "0/1" );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texts that are no fraction, or one the type cannot hold, are refused without an exception" )
        try
        {
            static const UInt8 types[] = { GUCEF_DATATYPE_INT32T2_LE_FRACTION, GUCEF_DATATYPE_INT32T2_BE_FRACTION, GUCEF_DATATYPE_UINT32T2_LE_FRACTION, GUCEF_DATATYPE_UINT32T2_BE_FRACTION,
                                           GUCEF_DATATYPE_INT64_INT32_LE_FRACTION, GUCEF_DATATYPE_INT64_INT32_BE_FRACTION, GUCEF_DATATYPE_UINT64_UINT32_LE_FRACTION, GUCEF_DATATYPE_UINT64_UINT32_BE_FRACTION,
                                           GUCEF_DATATYPE_INT64T2_LE_FRACTION, GUCEF_DATATYPE_INT64T2_BE_FRACTION, GUCEF_DATATYPE_UINT64T2_LE_FRACTION, GUCEF_DATATYPE_UINT64T2_BE_FRACTION };
            static const char* const parts[] = { "0", "-0", "1", "-1", "2", "-2", "3", "127", "-128", "128", "-129", "255", "256", "32767", "-32768", "65536", "2147483647", "-2147483648", "2147483648",
                                                 "-2147483649", "4294967295", "4294967296", "-4294967296", "9223372036854775807", "-9223372036854775808", "9223372036854775808", "-9223372036854775809",
                                                 "18446744073709551615", "18446744073709551616", "-18446744073709551615", "99999999999999999999999999999999999999", "-99999999999999999999999999999999999999",
                                                 "", " ", "x", "-", "+", "+5", "--5", " 7", "7 ", "1e9", "0x10", "1/2", "/", "nan", "inf" };
            const UInt32 count = sizeof( parts ) / sizeof( parts[ 0 ] );
            CORE::CVariant value;
            ASSERT_FALSE( value.SetFromString( GUCEF_DATATYPE_INT64_INT32_LE_FRACTION, "9223372036854775807/-2147483648" ) );
            ASSERT_FALSE( value.SetFromString( GUCEF_DATATYPE_INT64T2_LE_FRACTION, "1/-9223372036854775808" ) );
            for ( UInt32 t=0; t<sizeof( types ); ++t )
            {
                for ( UInt32 n=0; n<count; ++n )
                {
                    for ( UInt32 d=0; d<count; ++d )
                    {
                        CORE::CVariant parsed;
                        if ( !parsed.SetFromString( types[ t ], CORE::CString( parts[ n ] ) + "/" + parts[ d ] ) )
                            continue;
                        // what is taken can be read, compared and written
                        parsed.AsFloat32();
                        parsed.AsFloat64();
                        CORE::CDecimal decimal;
                        parsed.GetDecimal( decimal );
                        ASSERT_TRUE( parsed == parsed && !( parsed < parsed ) );
                        CORE::CVariant again;
                        ASSERT_TRUE( again.SetFromString( types[ t ], parsed.AsString() ) && again.AsString() == parsed.AsString() );
                    }
                }
            }

            CORE::TInt32Fraction f( 9, 7 );
            static const char* const refused[] = { "1/2147483648", "2147483648/3", "1/-2147483648", "4294967297/5", "5/4294967297", "3", "", "/", "1/", "1/x", "1/0", "1/-0" };
            for ( UInt32 i=0; i<sizeof( refused ) / sizeof( refused[ 0 ] ); ++i )
                ASSERT_TRUE( !f.FromString( refused[ i ] ) && f == CORE::TInt32Fraction( 9, 7 ) );
            ASSERT_TRUE( f.FromString( "-2147483648/-2" ) && 1073741824 == f.GetNumerator() && 1 == f.GetDenominator() );
            ASSERT_TRUE( f.FromString( "2/-2147483648" ) && -1 == f.GetNumerator() && 1073741824 == f.GetDenominator() );
            ASSERT_TRUE( f.FromString( "-2147483648/1" ) && -2147483647 - 1 == f.GetNumerator() );
            CORE::TUInt32Fraction u;
            ASSERT_TRUE( !u.FromString( "4294967296/3" ) && u.FromString( "4294967295/4294967294" ) && 4294967295u == u.GetNumerator() );

            CORE::CDecimal decimal;
            ASSERT_TRUE( CORE::DecimalStatusIsError( CORE::TUInt64Fraction( 0xFFFFFFFFFFFFFFFFULL, 1 ).ToDecimal( CORE::CDecimalContext( 0, CORE::ROUNDINGMODE_HALF_EVEN ), decimal ) ) );
            CORE::TUInt32Fraction unsignedOne( 1, 3 );
            ASSERT_TRUE( !unsignedOne.FromDecimal( CORE::CDecimal::Parse( "-0.5" ) ) && unsignedOne == CORE::TUInt32Fraction( 1, 3 ) );
            CORE::TUInt64Fraction unsignedTwo( 1, 3 );
            ASSERT_TRUE( !unsignedTwo.FromDecimal( CORE::CDecimal::Parse( "-0.5" ) ) && unsignedTwo == CORE::TUInt64Fraction( 1, 3 ) );
            CORE::TInt8Fraction narrow;
            ASSERT_TRUE( narrow.FromDecimal( CORE::CDecimal::Parse( "0.500000000" ) ) && narrow == CORE::TInt8Fraction( 1, 2 ) );

            // random bytes
            CSplitMix64 rng( 11 );
            static const char alphabet[] = "0123456789-+/ .x\t";
            for ( UInt32 i=0; i<100000; ++i )
            {
                char text[ 48 ];
                const UInt32 length = (UInt32) rng.Below( sizeof( text ) );
                for ( UInt32 c=0; c<length; ++c )
                    text[ c ] = alphabet[ rng.Below( sizeof( alphabet ) - 1 ) ];
                if ( length > 2 )
                    text[ 1 + rng.Below( length - 1 ) ] = '/';
                CORE::CVariant parsed;
                if ( parsed.SetFromString( types[ rng.Below( sizeof( types ) ) ], CORE::CString( text, length ) ) )
                    parsed.AsFloat64();
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** CTFraction over CBigInteger */
static void
PerformBigIntegerFractionTests( void )
{
    // the arithmetic of the Int64 fractions repeated with big integer fractions, and exact sums
    GUCEF_TESTFW_TESTCASE( "CTFraction< CBigInteger > arithmetic, comparison and mixed fractions equal the exact Int64 results" )
        try
        {
            TBigFraction zero;
            ASSERT_TRUE( zero.GetNumerator().IsZero() && zero.GetDenominator().IsOne() );
            TBigFraction a( 6, -8 );
            ASSERT_TRUE( a.GetNumerator() == -3 && a.GetDenominator() == 4 );
            TBigFraction b( 1, 6 );
            ASSERT_TRUE( ( a + b ).ToString() == "-7/12" && ( a - b ).ToString() == "-11/12" );
            ASSERT_TRUE( ( a * b ).ToString() == "-1/8" && ( a / b ).ToString() == "-9/2" );
            ASSERT_TRUE( ( a + 2 ).ToString() == "5/4" && ( a - 2 ).ToString() == "-11/4" && ( a * 2 ).ToString() == "-3/2" && ( a / 3 ).ToString() == "-1/4" );
            ASSERT_TRUE( a < b && b > a && a <= a && a >= a && a != b && a == TBigFraction( -9, 12 ) );
            ASSERT_TRUE( ( a - a ).GetNumerator().IsZero() && ( a - a ).GetDenominator().IsOne() );
            ASSERT_TRUE( ( a * TBigFraction() ).GetDenominator().IsOne() );
            CORE::CBigInteger whole;
            TBigFraction part;
            ASSERT_TRUE( TBigFraction( 7, 3 ).ToMixedFraction( whole, part ) && whole == 2 && part.ToString() == "1/3" );
            TBigFraction mixed;
            mixed.FromMixedFraction( 2, TBigFraction( 1, 3 ) );
            ASSERT_TRUE( mixed.ToString() == "7/3" );
            bool threw = false;
            try
            {
                TBigFraction bad( 1, 0 );
            }
            catch ( const GUCEF::invalid_argument& )
            {
                threw = true;
            }
            ASSERT_TRUE( threw );
            threw = false;
            try
            {
                a /= TBigFraction();
            }
            catch ( const GUCEF::invalid_argument& )
            {
                threw = true;
            }
            ASSERT_TRUE( threw );
            TBigFraction tryResult( 5, 7 );
            ASSERT_FALSE( a.TryDivide( TBigFraction(), tryResult ) );
            ASSERT_TRUE( tryResult.ToString() == "5/7" );
            ASSERT_TRUE( a.TryAdd( b, tryResult ) && tryResult.ToString() == "-7/12" );

            // H(100) summed term by term and a telescoping product
            TBigFraction harmonic;
            for ( Int32 k=1; k<=100; ++k )
                harmonic += TBigFraction( 1, k );
            ASSERT_TRUE( harmonic.ToString() == "14466636279520351160221518043104131447711/2788815009188499086581352357412492142272" );
            TBigFraction product( 1 );
            for ( Int32 k=1; k<=500; ++k )
                product *= TBigFraction( k, k + 1 );
            ASSERT_TRUE( product.ToString() == "1/501" );

            // seeded full range Int64 operands: every operation and every comparison equals the Int64 fraction
            // (exact 128 bit intermediates) where that one fits, the comparisons always (against big fractions)
            CSplitMix64 rng( g_testSeedFraction + 600 );
            UInt32 failures = 0;
            for ( UInt32 i=0; i<20000 && failures < 5; ++i )
            {
                Int64 n1 = (Int64) rng.Next() >> (UInt32) rng.Below( 63 );
                Int64 d1 = (Int64) ( rng.Next() >> ( 1 + (UInt32) rng.Below( 63 ) ) ) + 1;
                Int64 n2 = (Int64) rng.Next() >> (UInt32) rng.Below( 63 );
                Int64 d2 = (Int64) ( rng.Next() >> ( 1 + (UInt32) rng.Below( 63 ) ) ) + 1;
                if ( n1 == g_fractionInt64Min || n2 == g_fractionInt64Min )
                    continue;
                CORE::TInt64Fraction x( n1, d1 );
                CORE::TInt64Fraction y( n2, d2 );
                TBigFraction bx( n1, d1 );
                TBigFraction by( n2, d2 );
                bool ok = SameFraction( bx, x ) && SameFraction( by, y );
                ok = ok && ( bx < by ) == ( x < y ) && ( bx <= by ) == ( x <= y ) && ( bx > by ) == ( x > y );
                ok = ok && ( bx >= by ) == ( x >= y ) && ( bx == by ) == ( x == y ) && ( bx != by ) == ( x != y );
                CORE::TInt64Fraction r;
                if ( x.TryAdd( y, r ) ) ok = ok && SameFraction( bx + by, r );
                if ( x.TrySubtract( y, r ) ) ok = ok && SameFraction( bx - by, r );
                if ( x.TryMultiply( y, r ) ) ok = ok && SameFraction( bx * by, r );
                if ( 0 != n2 && x.TryDivide( y, r ) ) ok = ok && SameFraction( bx / by, r );
                // the big result is exact in every case: ( x + y ) - y == x
                ok = ok && ( bx + by ) - by == bx && ( 0 == n2 || ( bx * by ) / by == bx );
                if ( !ok )
                {
                    ++failures;
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "big fraction mismatch at iteration " << i << " seed " << ( g_testSeedFraction + 600 ) );
                    ERRORHERE;
                }
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // text of big integer fractions is parsed strictly; the built-in types keep their results
    GUCEF_TESTFW_TESTCASE( "CTFraction< CBigInteger >::FromString is strict, built-in types keep their results" )
        try
        {
            TBigFraction f;
            ASSERT_TRUE( f.FromString( "123456789012345678901234567890/9876543210" ) );
            TBigFraction g;
            ASSERT_TRUE( g.FromString( f.ToString() ) && g == f );
            ASSERT_TRUE( f == TBigFraction( CORE::CBigInteger::Parse( "123456789012345678901234567890" ), CORE::CBigInteger( 9876543210LL ) ) );
            ASSERT_TRUE( f.FromString( "-6/-4" ) && f.ToString() == "3/2" );
            static const char* bad[] = { "abc/3", "1/0", "/3", "1/", "1/x", "12x/5", " 5/10" };
            for ( UInt32 i=0; i<sizeof( bad ) / sizeof( bad[ 0 ] ); ++i )
            {
                TBigFraction h( 9, 7 );
                ASSERT_FALSE( h.FromString( bad[ i ] ) );
                ASSERT_TRUE( h.ToString() == "9/7" );     // unchanged, not a silently zero numerator
            }

            // built-in types: recorded with the header before the text conversion was routed through the integer
            // operations policy (both versions compared by a probe): malformed numerator text reads as 0
            CORE::TInt32Fraction i32( 9, 7 );
            ASSERT_TRUE( i32.FromString( "abc/3" ) && i32.ToString() == "0/1" );
            i32 = CORE::TInt32Fraction( 9, 7 );
            ASSERT_TRUE( i32.FromString( "/3" ) && i32.ToString() == "0/1" );
            i32 = CORE::TInt32Fraction( 9, 7 );
            ASSERT_FALSE( i32.FromString( "1/" ) );
            ASSERT_TRUE( i32.ToString() == "9/7" );
            ASSERT_FALSE( i32.FromString( "1/0" ) );
            ASSERT_TRUE( i32.FromString( "12x/5" ) && i32.ToString() == "12/5" );
            CORE::TUInt32Fraction u32( 9, 7 );
            ASSERT_TRUE( u32.FromString( "2/-4" ) && u32.ToString() == "1/2147483646" );
            CORE::TInt64Fraction i64( 9, 7 );
            ASSERT_TRUE( i64.FromString( "abc/3" ) && i64.ToString() == "0/1" );
            ASSERT_TRUE( i64.FromString( "2/-4" ) && i64.ToString() == "-1/2" );

            // decimal conversions of big fractions
            CORE::CDecimal decimal;
            ASSERT_TRUE( CORE::DECIMALSTATUS_INEXACT == TBigFraction( 2, 3 ).ToDecimal( CORE::CDecimalContext( 18, CORE::ROUNDINGMODE_HALF_EVEN ), decimal ) );
            ASSERT_TRUE( decimal.ToString() == "0.666666666666666667" );
            TBigFraction fromDecimal;
            ASSERT_TRUE( fromDecimal.FromDecimal( CORE::CDecimal::Parse( "-12.50" ) ) && fromDecimal.ToString() == "-25/2" );
            ASSERT_TRUE( fromDecimal.FromDecimal( CORE::CDecimal::Parse( "0.000000000000000001" ) ) && fromDecimal.ToString() == "1/1000000000000000000" );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // no heap use for values within 256 bits
    GUCEF_TESTFW_TESTCASE( "CTFraction< CBigInteger > operations within 256 bits make no heap allocation" )
        GUCEF_TESTFW_SKIP_IF( !CORETEST::IsAllocationCountingAvailable(), CORETEST::GetAllocationCountingUnavailableReason() );
        try
        {
            TBigFraction x( CORE::CBigInteger::Parse( "-1267650600228229401496703205653" ), CORE::CBigInteger::Parse( "633825300114114700748351602943" ) );
            TBigFraction y( CORE::CBigInteger::Parse( "1180591620717411303423" ), CORE::CBigInteger::Parse( "1237940039285380274899124191" ) );
            TBigFraction r;
            CORETEST::StartAllocationCounting();
            r = x + y;
            r = x - y;
            r = x * y;
            r = x / y;
            r += 7;
            bool less = x < y;
            bool equal = x == y;
            Float64 asDouble = x.ToFloat64();
            UInt32 allocations = CORETEST::StopAllocationCounting();
            ASSERT_TRUE( 0 == allocations );
            ASSERT_TRUE( less && !equal && asDouble < -1.99 && asDouble > -2.01 );
            if ( 0 != allocations )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "allocations: " << allocations << "\n" << CORETEST::GetCountedAllocationStacks() );

            // above 256 bits, comparing for equality copies nothing
            TBigFraction big( CORE::CBigInteger( 1 ) << 400, ( CORE::CBigInteger( 1 ) << 300 ) + 1 );
            TBigFraction other( big );
            CORETEST::StartAllocationCounting();
            bool same = big == other;
            allocations = CORETEST::StopAllocationCounting();
            ASSERT_TRUE( same && 0 == allocations );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // the correctly rounded conversion
    GUCEF_TESTFW_TESTCASE( "CTFraction< CBigInteger >::ToFloat64 is correctly rounded" )
        try
        {
            TBigFraction f( 3706778661852469502LL, 239877 );
            ASSERT_TRUE( 15452830666768.676 == f.ToFloat64() );
            Float64 helper = 0.0;
            ASSERT_TRUE( CORE::BIGINTEGERSTATUS_INEXACT == CORE::CBigInteger::RatioToFloat64( 3706778661852469502LL, 239877, CORE::ROUNDINGMODE_HALF_EVEN, helper ) && 15452830666768.676 == helper );
            ASSERT_TRUE( 1.0f / 3.0f == TBigFraction( 1, 3 ).ToFloat32() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformFractionTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING CTFraction TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "CTFraction" );

    // Test 1: Default construction (0/1)
    GUCEF_TESTFW_TESTCASE( "Test 1: Default construction" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 1: Default construction" );
            CORE::TInt32Fraction f;
            ASSERT_TRUE( f.GetNumerator() == 0 );
            ASSERT_TRUE( f.GetDenominator() == 1 );
            ASSERT_TRUE( f.ToFloat32() == 0.0f );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 2: Basic parameterized construction - coprime values
    GUCEF_TESTFW_TESTCASE( "Test 2: Basic construction - coprime values" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 2: Basic construction - coprime values" );
            CORE::TInt32Fraction f( 1, 2 );
            ASSERT_TRUE( f.GetNumerator() == 1 );
            ASSERT_TRUE( f.GetDenominator() == 2 );

            CORE::TInt32Fraction g( 3, 7 );
            ASSERT_TRUE( g.GetNumerator() == 3 );
            ASSERT_TRUE( g.GetDenominator() == 7 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 3: Normalization by GCD reduction (positive values)
    GUCEF_TESTFW_TESTCASE( "Test 3: Normalization by GCD" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 3: Normalization by GCD" );
            // 6/4 -> GCD(6,4)=2 -> 3/2
            CORE::TInt32Fraction f( 6, 4 );
            ASSERT_TRUE( f.GetNumerator() == 3 );
            ASSERT_TRUE( f.GetDenominator() == 2 );

            // 9/3 -> GCD(9,3)=3 -> 3/1
            CORE::TInt32Fraction g( 9, 3 );
            ASSERT_TRUE( g.GetNumerator() == 3 );
            ASSERT_TRUE( g.GetDenominator() == 1 );

            // 2/6 -> GCD(2,6)=2 -> 1/3
            CORE::TInt32Fraction h( 2, 6 );
            ASSERT_TRUE( h.GetNumerator() == 1 );
            ASSERT_TRUE( h.GetDenominator() == 3 );

            // Already normalized: 1/1
            CORE::TInt32Fraction i( 4, 4 );
            ASSERT_TRUE( i.GetNumerator() == 1 );
            ASSERT_TRUE( i.GetDenominator() == 1 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 4: Zero denominator throws an exception
    GUCEF_TESTFW_TESTCASE( "Test 4: Zero denominator throws" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 4: Zero denominator throws" );
            bool exceptionThrown = false;
            try
            {
                CORE::TInt32Fraction f( 1, 0 );
            }
            catch( const GUCEF::invalid_argument& )
            {
                exceptionThrown = true;
            }
            catch( const std::invalid_argument& )
            {
                exceptionThrown = true;
            }
            catch( ... )
            {
                exceptionThrown = true;
            }
            ASSERT_TRUE( exceptionThrown );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 5: Unsigned type construction
    GUCEF_TESTFW_TESTCASE( "Test 5: Unsigned type construction" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 5: Unsigned type construction" );
            CORE::TUInt32Fraction f( 3, 6 );  // GCD(3,6)=3 -> 1/2
            ASSERT_TRUE( f.GetNumerator() == 1 );
            ASSERT_TRUE( f.GetDenominator() == 2 );

            CORE::TUInt64UInt32Fraction g( 10, 4 );  // GCD(10,4)=2 -> 5/2
            ASSERT_TRUE( g.GetNumerator() == 5 );
            ASSERT_TRUE( g.GetDenominator() == 2 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 6: Construction from TInt32T2Fraction C-style struct
    GUCEF_TESTFW_TESTCASE( "Test 6: Construction from TInt32T2Fraction" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 6: Construction from TInt32T2Fraction" );
            CORE::TInt32T2Fraction cs;
            cs.numerator = 3;
            cs.denominator = 4;
            CORE::TInt32Fraction f( cs );
            ASSERT_TRUE( f.GetNumerator() == 3 );
            ASSERT_TRUE( f.GetDenominator() == 4 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 7: Construction from TUInt32T2Fraction C-style struct
    GUCEF_TESTFW_TESTCASE( "Test 7: Construction from TUInt32T2Fraction" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 7: Construction from TUInt32T2Fraction" );
            CORE::TUInt32T2Fraction cs;
            cs.numerator = 5;
            cs.denominator = 6;
            CORE::TUInt32Fraction f( cs );
            ASSERT_TRUE( f.GetNumerator() == 5 );
            ASSERT_TRUE( f.GetDenominator() == 6 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 8: Construction from TInt64WInt32Fraction C-style struct
    GUCEF_TESTFW_TESTCASE( "Test 8: Construction from TInt64WInt32Fraction" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 8: Construction from TInt64WInt32Fraction" );
            CORE::TInt64WInt32Fraction cs;
            cs.numerator = 7;
            cs.denominator = 2;
            CORE::TInt64Int32Fraction f( cs );
            ASSERT_TRUE( f.GetNumerator() == 7 );
            ASSERT_TRUE( f.GetDenominator() == 2 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 9: Construction from TUInt64WUInt32Fraction C-style struct
    GUCEF_TESTFW_TESTCASE( "Test 9: Construction from TUInt64WUInt32Fraction" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 9: Construction from TUInt64WUInt32Fraction" );
            CORE::TUInt64WUInt32Fraction cs;
            cs.numerator = 8;
            cs.denominator = 3;
            CORE::TUInt64UInt32Fraction f( cs );
            ASSERT_TRUE( f.GetNumerator() == 8 );
            ASSERT_TRUE( f.GetDenominator() == 3 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 10: Construction from TInt64T2Fraction C-style struct
    GUCEF_TESTFW_TESTCASE( "Test 10: Construction from TInt64T2Fraction" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 10: Construction from TInt64T2Fraction" );
            CORE::TInt64T2Fraction cs;
            cs.numerator = 5;
            cs.denominator = 9;
            CORE::TInt64Fraction f( cs );
            ASSERT_TRUE( f.GetNumerator() == 5 );
            ASSERT_TRUE( f.GetDenominator() == 9 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 11: operator== and operator!=
    GUCEF_TESTFW_TESTCASE( "Test 11: operator== and operator!=" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 11: operator== and operator!=" );
            CORE::TInt32Fraction a( 1, 2 );
            CORE::TInt32Fraction b( 1, 2 );
            CORE::TInt32Fraction c( 2, 4 );  // normalizes to 1/2
            CORE::TInt32Fraction d( 1, 3 );

            ASSERT_TRUE( a == b );
            ASSERT_TRUE( a == c );  // both normalize to 1/2
            ASSERT_FALSE( a == d );
            ASSERT_TRUE( a != d );
            ASSERT_FALSE( a != b );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 12: Comparison operators <, <=, >, >=
    GUCEF_TESTFW_TESTCASE( "Test 12: Comparison operators" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 12: Comparison operators" );
            CORE::TInt32Fraction oneThird( 1, 3 );
            CORE::TInt32Fraction oneHalf( 1, 2 );
            CORE::TInt32Fraction twoThirds( 2, 3 );
            CORE::TInt32Fraction oneHalfDup( 1, 2 );

            ASSERT_TRUE( oneThird < oneHalf );
            ASSERT_TRUE( oneHalf < twoThirds );
            ASSERT_TRUE( oneThird < twoThirds );

            ASSERT_FALSE( oneHalf < oneThird );
            ASSERT_FALSE( oneHalf < oneHalf );

            ASSERT_TRUE( oneHalf <= oneHalf );
            ASSERT_TRUE( oneThird <= oneHalf );
            ASSERT_FALSE( oneHalf <= oneThird );

            ASSERT_TRUE( twoThirds > oneHalf );
            ASSERT_FALSE( oneThird > oneHalf );
            ASSERT_FALSE( oneHalf > oneHalf );

            ASSERT_TRUE( oneHalf >= oneHalf );
            ASSERT_TRUE( twoThirds >= oneHalf );
            ASSERT_FALSE( oneThird >= oneHalf );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 13: operator+= with fraction
    GUCEF_TESTFW_TESTCASE( "Test 13: operator+= with fraction" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 13: operator+= with fraction" );
            // 1/4 + 1/4 = 2/4 = 1/2
            CORE::TInt32Fraction f( 1, 4 );
            f += CORE::TInt32Fraction( 1, 4 );
            ASSERT_TRUE( f == CORE::TInt32Fraction( 1, 2 ) );

            // 1/3 + 1/6 = 2/6 + 1/6 = 3/6 = 1/2
            CORE::TInt32Fraction g( 1, 3 );
            g += CORE::TInt32Fraction( 1, 6 );
            ASSERT_TRUE( g == CORE::TInt32Fraction( 1, 2 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 14: operator-= with fraction
    GUCEF_TESTFW_TESTCASE( "Test 14: operator-= with fraction" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 14: operator-= with fraction" );
            // 3/4 - 1/4 = 2/4 = 1/2
            CORE::TInt32Fraction f( 3, 4 );
            f -= CORE::TInt32Fraction( 1, 4 );
            ASSERT_TRUE( f == CORE::TInt32Fraction( 1, 2 ) );

            // 1/1 - 1/2 = 2/2 - 1/2 = 1/2
            CORE::TInt32Fraction g( 1, 1 );
            g -= CORE::TInt32Fraction( 1, 2 );
            ASSERT_TRUE( g == CORE::TInt32Fraction( 1, 2 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 15: operator*= with fraction
    GUCEF_TESTFW_TESTCASE( "Test 15: operator*= with fraction" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 15: operator*= with fraction" );
            // 2/3 * 3/4 = 6/12 = 1/2
            CORE::TInt32Fraction f( 2, 3 );
            f *= CORE::TInt32Fraction( 3, 4 );
            ASSERT_TRUE( f == CORE::TInt32Fraction( 1, 2 ) );

            // 3/5 * 5/3 = 15/15 = 1/1
            CORE::TInt32Fraction g( 3, 5 );
            g *= CORE::TInt32Fraction( 5, 3 );
            ASSERT_TRUE( g == CORE::TInt32Fraction( 1, 1 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 16: operator/= with fraction
    GUCEF_TESTFW_TESTCASE( "Test 16: operator/= with fraction" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 16: operator/= with fraction" );
            // 1/2 / 1/4 = 1/2 * 4/1 = 4/2 = 2/1
            CORE::TInt32Fraction f( 1, 2 );
            f /= CORE::TInt32Fraction( 1, 4 );
            ASSERT_TRUE( f == CORE::TInt32Fraction( 2, 1 ) );

            // 2/3 / 4/3 = 2/3 * 3/4 = 6/12 = 1/2
            CORE::TInt32Fraction g( 2, 3 );
            g /= CORE::TInt32Fraction( 4, 3 );
            ASSERT_TRUE( g == CORE::TInt32Fraction( 1, 2 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 17: operator/= with fraction - division by zero fraction
    GUCEF_TESTFW_TESTCASE( "Test 17: Division by zero fraction throws" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 17: Division by zero fraction throws" );
            bool exceptionThrown = false;
            try
            {
                CORE::TInt32Fraction f( 1, 2 );
                f /= CORE::TInt32Fraction( 0, 1 );
            }
            catch( const GUCEF::invalid_argument& )
            {
                exceptionThrown = true;
            }
            catch( const std::invalid_argument& )
            {
                exceptionThrown = true;
            }
            catch( ... )
            {
                exceptionThrown = true;
            }
            ASSERT_TRUE( exceptionThrown );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 18: operator+= with scalar
    GUCEF_TESTFW_TESTCASE( "Test 18: operator+= with scalar" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 18: operator+= with scalar" );
            // 1/4 + 1 = 1/4 + 4/4 = 5/4
            CORE::TInt32Fraction f( 1, 4 );
            f += (Int32) 1;
            ASSERT_TRUE( f == CORE::TInt32Fraction( 5, 4 ) );

            // 1/3 + 2 = 1/3 + 6/3 = 7/3
            CORE::TInt32Fraction g( 1, 3 );
            g += (Int32) 2;
            ASSERT_TRUE( g == CORE::TInt32Fraction( 7, 3 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 19: operator-= with scalar
    GUCEF_TESTFW_TESTCASE( "Test 19: operator-= with scalar" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 19: operator-= with scalar" );
            // 5/4 - 1 = 5/4 - 4/4 = 1/4
            CORE::TInt32Fraction f( 5, 4 );
            f -= (Int32) 1;
            ASSERT_TRUE( f == CORE::TInt32Fraction( 1, 4 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 20: operator*= with scalar
    GUCEF_TESTFW_TESTCASE( "Test 20: operator*= with scalar" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 20: operator*= with scalar" );
            // 1/4 * 3 = 3/4
            CORE::TInt32Fraction f( 1, 4 );
            f *= (Int32) 3;
            ASSERT_TRUE( f == CORE::TInt32Fraction( 3, 4 ) );

            // 1/6 * 2 = 2/6 = 1/3
            CORE::TInt32Fraction g( 1, 6 );
            g *= (Int32) 2;
            ASSERT_TRUE( g == CORE::TInt32Fraction( 1, 3 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 21: operator/= with scalar
    GUCEF_TESTFW_TESTCASE( "Test 21: operator/= with scalar" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 21: operator/= with scalar" );
            // 3/4 / 3 = 3/(4*3) = 3/12 = 1/4
            CORE::TInt32Fraction f( 3, 4 );
            f /= (Int32) 3;
            ASSERT_TRUE( f == CORE::TInt32Fraction( 1, 4 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 22: operator/= with scalar zero throws
    GUCEF_TESTFW_TESTCASE( "Test 22: Scalar division by zero throws" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 22: Scalar division by zero throws" );
            bool exceptionThrown = false;
            try
            {
                CORE::TInt32Fraction f( 1, 2 );
                f /= (Int32) 0;
            }
            catch( const GUCEF::invalid_argument& )
            {
                exceptionThrown = true;
            }
            catch( const std::invalid_argument& )
            {
                exceptionThrown = true;
            }
            catch( ... )
            {
                exceptionThrown = true;
            }
            ASSERT_TRUE( exceptionThrown );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 23: Binary operator+
    GUCEF_TESTFW_TESTCASE( "Test 23: Binary operator+" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 23: Binary operator+" );
            // 1/4 + 1/4 = 1/2
            CORE::TInt32Fraction result = CORE::TInt32Fraction( 1, 4 ) + CORE::TInt32Fraction( 1, 4 );
            ASSERT_TRUE( result == CORE::TInt32Fraction( 1, 2 ) );

            // 1/3 + 2 = 7/3
            CORE::TInt32Fraction result2 = CORE::TInt32Fraction( 1, 3 ) + (Int32) 2;
            ASSERT_TRUE( result2 == CORE::TInt32Fraction( 7, 3 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 24: Binary operator-
    GUCEF_TESTFW_TESTCASE( "Test 24: Binary operator-" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 24: Binary operator-" );
            // 3/4 - 1/4 = 1/2
            CORE::TInt32Fraction result = CORE::TInt32Fraction( 3, 4 ) - CORE::TInt32Fraction( 1, 4 );
            ASSERT_TRUE( result == CORE::TInt32Fraction( 1, 2 ) );

            // 5/4 - 1 = 1/4
            CORE::TInt32Fraction result2 = CORE::TInt32Fraction( 5, 4 ) - (Int32) 1;
            ASSERT_TRUE( result2 == CORE::TInt32Fraction( 1, 4 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 25: Binary operator*
    GUCEF_TESTFW_TESTCASE( "Test 25: Binary operator*" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 25: Binary operator*" );
            // 1/2 * 1/3 = 1/6
            CORE::TInt32Fraction result = CORE::TInt32Fraction( 1, 2 ) * CORE::TInt32Fraction( 1, 3 );
            ASSERT_TRUE( result == CORE::TInt32Fraction( 1, 6 ) );

            // 1/4 * 2 = 2/4 = 1/2
            CORE::TInt32Fraction result2 = CORE::TInt32Fraction( 1, 4 ) * (Int32) 2;
            ASSERT_TRUE( result2 == CORE::TInt32Fraction( 1, 2 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 26: Binary operator/
    GUCEF_TESTFW_TESTCASE( "Test 26: Binary operator/" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 26: Binary operator/" );
            // 1/2 / 1/4 = 2
            CORE::TInt32Fraction result = CORE::TInt32Fraction( 1, 2 ) / CORE::TInt32Fraction( 1, 4 );
            ASSERT_TRUE( result == CORE::TInt32Fraction( 2, 1 ) );

            // 3/4 / 3 = 1/4
            CORE::TInt32Fraction result2 = CORE::TInt32Fraction( 3, 4 ) / (Int32) 3;
            ASSERT_TRUE( result2 == CORE::TInt32Fraction( 1, 4 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 27: ToFloat32 - exact fractions
    GUCEF_TESTFW_TESTCASE( "Test 27: ToFloat32" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 27: ToFloat32" );
            ASSERT_TRUE( CORE::TInt32Fraction( 1, 2 ).ToFloat32() == 0.5f );
            ASSERT_TRUE( CORE::TInt32Fraction( 1, 4 ).ToFloat32() == 0.25f );
            ASSERT_TRUE( CORE::TInt32Fraction( 3, 4 ).ToFloat32() == 0.75f );
            ASSERT_TRUE( CORE::TInt32Fraction( 1, 1 ).ToFloat32() == 1.0f );
            ASSERT_TRUE( CORE::TInt32Fraction( 0, 1 ).ToFloat32() == 0.0f );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 28: ToFloat64 - exact fractions
    GUCEF_TESTFW_TESTCASE( "Test 28: ToFloat64" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 28: ToFloat64" );
            ASSERT_TRUE( CORE::TInt32Fraction( 1, 2 ).ToFloat64() == 0.5 );
            ASSERT_TRUE( CORE::TInt32Fraction( 1, 4 ).ToFloat64() == 0.25 );
            ASSERT_TRUE( CORE::TInt32Fraction( 3, 4 ).ToFloat64() == 0.75 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 29: FromFloat32 and back
    GUCEF_TESTFW_TESTCASE( "Test 29: FromFloat32 round-trip" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 29: FromFloat32 round-trip" );
            CORE::TInt32Fraction f;
            f.FromFloat32( 0.5f );
            ASSERT_TRUE( f.ToFloat32() == 0.5f );

            CORE::TInt32Fraction g;
            g.FromFloat32( 0.25f );
            ASSERT_TRUE( g.ToFloat32() == 0.25f );

            CORE::TInt32Fraction h;
            h.FromFloat32( 0.75f );
            ASSERT_TRUE( h.ToFloat32() == 0.75f );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 30: ConvertFloat32ToFraction normalizes to exact fraction
    GUCEF_TESTFW_TESTCASE( "Test 30: ConvertFloat32ToFraction" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 30: ConvertFloat32ToFraction" );
            // 0.5 * 1000000 = 500000 / 1000000 -> GCD -> 1/2
            CORE::TInt32Fraction f = CORE::TInt32Fraction::ConvertFloat32ToFraction( 0.5f );
            ASSERT_TRUE( f == CORE::TInt32Fraction( 1, 2 ) );

            // 0.25 * 1000000 = 250000 / 1000000 -> GCD -> 1/4
            CORE::TInt32Fraction g = CORE::TInt32Fraction::ConvertFloat32ToFraction( 0.25f );
            ASSERT_TRUE( g == CORE::TInt32Fraction( 1, 4 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 31: FromFloat64 and back
    GUCEF_TESTFW_TESTCASE( "Test 31: FromFloat64 round-trip" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 31: FromFloat64 round-trip" );
            CORE::TInt32Fraction f;
            f.FromFloat64( 0.5 );
            ASSERT_TRUE( f.ToFloat64() == 0.5 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 32: ToMixedFraction - proper fraction (< 1)
    GUCEF_TESTFW_TESTCASE( "Test 32: ToMixedFraction - proper fraction" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 32: ToMixedFraction - proper fraction" );
            CORE::TInt32Fraction f( 3, 4 );
            Int32 wholePart = 99;
            CORE::TInt32Fraction fractionalPart;
            bool ok = f.ToMixedFraction( wholePart, fractionalPart );
            ASSERT_TRUE( ok );
            ASSERT_TRUE( wholePart == 0 );
            ASSERT_TRUE( fractionalPart == CORE::TInt32Fraction( 3, 4 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 33: ToMixedFraction - improper fraction (>= 1)
    GUCEF_TESTFW_TESTCASE( "Test 33: ToMixedFraction - improper fraction" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 33: ToMixedFraction - improper fraction" );
            // 7/4 = 1 + 3/4
            CORE::TInt32Fraction f( 7, 4 );
            Int32 wholePart = 0;
            CORE::TInt32Fraction fractionalPart;
            bool ok = f.ToMixedFraction( wholePart, fractionalPart );
            ASSERT_TRUE( ok );
            ASSERT_TRUE( wholePart == 1 );
            ASSERT_TRUE( fractionalPart == CORE::TInt32Fraction( 3, 4 ) );

            // 9/3 = 3 (normalizes to 3/1) -> wholePart=3, fractional=0/1
            CORE::TInt32Fraction g( 9, 3 );
            Int32 wholePart2 = 0;
            CORE::TInt32Fraction frac2;
            g.ToMixedFraction( wholePart2, frac2 );
            ASSERT_TRUE( wholePart2 == 3 );
            ASSERT_TRUE( frac2 == CORE::TInt32Fraction( 0, 1 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 34: FromMixedFraction round-trip
    GUCEF_TESTFW_TESTCASE( "Test 34: FromMixedFraction round-trip" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 34: FromMixedFraction round-trip" );
            // 1 + 3/4 = 7/4
            CORE::TInt32Fraction f;
            f.FromMixedFraction( (Int32) 1, CORE::TInt32Fraction( 3, 4 ) );
            ASSERT_TRUE( f == CORE::TInt32Fraction( 7, 4 ) );

            // 0 + 1/2 = 1/2
            CORE::TInt32Fraction g;
            g.FromMixedFraction( (Int32) 0, CORE::TInt32Fraction( 1, 2 ) );
            ASSERT_TRUE( g == CORE::TInt32Fraction( 1, 2 ) );

            // 3 + 0/1 = 3/1
            CORE::TInt32Fraction h;
            h.FromMixedFraction( (Int32) 3, CORE::TInt32Fraction( 0, 1 ) );
            ASSERT_TRUE( h == CORE::TInt32Fraction( 3, 1 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 35: ToString
    GUCEF_TESTFW_TESTCASE( "Test 35: ToString" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 35: ToString" );
            ASSERT_TRUE( CORE::TInt32Fraction( 1, 2 ).ToString() == "1/2" );
            ASSERT_TRUE( CORE::TInt32Fraction( 3, 4 ).ToString() == "3/4" );
            ASSERT_TRUE( CORE::TInt32Fraction( 0, 1 ).ToString() == "0/1" );
            ASSERT_TRUE( CORE::TInt32Fraction( 1, 1 ).ToString() == "1/1" );

            // Normalized form: 6/4 -> 3/2
            ASSERT_TRUE( CORE::TInt32Fraction( 6, 4 ).ToString() == "3/2" );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 36: FromString - valid input
    // FromString assigns the denominator from the parsed string
    GUCEF_TESTFW_TESTCASE( "Test 36: FromString - valid input" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 36: FromString - valid input" );
            CORE::TInt32Fraction f;
            bool ok = f.FromString( "3/4" );
            ASSERT_TRUE( ok );
            ASSERT_TRUE( f.GetNumerator() == 3 );
            ASSERT_TRUE( f.GetDenominator() == 4 );

            CORE::TInt32Fraction g;
            ok = g.FromString( "1/2" );
            ASSERT_TRUE( ok );
            ASSERT_TRUE( g.GetNumerator() == 1 );
            ASSERT_TRUE( g.GetDenominator() == 2 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 37: FromString - invalid input (no slash)
    GUCEF_TESTFW_TESTCASE( "Test 37: FromString - no slash returns false" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 37: FromString - no slash returns false" );
            CORE::TInt32Fraction f;
            ASSERT_FALSE( f.FromString( "34" ) );
            ASSERT_FALSE( f.FromString( "" ) );
            ASSERT_FALSE( f.FromString( "abc" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 38: FromString - zero denominator returns false
    GUCEF_TESTFW_TESTCASE( "Test 38: FromString - zero denominator returns false" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 38: FromString - zero denominator returns false" );
            CORE::TInt32Fraction f;
            ASSERT_FALSE( f.FromString( "1/0" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 39: ToString/FromString round-trip
    // NOTE: Depends on FromString being correctly implemented (see Test 36 note).
    GUCEF_TESTFW_TESTCASE( "Test 39: ToString/FromString round-trip" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 39: ToString/FromString round-trip" );
            CORE::TInt32Fraction original( 5, 7 );
            CORE::CString str = original.ToString();

            CORE::TInt32Fraction parsed;
            ASSERT_TRUE( parsed.FromString( str ) );
            ASSERT_TRUE( parsed == original );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 40: Multiple typedef instantiations
    GUCEF_TESTFW_TESTCASE( "Test 40: Multiple typedef instantiations" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 40: Multiple typedef instantiations" );
            CORE::TInt8Fraction   i8f( 1, 4 );
            ASSERT_TRUE( i8f.GetNumerator() == 1 && i8f.GetDenominator() == 4 );

            CORE::TUInt8Fraction  u8f( 3, 6 );
            ASSERT_TRUE( u8f.GetNumerator() == 1 && u8f.GetDenominator() == 2 );

            CORE::TInt16Fraction  i16f( 5, 10 );
            ASSERT_TRUE( i16f.GetNumerator() == 1 && i16f.GetDenominator() == 2 );

            CORE::TUInt16Fraction u16f( 7, 3 );
            ASSERT_TRUE( u16f.GetNumerator() == 7 && u16f.GetDenominator() == 3 );

            CORE::TInt64Fraction  i64f( 100, 25 );
            ASSERT_TRUE( i64f.GetNumerator() == 4 && i64f.GetDenominator() == 1 );

            CORE::TUInt64Fraction u64f( 8, 4 );
            ASSERT_TRUE( u64f.GetNumerator() == 2 && u64f.GetDenominator() == 1 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 41: Identity operations
    GUCEF_TESTFW_TESTCASE( "Test 41: Identity operations" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 41: Identity operations" );
            CORE::TInt32Fraction f( 3, 7 );

            // Adding zero fraction
            CORE::TInt32Fraction result = f + CORE::TInt32Fraction( 0, 1 );
            ASSERT_TRUE( result == f );

            // Multiplying by 1/1
            result = f * CORE::TInt32Fraction( 1, 1 );
            ASSERT_TRUE( result == f );

            // Dividing by 1/1
            result = f / CORE::TInt32Fraction( 1, 1 );
            ASSERT_TRUE( result == f );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // the normalisation equals a plain Euclid oracle on every compiler, for several types
    GUCEF_TESTFW_TESTCASE( "Normalize equals the Euclid oracle for Int8, Int32, UInt32, Int64 and UInt64" )
        try
        {
            ASSERT_TRUE( CheckNormalizeAgainstOracle< Int8 >( g_testSeedFraction ) );
            ASSERT_TRUE( CheckNormalizeAgainstOracle< Int32 >( g_testSeedFraction + 1 ) );
            ASSERT_TRUE( CheckNormalizeAgainstOracle< UInt32 >( g_testSeedFraction + 2 ) );
            ASSERT_TRUE( CheckNormalizeAgainstOracle< Int64 >( g_testSeedFraction + 3 ) );
            ASSERT_TRUE( CheckNormalizeAgainstOracle< UInt64 >( g_testSeedFraction + 4 ) );

            CORE::TInt32Fraction zero( 0, -5 );
            ASSERT_TRUE( 0 == zero.GetNumerator() && 1 == zero.GetDenominator() );
            CORE::TInt32Fraction flipped( 6, -4 );
            ASSERT_TRUE( -3 == flipped.GetNumerator() && 2 == flipped.GetDenominator() );
            CORE::TInt32Fraction both( -6, -4 );
            ASSERT_TRUE( 3 == both.GetNumerator() && 2 == both.GetDenominator() );
            CORE::TInt64Fraction zero64( 0, 77 );
            ASSERT_TRUE( 0 == zero64.GetNumerator() && 1 == zero64.GetDenominator() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // INT64_MIN handling, defined and without UB
    GUCEF_TESTFW_TESTCASE( "INT64_MIN handling" )
        try
        {
            CORE::TInt64Fraction a( g_fractionInt64Min, 2 );
            ASSERT_TRUE( -4611686018427387904LL == a.GetNumerator() && 1 == a.GetDenominator() );
            CORE::TInt64Fraction b( g_fractionInt64Min, 1 );
            ASSERT_TRUE( g_fractionInt64Min == b.GetNumerator() && 1 == b.GetDenominator() );
            CORE::TInt64Fraction c( 2, g_fractionInt64Min );
            ASSERT_TRUE( -1 == c.GetNumerator() && 4611686018427387904LL == c.GetDenominator() );
            CORE::TInt64Fraction d( g_fractionInt64Min, g_fractionInt64Min );
            ASSERT_TRUE( 1 == d.GetNumerator() && 1 == d.GetDenominator() );
            CORE::TInt64Fraction e( 0, g_fractionInt64Min );
            ASSERT_TRUE( 0 == e.GetNumerator() && 1 == e.GetDenominator() );

            // ( 1, INT64_MIN ) is -1 / 2^63: the denominator 2^63 is not representable
            bool thrown = false;
            try
            {
                CORE::TInt64Fraction f( 1, g_fractionInt64Min );
            }
            catch ( const std::overflow_error& )
            {
                thrown = true;
            }
            ASSERT_TRUE( thrown );

            // ( INT64_MIN, -1 ) is 2^63: the numerator is not representable
            thrown = false;
            try
            {
                CORE::TInt64Fraction g( g_fractionInt64Min, -1 );
            }
            catch ( const std::overflow_error& )
            {
                thrown = true;
            }
            ASSERT_TRUE( thrown );

            // arithmetic that lands on the minimum is fine
            CORE::TInt64Fraction minusHalf( -1, 2 );
            CORE::TInt64Fraction product = CORE::TInt64Fraction( g_fractionInt64Min / 2, 1 ) * CORE::TInt64Fraction( 2, 1 );
            ASSERT_TRUE( g_fractionInt64Min == product.GetNumerator() && 1 == product.GetDenominator() );
            ASSERT_TRUE( minusHalf < CORE::TInt64Fraction( 0, 1 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Int64 cross product overflow in arithmetic
    GUCEF_TESTFW_TESTCASE( "Int64 arithmetic with 128 bit intermediates" )
        try
        {
            CORE::TInt64Fraction tiny( 1, 3037000500LL );
            CORE::TInt64Fraction sum = tiny + tiny;
            ASSERT_TRUE( 1 == sum.GetNumerator() && 1518500250LL == sum.GetDenominator() );

            CORE::TInt64Fraction p = CORE::TInt64Fraction( 3037000499LL, 3037000500LL ) * CORE::TInt64Fraction( 3037000500LL, 3037000499LL );
            ASSERT_TRUE( 1 == p.GetNumerator() && 1 == p.GetDenominator() );

            // 1/3037000500 + 1/3037000501: consecutive denominators are coprime, the denominator 3037000500 * 3037000501
            // is 9223372040037250500 > 2^63 - 1 and nothing cancels
            CORE::TInt64Fraction x( 1, 3037000500LL );
            CORE::TInt64Fraction y( 1, 3037000501LL );
            CORE::TInt64Fraction result( 7, 1 );
            ASSERT_FALSE( x.TryAdd( y, result ) );
            ASSERT_TRUE( 7 == result.GetNumerator() && 1 == result.GetDenominator() );
            bool thrown = false;
            try
            {
                CORE::TInt64Fraction z = x + y;
            }
            catch ( const std::overflow_error& )
            {
                thrown = true;
            }
            ASSERT_TRUE( thrown );
            thrown = false;
            try
            {
                CORE::TInt64Fraction z = x;
                z += y;
            }
            catch ( const std::overflow_error& )
            {
                thrown = true;
            }
            ASSERT_TRUE( thrown );

            ASSERT_TRUE( x.TryAdd( x, result ) && 1 == result.GetNumerator() && 1518500250LL == result.GetDenominator() );
            ASSERT_TRUE( x.TrySubtract( x, result ) && 0 == result.GetNumerator() && 1 == result.GetDenominator() );
            ASSERT_TRUE( x.TryMultiply( y, result ) == false );
            ASSERT_TRUE( x.TryDivide( y, result ) && 3037000501LL == result.GetNumerator() && 3037000500LL == result.GetDenominator() );
            ASSERT_FALSE( x.TryDivide( CORE::TInt64Fraction( 0, 1 ), result ) );

            // the scalar operators and the mixed fraction go through the same exact path
            CORE::TInt64Fraction s( 1, 3037000500LL );
            s *= 3037000500LL;
            ASSERT_TRUE( 1 == s.GetNumerator() && 1 == s.GetDenominator() );
            // 1 / 3037000501^2: the denominator 9223372043074251001 exceeds 2^63 - 1 and nothing cancels
            CORE::TInt64Fraction t( 1, 3037000501LL );
            thrown = false;
            try
            {
                t /= 3037000501LL;
            }
            catch ( const std::overflow_error& )
            {
                thrown = true;
            }
            ASSERT_TRUE( thrown );
            ASSERT_TRUE( 1 == t.GetNumerator() && 3037000501LL == t.GetDenominator() );
            t = CORE::TInt64Fraction( 3037000500LL, 7 );
            t /= 3037000500LL;
            ASSERT_TRUE( 1 == t.GetNumerator() && 7 == t.GetDenominator() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Int64 arithmetic against the exact reference, 20000 seeded cases per operation" )
        try
        {
            CSplitMix64 rng( g_testSeedFraction + 10 );
            UInt32 overflows = 0;
            UInt32 fitting = 0;
            for ( UInt32 i=0; i<20000; ++i )
            {
                CORE::TInt64Fraction a = RandomInt64Fraction( rng );
                CORE::TInt64Fraction b = RandomInt64Fraction( rng );
                for ( UInt32 op=0; op<4; ++op )
                {
                    if ( 3 == op && 0 == b.GetNumerator() )
                        continue;
                    SRefFraction expected = RefOperation( op, a, b );
                    bool fits = RefFitsInt64( expected.n ) && RefFitsInt64( expected.d );
                    CORE::TInt64Fraction result( 9, 1 );
                    bool ok = false;
                    switch ( op )
                    {
                        case 0: ok = a.TryAdd( b, result ); break;
                        case 1: ok = a.TrySubtract( b, result ); break;
                        case 2: ok = a.TryMultiply( b, result ); break;
                        default: ok = a.TryDivide( b, result ); break;
                    }
                    bool good = ok == fits;
                    if ( fits )
                    {
                        ++fitting;
                        good = good && 0 == CRefInt::Compare( CRefInt::FromInt64( result.GetNumerator() ), expected.n )
                                    && 0 == CRefInt::Compare( CRefInt::FromInt64( result.GetDenominator() ), expected.d );
                    }
                    else
                    {
                        ++overflows;
                        good = good && 9 == result.GetNumerator() && 1 == result.GetDenominator();
                    }
                    if ( good && 0 == i % 10 )
                    {
                        // the operator form throws exactly when the exact result does not fit
                        bool thrown = false;
                        CORE::TInt64Fraction viaOperator;
                        try
                        {
                            switch ( op )
                            {
                                case 0: viaOperator = a + b; break;
                                case 1: viaOperator = a - b; break;
                                case 2: viaOperator = a * b; break;
                                default: viaOperator = a / b; break;
                            }
                        }
                        catch ( const std::overflow_error& )
                        {
                            thrown = true;
                        }
                        good = thrown == !fits && ( thrown || viaOperator == result );
                    }
                    if ( !good )
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Int64 fraction arithmetic mismatch at iteration " << i << " operation " << op << " seed " << ( g_testSeedFraction + 10 ) );
                        ERRORHERE;
                        i = 20000;
                        break;
                    }
                }
            }
            // the generator must exercise both outcomes or the test proves nothing
            ASSERT_TRUE( overflows > 100 && fitting > 1000 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Int64 comparison overflow
    GUCEF_TESTFW_TESTCASE( "Int64 comparison is exact" )
        try
        {
            CORE::TInt64Fraction lo( 4611686018427387903LL, 4611686018427387904LL );
            CORE::TInt64Fraction hi( 4611686018427387904LL, 4611686018427387905LL );
            ASSERT_TRUE( lo < hi && lo <= hi && hi > lo && hi >= lo && !( hi < lo ) && !( lo >= hi ) );
            ASSERT_TRUE( lo <= lo && lo >= lo && !( lo < lo ) && !( lo > lo ) && lo == lo );

            CSplitMix64 rng( g_testSeedFraction + 20 );
            for ( UInt32 i=0; i<100000; ++i )
            {
                CORE::TInt64Fraction a = RandomInt64Fraction( rng );
                CORE::TInt64Fraction b = RandomInt64Fraction( rng );
                Int32 c = CRefInt::Compare( CRefInt::Multiply( CRefInt::FromInt64( a.GetNumerator() ), CRefInt::FromInt64( b.GetDenominator() ) ),
                                            CRefInt::Multiply( CRefInt::FromInt64( b.GetNumerator() ), CRefInt::FromInt64( a.GetDenominator() ) ) );
                bool good = ( a < b ) == ( c < 0 ) && ( a <= b ) == ( c <= 0 ) && ( a > b ) == ( c > 0 ) && ( a >= b ) == ( c >= 0 )
                         && ( a == b ) == ( 0 == c ) && ( a != b ) == ( 0 != c );
                if ( !good )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Int64 fraction comparison mismatch at iteration " << i << " seed " << ( g_testSeedFraction + 20 ) );
                    ERRORHERE;
                    break;
                }
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // a denominator above the narrow type of a mixed type fraction
    GUCEF_TESTFW_TESTCASE( "TInt64Int32Fraction division by 2^33 is refused: the denominator does not fit" )
        try
        {
            CORE::TInt64Int32Fraction f( 1, 2 );
            CORE::TInt64Int32Fraction divisor( 8589934592LL, 1 );
            ASSERT_TRUE( 8589934592LL == divisor.GetNumerator() && 1 == divisor.GetDenominator() );
            bool outcomeThrew = false;
            try
            {
                f /= divisor;
            }
            catch ( const std::overflow_error& )
            {
                outcomeThrew = true;
            }
            ASSERT_TRUE( outcomeThrew );
            ASSERT_TRUE( 1 == f.GetNumerator() && 2 == f.GetDenominator() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // the float conversion is not correctly rounded: the behaviour is pinned
    GUCEF_TESTFW_TESTCASE( "ToFloat64 divides the separately rounded numerator, existing behaviour pinned" )
        try
        {
            CORE::TInt64Fraction f( 3706778661852469502LL, 239877 );
            // the exact quotient rounds to 15452830666768.676 (checked offline with exact rational arithmetic),
            // the existing conversion rounds numerator and denominator separately and yields ...674
            ASSERT_TRUE( 3706778661852469502LL == f.GetNumerator() && 239877 == f.GetDenominator() );
            ASSERT_TRUE( 15452830666768.674 == f.ToFloat64() );
            ASSERT_FALSE( 15452830666768.676 == f.ToFloat64() );
            ASSERT_TRUE( 15452830666768.674 != 15452830666768.676 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // the Int64 specialization is the same instantiation in every translation unit
    GUCEF_TESTFW_TESTCASE( "Int64 fraction arithmetic from a unit that includes only the fraction header" )
        try
        {
            // this unit and the CVariant implementation in the library both instantiate TInt64Fraction: a duplicate
            // definition would fail at link time, and both must compute the same exact results
            CORE::TInt64Fraction a( 1, 3037000500LL );
            CORE::TInt64Fraction b = a + a;
            ASSERT_TRUE( 1 == b.GetNumerator() && 1518500250LL == b.GetDenominator() );
            ASSERT_TRUE( b.ToString() == "1/1518500250" );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // decimal conversions
    GUCEF_TESTFW_TESTCASE( "fraction to and from decimal" )
        try
        {
            CORE::CDecimal out;
            CORE::TInt64Fraction third( 1, 3 );
            CORE::TDecimalStatus status = third.ToDecimal( CORE::CDecimalContext( 4, CORE::ROUNDINGMODE_HALF_EVEN ), out );
            ASSERT_TRUE( ( status & ~(CORE::TDecimalStatus) CORE::DECIMALSTATUS_INEXACT ) == 0 );
            ASSERT_TRUE( 3333 == out.GetUnscaledValue() && 4 == out.GetScale() );
            CORE::TInt64Fraction minusTwoThirds( -2, 3 );
            status = minusTwoThirds.ToDecimal( CORE::CDecimalContext( 2, CORE::ROUNDINGMODE_HALF_EVEN ), out );
            ASSERT_TRUE( -67 == out.GetUnscaledValue() && 2 == out.GetScale() );

            CORE::TInt64Fraction fromDecimal;
            ASSERT_TRUE( fromDecimal.FromDecimal( CORE::CDecimal::Parse( "0.0825" ) ) );
            ASSERT_TRUE( 33 == fromDecimal.GetNumerator() && 400 == fromDecimal.GetDenominator() );
            ASSERT_TRUE( fromDecimal.FromDecimal( CORE::CDecimal::Parse( "-12.50" ) ) );
            ASSERT_TRUE( -25 == fromDecimal.GetNumerator() && 2 == fromDecimal.GetDenominator() );
            ASSERT_TRUE( fromDecimal.FromDecimal( CORE::CDecimal::Parse( "0.000000000000000001" ) ) );
            ASSERT_TRUE( 1 == fromDecimal.GetNumerator() && 1000000000000000000LL == fromDecimal.GetDenominator() );
            CORE::TInt32Fraction narrow;
            ASSERT_FALSE( narrow.FromDecimal( CORE::CDecimal::Parse( "0.000000000000000001" ) ) );
            ASSERT_TRUE( narrow.FromDecimal( CORE::CDecimal::Parse( "1.5" ) ) && 3 == narrow.GetNumerator() && 2 == narrow.GetDenominator() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    PerformBigIntegerFractionTests();
    PerformFractionLimitsTests();

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL CTFraction TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
