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
#include <float.h>

#include "gucefPHYSICS_COrbitalMechanics.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL HELPERS                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

class COrbitalHelpers
{
    public:

    static Float64 WrapTwoPi( Float64 angle )
    {
        const Float64 twoPi = CAstroConstants::TwoPi();
        angle = fmod( angle, twoPi );
        if ( angle < 0.0 )
            angle += twoPi;
        return angle;
    }

    static Float64 VecLenSq( const MATH::CTVector3D< Float64 >& v )
    {
        return v.x * v.x + v.y * v.y + v.z * v.z;
    }

    static Float64 VecLen( const MATH::CTVector3D< Float64 >& v )
    {
        return sqrt( VecLenSq( v ) );
    }

    static Float64 VecDot( const MATH::CTVector3D< Float64 >& a, const MATH::CTVector3D< Float64 >& b )
    {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    static MATH::CTVector3D< Float64 > VecCross( const MATH::CTVector3D< Float64 >& a, const MATH::CTVector3D< Float64 >& b )
    {
        return MATH::CTVector3D< Float64 >(
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x );
    }

    static Float64 ClampUnit( Float64 x )
    {
        if ( x > 1.0 ) return 1.0;
        if ( x < -1.0 ) return -1.0;
        return x;
    }

    /* Collinear Lagrange point residual f(x) = x - mu1*(x + mu2)/|x + mu2|^3 - mu2*(x - mu1)/|x - mu1|^3 */
    static Float64 CollinearLagrangeResidual( Float64 x, Float64 mu1, Float64 mu2 )
    {
        const Float64 r1 = x + mu2;
        const Float64 r2 = x - mu1;
        const Float64 d1 = fabs( r1 );
        const Float64 d2 = fabs( r2 );
        return x - mu1 * r1 / ( d1 * d1 * d1 ) - mu2 * r2 / ( d2 * d2 * d2 );
    }

    static Float64 SolveBracketedRoot( Float64 lo, Float64 hi, Float64 mu1, Float64 mu2 )
    {
        Float64 flo = CollinearLagrangeResidual( lo, mu1, mu2 );
        for ( UInt32 iter = 0U; iter < 100U; ++iter )
        {
            const Float64 mid = 0.5 * ( lo + hi );
            const Float64 fmid = CollinearLagrangeResidual( mid, mu1, mu2 );
            if ( fabs( fmid ) < 1e-14 || fabs( hi - lo ) < 1e-14 )
                return mid;
            if ( ( flo < 0.0 && fmid < 0.0 ) || ( flo > 0.0 && fmid > 0.0 ) )
            {
                lo = mid;
                flo = fmid;
            }
            else
            {
                hi = mid;
            }
        }
        return 0.5 * ( lo + hi );
    }

    static Float64 LambertY( Float64 z, Float64 r1, Float64 r2, Float64 A )
    {
        const Float64 c = COrbitalMechanics::StumpffC( z );
        const Float64 s = COrbitalMechanics::StumpffS( z );
        if ( c <= 0.0 )
            return -1.0;
        return r1 + r2 + A * ( z * s - 1.0 ) / sqrt( c );
    }

    static Float64 LambertTOF( Float64 z, Float64 r1, Float64 r2, Float64 A, Float64 sqrtMu )
    {
        const Float64 y = LambertY( z, r1, r2, A );
        if ( y < 0.0 )
            return -1.0;
        const Float64 c = COrbitalMechanics::StumpffC( z );
        const Float64 s = COrbitalMechanics::StumpffS( z );
        const Float64 x = sqrt( y / c );
        return ( x * x * x * s + A * sqrt( y ) ) / sqrtMu;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONIC / VIS-VIVA / HYPERBOLIC FLYBY                                //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeVisVivaSpeed( Float64 mu, Float64 radius, Float64 semiMajorAxis )
{
    if ( mu <= 0.0 || radius <= 0.0 )
        return 0.0;
    const Float64 invA = ( fabs( semiMajorAxis ) > 1e-30 ) ? ( 1.0 / semiMajorAxis ) : 0.0;
    const Float64 vSq = mu * ( 2.0 / radius - invA );
    return ( vSq > 0.0 ) ? sqrt( vSq ) : 0.0;
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeCircularSpeed( Float64 mu, Float64 radius )
{
    if ( mu <= 0.0 || radius <= 0.0 )
        return 0.0;
    return sqrt( mu / radius );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeEscapeSpeed( Float64 mu, Float64 radius )
{
    if ( mu <= 0.0 || radius <= 0.0 )
        return 0.0;
    return sqrt( 2.0 * mu / radius );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeOrbitalPeriod( Float64 mu, Float64 semiMajorAxis )
{
    if ( mu <= 0.0 || semiMajorAxis <= 0.0 )
        return 0.0;
    return CAstroConstants::TwoPi() * sqrt( ( semiMajorAxis * semiMajorAxis * semiMajorAxis ) / mu );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeMeanMotion( Float64 mu, Float64 semiMajorAxis )
{
    if ( mu <= 0.0 || semiMajorAxis <= 0.0 )
        return 0.0;
    return sqrt( mu / ( semiMajorAxis * semiMajorAxis * semiMajorAxis ) );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeSpecificEnergy( Float64 mu, Float64 radius, Float64 speed )
{
    if ( mu <= 0.0 || radius <= 0.0 )
        return 0.0;
    return 0.5 * speed * speed - mu / radius;
}

/*-------------------------------------------------------------------------*/

COrbitalMechanics::TVec3
COrbitalMechanics::ComputeSpecificAngularMomentum( const TVec3& pos, const TVec3& vel )
{
    return COrbitalHelpers::VecCross( pos, vel );
}

/*-------------------------------------------------------------------------*/

COrbitalMechanics::TVec3
COrbitalMechanics::ComputeEccentricityVector( const TVec3& pos, const TVec3& vel, Float64 mu )
{
    const Float64 r = COrbitalHelpers::VecLen( pos );
    if ( mu <= 0.0 || r <= 0.0 )
        return TVec3( 0.0, 0.0, 0.0 );
    const Float64 vSq = COrbitalHelpers::VecLenSq( vel );
    const Float64 rv = COrbitalHelpers::VecDot( pos, vel );
    const Float64 c1 = ( vSq - mu / r ) / mu;
    const Float64 c2 = rv / mu;
    return TVec3(
        c1 * pos.x - c2 * vel.x,
        c1 * pos.y - c2 * vel.y,
        c1 * pos.z - c2 * vel.z );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputePeriapsisRadius( Float64 a, Float64 e )
{
    return a * ( 1.0 - e );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeApoapsisRadius( Float64 a, Float64 e )
{
    if ( e >= 1.0 )
        return 0.0;
    return a * ( 1.0 + e );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeSemiLatusRectum( Float64 a, Float64 e )
{
    return a * ( 1.0 - e * e );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeFlightPathAngle( Float64 e, Float64 trueAnomalyRad )
{
    return atan2( e * sin( trueAnomalyRad ), 1.0 + e * cos( trueAnomalyRad ) );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeHyperbolicExcessSpeed( Float64 mu, Float64 semiMajorAxis )
{
    if ( mu <= 0.0 || semiMajorAxis >= 0.0 )
        return 0.0;
    return sqrt( -mu / semiMajorAxis );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeHyperbolicTurnAngle( Float64 e )
{
    if ( e <= 1.0 )
        return 0.0;
    return 2.0 * asin( 1.0 / e );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      KEPLER SOLVERS & UNIVERSAL VARIABLE PROPAGATOR                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::StumpffC( Float64 z )
{
    if ( fabs( z ) < 1e-6 )
    {
        return 0.5 - z / 24.0 + ( z * z ) / 720.0 - ( z * z * z ) / 40320.0;
    }
    if ( z > 0.0 )
    {
        const Float64 sq = sqrt( z );
        return ( 1.0 - cos( sq ) ) / z;
    }
    const Float64 sq = sqrt( -z );
    return ( cosh( sq ) - 1.0 ) / ( -z );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::StumpffS( Float64 z )
{
    if ( fabs( z ) < 1e-6 )
    {
        return ( 1.0 / 6.0 ) - z / 120.0 + ( z * z ) / 5040.0 - ( z * z * z ) / 362880.0;
    }
    if ( z > 0.0 )
    {
        const Float64 sq = sqrt( z );
        return ( sq - sin( sq ) ) / ( sq * sq * sq );
    }
    const Float64 sq = sqrt( -z );
    return ( sinh( sq ) - sq ) / ( sq * sq * sq );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::SolveKeplerElliptic( Float64 meanAnomalyRad, Float64 eccentricity )
{
    if ( eccentricity < 0.0 || eccentricity >= 1.0 )
        return 0.0;
    if ( eccentricity < 1e-14 )
        return COrbitalHelpers::WrapTwoPi( meanAnomalyRad );

    const Float64 M = COrbitalHelpers::WrapTwoPi( meanAnomalyRad );
    Float64 E = ( eccentricity < 0.8 ) ? M : CAstroConstants::Pi();
    if ( eccentricity >= 0.8 && M > CAstroConstants::Pi() )
        E = CAstroConstants::Pi();

    for ( UInt32 iter = 0U; iter < 50U; ++iter )
    {
        const Float64 sinE = sin( E );
        const Float64 cosE = cos( E );
        const Float64 f = E - eccentricity * sinE - M;
        if ( fabs( f ) < 1e-13 )
            break;
        const Float64 fp = 1.0 - eccentricity * cosE;
        const Float64 fpp = eccentricity * sinE;
        const Float64 denom = fp - 0.5 * f * fpp / fp;
        const Float64 step = ( fabs( denom ) > 1e-15 ) ? ( f / denom ) : ( f / fp );
        E -= step;
    }
    return E;
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::SolveKeplerHyperbolic( Float64 meanAnomaly, Float64 eccentricity )
{
    if ( eccentricity <= 1.0 )
        return 0.0;
    if ( fabs( meanAnomaly ) < 1e-15 )
        return 0.0;

    const Float64 signM = ( meanAnomaly < 0.0 ) ? -1.0 : 1.0;
    const Float64 absM = fabs( meanAnomaly );
    Float64 H = log( 2.0 * absM / eccentricity + 1.8 );
    if ( H < 0.0 ) H = 0.0;

    for ( UInt32 iter = 0U; iter < 80U; ++iter )
    {
        const Float64 sinhH = sinh( H );
        const Float64 coshH = cosh( H );
        const Float64 f = eccentricity * sinhH - H - absM;
        if ( fabs( f ) < 1e-13 * ( 1.0 + absM ) )
            break;
        const Float64 fp = eccentricity * coshH - 1.0;
        Float64 step = f / fp;
        if ( step > 2.0 ) step = 2.0;
        if ( step < -2.0 ) step = -2.0;
        H -= step;
    }
    return signM * H;
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::SolveKeplerParabolic( Float64 meanAnomaly )
{
    /* Barker's equation: M = D/2 + D^3/6  =>  D^3 + 3D - 6M = 0 */
    const Float64 A = 3.0 * meanAnomaly;
    const Float64 B = pow( A + sqrt( A * A + 1.0 ), 1.0 / 3.0 );
    return B - 1.0 / B;
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::TrueToEccentricAnomaly( Float64 trueAnomalyRad, Float64 eccentricity )
{
    if ( eccentricity < 1.0 )
    {
        const Float64 s = sqrt( 1.0 - eccentricity * eccentricity ) * sin( trueAnomalyRad );
        const Float64 c = eccentricity + cos( trueAnomalyRad );
        return COrbitalHelpers::WrapTwoPi( atan2( s, c ) );
    }
    if ( eccentricity > 1.0 )
    {
        const Float64 val = sqrt( ( eccentricity - 1.0 ) / ( eccentricity + 1.0 ) ) * tan( 0.5 * trueAnomalyRad );
        return 2.0 * log( ( 1.0 + val ) / ( 1.0 - val ) ) * 0.5;
    }
    return tan( 0.5 * trueAnomalyRad );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::EccentricToTrueAnomaly( Float64 eccentricAnomalyRad, Float64 eccentricity )
{
    if ( eccentricity < 1.0 )
    {
        const Float64 s = sqrt( 1.0 - eccentricity * eccentricity ) * sin( eccentricAnomalyRad );
        const Float64 c = cos( eccentricAnomalyRad ) - eccentricity;
        return COrbitalHelpers::WrapTwoPi( atan2( s, c ) );
    }
    if ( eccentricity > 1.0 )
    {
        const Float64 val = sqrt( ( eccentricity + 1.0 ) / ( eccentricity - 1.0 ) ) * tanh( 0.5 * eccentricAnomalyRad );
        return 2.0 * atan( val );
    }
    return 2.0 * atan( eccentricAnomalyRad );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::EccentricToMeanAnomaly( Float64 eccentricAnomalyRad, Float64 eccentricity )
{
    if ( eccentricity < 1.0 )
        return COrbitalHelpers::WrapTwoPi( eccentricAnomalyRad - eccentricity * sin( eccentricAnomalyRad ) );
    if ( eccentricity > 1.0 )
        return eccentricity * sinh( eccentricAnomalyRad ) - eccentricAnomalyRad;
    return 0.5 * eccentricAnomalyRad + ( eccentricAnomalyRad * eccentricAnomalyRad * eccentricAnomalyRad ) / 6.0;
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::TrueToMeanAnomaly( Float64 trueAnomalyRad, Float64 eccentricity )
{
    return EccentricToMeanAnomaly( TrueToEccentricAnomaly( trueAnomalyRad, eccentricity ), eccentricity );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::MeanToTrueAnomaly( Float64 meanAnomalyRad, Float64 eccentricity )
{
    if ( eccentricity < 1.0 )
        return EccentricToTrueAnomaly( SolveKeplerElliptic( meanAnomalyRad, eccentricity ), eccentricity );
    if ( eccentricity > 1.0 )
        return EccentricToTrueAnomaly( SolveKeplerHyperbolic( meanAnomalyRad, eccentricity ), eccentricity );
    return EccentricToTrueAnomaly( SolveKeplerParabolic( meanAnomalyRad ), eccentricity );
}

/*-------------------------------------------------------------------------*/

SOrbitalStateVector
COrbitalMechanics::PropagateKeplerUniversal( const SOrbitalStateVector& state, Float64 mu, Float64 dtSeconds )
{
    if ( mu <= 0.0 || fabs( dtSeconds ) < 1e-15 )
        return state;

    const Float64 r0 = COrbitalHelpers::VecLen( state.position );
    const Float64 v0Sq = COrbitalHelpers::VecLenSq( state.velocity );
    if ( r0 <= 1e-12 )
        return state;

    const Float64 vr0 = COrbitalHelpers::VecDot( state.position, state.velocity ) / r0;
    const Float64 sqrtMu = sqrt( mu );
    const Float64 alpha = 2.0 / r0 - v0Sq / mu; /* 1 / a */

    /* Initial guess for universal anomaly chi */
    Float64 chi = sqrtMu * fabs( alpha ) * dtSeconds;
    if ( fabs( alpha ) < 1e-12 )
        chi = sqrtMu * dtSeconds / r0;

    Float64 z = 0.0;
    Float64 c = 0.5;
    Float64 s = 1.0 / 6.0;

    for ( UInt32 iter = 0U; iter < 80U; ++iter )
    {
        const Float64 chi2 = chi * chi;
        z = alpha * chi2;
        c = StumpffC( z );
        s = StumpffS( z );

        const Float64 f = ( r0 * vr0 / sqrtMu ) * chi2 * c + ( 1.0 - alpha * r0 ) * chi2 * chi * s + r0 * chi - sqrtMu * dtSeconds;
        const Float64 df = ( r0 * vr0 / sqrtMu ) * chi * ( 1.0 - z * s ) + ( 1.0 - alpha * r0 ) * chi2 * c + r0;

        if ( fabs( df ) < 1e-15 )
            break;

        Float64 ratio = f / df;
        if ( fabs( ratio ) > fabs( chi ) + r0 )
        {
            const Float64 signR = ( ratio < 0.0 ) ? -1.0 : 1.0;
            ratio = signR * ( fabs( chi ) + r0 ) * 0.5;
        }
        chi -= ratio;
        if ( fabs( ratio ) < 1e-12 * ( 1.0 + fabs( chi ) ) )
            break;
    }

    const Float64 chi2 = chi * chi;
    z = alpha * chi2;
    c = StumpffC( z );
    s = StumpffS( z );

    const Float64 f = 1.0 - ( chi2 / r0 ) * c;
    const Float64 g = dtSeconds - ( 1.0 / sqrtMu ) * chi2 * chi * s;

    const TVec3 rVec(
        f * state.position.x + g * state.velocity.x,
        f * state.position.y + g * state.velocity.y,
        f * state.position.z + g * state.velocity.z );

    const Float64 r = COrbitalHelpers::VecLen( rVec );
    if ( r <= 1e-12 )
        return state;

    const Float64 fdot = ( sqrtMu / ( r * r0 ) ) * ( z * s - 1.0 ) * chi;
    const Float64 gdot = 1.0 - ( chi2 / r ) * c;

    const TVec3 vVec(
        fdot * state.position.x + gdot * state.velocity.x,
        fdot * state.position.y + gdot * state.velocity.y,
        fdot * state.position.z + gdot * state.velocity.z );

    return SOrbitalStateVector( rVec, vVec );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      ELEMENTS <-> STATE VECTOR                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

SOrbitalElements
COrbitalMechanics::StateVectorToElements( const SOrbitalStateVector& state, Float64 mu )
{
    SOrbitalElements el;
    el.mu = mu;

    const Float64 r = COrbitalHelpers::VecLen( state.position );
    const Float64 vSq = COrbitalHelpers::VecLenSq( state.velocity );
    if ( mu <= 0.0 || r <= 1e-12 )
        return el;

    const TVec3 hVec = COrbitalHelpers::VecCross( state.position, state.velocity );
    const Float64 h = COrbitalHelpers::VecLen( hVec );
    if ( h <= 1e-12 )
        return el;

    const TVec3 nVec( -hVec.y, hVec.x, 0.0 );
    const Float64 n = COrbitalHelpers::VecLen( nVec );

    const TVec3 eVec = ComputeEccentricityVector( state.position, state.velocity, mu );
    const Float64 e = COrbitalHelpers::VecLen( eVec );

    const Float64 energy = 0.5 * vSq - mu / r;
    const Float64 a = ( fabs( energy ) > 1e-15 ) ? ( -mu / ( 2.0 * energy ) ) : 0.0;

    const Float64 inc = acos( COrbitalHelpers::ClampUnit( hVec.z / h ) );

    Float64 raan = 0.0;
    if ( n > 1e-12 )
    {
        raan = acos( COrbitalHelpers::ClampUnit( nVec.x / n ) );
        if ( nVec.y < 0.0 )
            raan = CAstroConstants::TwoPi() - raan;
    }

    Float64 argP = 0.0;
    if ( n > 1e-12 && e > 1e-11 )
    {
        argP = acos( COrbitalHelpers::ClampUnit( COrbitalHelpers::VecDot( nVec, eVec ) / ( n * e ) ) );
        if ( eVec.z < 0.0 )
            argP = CAstroConstants::TwoPi() - argP;
    }
    else if ( e > 1e-11 )
    {
        argP = COrbitalHelpers::WrapTwoPi( atan2( eVec.y, eVec.x ) );
    }

    Float64 nu = 0.0;
    if ( e > 1e-11 )
    {
        nu = acos( COrbitalHelpers::ClampUnit( COrbitalHelpers::VecDot( eVec, state.position ) / ( e * r ) ) );
        if ( COrbitalHelpers::VecDot( state.position, state.velocity ) < 0.0 )
            nu = CAstroConstants::TwoPi() - nu;
    }
    else if ( n > 1e-12 )
    {
        nu = acos( COrbitalHelpers::ClampUnit( COrbitalHelpers::VecDot( nVec, state.position ) / ( n * r ) ) );
        if ( state.position.z < 0.0 )
            nu = CAstroConstants::TwoPi() - nu;
    }
    else
    {
        nu = COrbitalHelpers::WrapTwoPi( atan2( state.position.y, state.position.x ) );
    }

    el.semiMajorAxis = a;
    el.eccentricity = e;
    el.inclination = inc;
    el.raan = raan;
    el.argOfPeriapsis = argP;
    el.trueAnomaly = nu;
    return el;
}

/*-------------------------------------------------------------------------*/

SOrbitalStateVector
COrbitalMechanics::ElementsToStateVector( const SOrbitalElements& elements )
{
    SOrbitalStateVector state;
    if ( elements.mu <= 0.0 )
        return state;

    const Float64 e = elements.eccentricity;
    const Float64 p = elements.semiMajorAxis * ( 1.0 - e * e );
    if ( p <= 1e-12 )
        return state;

    const Float64 cosNu = cos( elements.trueAnomaly );
    const Float64 sinNu = sin( elements.trueAnomaly );
    const Float64 denom = 1.0 + e * cosNu;
    if ( denom <= 1e-12 )
        return state;

    const Float64 r = p / denom;
    const Float64 rp = r * cosNu;
    const Float64 rq = r * sinNu;

    const Float64 velScale = sqrt( elements.mu / p );
    const Float64 vp = -velScale * sinNu;
    const Float64 vq = velScale * ( e + cosNu );

    const Float64 cO = cos( elements.raan );
    const Float64 sO = sin( elements.raan );
    const Float64 cW = cos( elements.argOfPeriapsis );
    const Float64 sW = sin( elements.argOfPeriapsis );
    const Float64 cI = cos( elements.inclination );
    const Float64 sI = sin( elements.inclination );

    const Float64 px = cO * cW - sO * sW * cI;
    const Float64 py = sO * cW + cO * sW * cI;
    const Float64 pz = sW * sI;

    const Float64 qx = -cO * sW - sO * cW * cI;
    const Float64 qy = -sO * sW + cO * cW * cI;
    const Float64 qz = cW * sI;

    state.position = TVec3( px * rp + qx * rq, py * rp + qy * rq, pz * rp + qz * rq );
    state.velocity = TVec3( px * vp + qx * vq, py * vp + qy * vq, pz * vp + qz * vq );
    return state;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TRANSFERS & MANEUVERS                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

SHohmannTransferResult
COrbitalMechanics::ComputeHohmannTransfer( Float64 mu, Float64 r1, Float64 r2 )
{
    SHohmannTransferResult res;
    if ( mu <= 0.0 || r1 <= 0.0 || r2 <= 0.0 )
        return res;

    const Float64 aT = 0.5 * ( r1 + r2 );
    const Float64 v1 = sqrt( mu / r1 );
    const Float64 v2 = sqrt( mu / r2 );
    const Float64 vt1 = ComputeVisVivaSpeed( mu, r1, aT );
    const Float64 vt2 = ComputeVisVivaSpeed( mu, r2, aT );

    res.dv1 = vt1 - v1;
    res.dv2 = v2 - vt2;
    res.totalDv = fabs( res.dv1 ) + fabs( res.dv2 );
    res.transferSemiMajorAxis = aT;
    res.transferTimeS = CAstroConstants::Pi() * sqrt( ( aT * aT * aT ) / mu );

    const Float64 n2 = ComputeMeanMotion( mu, r2 );
    res.requiredPhaseAngleRad = CAstroConstants::Pi() - n2 * res.transferTimeS;
    res.valid = true;
    return res;
}

/*-------------------------------------------------------------------------*/

SBiEllipticTransferResult
COrbitalMechanics::ComputeBiEllipticTransfer( Float64 mu, Float64 r1, Float64 r2, Float64 rIntermediate )
{
    SBiEllipticTransferResult res;
    if ( mu <= 0.0 || r1 <= 0.0 || r2 <= 0.0 || rIntermediate <= 0.0 )
        return res;

    const Float64 a1 = 0.5 * ( r1 + rIntermediate );
    const Float64 a2 = 0.5 * ( rIntermediate + r2 );

    const Float64 v1 = sqrt( mu / r1 );
    const Float64 v2 = sqrt( mu / r2 );
    const Float64 vt1p = ComputeVisVivaSpeed( mu, r1, a1 );
    const Float64 vt1a = ComputeVisVivaSpeed( mu, rIntermediate, a1 );
    const Float64 vt2a = ComputeVisVivaSpeed( mu, rIntermediate, a2 );
    const Float64 vt2p = ComputeVisVivaSpeed( mu, r2, a2 );

    res.dv1 = vt1p - v1;
    res.dv2 = vt2a - vt1a;
    res.dv3 = v2 - vt2p;
    res.totalDv = fabs( res.dv1 ) + fabs( res.dv2 ) + fabs( res.dv3 );
    res.transferTimeS = CAstroConstants::Pi() * ( sqrt( ( a1 * a1 * a1 ) / mu ) + sqrt( ( a2 * a2 * a2 ) / mu ) );
    res.valid = true;
    return res;
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputePlaneChangeDeltaV( Float64 speed, Float64 deltaInclinationRad )
{
    return 2.0 * fabs( speed ) * fabs( sin( 0.5 * deltaInclinationRad ) );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeCombinedBurnDeltaV( Float64 v1, Float64 v2, Float64 deltaInclinationRad )
{
    const Float64 dvSq = v1 * v1 + v2 * v2 - 2.0 * v1 * v2 * cos( deltaInclinationRad );
    return ( dvSq > 0.0 ) ? sqrt( dvSq ) : 0.0;
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputePhasingDeltaV( Float64 mu, Float64 radius, Float64 phaseAngleRad, UInt32 revolutions )
{
    if ( mu <= 0.0 || radius <= 0.0 || revolutions == 0U )
        return 0.0;

    const Float64 t0 = ComputeOrbitalPeriod( mu, radius );
    const Float64 tPhase = t0 * ( 1.0 + phaseAngleRad / ( CAstroConstants::TwoPi() * static_cast< Float64 >( revolutions ) ) );
    if ( tPhase <= 0.0 )
        return 0.0;

    const Float64 aPhase = pow( mu * ( tPhase / CAstroConstants::TwoPi() ) * ( tPhase / CAstroConstants::TwoPi() ), 1.0 / 3.0 );
    const Float64 v0 = ComputeCircularSpeed( mu, radius );
    const Float64 vp = ComputeVisVivaSpeed( mu, radius, aPhase );
    return 2.0 * fabs( vp - v0 );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeSynodicPeriod( Float64 period1, Float64 period2 )
{
    if ( period1 <= 0.0 || period2 <= 0.0 )
        return 0.0;
    const Float64 diff = fabs( 1.0 / period1 - 1.0 / period2 );
    if ( diff <= 1e-18 )
        return 0.0;
    return 1.0 / diff;
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeOberthFinalVInfinity( Float64 mu, Float64 periapsisRadius, Float64 approachVInfinity, Float64 burnDeltaV )
{
    if ( mu <= 0.0 || periapsisRadius <= 0.0 )
        return 0.0;
    const Float64 vEscSq = 2.0 * mu / periapsisRadius;
    const Float64 vp = sqrt( approachVInfinity * approachVInfinity + vEscSq );
    const Float64 vpAfter = vp + burnDeltaV;
    const Float64 vInfSq = vpAfter * vpAfter - vEscSq;
    return ( vInfSq > 0.0 ) ? sqrt( vInfSq ) : 0.0;
}

/*-------------------------------------------------------------------------*/

SLambertSolution
COrbitalMechanics::SolveLambert( const TVec3& r1Vec, const TVec3& r2Vec, Float64 dtSeconds, Float64 mu, bool prograde )
{
    SLambertSolution sol;
    const Float64 r1 = COrbitalHelpers::VecLen( r1Vec );
    const Float64 r2 = COrbitalHelpers::VecLen( r2Vec );
    if ( mu <= 0.0 || dtSeconds <= 0.0 || r1 <= 1e-12 || r2 <= 1e-12 )
        return sol;

    const TVec3 cross = COrbitalHelpers::VecCross( r1Vec, r2Vec );
    const Float64 cosDnu = COrbitalHelpers::ClampUnit( COrbitalHelpers::VecDot( r1Vec, r2Vec ) / ( r1 * r2 ) );
    Float64 dnu = acos( cosDnu );

    if ( prograde )
    {
        if ( cross.z < 0.0 )
            dnu = CAstroConstants::TwoPi() - dnu;
    }
    else
    {
        if ( cross.z >= 0.0 )
            dnu = CAstroConstants::TwoPi() - dnu;
    }

    const Float64 sinDnu = sin( dnu );
    if ( fabs( sinDnu ) < 1e-12 )
        return sol;

    const Float64 A = sinDnu * sqrt( r1 * r2 / ( 1.0 - cosDnu ) );
    if ( fabs( A ) < 1e-12 )
        return sol;

    const Float64 sqrtMu = sqrt( mu );
    const Float64 fourPiSq = CAstroConstants::TwoPi() * CAstroConstants::TwoPi();

    /* Establish safe bracket [zLow, zHigh] where y(z) > 0 and TOF spans dtSeconds */
    Float64 zLow = -4.0 * CAstroConstants::Pi() * CAstroConstants::Pi();
    Float64 zHigh = fourPiSq - 1e-5;

    if ( A < 0.0 )
    {
        /* For long-way transfers, find lower bound where y(z) crosses 0 */
        Float64 testZ = 0.0;
        while ( testZ > -50.0 && COrbitalHelpers::LambertY( testZ, r1, r2, A ) <= 0.0 )
        {
            testZ += 0.1;
            if ( testZ >= zHigh )
                break;
        }
        zLow = testZ;
    }

    /* Expand zLow downward for hyperbolic transfers if needed */
    while ( COrbitalHelpers::LambertTOF( zLow, r1, r2, A, sqrtMu ) > dtSeconds && zLow > -1e4 )
    {
        zLow *= 2.0;
    }

    /* Advance zLow upward if y(zLow) < 0 */
    if ( COrbitalHelpers::LambertY( zLow, r1, r2, A ) <= 0.0 )
    {
        Float64 a = zLow;
        Float64 b = 0.0;
        for ( UInt32 k = 0U; k < 60U; ++k )
        {
            const Float64 m = 0.5 * ( a + b );
            if ( COrbitalHelpers::LambertY( m, r1, r2, A ) > 0.0 )
                b = m;
            else
                a = m;
        }
        zLow = b + 1e-9;
    }

    /* Verify upper bracket TOF >= dtSeconds */
    if ( COrbitalHelpers::LambertTOF( zHigh, r1, r2, A, sqrtMu ) < dtSeconds )
    {
        zHigh = fourPiSq - 1e-8;
    }

    Float64 z = 0.5 * ( zLow + zHigh );
    bool converged = false;
    UInt32 iter = 0U;

    for ( iter = 0U; iter < 100U; ++iter )
    {
        const Float64 t = COrbitalHelpers::LambertTOF( z, r1, r2, A, sqrtMu );
        const Float64 err = t - dtSeconds;
        if ( fabs( err ) < 1e-9 * ( 1.0 + dtSeconds ) )
        {
            converged = true;
            break;
        }

        if ( t < 0.0 || err < 0.0 )
            zLow = z;
        else
            zHigh = z;

        /* Secant / finite-difference derivative with strict bisection fallback */
        const Float64 eps = ( fabs( z ) > 1.0 ) ? ( 1e-6 * fabs( z ) ) : 1e-6;
        const Float64 t2 = COrbitalHelpers::LambertTOF( z + eps, r1, r2, A, sqrtMu );
        Float64 zNext = 0.5 * ( zLow + zHigh );
        if ( t2 > 0.0 && t > 0.0 )
        {
            const Float64 dtDz = ( t2 - t ) / eps;
            if ( fabs( dtDz ) > 1e-12 )
            {
                const Float64 cand = z - err / dtDz;
                if ( cand > zLow && cand < zHigh )
                    zNext = cand;
            }
        }
        z = zNext;
        if ( fabs( zHigh - zLow ) < 1e-13 )
        {
            converged = ( fabs( err ) < 1e-6 * ( 1.0 + dtSeconds ) );
            break;
        }
    }

    sol.iterations = iter;
    if ( !converged )
        return sol;

    const Float64 y = COrbitalHelpers::LambertY( z, r1, r2, A );
    if ( y <= 0.0 )
        return sol;

    const Float64 f = 1.0 - y / r1;
    const Float64 g = A * sqrt( y / mu );
    const Float64 gdot = 1.0 - y / r2;
    if ( fabs( g ) < 1e-15 )
        return sol;

    sol.v1 = TVec3(
        ( r2Vec.x - f * r1Vec.x ) / g,
        ( r2Vec.y - f * r1Vec.y ) / g,
        ( r2Vec.z - f * r1Vec.z ) / g );
    sol.v2 = TVec3(
        ( gdot * r2Vec.x - r1Vec.x ) / g,
        ( gdot * r2Vec.y - r1Vec.y ) / g,
        ( gdot * r2Vec.z - r1Vec.z ) / g );
    sol.converged = true;
    return sol;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      PERTURBATIONS, THREE-BODY & RENDEZVOUS                             //
//                                                                         //
//-------------------------------------------------------------------------*/

COrbitalMechanics::TVec3
COrbitalMechanics::ComputeJ2Acceleration( const TVec3& position, Float64 mu, Float64 equatorialRadius, Float64 j2 )
{
    const Float64 rSq = COrbitalHelpers::VecLenSq( position );
    if ( mu <= 0.0 || equatorialRadius <= 0.0 || rSq <= 1e-12 )
        return TVec3( 0.0, 0.0, 0.0 );

    const Float64 r = sqrt( rSq );
    const Float64 r5 = rSq * rSq * r;
    const Float64 zOverRSq = ( position.z * position.z ) / rSq;
    const Float64 factor = -1.5 * j2 * mu * ( equatorialRadius * equatorialRadius ) / r5;
    const Float64 xyTerm = 1.0 - 5.0 * zOverRSq;
    const Float64 zTerm = 3.0 - 5.0 * zOverRSq;

    return TVec3(
        factor * position.x * xyTerm,
        factor * position.y * xyTerm,
        factor * position.z * zTerm );
}

/*-------------------------------------------------------------------------*/

SJ2SecularRates
COrbitalMechanics::ComputeJ2SecularRates( Float64 mu, Float64 semiMajorAxis, Float64 eccentricity, Float64 inclinationRad, Float64 equatorialRadius, Float64 j2 )
{
    SJ2SecularRates rates;
    if ( mu <= 0.0 || semiMajorAxis <= 0.0 || eccentricity < 0.0 || eccentricity >= 1.0 || equatorialRadius <= 0.0 )
        return rates;

    const Float64 p = semiMajorAxis * ( 1.0 - eccentricity * eccentricity );
    const Float64 n = ComputeMeanMotion( mu, semiMajorAxis );
    const Float64 reOverPSq = ( equatorialRadius / p ) * ( equatorialRadius / p );
    const Float64 cosI = cos( inclinationRad );
    const Float64 sinI = sin( inclinationRad );
    const Float64 base = 1.5 * n * j2 * reOverPSq;

    rates.raanRateRadS = -base * cosI;
    rates.argPeriapsisRateRadS = 0.5 * base * ( 4.0 - 5.0 * sinI * sinI );
    rates.meanAnomalyCorrectionRadS = 0.5 * base * sqrt( 1.0 - eccentricity * eccentricity ) * ( 2.0 - 3.0 * sinI * sinI );
    return rates;
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeSunSynchronousInclination( Float64 mu, Float64 semiMajorAxis, Float64 eccentricity, Float64 equatorialRadius, Float64 j2 )
{
    if ( mu <= 0.0 || semiMajorAxis <= 0.0 || eccentricity < 0.0 || eccentricity >= 1.0 || equatorialRadius <= 0.0 || j2 <= 0.0 )
        return -1.0;

    /* Desired nodal precession = 2*pi / tropical year (~1.99096871e-7 rad/s) */
    const Float64 targetRaanRate = CAstroConstants::TwoPi() / 31556925.9747;
    const Float64 p = semiMajorAxis * ( 1.0 - eccentricity * eccentricity );
    const Float64 n = ComputeMeanMotion( mu, semiMajorAxis );
    const Float64 reOverPSq = ( equatorialRadius / p ) * ( equatorialRadius / p );
    const Float64 denom = -1.5 * n * j2 * reOverPSq;
    if ( fabs( denom ) < 1e-30 )
        return -1.0;

    const Float64 cosI = targetRaanRate / denom;
    if ( cosI < -1.0 || cosI > 1.0 )
        return -1.0;
    return acos( cosI );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeHillSphereRadius( Float64 semiMajorAxis, Float64 eccentricity, Float64 bodyMass, Float64 primaryMass )
{
    if ( semiMajorAxis <= 0.0 || bodyMass <= 0.0 || primaryMass <= 0.0 )
        return 0.0;
    return semiMajorAxis * ( 1.0 - eccentricity ) * pow( bodyMass / ( 3.0 * primaryMass ), 1.0 / 3.0 );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeSphereOfInfluenceRadius( Float64 semiMajorAxis, Float64 bodyMass, Float64 primaryMass )
{
    if ( semiMajorAxis <= 0.0 || bodyMass <= 0.0 || primaryMass <= 0.0 )
        return 0.0;
    return semiMajorAxis * pow( bodyMass / primaryMass, 0.4 );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeRocheLimitRigid( Float64 primaryRadius, Float64 primaryDensity, Float64 secondaryDensity )
{
    if ( primaryRadius <= 0.0 || primaryDensity <= 0.0 || secondaryDensity <= 0.0 )
        return 0.0;
    return 1.26 * primaryRadius * pow( primaryDensity / secondaryDensity, 1.0 / 3.0 );
}

/*-------------------------------------------------------------------------*/

Float64
COrbitalMechanics::ComputeRocheLimitFluid( Float64 primaryRadius, Float64 primaryDensity, Float64 secondaryDensity )
{
    if ( primaryRadius <= 0.0 || primaryDensity <= 0.0 || secondaryDensity <= 0.0 )
        return 0.0;
    return 2.44 * primaryRadius * pow( primaryDensity / secondaryDensity, 1.0 / 3.0 );
}

/*-------------------------------------------------------------------------*/

SLagrangePoints
COrbitalMechanics::ComputeLagrangePoints( Float64 separationDistance, Float64 primaryMass, Float64 secondaryMass )
{
    SLagrangePoints pts;
    const Float64 totalMass = primaryMass + secondaryMass;
    if ( separationDistance <= 0.0 || primaryMass <= 0.0 || secondaryMass <= 0.0 || totalMass <= 0.0 )
        return pts;

    /* Ensure mu2 <= mu1 for stable bracketing */
    const Float64 mu2 = secondaryMass / totalMass;
    const Float64 mu1 = 1.0 - mu2;

    const Float64 xPrimary = -mu2;
    const Float64 xSecondary = mu1;

    /* L1 lies strictly between primary and secondary */
    const Float64 xL1 = COrbitalHelpers::SolveBracketedRoot( xPrimary + 1e-6, xSecondary - 1e-6, mu1, mu2 );
    /* L2 lies beyond secondary */
    const Float64 xL2 = COrbitalHelpers::SolveBracketedRoot( xSecondary + 1e-6, xSecondary + 1.5, mu1, mu2 );
    /* L3 lies opposite secondary beyond primary */
    const Float64 xL3 = COrbitalHelpers::SolveBracketedRoot( xPrimary - 1.5, xPrimary - 1e-6, mu1, mu2 );

    pts.l1 = TVec3( xL1 * separationDistance, 0.0, 0.0 );
    pts.l2 = TVec3( xL2 * separationDistance, 0.0, 0.0 );
    pts.l3 = TVec3( xL3 * separationDistance, 0.0, 0.0 );

    const Float64 xTri = ( 0.5 - mu2 ) * separationDistance;
    const Float64 yTri = ( sqrt( 3.0 ) * 0.5 ) * separationDistance;
    pts.l4 = TVec3( xTri, yTri, 0.0 );
    pts.l5 = TVec3( xTri, -yTri, 0.0 );
    return pts;
}

/*-------------------------------------------------------------------------*/

COrbitalMechanics::TVec3
COrbitalMechanics::ComputeSolarRadiationPressureAccel( const TVec3& posFromSunM, Float64 reflectivityCr, Float64 areaToMassM2PerKg, Float64 solarIrradiance1AU )
{
    const Float64 rSq = COrbitalHelpers::VecLenSq( posFromSunM );
    if ( rSq <= 1e-12 || reflectivityCr <= 0.0 || areaToMassM2PerKg <= 0.0 || solarIrradiance1AU <= 0.0 )
        return TVec3( 0.0, 0.0, 0.0 );

    const Float64 r = sqrt( rSq );
    const Float64 au = CAstroConstants::AstronomicalUnit();
    const Float64 p1AU = solarIrradiance1AU / CAstroConstants::SpeedOfLight();
    const Float64 scale = ( au / r ) * ( au / r );
    const Float64 accelMag = p1AU * scale * reflectivityCr * areaToMassM2PerKg;
    return TVec3( accelMag * ( posFromSunM.x / r ), accelMag * ( posFromSunM.y / r ), accelMag * ( posFromSunM.z / r ) );
}

/*-------------------------------------------------------------------------*/

SOrbitalStateVector
COrbitalMechanics::PropagateClohessyWiltshire( const SOrbitalStateVector& relLvlhState, Float64 meanMotionRadS, Float64 dtSeconds )
{
    if ( fabs( meanMotionRadS ) < 1e-18 || fabs( dtSeconds ) < 1e-15 )
        return relLvlhState;

    const Float64 n = meanMotionRadS;
    const Float64 nt = n * dtSeconds;
    const Float64 s = sin( nt );
    const Float64 c = cos( nt );

    const Float64 x0 = relLvlhState.position.x;
    const Float64 y0 = relLvlhState.position.y;
    const Float64 z0 = relLvlhState.position.z;
    const Float64 vx0 = relLvlhState.velocity.x;
    const Float64 vy0 = relLvlhState.velocity.y;
    const Float64 vz0 = relLvlhState.velocity.z;

    SOrbitalStateVector out;
    out.position.x = ( 4.0 - 3.0 * c ) * x0 + ( s / n ) * vx0 + ( 2.0 / n ) * ( 1.0 - c ) * vy0;
    out.position.y = 6.0 * ( s - nt ) * x0 + y0 - ( 2.0 / n ) * ( 1.0 - c ) * vx0 + ( ( 4.0 * s - 3.0 * nt ) / n ) * vy0;
    out.position.z = c * z0 + ( s / n ) * vz0;

    out.velocity.x = 3.0 * n * s * x0 + c * vx0 + 2.0 * s * vy0;
    out.velocity.y = 6.0 * n * ( c - 1.0 ) * x0 - 2.0 * s * vx0 + ( 4.0 * c - 3.0 ) * vy0;
    out.velocity.z = -n * s * z0 + c * vz0;
    return out;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */
