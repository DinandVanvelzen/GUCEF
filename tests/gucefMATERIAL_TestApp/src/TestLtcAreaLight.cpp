/*
 *  gucefMATERIAL_TestApp: Tests of the LTC table of the GGX BRDF and the LTC integral of rect area lights and its place in the material graph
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATERIAL_H
#include "gucefMATERIAL.h"
#define GUCEF_MATERIAL_H
#endif /* GUCEF_MATERIAL_H ? */

#include "TestLtcAreaLight.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::MATERIAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const double Pi = 3.14159265358979323846;

bool Near( double a, double b, double tolerance ) { return fabs( a - b ) <= tolerance; }

/** The integral of a distribution over the solid angle of a rect by dense sampling of the rect: the clamped cosine of the normal, or the LTC density of 'matrix' in the frame of the point */
double
NumericRectIntegral( const Float32* matrix, const double normal[ 3 ], const double view[ 3 ], const double position[ 3 ],
                     const double centre[ 3 ], const double halfWidth[ 3 ], const double halfHeight[ 3 ], UInt32 side )
{
    // the facing of the rect: the cross product of the half vectors; the rect emits to the side opposite to it
    const double facing[ 3 ] = { halfWidth[ 1 ] * halfHeight[ 2 ] - halfWidth[ 2 ] * halfHeight[ 1 ],
                                 halfWidth[ 2 ] * halfHeight[ 0 ] - halfWidth[ 0 ] * halfHeight[ 2 ],
                                 halfWidth[ 0 ] * halfHeight[ 1 ] - halfWidth[ 1 ] * halfHeight[ 0 ] };
    const double facingLength = sqrt( facing[ 0 ] * facing[ 0 ] + facing[ 1 ] * facing[ 1 ] + facing[ 2 ] * facing[ 2 ] );
    const double area = 4.0 * facingLength;
    double t1[ 3 ];
    const double nv = normal[ 0 ] * view[ 0 ] + normal[ 1 ] * view[ 1 ] + normal[ 2 ] * view[ 2 ];
    for ( UInt32 i=0; i<3; ++i ) t1[ i ] = view[ i ] - normal[ i ] * nv;
    double l1 = sqrt( t1[ 0 ] * t1[ 0 ] + t1[ 1 ] * t1[ 1 ] + t1[ 2 ] * t1[ 2 ] );
    if ( l1 < 1e-9 ) { t1[ 0 ] = 1.0; t1[ 1 ] = 0.0; t1[ 2 ] = 0.0; l1 = 1.0; }
    for ( UInt32 i=0; i<3; ++i ) t1[ i ] /= l1;
    const double t2[ 3 ] = { normal[ 1 ] * t1[ 2 ] - normal[ 2 ] * t1[ 1 ], normal[ 2 ] * t1[ 0 ] - normal[ 0 ] * t1[ 2 ], normal[ 0 ] * t1[ 1 ] - normal[ 1 ] * t1[ 0 ] };
    double sum = 0.0;
    for ( UInt32 i=0; i<side; ++i )
    {
        for ( UInt32 j=0; j<side; ++j )
        {
            const double s = 2.0 * ( i + 0.5 ) / side - 1.0, t = 2.0 * ( j + 0.5 ) / side - 1.0;
            double d[ 3 ];
            for ( UInt32 k=0; k<3; ++k )
                d[ k ] = centre[ k ] + s * halfWidth[ k ] + t * halfHeight[ k ] - position[ k ];
            const double rho2 = d[ 0 ] * d[ 0 ] + d[ 1 ] * d[ 1 ] + d[ 2 ] * d[ 2 ];
            const double rho = sqrt( rho2 );
            for ( UInt32 k=0; k<3; ++k ) d[ k ] /= rho;
            const double cosLight = ( d[ 0 ] * facing[ 0 ] + d[ 1 ] * facing[ 1 ] + d[ 2 ] * facing[ 2 ] ) / facingLength;
            if ( cosLight <= 0.0 )
                continue;
            const double w[ 3 ] = { d[ 0 ] * t1[ 0 ] + d[ 1 ] * t1[ 1 ] + d[ 2 ] * t1[ 2 ],
                                    d[ 0 ] * t2[ 0 ] + d[ 1 ] * t2[ 1 ] + d[ 2 ] * t2[ 2 ],
                                    d[ 0 ] * normal[ 0 ] + d[ 1 ] * normal[ 1 ] + d[ 2 ] * normal[ 2 ] };
            double density;
            if ( GUCEF_NULL == matrix )
                density = w[ 2 ] > 0.0 ? w[ 2 ] / Pi : 0.0;
            else
            {
                const double m[ 4 ] = { matrix[ 0 ], matrix[ 1 ], matrix[ 2 ], matrix[ 3 ] };
                density = CLtcTable::LtcDensity( m, w );
            }
            sum += density * cosLight * area / ( (double) side * side ) / rho2;
        }
    }
    return sum;
}

/** A frame for the tests: the normal is +y, the view direction at the angle 'viewAngle' from it in the xy plane */
void
MakeView( double viewAngle, double view[ 3 ] )
{
    view[ 0 ] = sin( viewAngle ); view[ 1 ] = cos( viewAngle ); view[ 2 ] = 0.0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformLtcAreaLightTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "LtcAreaLight" );

    GUCEF_TESTFW_TESTCASE( "LtcTable: the fit of the GGX BRDF reproduces the normalised BRDF times the cosine within a total variation distance of 0.09 for N.V >= 0.41, 0.26 for N.V >= 0.08 and 0.35 down to the smallest N.V of the table, 0.02 ( the grazing views are the weak part of the method: the errors there are those of the best fit of the matrix form, a restart search from random matrices finds none better ), the magnitude and the Fresnel term are those of the BRDF, the specular of a fit over 0.30 fades by name" )
    try
    {
        const CLtcTable& table = CLtcTable::GetShared();
        ASSERT_TRUE( table.IsBuilt() && CLtcTable::SharedSize == table.GetSize() );
        const UInt32 last = table.GetSize() - 1;
        ASSERT_TRUE( Near( table.GetNormalDotView( last ), CLtcTable::MinNormalDotView, 1e-6 ) && Near( table.GetNormalDotView( 0 ), 1.0, 1e-6 ) );
        double worst = 0.0, worstSmooth = 0.0, worstLast = 0.0;
        UInt32 unreliable = 0;
        for ( UInt32 r=0; r<table.GetSize(); ++r )
        {
            for ( UInt32 v=0; v<table.GetSize(); ++v )
            {
                const CLtcTable::SEntry& entry = table.GetEntry( r, v );
                if ( v <= 24 && entry.error > worst ) worst = entry.error;
                if ( v > 24 && v < last && entry.error > worstSmooth ) worstSmooth = entry.error;
                if ( v == last && entry.error > worstLast ) worstLast = entry.error;
                if ( entry.error > CLtcTable::MaxReliableError ) ++unreliable;
                ASSERT_TRUE( entry.magnitude > 0.0f && entry.magnitude <= 1.05f && entry.fresnel >= 0.0f && entry.fresnel <= entry.magnitude + 0.001f );
                const double det = (double) entry.matrix[ 0 ] * entry.matrix[ 3 ] - (double) entry.matrix[ 1 ] * entry.matrix[ 2 ];
                ASSERT_TRUE( det > 0.0 );
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LtcTable: worst total variation distance: view index up to 24 (N.V of 0.41 and up) " << worst << ", view index 25 .. 30 (N.V down to 0.08) " << worstSmooth << ", last view index (N.V 0.02) " << worstLast << "; entries over " << CLtcTable::MaxReliableError << ": " << unreliable );
        ASSERT_TRUE( worst <= 0.09 );
        ASSERT_TRUE( worstSmooth <= 0.26 );
        ASSERT_TRUE( worstLast <= 0.35 );
        // only the last view entry of the smoothest surfaces and of the roughness near 0.3 is over the reliable limit
        ASSERT_TRUE( unreliable <= 4 && worstSmooth <= CLtcTable::MaxReliableError );

        // the specular reliability: 1 up to the limit, linear to 0 over the range
        ASSERT_TRUE( 1.0f == CLtcTable::GetSpecularReliability( 0.0f ) && 1.0f == CLtcTable::GetSpecularReliability( CLtcTable::MaxReliableError ) );
        ASSERT_TRUE( Near( CLtcTable::GetSpecularReliability( CLtcTable::MaxReliableError + 0.5f * CLtcTable::UnreliableErrorRange ), 0.5, 1e-5 ) );
        ASSERT_TRUE( Near( CLtcTable::GetSpecularReliability( CLtcTable::MaxReliableError + CLtcTable::UnreliableErrorRange ), 0.0, 1e-5 ) && 0.0f == CLtcTable::GetSpecularReliability( 1.0f ) );
        // the lookup clamps below the smallest N.V of the table
        const CLtcTable::SEntry clamped = table.Lookup( 0.5f, 0.0f );
        const CLtcTable::SEntry atLimit = table.Lookup( 0.5f, CLtcTable::MinNormalDotView );
        for ( UInt32 k=0; k<4; ++k )
            ASSERT_TRUE( clamped.matrix[ k ] == atLimit.matrix[ k ] );

        // an independent check: a uniform ( theta, phi ) grid over the hemisphere for entries that the grid resolves ( perceptual roughness 0.5 and 1 )
        const UInt32 views[ 5 ] = { 0, 12, 24, 30, 31 };
        const UInt32 roughnesses[ 2 ] = { table.GetSize() / 2, table.GetSize() - 1 };
        for ( UInt32 rr=0; rr<2; ++rr )
        {
            for ( UInt32 vv=0; vv<5; ++vv )
            {
                const CLtcTable::SEntry& entry = table.GetEntry( roughnesses[ rr ], views[ vv ] );
                const double p = table.GetPerceptualRoughness( roughnesses[ rr ] );
                const double nov = table.GetNormalDotView( views[ vv ] );
                const double view[ 3 ] = { sqrt( 1.0 - nov * nov ), 0.0, nov };
                double magnitude = 0.0, distance = 0.0;
                const double m[ 4 ] = { entry.matrix[ 0 ], entry.matrix[ 1 ], entry.matrix[ 2 ], entry.matrix[ 3 ] };
                const UInt32 steps = 600;
                for ( UInt32 pass=0; pass<2; ++pass )
                {
                    for ( UInt32 i=0; i<steps; ++i )
                    {
                        const double theta = 0.5 * Pi * ( i + 0.5 ) / steps;
                        for ( UInt32 j=0; j<2*steps; ++j )
                        {
                            const double phi = Pi * ( j + 0.5 ) / steps;
                            const double l[ 3 ] = { sin( theta ) * cos( phi ), sin( theta ) * sin( phi ), cos( theta ) };
                            const double dOmega = sin( theta ) * ( 0.5 * Pi / steps ) * ( Pi / steps );
                            const double f = CLtcTable::BrdfTimesCosine( p * p, view, l );
                            if ( 0 == pass )
                                magnitude += f * dOmega;
                            else
                                distance += fabs( f / magnitude - CLtcTable::LtcDensity( m, l ) ) * dOmega;
                        }
                    }
                }
                ASSERT_TRUE( Near( magnitude, entry.magnitude, 0.01 ) );
                ASSERT_TRUE( Near( 0.5 * distance, entry.error, 0.01 ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LtcAreaLight: ShadeRect scales the specular term by the reliability of the fit ( the smoothest surface at the smallest N.V ) and leaves the diffuse term alone" )
    try
    {
        const CLtcTable& table = CLtcTable::GetShared();
        const double normal[ 3 ] = { 0.0, 1.0, 0.0 };
        const double origin[ 3 ] = { 0.0, 0.0, 0.0 };
        const double nov = CLtcTable::MinNormalDotView;
        const double view[ 3 ] = { sqrt( 1.0 - nov * nov ), nov, 0.0 };
        const double centre[ 3 ] = { -2.0, 1.0, 0.0 };
        // facing the point: hw x hh along ( origin - centre )
        const double hw[ 3 ] = { 0.0, 0.0, 0.5 };
        const double hh[ 3 ] = { 0.3, 0.6, 0.0 };
        const Float32 f0[ 3 ] = { 0.04f, 0.5f, 0.9f };
        const Float32 albedo[ 3 ] = { 0.8f, 0.5f, 0.2f };
        const CLtcTable::SEntry entry = table.Lookup( CLtcTable::MinPerceptualRoughness, (Float32) nov );
        const Float32 reliability = CLtcTable::GetSpecularReliability( entry.error );
        ASSERT_TRUE( entry.error > CLtcTable::MaxReliableError && reliability < 1.0f && reliability > 0.0f );
        double corners[ 12 ];
        CLtcAreaLight::MakeRectCorners( centre, hw, hh, corners );
        const double ltc = CLtcAreaLight::IntegratePolygon( table, entry.matrix, normal, view, origin, corners, 4 );
        const double cosine = CLtcAreaLight::IntegratePolygon( table, GUCEF_NULL, normal, view, origin, corners, 4 );
        ASSERT_TRUE( ltc > 0.0 && cosine > 0.0 );
        double diffuse[ 3 ], specular[ 3 ];
        CLtcAreaLight::ShadeRect( table, CLtcTable::MinPerceptualRoughness, normal, view, origin, centre, hw, hh, f0, albedo, diffuse, specular );
        for ( UInt32 c=0; c<3; ++c )
        {
            ASSERT_TRUE( Near( diffuse[ c ], albedo[ c ] * cosine, 1e-9 ) );
            const double expected = ( f0[ c ] * ( entry.magnitude - entry.fresnel ) + entry.fresnel ) * ltc * reliability;
            ASSERT_TRUE( Near( specular[ c ], expected, 1e-9 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LtcAreaLight: the cosine integral of a rect above the point is the analytic form factor ( a hemisphere sized rect gives 1 ), a rect partly below the horizon and the LTC distribution of the fit match the dense integration, a rect seen from behind gives 0" )
    try
    {
        const CLtcTable& table = CLtcTable::GetShared();
        const double normal[ 3 ] = { 0.0, 1.0, 0.0 };
        const double origin[ 3 ] = { 0.0, 0.0, 0.0 };
        double view[ 3 ];
        MakeView( 0.0, view );
        // the rect at height 1, half sizes x and y: ( 2 / pi ) ( x / sqrt( 1 + x^2 ) atan( y / sqrt( 1 + x^2 ) ) + y / sqrt( 1 + y^2 ) atan( x / sqrt( 1 + y^2 ) ) )
        const double sizes[ 4 ][ 2 ] = { { 0.3, 0.3 }, { 0.7, 1.2 }, { 3.0, 3.0 }, { 1000.0, 1000.0 } };
        for ( UInt32 i=0; i<4; ++i )
        {
            const double x = sizes[ i ][ 0 ], y = sizes[ i ][ 1 ];
            const double centre[ 3 ] = { 0.0, 1.0, 0.0 }, hw[ 3 ] = { 0.0, 0.0, y }, hh[ 3 ] = { x, 0.0, 0.0 };
            double corners[ 12 ];
            CLtcAreaLight::MakeRectCorners( centre, hw, hh, corners );
            const double analytic = ( 2.0 / Pi ) * ( x / sqrt( 1.0 + x * x ) * atan( y / sqrt( 1.0 + x * x ) ) + y / sqrt( 1.0 + y * y ) * atan( x / sqrt( 1.0 + y * y ) ) );
            const double computed = CLtcAreaLight::IntegratePolygon( table, GUCEF_NULL, normal, view, origin, corners, 4 );
            ASSERT_TRUE( Near( computed, analytic, 1e-3 ) );
            if ( x < 5.0 )
                ASSERT_TRUE( Near( NumericRectIntegral( GUCEF_NULL, normal, view, origin, centre, hw, hh, 400 ), analytic, 2e-3 ) );
        }
        // from behind: the same rect with the half vectors swapped faces away
        {
            const double centre[ 3 ] = { 0.0, 1.0, 0.0 }, hw[ 3 ] = { 1.0, 0.0, 0.0 }, hh[ 3 ] = { 0.0, 0.0, 1.0 };
            double corners[ 12 ];
            CLtcAreaLight::MakeRectCorners( centre, hw, hh, corners );
            ASSERT_TRUE( 0.0 == CLtcAreaLight::IntegratePolygon( table, GUCEF_NULL, normal, view, origin, corners, 4 ) );
        }
        // a rect that crosses the horizon of the point, seen from three view angles: the clipless approximation of the paper
        const CLtcTable::SEntry entry = table.Lookup( 0.5f, 0.8f );
        double worstCosine = 0.0, worstLtc = 0.0;
        const double tilts[ 3 ] = { 0.4, 0.9, 1.3 };
        for ( UInt32 t=0; t<3; ++t )
        {
            // a 1.6 x 0.8 rect centred 0.8 m to the side at the height 0.2 m, tilted about the z axis, facing the point; it crosses the horizon of the point
            const double a = tilts[ t ];
            const double centre[ 3 ] = { -0.8, 0.2, 0.0 };
            const double hw[ 3 ] = { 0.0, 0.0, 0.8 };
            const double hh[ 3 ] = { 0.4 * sin( a ), 0.4 * cos( a ), 0.0 };
            double v[ 3 ];
            MakeView( 0.6, v );
            double corners[ 12 ];
            CLtcAreaLight::MakeRectCorners( centre, hw, hh, corners );
            const double cosineReference = NumericRectIntegral( GUCEF_NULL, normal, v, origin, centre, hw, hh, 500 );
            const double cosineComputed = CLtcAreaLight::IntegratePolygon( table, GUCEF_NULL, normal, v, origin, corners, 4 );
            const double ltcReference = NumericRectIntegral( entry.matrix, normal, v, origin, centre, hw, hh, 500 );
            const double ltcComputed = CLtcAreaLight::IntegratePolygon( table, entry.matrix, normal, v, origin, corners, 4 );
            ASSERT_TRUE( cosineReference > 0.05 && ltcReference > 0.02 );
            if ( fabs( cosineComputed - cosineReference ) > worstCosine ) worstCosine = fabs( cosineComputed - cosineReference );
            if ( fabs( ltcComputed - ltcReference ) > worstLtc ) worstLtc = fabs( ltcComputed - ltcReference );
        }
        ASSERT_TRUE( worstCosine <= 0.01 );
        ASSERT_TRUE( worstLtc <= 0.005 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LtcAreaLight: a small distant rect light gives the result of a point light of the intensity radiance x area x cosine ( diffuse and specular within 6 percent )" )
    try
    {
        const CLtcTable& table = CLtcTable::GetShared();
        const double normal[ 3 ] = { 0.0, 1.0, 0.0 };
        const double origin[ 3 ] = { 0.0, 0.0, 0.0 };
        const Float32 roughnesses[ 2 ] = { 0.5f, 0.8f };
        const double viewAngles[ 2 ] = { 0.3, 0.9 };
        for ( UInt32 k=0; k<2; ++k )
        {
            const double p = roughnesses[ k ];
            double view[ 3 ];
            MakeView( viewAngles[ k ], view );
            // the light a little off the mirror direction of the view, 30 m away, 0.3 m square, facing the point
            const double mirror[ 3 ] = { -view[ 0 ], view[ 1 ], 0.0 };
            const double towards[ 3 ] = { mirror[ 0 ] + 0.04, mirror[ 1 ], 0.03 };
            const double tl = sqrt( towards[ 0 ] * towards[ 0 ] + towards[ 1 ] * towards[ 1 ] + towards[ 2 ] * towards[ 2 ] );
            const double distance = 30.0;
            const double l[ 3 ] = { towards[ 0 ] / tl, towards[ 1 ] / tl, towards[ 2 ] / tl };
            const double centre[ 3 ] = { l[ 0 ] * distance, l[ 1 ] * distance, l[ 2 ] * distance };
            // half vectors perpendicular to l with hw x hh along -l ... the light faces the point when hw x hh points along l ( d . facing > 0 )
            double hw[ 3 ] = { 0.0, 0.0, 1.0 };
            double hh[ 3 ] = { l[ 1 ], -l[ 0 ], 0.0 };
            const double hhLength = sqrt( hh[ 0 ] * hh[ 0 ] + hh[ 1 ] * hh[ 1 ] );
            double side = 0.15;
            for ( UInt32 i=0; i<3; ++i ) { hw[ i ] *= side; }
            for ( UInt32 i=0; i<3; ++i ) { hh[ i ] *= side / hhLength; }
            // make the facing point along l
            const double fc[ 3 ] = { hw[ 1 ] * hh[ 2 ] - hw[ 2 ] * hh[ 1 ], hw[ 2 ] * hh[ 0 ] - hw[ 0 ] * hh[ 2 ], hw[ 0 ] * hh[ 1 ] - hw[ 1 ] * hh[ 0 ] };
            if ( fc[ 0 ] * l[ 0 ] + fc[ 1 ] * l[ 1 ] + fc[ 2 ] * l[ 2 ] < 0.0 )
                for ( UInt32 i=0; i<3; ++i ) hh[ i ] = -hh[ i ];
            const Float32 f0[ 3 ] = { 0.04f, 0.5f, 0.9f };
            const Float32 albedo[ 3 ] = { 0.8f, 0.5f, 0.2f };
            double diffuse[ 3 ], specular[ 3 ];
            CLtcAreaLight::ShadeRect( table, (Float32) p, normal, view, origin, centre, hw, hh, f0, albedo, diffuse, specular );

            // the point light: intensity = area cos( phi ) with the light normal along l ( cos phi = 1 ) over distance^2
            const double area = ( 2.0 * side ) * ( 2.0 * side );
            const double illumination = area / ( distance * distance );
            const double nol = l[ 1 ];
            const double alpha = p * p;
            const double viewLocal[ 3 ] = { view[ 0 ], view[ 2 ], view[ 1 ] };
            const double lightLocal[ 3 ] = { l[ 0 ], l[ 2 ], l[ 1 ] };
            const double f = CLtcTable::BrdfTimesCosine( alpha, viewLocal, lightLocal );
            double h[ 3 ] = { view[ 0 ] + l[ 0 ], view[ 1 ] + l[ 1 ], view[ 2 ] + l[ 2 ] };
            const double hl = sqrt( h[ 0 ] * h[ 0 ] + h[ 1 ] * h[ 1 ] + h[ 2 ] * h[ 2 ] );
            const double voh = ( view[ 0 ] * h[ 0 ] + view[ 1 ] * h[ 1 ] + view[ 2 ] * h[ 2 ] ) / hl;
            const double w = pow( 1.0 - voh, 5.0 );
            for ( UInt32 c=0; c<3; ++c )
            {
                const double pointDiffuse = albedo[ c ] * nol * illumination / Pi;
                const double pointSpecular = f * ( f0[ c ] * ( 1.0 - w ) + w ) * illumination;
                ASSERT_TRUE( Near( diffuse[ c ], pointDiffuse, 0.06 * pointDiffuse ) );
                ASSERT_TRUE( Near( specular[ c ], pointSpecular, 0.06 * pointSpecular ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
