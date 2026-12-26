/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#include "gucefPHYSICS_CQuantumCircuit.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CQuantumCircuit::CQuantumCircuit( UInt32 numQubits )
    : m_numQubits( 0U )
    , m_stateCount( 0U )
    , m_re()
    , m_im()
{
    Reset( numQubits );
}

/*-------------------------------------------------------------------------*/

CQuantumCircuit::~CQuantumCircuit()
{
}

/*-------------------------------------------------------------------------*/

bool
CQuantumCircuit::Reset( UInt32 numQubits )
{
    if ( numQubits == 0U || numQubits > MaxQubits )
        return false;
    m_numQubits = numQubits;
    m_stateCount = ( 1U << numQubits );
    m_re.assign( m_stateCount, 0.0 );
    m_im.assign( m_stateCount, 0.0 );
    m_re[ 0 ] = 1.0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CQuantumCircuit::GetAmplitude( UInt32 basisIndex, Float64& outRe, Float64& outIm ) const
{
    if ( basisIndex >= m_stateCount )
        return false;
    outRe = m_re[ basisIndex ];
    outIm = m_im[ basisIndex ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CQuantumCircuit::SetBasisState( UInt32 basisIndex )
{
    if ( basisIndex >= m_stateCount )
        return false;
    m_re.assign( m_stateCount, 0.0 );
    m_im.assign( m_stateCount, 0.0 );
    m_re[ basisIndex ] = 1.0;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplySingleQubitMatrix(
    UInt32 target,
    Float64 m00Re, Float64 m00Im,
    Float64 m01Re, Float64 m01Im,
    Float64 m10Re, Float64 m10Im,
    Float64 m11Re, Float64 m11Im )
{
    if ( target >= m_numQubits )
        return;

    const UInt32 mask = ( 1U << target );
    for ( UInt32 idx = 0U; idx < m_stateCount; ++idx )
    {
        if ( ( idx & mask ) != 0U )
            continue;
        const UInt32 idx1 = idx | mask;
        const Float64 aRe = m_re[ idx ];
        const Float64 aIm = m_im[ idx ];
        const Float64 bRe = m_re[ idx1 ];
        const Float64 bIm = m_im[ idx1 ];

        m_re[ idx ]  = ( m00Re * aRe - m00Im * aIm ) + ( m01Re * bRe - m01Im * bIm );
        m_im[ idx ]  = ( m00Re * aIm + m00Im * aRe ) + ( m01Re * bIm + m01Im * bRe );
        m_re[ idx1 ] = ( m10Re * aRe - m10Im * aIm ) + ( m11Re * bRe - m11Im * bIm );
        m_im[ idx1 ] = ( m10Re * aIm + m10Im * aRe ) + ( m11Re * bIm + m11Im * bRe );
    }
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyH( UInt32 target )
{
    const Float64 s = 0.70710678118654752440;
    ApplySingleQubitMatrix( target, s, 0.0, s, 0.0, s, 0.0, -s, 0.0 );
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyX( UInt32 target )
{
    ApplySingleQubitMatrix( target, 0.0, 0.0, 1.0, 0.0, 1.0, 0.0, 0.0, 0.0 );
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyY( UInt32 target )
{
    ApplySingleQubitMatrix( target, 0.0, 0.0, 0.0, -1.0, 0.0, 1.0, 0.0, 0.0 );
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyZ( UInt32 target )
{
    ApplySingleQubitMatrix( target, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, -1.0, 0.0 );
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyS( UInt32 target )
{
    ApplySingleQubitMatrix( target, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0 );
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyT( UInt32 target )
{
    const Float64 s = 0.70710678118654752440;
    ApplySingleQubitMatrix( target, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, s, s );
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyRx( UInt32 target, Float64 thetaRad )
{
    const Float64 c = cos( 0.5 * thetaRad );
    const Float64 s = sin( 0.5 * thetaRad );
    ApplySingleQubitMatrix( target, c, 0.0, 0.0, -s, 0.0, -s, c, 0.0 );
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyRy( UInt32 target, Float64 thetaRad )
{
    const Float64 c = cos( 0.5 * thetaRad );
    const Float64 s = sin( 0.5 * thetaRad );
    ApplySingleQubitMatrix( target, c, 0.0, -s, 0.0, s, 0.0, c, 0.0 );
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyRz( UInt32 target, Float64 thetaRad )
{
    const Float64 c = cos( 0.5 * thetaRad );
    const Float64 s = sin( 0.5 * thetaRad );
    ApplySingleQubitMatrix( target, c, -s, 0.0, 0.0, 0.0, 0.0, c, s );
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyPhase( UInt32 target, Float64 phiRad )
{
    ApplySingleQubitMatrix( target, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, cos( phiRad ), sin( phiRad ) );
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyCNOT( UInt32 control, UInt32 target )
{
    if ( control >= m_numQubits || target >= m_numQubits || control == target )
        return;

    const UInt32 cMask = ( 1U << control );
    const UInt32 tMask = ( 1U << target );
    for ( UInt32 idx = 0U; idx < m_stateCount; ++idx )
    {
        if ( ( idx & cMask ) != 0U && ( idx & tMask ) == 0U )
        {
            const UInt32 idx1 = idx | tMask;
            const Float64 tmpRe = m_re[ idx ];
            const Float64 tmpIm = m_im[ idx ];
            m_re[ idx ] = m_re[ idx1 ];
            m_im[ idx ] = m_im[ idx1 ];
            m_re[ idx1 ] = tmpRe;
            m_im[ idx1 ] = tmpIm;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyCZ( UInt32 control, UInt32 target )
{
    if ( control >= m_numQubits || target >= m_numQubits || control == target )
        return;

    const UInt32 mask = ( 1U << control ) | ( 1U << target );
    for ( UInt32 idx = 0U; idx < m_stateCount; ++idx )
    {
        if ( ( idx & mask ) == mask )
        {
            m_re[ idx ] = -m_re[ idx ];
            m_im[ idx ] = -m_im[ idx ];
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplySWAP( UInt32 q1, UInt32 q2 )
{
    if ( q1 >= m_numQubits || q2 >= m_numQubits || q1 == q2 )
        return;

    const UInt32 m1 = ( 1U << q1 );
    const UInt32 m2 = ( 1U << q2 );
    for ( UInt32 idx = 0U; idx < m_stateCount; ++idx )
    {
        if ( ( idx & m1 ) != 0U && ( idx & m2 ) == 0U )
        {
            const UInt32 idxSwap = ( idx ^ m1 ) | m2;
            const Float64 tmpRe = m_re[ idx ];
            const Float64 tmpIm = m_im[ idx ];
            m_re[ idx ] = m_re[ idxSwap ];
            m_im[ idx ] = m_im[ idxSwap ];
            m_re[ idxSwap ] = tmpRe;
            m_im[ idxSwap ] = tmpIm;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyCPhase( UInt32 control, UInt32 target, Float64 phiRad )
{
    if ( control >= m_numQubits || target >= m_numQubits || control == target )
        return;

    const Float64 c = cos( phiRad );
    const Float64 s = sin( phiRad );
    const UInt32 mask = ( 1U << control ) | ( 1U << target );
    for ( UInt32 idx = 0U; idx < m_stateCount; ++idx )
    {
        if ( ( idx & mask ) == mask )
        {
            const Float64 r = m_re[ idx ];
            const Float64 im = m_im[ idx ];
            m_re[ idx ] = c * r - s * im;
            m_im[ idx ] = s * r + c * im;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyToffoli( UInt32 control1, UInt32 control2, UInt32 target )
{
    if ( control1 >= m_numQubits || control2 >= m_numQubits || target >= m_numQubits )
        return;
    if ( control1 == control2 || control1 == target || control2 == target )
        return;

    const UInt32 cMask = ( 1U << control1 ) | ( 1U << control2 );
    const UInt32 tMask = ( 1U << target );
    for ( UInt32 idx = 0U; idx < m_stateCount; ++idx )
    {
        if ( ( idx & cMask ) == cMask && ( idx & tMask ) == 0U )
        {
            const UInt32 idx1 = idx | tMask;
            const Float64 tmpRe = m_re[ idx ];
            const Float64 tmpIm = m_im[ idx ];
            m_re[ idx ] = m_re[ idx1 ];
            m_im[ idx ] = m_im[ idx1 ];
            m_re[ idx1 ] = tmpRe;
            m_im[ idx1 ] = tmpIm;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyQFT( void )
{
    for ( Int32 j = static_cast< Int32 >( m_numQubits ) - 1; j >= 0; --j )
    {
        const UInt32 ju = static_cast< UInt32 >( j );
        ApplyH( ju );
        for ( Int32 k = j - 1; k >= 0; --k )
        {
            const UInt32 ku = static_cast< UInt32 >( k );
            const Float64 phi = CAstroConstants::Pi() / static_cast< Float64 >( 1U << ( ju - ku ) );
            ApplyCPhase( ku, ju, phi );
        }
    }
    for ( UInt32 i = 0U; i < m_numQubits / 2U; ++i )
        ApplySWAP( i, m_numQubits - 1U - i );
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ApplyInverseQFT( void )
{
    for ( UInt32 i = 0U; i < m_numQubits / 2U; ++i )
        ApplySWAP( i, m_numQubits - 1U - i );

    for ( UInt32 j = 0U; j < m_numQubits; ++j )
    {
        for ( UInt32 k = 0U; k < j; ++k )
        {
            const Float64 phi = -CAstroConstants::Pi() / static_cast< Float64 >( 1U << ( j - k ) );
            ApplyCPhase( k, j, phi );
        }
        ApplyH( j );
    }
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumCircuit::GetBasisProbability( UInt32 basisIndex ) const
{
    if ( basisIndex >= m_stateCount )
        return 0.0;
    return m_re[ basisIndex ] * m_re[ basisIndex ] + m_im[ basisIndex ] * m_im[ basisIndex ];
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumCircuit::GetQubitProbabilityOne( UInt32 qubit ) const
{
    if ( qubit >= m_numQubits )
        return 0.0;
    const UInt32 mask = ( 1U << qubit );
    Float64 p1 = 0.0;
    for ( UInt32 idx = 0U; idx < m_stateCount; ++idx )
    {
        if ( ( idx & mask ) != 0U )
            p1 += m_re[ idx ] * m_re[ idx ] + m_im[ idx ] * m_im[ idx ];
    }
    return p1;
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumCircuit::ComputeExpectationZ( UInt32 qubit ) const
{
    if ( qubit >= m_numQubits )
        return 0.0;
    const Float64 p1 = GetQubitProbabilityOne( qubit );
    return 1.0 - 2.0 * p1;
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumCircuit::ComputeNormSquared( void ) const
{
    Float64 sum = 0.0;
    for ( UInt32 idx = 0U; idx < m_stateCount; ++idx )
        sum += m_re[ idx ] * m_re[ idx ] + m_im[ idx ] * m_im[ idx ];
    return sum;
}

/*-------------------------------------------------------------------------*/

void
CQuantumCircuit::ComputeReducedDensityMatrix( UInt32 qubit, Float64& rho00, Float64& rho11, Float64& rho01Re, Float64& rho01Im ) const
{
    rho00 = 0.0; rho11 = 0.0; rho01Re = 0.0; rho01Im = 0.0;
    if ( qubit >= m_numQubits )
        return;

    const UInt32 mask = ( 1U << qubit );
    for ( UInt32 idx = 0U; idx < m_stateCount; ++idx )
    {
        if ( ( idx & mask ) != 0U )
            continue;
        const UInt32 idx1 = idx | mask;
        const Float64 aRe = m_re[ idx ];
        const Float64 aIm = m_im[ idx ];
        const Float64 bRe = m_re[ idx1 ];
        const Float64 bIm = m_im[ idx1 ];
        rho00 += aRe * aRe + aIm * aIm;
        rho11 += bRe * bRe + bIm * bIm;
        /* rho_01 = sum a * conj(b) */
        rho01Re += aRe * bRe + aIm * bIm;
        rho01Im += aIm * bRe - aRe * bIm;
    }
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumCircuit::ComputeReducedDensityPurity( UInt32 qubit ) const
{
    Float64 r00, r11, r01Re, r01Im;
    ComputeReducedDensityMatrix( qubit, r00, r11, r01Re, r01Im );
    return r00 * r00 + r11 * r11 + 2.0 * ( r01Re * r01Re + r01Im * r01Im );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumCircuit::ComputeEntanglementEntropyBits( UInt32 qubit ) const
{
    Float64 r00, r11, r01Re, r01Im;
    ComputeReducedDensityMatrix( qubit, r00, r11, r01Re, r01Im );
    /* Eigenvalues of 2x2 Hermitian density matrix */
    const Float64 diff = r00 - r11;
    const Float64 disc = sqrt( diff * diff + 4.0 * ( r01Re * r01Re + r01Im * r01Im ) );
    const Float64 lam1 = 0.5 * ( 1.0 + disc );
    const Float64 lam2 = 0.5 * ( 1.0 - disc );
    const Float64 invLn2 = 1.44269504088896340736;
    Float64 s = 0.0;
    if ( lam1 > 1e-15 ) s -= lam1 * log( lam1 ) * invLn2;
    if ( lam2 > 1e-15 ) s -= lam2 * log( lam2 ) * invLn2;
    return s;
}

/*-------------------------------------------------------------------------*/

UInt32
CQuantumCircuit::MeasureQubit( UInt32 qubit, Float64 randomUnit01 )
{
    if ( qubit >= m_numQubits )
        return 0U;

    const Float64 p1 = GetQubitProbabilityOne( qubit );
    const Float64 p0 = 1.0 - p1;
    const UInt32 outcome = ( randomUnit01 < p0 ) ? 0U : 1U;
    const Float64 pOut = ( outcome == 0U ) ? p0 : p1;
    const Float64 invNorm = ( pOut > 1e-30 ) ? ( 1.0 / sqrt( pOut ) ) : 0.0;
    const UInt32 mask = ( 1U << qubit );

    for ( UInt32 idx = 0U; idx < m_stateCount; ++idx )
    {
        const UInt32 bit = ( ( idx & mask ) != 0U ) ? 1U : 0U;
        if ( bit == outcome )
        {
            m_re[ idx ] *= invNorm;
            m_im[ idx ] *= invNorm;
        }
        else
        {
            m_re[ idx ] = 0.0;
            m_im[ idx ] = 0.0;
        }
    }
    return outcome;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */
