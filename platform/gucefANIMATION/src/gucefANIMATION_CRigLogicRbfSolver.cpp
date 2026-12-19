/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include "gucefANIMATION_CRigLogicRbfSolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float32 Pi = 3.14159265358979323846f;

/*-------------------------------------------------------------------------*/

Float32
GetArcLength( const Float32* a, const Float32* b ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 dot = a[ 0 ] * b[ 0 ] + a[ 1 ] * b[ 1 ] + a[ 2 ] * b[ 2 ] + a[ 3 ] * b[ 3 ];
    const Float32 dotSquared = dot * dot;
    if ( dotSquared > 1.0f )
        return 0.0f;
    return acosf( ( 2.0f * dotSquared ) - 1.0f );
}

/*-------------------------------------------------------------------------*/

/** The quaternion xyzw 'q' replaced by its swing about the twist axis: the component of the axis is 0, w is negative */
void
GetSwing( Float32* q, UInt32 axis ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 x = q[ 0 ];
    const Float32 y = q[ 1 ];
    const Float32 z = q[ 2 ];
    const Float32 w = q[ 3 ];
    if ( CRigLogicDefinition::RBFTWISTAXIS_X == axis )
    {
        q[ 3 ] = -sqrtf( x * x + w * w );
        q[ 2 ] = ( w * z + x * y ) / q[ 3 ];
        q[ 1 ] = ( w * y - x * z ) / q[ 3 ];
        q[ 0 ] = 0.0f;
    }
    else
    if ( CRigLogicDefinition::RBFTWISTAXIS_Y == axis )
    {
        q[ 3 ] = -sqrtf( y * y + w * w );
        q[ 2 ] = ( w * z - y * x ) / q[ 3 ];
        q[ 1 ] = 0.0f;
        q[ 0 ] = ( w * x + y * z ) / q[ 3 ];
    }
    else
    {
        q[ 3 ] = -sqrtf( z * z + w * w );
        q[ 2 ] = 0.0f;
        q[ 1 ] = ( w * y + z * x ) / q[ 3 ];
        q[ 0 ] = ( w * x - z * y ) / q[ 3 ];
    }
}

/*-------------------------------------------------------------------------*/

/** The quaternion 'q' replaced by the unwound twist angle in radians about the axis in slot 0, 0 in the other slots */
void
GetTwistAngleForm( Float32* q, UInt32 axis ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 twistIndex = axis;
    q[ ( twistIndex + 1 ) % 3 ] = 0.0f;
    q[ ( twistIndex + 2 ) % 3 ] = 0.0f;
    const Float32 magnitude = sqrtf( q[ twistIndex ] * q[ twistIndex ] + q[ 3 ] * q[ 3 ] );
    if ( 0.0f == magnitude )
    {
        // a half turn about an axis across the twist axis has no twist
        q[ twistIndex ] = 0.0f;
        q[ 3 ] = 1.0f;
    }
    else
    {
        q[ twistIndex ] /= magnitude;
        q[ 3 ] /= magnitude;
    }
    Float32 angle = 2.0f * atan2f( q[ 0 ] + q[ 1 ] + q[ 2 ], q[ 3 ] );
    if ( angle > Pi )
        angle -= 2.0f * Pi;
    else
    if ( angle < -Pi )
        angle += 2.0f * Pi;
    q[ 0 ] = angle;
    q[ 1 ] = 0.0f;
    q[ 2 ] = 0.0f;
    q[ 3 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

/** The inverse of the square matrix by LU decomposition with implicit scaling and partial pivoting; false for a matrix with an all zero row */
bool
Invert( GUCEF::vector< GUCEF::vector< Float32 > >& m )
{GUCEF_TRACE;

    const size_t n = m.size();
    GUCEF::vector< size_t > permute( n, 0 );
    GUCEF::vector< Float32 > scale( n, 0.0f );
    for ( size_t i=0; i<n; ++i )
    {
        Float32 rowMax = 0.0f;
        for ( size_t j=0; j<n; ++j )
            rowMax = fabsf( m[ i ][ j ] ) > rowMax ? fabsf( m[ i ][ j ] ) : rowMax;
        if ( 0.0f == rowMax )
            return false;
        scale[ i ] = 1.0f / rowMax;
    }
    for ( size_t j=0; j<n; ++j )
    {
        for ( size_t i=0; i<j; ++i )
        {
            Float32 sum = m[ i ][ j ];
            for ( size_t k=0; k<i; ++k )
                sum -= m[ i ][ k ] * m[ k ][ j ];
            m[ i ][ j ] = sum;
        }
        size_t best = 0;
        Float32 columnMax = 0.0f;
        for ( size_t i=j; i<n; ++i )
        {
            Float32 sum = m[ i ][ j ];
            for ( size_t k=0; k<j; ++k )
                sum -= m[ i ][ k ] * m[ k ][ j ];
            m[ i ][ j ] = sum;
            const Float32 candidate = scale[ i ] * fabsf( sum );
            if ( candidate >= columnMax )
            {
                columnMax = candidate;
                best = i;
            }
        }
        if ( j != best )
        {
            for ( size_t k=0; k<n; ++k )
            {
                const Float32 swap = m[ best ][ k ];
                m[ best ][ k ] = m[ j ][ k ];
                m[ j ][ k ] = swap;
            }
            scale[ best ] = scale[ j ];
        }
        permute[ j ] = best;
        if ( 0.0f == m[ j ][ j ] )
            m[ j ][ j ] = 1.0e-20f;
        if ( j != n - 1 )
        {
            const Float32 inverse = 1.0f / m[ j ][ j ];
            for ( size_t i=j+1; i<n; ++i )
                m[ i ][ j ] *= inverse;
        }
    }

    GUCEF::vector< GUCEF::vector< Float32 > > result( n, GUCEF::vector< Float32 >( n, 0.0f ) );
    GUCEF::vector< Float32 > b( n, 0.0f );
    for ( size_t column=0; column<n; ++column )
    {
        b.assign( n, 0.0f );
        b[ column ] = 1.0f;
        size_t firstNonZero = 0;
        for ( size_t i=0; i<n; ++i )
        {
            const size_t ip = permute[ i ];
            Float32 sum = b[ ip ];
            b[ ip ] = b[ i ];
            if ( 0 != firstNonZero )
            {
                for ( size_t j=firstNonZero-1; j<i; ++j )
                    sum -= m[ i ][ j ] * b[ j ];
            }
            else
            if ( 0.0f != sum )
                firstNonZero = i + 1;
            b[ i ] = sum;
        }
        for ( size_t back=n; back>0; --back )
        {
            const size_t i = back - 1;
            Float32 sum = b[ i ];
            for ( size_t j=i+1; j<n; ++j )
                sum -= m[ i ][ j ] * b[ j ];
            b[ i ] = sum / m[ i ][ i ];
        }
        for ( size_t i=0; i<n; ++i )
            result[ i ][ column ] = b[ i ];
    }
    m = result;
    return true;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigLogicRbfSolver::CRigLogicRbfSolver( void )
    : m_inputCount( 0 )
    , m_distanceMethod( CRigLogicDefinition::RBFDISTANCE_EUCLIDEAN )
    , m_functionType( CRigLogicDefinition::RBFFUNCTION_GAUSSIAN )
    , m_normalizeMethod( CRigLogicDefinition::RBFNORMALIZE_ONLYABOVEONE )
    , m_twistAxis( CRigLogicDefinition::RBFTWISTAXIS_X )
    , m_solverType( CRigLogicDefinition::RBFSOLVER_ADDITIVE )
    , m_radius( 1.0f )
    , m_weightThreshold( 0.0f )
    , m_targets()
    , m_distanceTargets()
    , m_scales()
    , m_coefficients()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicRbfSolver::Setup( const CRigLogicDefinition::SRbfSolver& definition, const TFloat32Vector& poseScales, CORE::CString& problem )
{GUCEF_TRACE;

    const size_t inputCount = definition.rawControlIndices.size();
    const size_t targetCount = definition.poseIndices.size();
    if ( definition.targetValues.size() != inputCount * targetCount )
    {
        problem = "the solver '" + definition.name + "' holds " + CORE::UInt64ToString( definition.targetValues.size() ) + " target values for " + CORE::UInt64ToString( targetCount ) + " targets of " + CORE::UInt64ToString( inputCount ) + " inputs";
        return false;
    }
    if ( poseScales.size() != targetCount )
    {
        problem = "the solver '" + definition.name + "' has no scale for each of its targets";
        return false;
    }
    if ( definition.solverType > CRigLogicDefinition::RBFSOLVER_INTERPOLATIVE || definition.distanceMethod > CRigLogicDefinition::RBFDISTANCE_TWISTANGLE ||
         definition.functionType > CRigLogicDefinition::RBFFUNCTION_QUINTIC || definition.normalizeMethod > CRigLogicDefinition::RBFNORMALIZE_ALWAYS ||
         definition.twistAxis > CRigLogicDefinition::RBFTWISTAXIS_Z )
    {
        problem = "the solver '" + definition.name + "' has a solver type, distance method, function type, normalize method or twist axis that is not defined";
        return false;
    }
    if ( definition.distanceMethod != CRigLogicDefinition::RBFDISTANCE_EUCLIDEAN && 0 != inputCount % 4 )
    {
        problem = "the solver '" + definition.name + "' reads quaternions but has " + CORE::UInt64ToString( inputCount ) + " inputs, which is not a multiple of 4";
        return false;
    }
    if ( !definition.automaticRadius && !( definition.radius > 0.0f ) )
    {
        problem = "the solver '" + definition.name + "' has a radius that is not above 0";
        return false;
    }
    if ( definition.automaticRadius && targetCount < 2 )
    {
        problem = "the solver '" + definition.name + "' has an automatic radius but fewer than two targets";
        return false;
    }

    m_inputCount = (UInt32) inputCount;
    m_distanceMethod = definition.distanceMethod;
    m_functionType = definition.functionType;
    m_normalizeMethod = definition.normalizeMethod;
    m_twistAxis = definition.twistAxis;
    m_solverType = definition.solverType;
    m_radius = definition.radius;
    m_weightThreshold = definition.weightThreshold;
    m_scales = poseScales;
    m_distanceTargets.clear();
    m_coefficients.clear();

    // the target rows in the form of the converted input
    m_targets.assign( targetCount, TFloat32Vector( inputCount, 0.0f ) );
    for ( size_t t=0; t<targetCount; ++t )
    {
        for ( size_t i=0; i<inputCount; ++i )
            m_targets[ t ][ i ] = definition.targetValues[ t * inputCount + i ];
        if ( CRigLogicDefinition::RBFDISTANCE_SWINGANGLE == m_distanceMethod )
            for ( size_t q=0; q<inputCount/4; ++q )
                GetSwing( &m_targets[ t ][ q * 4 ], m_twistAxis );
        else
        if ( CRigLogicDefinition::RBFDISTANCE_TWISTANGLE == m_distanceMethod )
        {
            // the twist of each quaternion: the other two vector slots dropped, then renormalised
            for ( size_t q=0; q<inputCount/4; ++q )
            {
                Float32* quaternion = &m_targets[ t ][ q * 4 ];
                const UInt32 other0 = ( m_twistAxis + 1 ) % 3;
                const UInt32 other1 = ( m_twistAxis + 2 ) % 3;
                quaternion[ other0 ] = 0.0f;
                quaternion[ other1 ] = 0.0f;
            }
        }
    }
    if ( CRigLogicDefinition::RBFDISTANCE_TWISTANGLE == m_distanceMethod )
    {
        m_distanceTargets = m_targets;
        for ( size_t t=0; t<targetCount; ++t )
            for ( size_t q=0; q<inputCount/4; ++q )
                GetTwistAngleForm( &m_distanceTargets[ t ][ q * 4 ], m_twistAxis );
    }
    const TMatrix& distanceTargets = CRigLogicDefinition::RBFDISTANCE_TWISTANGLE == m_distanceMethod ? m_distanceTargets : m_targets;

    if ( definition.automaticRadius )
    {
        TFloat32Vector distances( targetCount, 0.0f );
        Float32 sum = 0.0f;
        for ( size_t i=0; i<targetCount; ++i )
        {
            GetDistances( distanceTargets, &distanceTargets[ i ][ 0 ], (UInt32) i + 1, &distances[ 0 ] );
            for ( size_t j=i+1; j<targetCount; ++j )
                sum += distances[ j ];
        }
        m_radius = sum / ( (Float32) targetCount * (Float32) ( targetCount - 1 ) / 2.0f );
        if ( !( m_radius > 0.0f ) )
        {
            problem = "the solver '" + definition.name + "' has targets that all lie at one place: its automatic radius is 0";
            return false;
        }
    }

    if ( CRigLogicDefinition::RBFSOLVER_INTERPOLATIVE == m_solverType )
    {
        m_coefficients.assign( targetCount, TFloat32Vector( targetCount, 0.0f ) );
        TFloat32Vector distances( targetCount, 0.0f );
        for ( size_t i=0; i<targetCount; ++i )
        {
            GetDistances( distanceTargets, &distanceTargets[ i ][ 0 ], (UInt32) i, &distances[ 0 ] );
            for ( size_t j=i; j<targetCount; ++j )
            {
                m_coefficients[ i ][ j ] = GetKernel( distances[ j ] );
                m_coefficients[ j ][ i ] = m_coefficients[ i ][ j ];
            }
        }
        if ( !Invert( m_coefficients ) )
        {
            problem = "the interpolation matrix of the solver '" + definition.name + "' has a row of zeros";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicRbfSolver::ConvertInput( Float32* input ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( CRigLogicDefinition::RBFDISTANCE_SWINGANGLE == m_distanceMethod )
    {
        for ( UInt32 q=0; q<m_inputCount/4; ++q )
            GetSwing( input + q * 4, m_twistAxis );
    }
    else
    if ( CRigLogicDefinition::RBFDISTANCE_TWISTANGLE == m_distanceMethod )
    {
        for ( UInt32 q=0; q<m_inputCount/4; ++q )
            GetTwistAngleForm( input + q * 4, m_twistAxis );
    }
}

/*-------------------------------------------------------------------------*/

void
CRigLogicRbfSolver::GetDistances( const TMatrix& targets, const Float32* input, UInt32 first, Float32* distances ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t t=first; t<targets.size(); ++t )
    {
        const Float32* target = &targets[ t ][ 0 ];
        Float32 sum = 0.0f;
        if ( CRigLogicDefinition::RBFDISTANCE_EUCLIDEAN == m_distanceMethod )
        {
            for ( UInt32 i=0; i<m_inputCount; ++i )
                sum += ( target[ i ] - input[ i ] ) * ( target[ i ] - input[ i ] );
        }
        else
        if ( CRigLogicDefinition::RBFDISTANCE_TWISTANGLE == m_distanceMethod )
        {
            for ( UInt32 q=0; q<m_inputCount/4; ++q )
                sum += ( target[ q * 4 ] - input[ q * 4 ] ) * ( target[ q * 4 ] - input[ q * 4 ] );
        }
        else
        {
            for ( UInt32 q=0; q<m_inputCount/4; ++q )
            {
                const Float32 arc = GetArcLength( target + q * 4, input + q * 4 );
                sum += arc * arc;
            }
        }
        distances[ t ] = sqrtf( sum );
    }
}

/*-------------------------------------------------------------------------*/

Float32
CRigLogicRbfSolver::GetKernel( Float32 distance ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    switch ( m_functionType )
    {
        case CRigLogicDefinition::RBFFUNCTION_GAUSSIAN : return expf( -distance / ( m_radius * m_radius ) );
        case CRigLogicDefinition::RBFFUNCTION_EXPONENTIAL : return expf( -2.0f * distance / m_radius );
        case CRigLogicDefinition::RBFFUNCTION_LINEAR :
        {
            const Float32 value = 1.0f - ( distance / m_radius );
            return value > 0.0f ? value : 0.0f;
        }
        case CRigLogicDefinition::RBFFUNCTION_CUBIC :
        {
            const Float32 x = distance / m_radius;
            const Float32 value = 1.0f - x * x * x;
            return value > 0.0f ? value : 0.0f;
        }
        default :
        {
            const Float32 x = distance / m_radius;
            const Float32 value = 1.0f - x * x * x * x * x;
            return value > 0.0f ? value : 0.0f;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CRigLogicRbfSolver::NormalizeAndCutOff( Float32* weights ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const size_t count = m_targets.size();
    Float32 sum = 0.0f;
    for ( size_t i=0; i<count; ++i )
        sum += weights[ i ];
    Float32 ratio = 1.0f;
    if ( sum > 1.0f || CRigLogicDefinition::RBFNORMALIZE_ALWAYS == m_normalizeMethod )
        ratio = 1.0f / sum;
    for ( size_t i=0; i<count; ++i )
    {
        const Float32 weight = weights[ i ] * ratio * m_scales[ i ];
        weights[ i ] = weight > m_weightThreshold ? weight : 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

void
CRigLogicRbfSolver::Solve( Float32* input, Float32* scratch, Float32* weights ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const size_t count = m_targets.size();
    ConvertInput( input );
    const TMatrix& distanceTargets = CRigLogicDefinition::RBFDISTANCE_TWISTANGLE == m_distanceMethod ? m_distanceTargets : m_targets;
    if ( CRigLogicDefinition::RBFSOLVER_INTERPOLATIVE == m_solverType )
    {
        GetDistances( distanceTargets, input, 0, scratch );
        for ( size_t i=0; i<count; ++i )
            scratch[ i ] = GetKernel( scratch[ i ] );
        for ( size_t i=0; i<count; ++i )
        {
            Float32 weight = 0.0f;
            for ( size_t j=0; j<count; ++j )
                weight += m_coefficients[ i ][ j ] * scratch[ j ];
            weights[ i ] = weight < 0.0f ? 0.0f : ( weight > 1.0f ? 1.0f : weight );
        }
    }
    else
    {
        GetDistances( distanceTargets, input, 0, weights );
        for ( size_t i=0; i<count; ++i )
            weights[ i ] = GetKernel( weights[ i ] );
    }
    NormalizeAndCutOff( weights );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicRbfSolver::GetInputCount( void ) const
{GUCEF_TRACE;
    return m_inputCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicRbfSolver::GetTargetCount( void ) const
{GUCEF_TRACE;
    return (UInt32) m_targets.size();
}

/*-------------------------------------------------------------------------*/

Float32
CRigLogicRbfSolver::GetRadius( void ) const
{GUCEF_TRACE;
    return m_radius;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
