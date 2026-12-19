/*
 *  gucefMATERIAL: a subsurface scattering profile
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

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#include "gucefMATERIAL_CSubsurfaceProfile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const double Pi = 3.14159265358979323846;

CORE::CString
ReadString( const CORE::CDataNode& node, const char* name, const CORE::CString& defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant value = node.GetAttributeValueOrChildValueByName( name );
    return value.IsInitialized() ? value.AsString( defaultValue ) : defaultValue;
}

void
ReadFloats( const CORE::CDataNode& node, const char* name, Float32* values, const Float32* defaults, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        values[ i ] = defaults[ i ];
    CORE::CDataNode::TVariantVector list;
    if ( node.GetValuesOfChildByName( name, list ) )
        for ( UInt32 i=0; i<count && i<list.size(); ++i )
            values[ i ] = list[ i ].AsFloat32( defaults[ i ] );
}

void
WriteFloats( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CDataNode::TVariantVector list;
    for ( UInt32 i=0; i<count; ++i )
        list.push_back( CORE::CVariant( values[ i ] ) );
    node.SetValuesOfChildByName( name, list );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSubsurfaceProfile::CSubsurfaceProfile( void )
    : name()
    , source()
    , model( "burley" )
    , ior( 1.4f )
    , roughness0( 0.75f )
    , roughness1( 1.3f )
    , lobeMix( 0.85f )
    , extinctionScale( 1.0f )
    , normalScale( 1.0f )
    , scatteringDistribution( 0.0f )
    , transmissionMode( "regular" )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        surfaceAlbedo[ i ] = 1.0f;
        meanFreePath[ i ] = 0.001f;
        tint[ i ] = 1.0f;
        transmissionTint[ i ] = 1.0f;
        boundaryColorBleed[ i ] = 1.0f;
    }
    thicknessRemap[ 0 ] = 0.0f;
    thicknessRemap[ 1 ] = 0.005f;
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceProfile::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( "burley" != model )
    {
        problem = "the model '" + model + "' is not known";
        return false;
    }
    if ( "regular" != transmissionMode && "thin" != transmissionMode )
    {
        problem = "the transmission mode '" + transmissionMode + "' is not known";
        return false;
    }
    for ( UInt32 i=0; i<3; ++i )
        if ( !( meanFreePath[ i ] >= 0.0f ) )
        {
            problem = "the mean free path is negative";
            return false;
        }
    if ( !( thicknessRemap[ 0 ] >= 0.0f ) || !( thicknessRemap[ 1 ] >= thicknessRemap[ 0 ] ) )
    {
        problem = "the thickness range is not ordered or negative";
        return false;
    }
    if ( !( ior > 1.0f ) )
    {
        problem = "the index of refraction is not above 1";
        return false;
    }
    if ( !( extinctionScale > 0.0f ) )
    {
        problem = "the extinction scale is not above 0";
        return false;
    }
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceProfile::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "format", "gupsss" );
    node.SetAttribute( "version", (UInt32) 1 );
    node.SetAttribute( "name", name );
    node.SetAttribute( "source", source );
    node.SetAttribute( "model", model );
    WriteFloats( node, "surfaceAlbedo", surfaceAlbedo, 3 );
    WriteFloats( node, "meanFreePath", meanFreePath, 3 );
    WriteFloats( node, "tint", tint, 3 );
    WriteFloats( node, "transmissionTint", transmissionTint, 3 );
    WriteFloats( node, "thicknessRemap", thicknessRemap, 2 );
    node.SetAttribute( "ior", ior );
    node.SetAttribute( "roughness0", roughness0 );
    node.SetAttribute( "roughness1", roughness1 );
    node.SetAttribute( "lobeMix", lobeMix );
    node.SetAttribute( "extinctionScale", extinctionScale );
    node.SetAttribute( "normalScale", normalScale );
    node.SetAttribute( "scatteringDistribution", scatteringDistribution );
    WriteFloats( node, "boundaryColorBleed", boundaryColorBleed, 3 );
    node.SetAttribute( "transmissionMode", transmissionMode );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceProfile::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CSubsurfaceProfile d;
    *this = d;
    name = ReadString( node, "name", d.name );
    source = ReadString( node, "source", d.source );
    model = ReadString( node, "model", d.model );
    ReadFloats( node, "surfaceAlbedo", surfaceAlbedo, d.surfaceAlbedo, 3 );
    ReadFloats( node, "meanFreePath", meanFreePath, d.meanFreePath, 3 );
    ReadFloats( node, "tint", tint, d.tint, 3 );
    ReadFloats( node, "transmissionTint", transmissionTint, d.transmissionTint, 3 );
    ReadFloats( node, "thicknessRemap", thicknessRemap, d.thicknessRemap, 2 );
    ior = node.GetAttributeValueOrChildValueByName( "ior" ).AsFloat32( d.ior );
    roughness0 = node.GetAttributeValueOrChildValueByName( "roughness0" ).AsFloat32( d.roughness0 );
    roughness1 = node.GetAttributeValueOrChildValueByName( "roughness1" ).AsFloat32( d.roughness1 );
    lobeMix = node.GetAttributeValueOrChildValueByName( "lobeMix" ).AsFloat32( d.lobeMix );
    extinctionScale = node.GetAttributeValueOrChildValueByName( "extinctionScale" ).AsFloat32( d.extinctionScale );
    normalScale = node.GetAttributeValueOrChildValueByName( "normalScale" ).AsFloat32( d.normalScale );
    scatteringDistribution = node.GetAttributeValueOrChildValueByName( "scatteringDistribution" ).AsFloat32( d.scatteringDistribution );
    ReadFloats( node, "boundaryColorBleed", boundaryColorBleed, d.boundaryColorBleed, 3 );
    transmissionMode = ReadString( node, "transmissionMode", d.transmissionMode );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceProfile::HasSameValues( const CSubsurfaceProfile& other ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        if ( surfaceAlbedo[ i ] != other.surfaceAlbedo[ i ] || meanFreePath[ i ] != other.meanFreePath[ i ] || tint[ i ] != other.tint[ i ] ||
             transmissionTint[ i ] != other.transmissionTint[ i ] || boundaryColorBleed[ i ] != other.boundaryColorBleed[ i ] )
            return false;
    return model == other.model && transmissionMode == other.transmissionMode && thicknessRemap[ 0 ] == other.thicknessRemap[ 0 ] &&
           thicknessRemap[ 1 ] == other.thicknessRemap[ 1 ] && ior == other.ior && roughness0 == other.roughness0 && roughness1 == other.roughness1 &&
           lobeMix == other.lobeMix && extinctionScale == other.extinctionScale && normalScale == other.normalScale &&
           scatteringDistribution == other.scatteringDistribution;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSubsurfaceProfile::GetUnsupportedControls( void ) const
{GUCEF_TRACE;

    CORE::CString controls;
    if ( 0.0f != scatteringDistribution )
        controls = "scatteringDistribution";
    for ( UInt32 i=0; i<3; ++i )
    {
        if ( 1.0f != boundaryColorBleed[ i ] )
        {
            if ( !controls.IsNULLOrEmpty() )
                controls += ", ";
            controls += "boundaryColorBleed";
            break;
        }
    }
    return controls;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSubsurfaceProfile::GetUnsupportedControlReasons( void ) const
{GUCEF_TRACE;

    CORE::CString reasons;
    if ( 0.0f != scatteringDistribution )
    {
        reasons = "scatteringDistribution (missing: the function by which the value changes the scattering of the Burley profile; the Burley profile of Christensen "
                  "and Burley 2015 has no phase function term and the Unreal documentation names the control without defining that function)";
    }
    for ( UInt32 i=0; i<3; ++i )
    {
        if ( 1.0f != boundaryColorBleed[ i ] )
        {
            if ( !reasons.IsNULLOrEmpty() )
                reasons += "; ";
            reasons += "boundaryColorBleed (missing: the function by which the colour tints the taps of the screen space kernel that fall outside the surface; the kernel "
                       "edge of Jimenez et al. 2015 replaces such a tap by the centre sample without a colour, and the Unreal documentation names the control without defining the function)";
            break;
        }
    }
    return reasons;
}

/*-------------------------------------------------------------------------*/

Float32
CSubsurfaceProfile::GetSpecularF0( void ) const
{GUCEF_TRACE;

    const Float32 f = ( ior - 1.0f ) / ( ior + 1.0f );
    return f * f;
}

/*-------------------------------------------------------------------------*/

Float32
CSubsurfaceProfile::BurleyShapeFactor( Float32 albedo )
{GUCEF_TRACE;

    const Float32 x = fabsf( albedo - 0.8f );
    return 1.85f - albedo + 7.0f * x * x * x;
}

/*-------------------------------------------------------------------------*/

void
CSubsurfaceProfile::GetBurleyScales( Float32 scales[ 3 ] ) const
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        scales[ c ] = meanFreePath[ c ] / ( extinctionScale * BurleyShapeFactor( surfaceAlbedo[ c ] ) );
}

/*-------------------------------------------------------------------------*/

Float32
CSubsurfaceProfile::BurleyProfile( Float32 r, Float32 d )
{GUCEF_TRACE;

    if ( !( d > 0.0f ) || !( r > 0.0f ) )
        return 0.0f;
    return (Float32) ( ( exp( -(double) r / d ) + exp( -(double) r / ( 3.0 * d ) ) ) / ( 8.0 * Pi * d * r ) );
}

/*-------------------------------------------------------------------------*/

Float32
CSubsurfaceProfile::BurleyCdf( Float32 r, Float32 d )
{GUCEF_TRACE;

    if ( !( d > 0.0f ) || !( r > 0.0f ) )
        return 0.0f;
    return (Float32) ( 1.0 - 0.25 * exp( -(double) r / d ) - 0.75 * exp( -(double) r / ( 3.0 * d ) ) );
}

/*-------------------------------------------------------------------------*/

Float32
CSubsurfaceProfile::BurleyTransmission( Float32 thickness, Float32 d )
{GUCEF_TRACE;

    if ( !( d > 0.0f ) )
        return 0.0f;
    if ( !( thickness > 0.0f ) )
        return 1.0f;
    return (Float32) ( 0.25 * exp( -(double) thickness / d ) + 0.75 * exp( -(double) thickness / ( 3.0 * d ) ) );
}

/*-------------------------------------------------------------------------*/

Float32
CSubsurfaceProfile::BurleyRadius( Float32 percentile, Float32 d )
{GUCEF_TRACE;

    if ( !( d > 0.0f ) || !( percentile > 0.0f ) || !( percentile < 1.0f ) )
        return 0.0f;
    double low = 0.0, high = 400.0 * d;
    for ( UInt32 i=0; i<200; ++i )
    {
        const double mid = 0.5 * ( low + high );
        const double cdf = 1.0 - 0.25 * exp( -mid / d ) - 0.75 * exp( -mid / ( 3.0 * d ) );
        if ( cdf < percentile )
            low = mid;
        else
            high = mid;
    }
    return (Float32) ( 0.5 * ( low + high ) );
}

/*-------------------------------------------------------------------------*/

Float32
CSubsurfaceProfile::BurleyMarginal( Float32 x, Float32 d )
{GUCEF_TRACE;

    const double ax = fabs( (double) x );
    if ( !( d > 0.0f ) || !( ax > 0.0 ) )
        return 0.0f;
    // P( x ) = 2 integral g( | x | cosh( t ) ) dt with g( r ) = r R( r ) = ( exp( -r / d ) + exp( -r / ( 3 d ) ) ) / ( 8 pi d )
    const double limit = 60.0 * d;
    const double top = ax >= limit ? 0.0 : acosh( limit / ax );
    const UInt32 steps = 256;
    double sum = 0.0;
    for ( UInt32 i=0; i<=steps; ++i )
    {
        const double t = top * (double) i / (double) steps;
        const double r = ax * cosh( t );
        const double g = ( exp( -r / d ) + exp( -r / ( 3.0 * d ) ) ) / ( 8.0 * Pi * d );
        sum += ( 0 == i || steps == i ) ? 0.5 * g : g;
    }
    return (Float32) ( 2.0 * sum * top / (double) steps );
}

/*-------------------------------------------------------------------------*/

Float32
CSubsurfaceProfile::BurleyMarginalIntegral( Float32 a, Float32 b, Float32 d )
{GUCEF_TRACE;

    if ( !( b > a ) || !( d > 0.0f ) )
        return 0.0f;
    // x = a + ( b - a ) u^4: the substitution takes the logarithmic singularity of the marginal at 0 out of the integrand
    const UInt32 steps = 400;
    double sum = 0.0;
    for ( UInt32 i=0; i<steps; ++i )
    {
        const double u = ( (double) i + 0.5 ) / (double) steps;
        const double x = (double) a + ( (double) b - (double) a ) * u * u * u * u;
        const double dx = 4.0 * ( (double) b - (double) a ) * u * u * u;
        sum += (double) BurleyMarginal( (Float32) x, d ) * dx;
    }
    return (Float32) ( sum / (double) steps );
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceProfile::BuildSeparableKernel( UInt32 taps, Float32 range, Float32* offsets, Float32* weights ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( taps < 2 || GUCEF_NULL == offsets || GUCEF_NULL == weights || !( range > 0.0f ) || !( range < 1.0f ) || !IsValid( problem ) )
        return false;

    Float32 scales[ 3 ];
    GetBurleyScales( scales );
    Float32 radius = 0.0f;
    for ( UInt32 c=0; c<3; ++c )
    {
        const Float32 r = BurleyRadius( range, scales[ c ] );
        radius = r > radius ? r : radius;
    }
    if ( !( radius > 0.0f ) )
        return false;

    // the non negative side: the centre and the positive offsets
    GUCEF::vector< Float32 > positive( taps, 0.0f );
    for ( UInt32 k=1; k<taps; ++k )
    {
        const Float32 f = (Float32) k / (Float32) ( taps - 1 );
        positive[ k ] = radius * f * f;
    }
    for ( UInt32 c=0; c<3; ++c )
    {
        GUCEF::vector< double > cell( taps, 0.0 );
        double total = 0.0;
        for ( UInt32 k=0; k<taps; ++k )
        {
            const Float32 low = 0 == k ? 0.0f : 0.5f * ( positive[ k - 1 ] + positive[ k ] );
            const Float32 high = k + 1 == taps ? radius : 0.5f * ( positive[ k ] + positive[ k + 1 ] );
            // a cell is both sides of the axis for the centre, one side for the others
            cell[ k ] = (double) BurleyMarginalIntegral( low, high, scales[ c ] );
            if ( 0 == k )
                cell[ k ] *= 2.0;
            total += 0 == k ? cell[ k ] : 2.0 * cell[ k ];
        }
        if ( !( total > 0.0 ) )
            return false;
        for ( UInt32 k=0; k<taps; ++k )
        {
            const Float32 weight = (Float32) ( cell[ k ] / total );
            weights[ 3 * k + c ] = weight;
            if ( k > 0 )
                weights[ 3 * ( taps - 1 + k ) + c ] = weight;
        }
    }
    for ( UInt32 k=0; k<taps; ++k )
    {
        offsets[ k ] = positive[ k ];
        if ( k > 0 )
            offsets[ taps - 1 + k ] = -positive[ k ];
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
