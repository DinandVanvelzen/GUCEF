/*
 *  gucefMATERIAL: the linearly transformed cosines (LTC) table of the GGX BRDF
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefMATERIAL_CLtcTable.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CLtcTable::MinPerceptualRoughness = 0.045f;
const Float32 CLtcTable::MinNormalDotView = 0.02f;
const Float32 CLtcTable::MaxReliableError = 0.30f;
const Float32 CLtcTable::UnreliableErrorRange = 0.10f;

namespace {

const double Pi = 3.14159265358979323846;
const UInt32 FitSampleSide = 14;        // GGX samples and cosine samples are FitSampleSide^2 each, per entry
const UInt32 FinalSampleSide = 72;      // the samples of the magnitude, the Fresnel term and the error of an entry
const UInt32 MaxIterations = 300;
const UInt32 FitRestarts = 3;           // simplex restarts per stage and start
const Float64 MinLobeScale = 1e-7;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

struct SFitSamples
{
    GUCEF::vector< Float64 > direction;     // 3 per sample
    GUCEF::vector< Float64 > normalised;    // the BRDF times the cosine over the magnitude
    GUCEF::vector< Float64 > weight;        // 1 / ( n pdf ) of the mixture
    Float64 magnitude;
    Float64 fresnel;
};

double
GgxDistribution( double alpha, double noh )
{
    const double d = noh * noh * ( alpha * alpha - 1.0 ) + 1.0;
    return alpha * alpha / ( Pi * d * d );
}

/*-------------------------------------------------------------------------*/

// the samples of one entry; the BRDF in 'normalised' is filled in once the magnitude is known
void
MakeSamples( double alpha, const double view[ 3 ], UInt32 side, SFitSamples& samples,
             double ( *brdf )( double, const double[ 3 ], const double[ 3 ] ) )
{GUCEF_TRACE;

    samples.direction.clear(); samples.normalised.clear(); samples.weight.clear();
    GUCEF::vector< Float64 > value;
    const double n = (double) side * side;
    double magnitude = 0.0, fresnel = 0.0;
    for ( UInt32 strategy=0; strategy<2; ++strategy )
    {
        for ( UInt32 i=0; i<side; ++i )
        {
            for ( UInt32 j=0; j<side; ++j )
            {
                const double u1 = ( i + 0.5 ) / side;
                const double u2 = ( j + 0.5 ) / side;
                const double phi = 2.0 * Pi * u2;
                double l[ 3 ];
                if ( 0 == strategy )
                {
                    const double cosH = sqrt( ( 1.0 - u1 ) / ( 1.0 + ( alpha * alpha - 1.0 ) * u1 ) );
                    const double sinH = sqrt( 1.0 - cosH * cosH );
                    const double h[ 3 ] = { sinH * cos( phi ), sinH * sin( phi ), cosH };
                    const double voh = view[ 0 ] * h[ 0 ] + view[ 1 ] * h[ 1 ] + view[ 2 ] * h[ 2 ];
                    l[ 0 ] = 2.0 * voh * h[ 0 ] - view[ 0 ]; l[ 1 ] = 2.0 * voh * h[ 1 ] - view[ 1 ]; l[ 2 ] = 2.0 * voh * h[ 2 ] - view[ 2 ];
                }
                else
                {
                    const double r = sqrt( u1 );
                    l[ 0 ] = r * cos( phi ); l[ 1 ] = r * sin( phi ); l[ 2 ] = sqrt( 1.0 - u1 );
                }
                if ( l[ 2 ] <= 1e-6 )
                    continue;
                double h[ 3 ] = { view[ 0 ] + l[ 0 ], view[ 1 ] + l[ 1 ], view[ 2 ] + l[ 2 ] };
                const double hl = sqrt( h[ 0 ] * h[ 0 ] + h[ 1 ] * h[ 1 ] + h[ 2 ] * h[ 2 ] );
                if ( hl < 1e-9 )
                    continue;
                h[ 0 ] /= hl; h[ 1 ] /= hl; h[ 2 ] /= hl;
                const double voh = view[ 0 ] * h[ 0 ] + view[ 1 ] * h[ 1 ] + view[ 2 ] * h[ 2 ];
                if ( voh <= 1e-9 )
                    continue;
                const double pdfGgx = GgxDistribution( alpha, h[ 2 ] ) * h[ 2 ] / ( 4.0 * voh );
                const double pdfCos = l[ 2 ] / Pi;
                const double weight = 1.0 / ( n * ( pdfGgx + pdfCos ) );
                const double f = brdf( alpha, view, l );
                const double fw = 1.0 - voh;
                magnitude += f * weight;
                fresnel += f * weight * fw * fw * fw * fw * fw;
                samples.direction.push_back( l[ 0 ] ); samples.direction.push_back( l[ 1 ] ); samples.direction.push_back( l[ 2 ] );
                samples.weight.push_back( weight );
                value.push_back( f );
            }
        }
    }
    samples.magnitude = magnitude;
    samples.fresnel = fresnel;
    const double inverse = magnitude > 0.0 ? 1.0 / magnitude : 0.0;
    for ( size_t i=0; i<value.size(); ++i )
        samples.normalised.push_back( value[ i ] * inverse );
}

/*-------------------------------------------------------------------------*/

// the Nelder-Mead minimisation of the parameters of a lobe
template< int DIM >
void
Minimise( double x[ DIM ], double ( *objective )( const double[ DIM ], const void* ), const void* context )
{GUCEF_TRACE;

    const UInt32 dim = DIM;
    double simplex[ DIM + 1 ][ DIM ];
    double value[ DIM + 1 ];
    for ( UInt32 i=0; i<=dim; ++i )
    {
        for ( UInt32 k=0; k<dim; ++k )
            simplex[ i ][ k ] = x[ k ];
        if ( i > 0 )
        {
            const double step = fabs( x[ i - 1 ] ) * 0.2 + 0.05;
            simplex[ i ][ i - 1 ] += step;
        }
        value[ i ] = objective( simplex[ i ], context );
    }
    for ( UInt32 iteration=0; iteration<MaxIterations; ++iteration )
    {
        UInt32 best = 0, worst = 0, second = 0;
        for ( UInt32 i=1; i<=dim; ++i )
        {
            if ( value[ i ] < value[ best ] ) best = i;
            if ( value[ i ] > value[ worst ] ) worst = i;
        }
        second = best;
        for ( UInt32 i=0; i<=dim; ++i )
            if ( i != worst && value[ i ] > value[ second ] ) second = i;
        if ( fabs( value[ worst ] - value[ best ] ) <= 1e-9 + 1e-6 * fabs( value[ best ] ) )
            break;

        double centroid[ DIM ] = {};
        for ( UInt32 i=0; i<=dim; ++i )
            if ( i != worst )
                for ( UInt32 k=0; k<dim; ++k )
                    centroid[ k ] += simplex[ i ][ k ] / dim;
        double reflected[ DIM ], other[ DIM ];
        for ( UInt32 k=0; k<dim; ++k )
            reflected[ k ] = centroid[ k ] + ( centroid[ k ] - simplex[ worst ][ k ] );
        const double reflectedValue = objective( reflected, context );
        if ( reflectedValue < value[ best ] )
        {
            for ( UInt32 k=0; k<dim; ++k )
                other[ k ] = centroid[ k ] + 2.0 * ( centroid[ k ] - simplex[ worst ][ k ] );
            const double expandedValue = objective( other, context );
            const double* chosen = expandedValue < reflectedValue ? other : reflected;
            for ( UInt32 k=0; k<dim; ++k ) simplex[ worst ][ k ] = chosen[ k ];
            value[ worst ] = expandedValue < reflectedValue ? expandedValue : reflectedValue;
        }
        else
        if ( reflectedValue < value[ second ] )
        {
            for ( UInt32 k=0; k<dim; ++k ) simplex[ worst ][ k ] = reflected[ k ];
            value[ worst ] = reflectedValue;
        }
        else
        {
            const bool outside = reflectedValue < value[ worst ];
            // outside contraction: between the centroid and the reflected point; inside: between the centroid and the worst point
            for ( UInt32 k=0; k<dim; ++k )
                other[ k ] = outside ? centroid[ k ] + 0.5 * ( reflected[ k ] - centroid[ k ] ) : centroid[ k ] + 0.5 * ( simplex[ worst ][ k ] - centroid[ k ] );
            const double contractedValue = objective( other, context );
            if ( contractedValue < ( outside ? reflectedValue : value[ worst ] ) )
            {
                for ( UInt32 k=0; k<dim; ++k ) simplex[ worst ][ k ] = other[ k ];
                value[ worst ] = contractedValue;
            }
            else
            {
                for ( UInt32 i=0; i<=dim; ++i )
                {
                    if ( i == best )
                        continue;
                    for ( UInt32 k=0; k<dim; ++k )
                        simplex[ i ][ k ] = simplex[ best ][ k ] + 0.5 * ( simplex[ i ][ k ] - simplex[ best ][ k ] );
                    value[ i ] = objective( simplex[ i ], context );
                }
            }
        }
    }
    UInt32 best = 0;
    for ( UInt32 i=1; i<=dim; ++i )
        if ( value[ i ] < value[ best ] ) best = i;
    for ( UInt32 k=0; k<dim; ++k )
        x[ k ] = simplex[ best ][ k ];
}

/*-------------------------------------------------------------------------*/

// the matrix [ a 0 b; 0 1 0; c 0 d ] of a lobe: the lobe frame has z along the mean direction of the BRDF times cosine
// ( in the plane of the view and the normal, rotated by lobe[ 3 ] ) and x perpendicular to it in that plane; in it the
// transform is ( m11 0 m13; 0 m22 0; 0 0 1 ) with ( m11, m22, m13 ) = lobe[ 0 .. 2 ], as the reference fit of Heitz et al.
// parametrises it. The matrix is returned as the inverse, scaled to the y scale 1
void
LobeToMatrix( const double lobe[ 4 ], const double mean[ 2 ], double matrix[ 4 ] )
{
    const double cd = cos( lobe[ 3 ] ), sd = sin( lobe[ 3 ] );
    const double zx = mean[ 0 ] * cd + mean[ 1 ] * sd;
    const double zz = mean[ 1 ] * cd - mean[ 0 ] * sd;
    const double xx = zz, xz = -zx;
    const double m00 = lobe[ 0 ] * xx, m10 = lobe[ 0 ] * xz;
    const double m01 = lobe[ 2 ] * xx + zx, m11 = lobe[ 2 ] * xz + zz;
    const double scale = lobe[ 1 ] / ( m00 * m11 - m01 * m10 );
    matrix[ 0 ] = m11 * scale; matrix[ 1 ] = -m01 * scale; matrix[ 2 ] = -m10 * scale; matrix[ 3 ] = m00 * scale;
}

struct SLobeContext
{
    const SFitSamples* samples;
    double mean[ 2 ];
    double power;       // the exponent of the difference in the objective: 2 to get close, 1 for the total variation distance
};

double
LobeObjective( const double lobe[ 4 ], const void* context )
{
    const SLobeContext& ctx = *static_cast< const SLobeContext* >( context );
    if ( lobe[ 0 ] < MinLobeScale || lobe[ 1 ] < MinLobeScale )
        return 1e9;
    double matrix[ 4 ];
    LobeToMatrix( lobe, ctx.mean, matrix );
    const double det = matrix[ 0 ] * matrix[ 3 ] - matrix[ 1 ] * matrix[ 2 ];
    if ( det < 1e-5 )
        return 1e9 + ( 1e-5 - det );
    const SFitSamples& samples = *ctx.samples;
    double error = 0.0;
    const size_t count = samples.weight.size();
    for ( size_t i=0; i<count; ++i )
    {
        const double difference = fabs( samples.normalised[ i ] - CLtcTable::LtcDensity( matrix, &samples.direction[ 3 * i ] ) );
        error += samples.weight[ i ] * ( ctx.power == 1.0 ? difference : difference * difference );
    }
    return error;
}

/*-------------------------------------------------------------------------*/

double
BilinearGrid( const GUCEF::vector< Float32 >& grid, UInt32 width, UInt32 height, UInt32 stride, UInt32 channel, double x, double y )
{
    // x along the columns, y along the rows, both in grid units
    if ( x < 0.0 ) x = 0.0;
    if ( y < 0.0 ) y = 0.0;
    if ( x > width - 1 ) x = width - 1;
    if ( y > height - 1 ) y = height - 1;
    UInt32 x0 = (UInt32) x, y0 = (UInt32) y;
    if ( x0 > width - 2 ) x0 = width - 2;
    if ( y0 > height - 2 ) y0 = height - 2;
    const double fx = x - x0, fy = y - y0;
    #define GUCEF_LTC_AT( xx, yy ) ( grid[ ( (size_t) ( yy ) * width + ( xx ) ) * stride + channel ] )
    return ( GUCEF_LTC_AT( x0, y0 ) * ( 1.0 - fx ) + GUCEF_LTC_AT( x0 + 1, y0 ) * fx ) * ( 1.0 - fy ) +
           ( GUCEF_LTC_AT( x0, y0 + 1 ) * ( 1.0 - fx ) + GUCEF_LTC_AT( x0 + 1, y0 + 1 ) * fx ) * fy;
    #undef GUCEF_LTC_AT
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLtcTable::CLtcTable( void )
    : m_entries()
    , m_sphere()
    , m_size( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float64
CLtcTable::BrdfTimesCosine( Float64 alpha, const Float64 view[ 3 ], const Float64 light[ 3 ] )
{GUCEF_TRACE;

    const double nol = light[ 2 ];
    if ( nol <= 0.0 )
        return 0.0;
    double nov = fabs( view[ 2 ] );
    if ( nov < 1e-4 ) nov = 1e-4;
    double h[ 3 ] = { view[ 0 ] + light[ 0 ], view[ 1 ] + light[ 1 ], view[ 2 ] + light[ 2 ] };
    const double hl = sqrt( h[ 0 ] * h[ 0 ] + h[ 1 ] * h[ 1 ] + h[ 2 ] * h[ 2 ] );
    if ( hl < 1e-12 )
        return 0.0;
    const double noh = h[ 2 ] / hl;
    const double a2 = alpha * alpha;
    const double lambdaV = nol * sqrt( ( nov - a2 * nov ) * nov + a2 );
    const double lambdaL = nov * sqrt( ( nol - a2 * nol ) * nol + a2 );
    return GgxDistribution( alpha, noh ) * ( 0.5 / ( lambdaV + lambdaL ) ) * nol;
}

/*-------------------------------------------------------------------------*/

Float64
CLtcTable::LtcDensity( const Float64 matrix[ 4 ], const Float64 w[ 3 ] )
{GUCEF_TRACE;

    const double u[ 3 ] = { matrix[ 0 ] * w[ 0 ] + matrix[ 1 ] * w[ 2 ], w[ 1 ], matrix[ 2 ] * w[ 0 ] + matrix[ 3 ] * w[ 2 ] };
    const double l2 = u[ 0 ] * u[ 0 ] + u[ 1 ] * u[ 1 ] + u[ 2 ] * u[ 2 ];
    if ( u[ 2 ] <= 0.0 || l2 <= 0.0 )
        return 0.0;
    const double l = sqrt( l2 );
    const double det = matrix[ 0 ] * matrix[ 3 ] - matrix[ 1 ] * matrix[ 2 ];
    return ( u[ 2 ] / l / Pi ) * fabs( det ) / ( l2 * l );
}

/*-------------------------------------------------------------------------*/

Float64
CLtcTable::ClippedSphereScale( Float64 z, Float64 length )
{GUCEF_TRACE;

    if ( length < 1e-5 ) length = 1e-5;
    if ( length > 1.0 ) length = 1.0;
    if ( z > 1.0 ) z = 1.0;
    if ( z < -1.0 ) z = -1.0;
    // the cap of half angle alpha, sin^2( alpha ) = length, around a direction at cosine z of the normal; the integral of
    // max( 0, cos ) / pi over it: the azimuth about the centre in closed form, the polar angle by Simpson's rule
    const double alpha = asin( sqrt( length ) );
    const double s = sqrt( 1.0 - z * z );
    const UInt32 steps = 256;
    double sum = 0.0;
    for ( UInt32 i=0; i<=steps; ++i )
    {
        const double rho = alpha * i / steps;
        const double a = z * cos( rho );
        const double b = s * sin( rho );
        double inner;
        if ( b < 1e-12 )
            inner = a > 0.0 ? 2.0 * Pi * a : 0.0;
        else
        if ( a >= b )
            inner = 2.0 * Pi * a;
        else
        if ( a <= -b )
            inner = 0.0;
        else
        {
            const double psi = acos( -a / b );
            inner = 2.0 * ( a * psi + b * sin( psi ) );
        }
        const double f = inner * sin( rho );
        const double w = ( 0 == i || steps == i ) ? 1.0 : ( ( i & 1 ) ? 4.0 : 2.0 );
        sum += w * f;
    }
    sum *= ( alpha / steps ) / 3.0;
    return ( sum / Pi ) / length;
}

/*-------------------------------------------------------------------------*/

Float32
CLtcTable::GetPerceptualRoughness( UInt32 roughnessIndex ) const
{GUCEF_TRACE;

    return MinPerceptualRoughness + ( 1.0f - MinPerceptualRoughness ) * (Float32) roughnessIndex / (Float32) ( m_size - 1 );
}

/*-------------------------------------------------------------------------*/

Float32
CLtcTable::GetNormalDotView( UInt32 viewIndex ) const
{GUCEF_TRACE;

    const Float64 y = (Float64) viewIndex / (Float64) ( m_size - 1 );
    return (Float32) ( 1.0 - y * y * ( 1.0 - MinNormalDotView ) );
}

/*-------------------------------------------------------------------------*/

bool
CLtcTable::Build( UInt32 size )
{GUCEF_TRACE;

    if ( size < 2 )
        return false;
    m_size = size;
    m_entries.assign( (size_t) size * size, SEntry() );
    // the lobe parameters of every entry: the sweep goes from the roughest row down, each entry starts from the one of the
    // next smaller view angle of its row ( the roughest row from the entry of the same view angle one row up )
    GUCEF::vector< double > lobes( (size_t) size * size * 4, 0.0 );
    for ( UInt32 rr=0; rr<size; ++rr )
    {
        const UInt32 r = size - 1 - rr;
        double current[ 4 ] = { 1.0, 1.0, 0.0, 0.0 };
        for ( UInt32 v=0; v<size; ++v )
        {
            const double* rougher = rr > 0 ? &lobes[ ( (size_t) ( r + 1 ) * size + v ) * 4 ] : GUCEF_NULL;
            if ( 0 == v && GUCEF_NULL != rougher )
                for ( UInt32 k=0; k<4; ++k ) current[ k ] = rougher[ k ];
            FitEntry( r, v, current, v > 0 ? rougher : GUCEF_NULL );
            for ( UInt32 k=0; k<4; ++k )
                lobes[ ( (size_t) r * size + v ) * 4 + k ] = current[ k ];
        }
    }
    // the table of the clipped sphere
    m_sphere.assign( (size_t) SphereSize * SphereSize, 0.0f );
    for ( UInt32 row=0; row<SphereSize; ++row )
        for ( UInt32 col=0; col<SphereSize; ++col )
            m_sphere[ (size_t) row * SphereSize + col ] = (Float32) ClippedSphereScale( 2.0 * col / ( SphereSize - 1 ) - 1.0, (Float64) row / ( SphereSize - 1 ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLtcTable::FitEntry( UInt32 roughnessIndex, UInt32 viewIndex, Float64 lobe[ 4 ], const Float64* alternative )
{GUCEF_TRACE;

    const double p = GetPerceptualRoughness( roughnessIndex );
    const double alpha = p * p;
    const double nov = GetNormalDotView( viewIndex );
    const double view[ 3 ] = { sqrt( 1.0 - nov * nov ), 0.0, nov };

    SFitSamples samples;
    MakeSamples( alpha, view, FitSampleSide, samples, &CLtcTable::BrdfTimesCosine );

    // the mean direction of the BRDF times the cosine in the plane of the view and the normal
    SLobeContext context;
    context.samples = &samples;
    context.mean[ 0 ] = context.mean[ 1 ] = 0.0;
    for ( size_t i=0; i<samples.weight.size(); ++i )
    {
        const double w = samples.weight[ i ] * samples.normalised[ i ];
        context.mean[ 0 ] += w * samples.direction[ 3 * i ];
        context.mean[ 1 ] += w * samples.direction[ 3 * i + 2 ];
    }
    const double meanLength = sqrt( context.mean[ 0 ] * context.mean[ 0 ] + context.mean[ 1 ] * context.mean[ 1 ] );
    if ( meanLength > 1e-12 )
    {
        context.mean[ 0 ] /= meanLength; context.mean[ 1 ] /= meanLength;
    }
    else
    {
        context.mean[ 0 ] = 0.0; context.mean[ 1 ] = 1.0;
    }

    // two starts ( the neighbour of the smaller view angle and the one of the next higher roughness ), each refined by simplex
    // restarts on the squared difference ( a smooth objective that finds the lobe even where the start misses it ) and then on
    // the total variation distance; the better result is kept
    double result[ 4 ] = { lobe[ 0 ], lobe[ 1 ], lobe[ 2 ], lobe[ 3 ] };
    const UInt32 starts = GUCEF_NULL != alternative ? 2 : 1;
    for ( UInt32 s=0; s<starts; ++s )
    {
        double candidate[ 4 ] = { lobe[ 0 ], lobe[ 1 ], lobe[ 2 ], lobe[ 3 ] };
        if ( 1 == s )
            for ( UInt32 k=0; k<4; ++k ) candidate[ k ] = alternative[ k ];
        for ( UInt32 stage=0; stage<2; ++stage )
        {
            context.power = 0 == stage ? 2.0 : 1.0;
            for ( UInt32 k=0; k<FitRestarts; ++k )
                Minimise< 4 >( candidate, &LobeObjective, &context );
        }
        context.power = 1.0;
        if ( 0 == s || LobeObjective( candidate, &context ) < LobeObjective( result, &context ) )
            for ( UInt32 k=0; k<4; ++k ) result[ k ] = candidate[ k ];
    }
    for ( UInt32 k=0; k<4; ++k )
        lobe[ k ] = result[ k ];
    double matrix[ 4 ];
    LobeToMatrix( result, context.mean, matrix );

    SFitSamples finalSamples;
    MakeSamples( alpha, view, FinalSampleSide, finalSamples, &CLtcTable::BrdfTimesCosine );
    double distance = 0.0;
    for ( size_t i=0; i<finalSamples.weight.size(); ++i )
        distance += finalSamples.weight[ i ] * fabs( finalSamples.normalised[ i ] - LtcDensity( matrix, &finalSamples.direction[ 3 * i ] ) );
    SEntry& entry = m_entries[ (size_t) roughnessIndex * m_size + viewIndex ];
    for ( UInt32 k=0; k<4; ++k )
        entry.matrix[ k ] = (Float32) matrix[ k ];
    entry.magnitude = (Float32) finalSamples.magnitude;
    entry.fresnel = (Float32) finalSamples.fresnel;
    entry.error = (Float32) ( 0.5 * distance );
}

/*-------------------------------------------------------------------------*/

const CLtcTable&
CLtcTable::GetShared( void )
{GUCEF_TRACE;

    static CLtcTable table;
    if ( !table.IsBuilt() )
        table.Build( SharedSize );
    return table;
}

/*-------------------------------------------------------------------------*/

bool
CLtcTable::IsBuilt( void ) const
{GUCEF_TRACE;

    return m_size > 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CLtcTable::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

UInt32
CLtcTable::GetSphereSize( void ) const
{GUCEF_TRACE;

    return m_sphere.empty() ? 0 : SphereSize;
}

/*-------------------------------------------------------------------------*/

const CLtcTable::SEntry&
CLtcTable::GetEntry( UInt32 roughnessIndex, UInt32 viewIndex ) const
{GUCEF_TRACE;

    return m_entries[ (size_t) roughnessIndex * m_size + viewIndex ];
}

/*-------------------------------------------------------------------------*/

CLtcTable::SEntry
CLtcTable::Lookup( Float32 perceptualRoughness, Float32 normalDotView ) const
{GUCEF_TRACE;

    SEntry result;
    double u = ( perceptualRoughness - MinPerceptualRoughness ) / ( 1.0 - MinPerceptualRoughness );
    if ( u < 0.0 ) u = 0.0;
    if ( u > 1.0 ) u = 1.0;
    double nov = normalDotView;
    if ( nov < MinNormalDotView ) nov = MinNormalDotView;
    if ( nov > 1.0 ) nov = 1.0;
    const double y = sqrt( ( 1.0 - nov ) / ( 1.0 - MinNormalDotView ) );
    const double x = u * ( m_size - 1 ), yy = y * ( m_size - 1 );
    UInt32 r0 = (UInt32) x; if ( r0 > m_size - 2 ) r0 = m_size - 2;
    UInt32 v0 = (UInt32) yy; if ( v0 > m_size - 2 ) v0 = m_size - 2;
    const double fr = x - r0, fv = yy - v0;
    const SEntry* e[ 4 ] = { &GetEntry( r0, v0 ), &GetEntry( r0 + 1, v0 ), &GetEntry( r0, v0 + 1 ), &GetEntry( r0 + 1, v0 + 1 ) };
    const double w[ 4 ] = { ( 1.0 - fr ) * ( 1.0 - fv ), fr * ( 1.0 - fv ), ( 1.0 - fr ) * fv, fr * fv };
    for ( UInt32 k=0; k<4; ++k )
    {
        result.matrix[ k ] = 0.0f;
        for ( UInt32 i=0; i<4; ++i )
            result.matrix[ k ] += (Float32) ( w[ i ] * e[ i ]->matrix[ k ] );
    }
    result.magnitude = result.fresnel = result.error = 0.0f;
    for ( UInt32 i=0; i<4; ++i )
    {
        result.magnitude += (Float32) ( w[ i ] * e[ i ]->magnitude );
        result.fresnel += (Float32) ( w[ i ] * e[ i ]->fresnel );
        result.error += (Float32) ( w[ i ] * e[ i ]->error );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

Float32
CLtcTable::GetSpecularReliability( Float32 error )
{GUCEF_TRACE;

    const Float32 w = 1.0f - ( error - MaxReliableError ) / UnreliableErrorRange;
    return w < 0.0f ? 0.0f : ( w > 1.0f ? 1.0f : w );
}

/*-------------------------------------------------------------------------*/

Float32
CLtcTable::LookupSphere( Float32 z, Float32 length ) const
{GUCEF_TRACE;

    return (Float32) BilinearGrid( m_sphere, SphereSize, SphereSize, 1, 0, ( (double) z * 0.5 + 0.5 ) * ( SphereSize - 1 ), (double) length * ( SphereSize - 1 ) );
}

/*-------------------------------------------------------------------------*/

void
CLtcTable::GetMatrixTexels( GUCEF::vector< Float32 >& texels ) const
{GUCEF_TRACE;

    // rows: the view index, columns: the roughness index
    texels.assign( (size_t) m_size * m_size * 4, 0.0f );
    for ( UInt32 v=0; v<m_size; ++v )
        for ( UInt32 r=0; r<m_size; ++r )
            for ( UInt32 k=0; k<4; ++k )
                texels[ ( (size_t) v * m_size + r ) * 4 + k ] = GetEntry( r, v ).matrix[ k ];
}

/*-------------------------------------------------------------------------*/

void
CLtcTable::GetBrdfTexels( GUCEF::vector< Float32 >& texels ) const
{GUCEF_TRACE;

    texels.assign( (size_t) m_size * m_size * 4, 0.0f );
    for ( UInt32 v=0; v<m_size; ++v )
    {
        for ( UInt32 r=0; r<m_size; ++r )
        {
            texels[ ( (size_t) v * m_size + r ) * 4 + 0 ] = GetEntry( r, v ).magnitude;
            texels[ ( (size_t) v * m_size + r ) * 4 + 1 ] = GetEntry( r, v ).fresnel;
            texels[ ( (size_t) v * m_size + r ) * 4 + 2 ] = GetEntry( r, v ).error;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CLtcTable::GetSphereTexels( GUCEF::vector< Float32 >& texels ) const
{GUCEF_TRACE;

    texels = m_sphere;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
