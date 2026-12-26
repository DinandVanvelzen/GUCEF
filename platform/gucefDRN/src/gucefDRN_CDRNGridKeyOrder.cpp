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

#ifndef GUCEF_CORE_CTFRACTION_H
#include "gucefCORE_CTFraction.h"
#define GUCEF_CORE_CTFRACTION_H
#endif /* GUCEF_CORE_CTFRACTION_H ? */

#ifndef GUCEF_CORE_CUINT128_H
#include "gucefCORE_CUInt128.h"
#define GUCEF_CORE_CUINT128_H
#endif /* GUCEF_CORE_CUINT128_H ? */

#include "gucefDRN_CDRNGridKeyOrder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

namespace {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A number without rounding: numerator / ( denominator * 2^shift ), or one beyond all that have this form */
class CExactNumber
{
    public:

    /** The key has to be a number that is usable */
    explicit CExactNumber( const CORE::CVariant& key );

    /** -1, 0 or 1. Of two floating point numbers beyond the form the order is not told */
    static Int32 Compare( const CExactNumber& left, const CExactNumber& right );

    private:

    void SetFloat( Float64 number );
    static Int32 CompareMagnitude( const CExactNumber& left, const CExactNumber& right );

    bool m_isNegative;
    bool m_isBeyond;            /**< 2^64 or more, infinity included: only a floating point number is */
    UInt64 m_numerator;
    UInt64 m_denominator;
    UInt32 m_shift;             /**< not 0 for a floating point number that needs a larger denominator than 2^63 */
};

/*-------------------------------------------------------------------------*/

CExactNumber::CExactNumber( const CORE::CVariant& key )
    : m_isNegative( false )
    , m_isBeyond( false )
    , m_numerator( 0 )
    , m_denominator( 1 )
    , m_shift( 0 )
{GUCEF_TRACE;

    if ( key.IsFloat() )
    {
        SetFloat( key.AsFloat64() );
        return;
    }
    if ( key.IsUnsignedFraction() )
    {
        const CORE::TUInt64Fraction fraction = key.AsUInt64Fraction();
        m_numerator = fraction.GetNumerator();
        m_denominator = fraction.GetDenominator();
        return;
    }

    Int64 numerator = 0;
    if ( key.IsFraction() )
    {
        const CORE::TInt64Fraction fraction = key.AsInt64Fraction();
        numerator = fraction.GetNumerator();
        const Int64 denominator = fraction.GetDenominator();
        m_isNegative = denominator < 0;
        m_denominator = denominator < 0 ? 0 - (UInt64) denominator : (UInt64) denominator;
    }
    else
    if ( key.IsDecimal() )
    {
        CORE::CDecimal decimal;
        key.GetDecimal( decimal );
        numerator = decimal.GetUnscaledValue();
        m_denominator = CORE::CUInt128::Pow10( decimal.GetScale() );
    }
    else
    if ( key.IsSignedInteger() )
    {
        numerator = key.AsInt64();
    }
    else
    {
        m_numerator = key.AsUInt64();
        return;
    }
    if ( numerator < 0 )
        m_isNegative = !m_isNegative;
    m_numerator = numerator < 0 ? 0 - (UInt64) numerator : (UInt64) numerator;
}

/*-------------------------------------------------------------------------*/

void
CExactNumber::SetFloat( Float64 number )
{GUCEF_TRACE;

    m_isNegative = number < 0.0;
    const Float64 magnitude = m_isNegative ? -number : number;
    if ( magnitude >= 18446744073709551616.0 )
    {
        m_isBeyond = true;
        return;
    }
    if ( 0.0 == magnitude )
        return;

    // the 53 bits of the number as an integer, times a power of two
    int exponent = 0;
    m_numerator = (UInt64) ldexp( frexp( magnitude, &exponent ), 53 );
    exponent -= 53;
    while ( 0 == ( m_numerator & 1 ) )
    {
        m_numerator >>= 1;
        ++exponent;
    }
    if ( exponent >= 0 )
        m_numerator <<= exponent;
    else
    if ( exponent >= -63 )
        m_denominator = (UInt64) 1 << -exponent;
    else
        m_shift = (UInt32) -exponent;
}

/*-------------------------------------------------------------------------*/

Int32
CExactNumber::CompareMagnitude( const CExactNumber& left, const CExactNumber& right )
{GUCEF_TRACE;

    if ( left.m_isBeyond || right.m_isBeyond )
        return left.m_isBeyond == right.m_isBeyond ? 0 : ( left.m_isBeyond ? 1 : -1 );
    if ( 1 == left.m_denominator && 1 == right.m_denominator && left.m_shift == right.m_shift )
        return left.m_numerator == right.m_numerator ? 0 : ( left.m_numerator < right.m_numerator ? -1 : 1 );

    // one of them has a shift at most, and a numerator below 2^53 then
    const CORE::CUInt128 leftProduct = CORE::CUInt128::Multiply( left.m_numerator, right.m_denominator );
    const CORE::CUInt128 rightProduct = CORE::CUInt128::Multiply( right.m_numerator, left.m_denominator );
    if ( 0 == left.m_shift && 0 == right.m_shift )
        return CORE::CUInt128::Compare( leftProduct, rightProduct );
    const bool isLeftShifted = 0 != left.m_shift;
    const CORE::CUInt128& small = isLeftShifted ? leftProduct : rightProduct;
    const CORE::CUInt128& large = isLeftShifted ? rightProduct : leftProduct;
    const UInt32 shift = isLeftShifted ? left.m_shift : right.m_shift;
    Int32 order = -1;       // of the one with the shift to the other one
    if ( large.IsZero() )
        order = 1;
    else
    if ( large.BitLength() + shift <= 128 )
        order = CORE::CUInt128::Compare( small, CORE::CUInt128::ShiftLeft( large, shift ) );
    return isLeftShifted ? order : -order;
}

/*-------------------------------------------------------------------------*/

Int32
CExactNumber::Compare( const CExactNumber& left, const CExactNumber& right )
{GUCEF_TRACE;

    const bool isLeftZero = 0 == left.m_numerator && !left.m_isBeyond;
    const bool isRightZero = 0 == right.m_numerator && !right.m_isBeyond;
    const Int32 leftSign = isLeftZero ? 0 : ( left.m_isNegative ? -1 : 1 );
    const Int32 rightSign = isRightZero ? 0 : ( right.m_isNegative ? -1 : 1 );
    if ( leftSign != rightSign || 0 == leftSign )
        return leftSign - rightSign;
    return leftSign * CompareMagnitude( left, right );
}

/*-------------------------------------------------------------------------*/

static UInt32
GetRank( const CORE::CVariant& key )
{GUCEF_TRACE;

    if ( key.IsBoolean() )
        return 0;
    return key.IsInteger() || key.IsFloat() || key.IsFraction() || key.IsDecimal() ? 1 : 2;
}

/*-------------------------------------------------------------------------*/

}; /* namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CDRNGridKeyOrder::operator()( const CORE::CVariant& left, const CORE::CVariant& right ) const
{GUCEF_TRACE;

    if ( left.IsInteger() && right.IsInteger() )
    {
        const bool isLeftNegative = left.IsSignedInteger() && left.AsInt64() < 0;
        const bool isRightNegative = right.IsSignedInteger() && right.AsInt64() < 0;
        if ( isLeftNegative != isRightNegative )
            return isLeftNegative;
        return isLeftNegative ? left.AsInt64() < right.AsInt64() : left.AsUInt64() < right.AsUInt64();
    }

    const UInt32 leftRank = GetRank( left );
    const UInt32 rightRank = GetRank( right );
    if ( leftRank != rightRank )
        return leftRank < rightRank;
    if ( 0 == leftRank )
        return !left.AsBool() && right.AsBool();
    if ( 2 == leftRank )
        return left < right;
    if ( left.IsFloat() && right.IsFloat() )
        return left.AsFloat64() < right.AsFloat64();
    return CExactNumber::Compare( CExactNumber( left ), CExactNumber( right ) ) < 0;
}

/*-------------------------------------------------------------------------*/

bool
CDRNGridKeyOrder::IsUsable( const CORE::CVariant& key )
{GUCEF_TRACE;

    if ( key.IsFloat() )
    {
        const Float64 number = key.AsFloat64();
        return number == number;
    }
    if ( !key.IsFraction() && !key.IsDecimal() )
        return true;
    CORE::CDecimal decimal;
    const CORE::TDecimalStatus status = key.GetDecimal( decimal );
    if ( key.IsDecimal() )
        return !CORE::DecimalStatusIsError( status );
    return 0 == ( status & ( CORE::DECIMALSTATUS_DIVISION_BY_ZERO | CORE::DECIMALSTATUS_INVALID_OPERAND ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNGridKeyOrder::IsSameKey( const CORE::CVariant& left, const CORE::CVariant& right )
{GUCEF_TRACE;

    const CDRNGridKeyOrder isBefore = CDRNGridKeyOrder();
    return IsUsable( left ) && IsUsable( right ) && !isBefore( left, right ) && !isBefore( right, left );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
