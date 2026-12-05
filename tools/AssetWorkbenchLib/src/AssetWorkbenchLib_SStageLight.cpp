/*
 *  AssetWorkbenchLib: one light of a stage light rig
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

#include "AssetWorkbenchLib_SStageLight.h"
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float64 Pi = 3.14159265358979323846;

Float32
ClampValue( Float32 value, Float32 low, Float32 high, Float32 fallback )
{
    if ( value != value )
        return fallback;
    return value < low ? low : ( value > high ? high : value );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SStageLight::SStageLight( void )
    : name( "Light" )
    , type( LIGHTTYPE_DIRECTIONAL )
    , space( LIGHTSPACE_CAMERA )
    , enabled( true )
    , azimuthDegrees( 0.0f )
    , elevationDegrees( 30.0f )
    , distance( 3.0f )
    , intensity( 1.0f )
    , specularFactor( 0.35f )
    , range( 0.0f )
    , spotInnerDegrees( 30.0f )
    , spotOuterDegrees( 45.0f )
    , castShadows( true )
{GUCEF_TRACE;

    colour[ 0 ] = colour[ 1 ] = colour[ 2 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
SStageLight::GetFromVector( Float32& x, Float32& y, Float32& z ) const
{GUCEF_TRACE;

    const Float64 azimuth = (Float64) azimuthDegrees * Pi / 180.0;
    const Float64 elevation = (Float64) elevationDegrees * Pi / 180.0;
    Float64 from[ 3 ] = { sin( azimuth ) * cos( elevation ), sin( elevation ), cos( azimuth ) * cos( elevation ) };
    Float64 largest = fabs( from[ 0 ] );
    for ( UInt32 i=1; i<3; ++i )
        if ( fabs( from[ i ] ) > largest )
            largest = fabs( from[ i ] );
    // a unit vector has a component of at least 0.57: there is no division by 0
    for ( UInt32 i=0; i<3; ++i )
        from[ i ] = floor( from[ i ] / largest * 100000.0 + 0.5 ) / 100000.0;
    x = (Float32) from[ 0 ];
    y = (Float32) from[ 1 ];
    z = (Float32) from[ 2 ];
}

/*-------------------------------------------------------------------------*/

void
SStageLight::GetFromDirection( Float32& x, Float32& y, Float32& z ) const
{GUCEF_TRACE;

    GetFromVector( x, y, z );
    const Float32 length = sqrtf( x*x + y*y + z*z );
    x /= length;
    y /= length;
    z /= length;
}

/*-------------------------------------------------------------------------*/

void
SStageLight::SetTravelDirection( Float64 x, Float64 y, Float64 z )
{GUCEF_TRACE;

    const Float64 length = sqrt( x*x + y*y + z*z );
    if ( !( length > 0.0 ) )
        return;
    // where the light comes from is the opposite of where it travels
    const Float64 fromX = -x / length;
    const Float64 fromY = -y / length;
    const Float64 fromZ = -z / length;
    azimuthDegrees = (Float32) ( atan2( fromX, fromZ ) * 180.0 / Pi );
    elevationDegrees = (Float32) ( asin( fromY > 1.0 ? 1.0 : ( fromY < -1.0 ? -1.0 : fromY ) ) * 180.0 / Pi );
}

/*-------------------------------------------------------------------------*/

void
SStageLight::Clamp( void )
{GUCEF_TRACE;

    if ( (Int32) type < 0 || (Int32) type >= (Int32) LIGHTTYPE_COUNT )
        type = LIGHTTYPE_DIRECTIONAL;
    if ( (Int32) space < 0 || (Int32) space >= (Int32) LIGHTSPACE_COUNT )
        space = LIGHTSPACE_CAMERA;
    azimuthDegrees = ClampValue( azimuthDegrees, -180.0f, 180.0f, 0.0f );
    elevationDegrees = ClampValue( elevationDegrees, -90.0f, 90.0f, 30.0f );
    distance = ClampValue( distance, 0.1f, 100.0f, 3.0f );
    for ( UInt32 i=0; i<3; ++i )
        colour[ i ] = ClampValue( colour[ i ], 0.0f, 1.0f, 1.0f );
    intensity = ClampValue( intensity, 0.0f, 10.0f, 1.0f );
    specularFactor = ClampValue( specularFactor, 0.0f, 2.0f, 0.35f );
    range = ClampValue( range, 0.0f, 1000.0f, 0.0f );
    spotOuterDegrees = ClampValue( spotOuterDegrees, 1.0f, 179.0f, 45.0f );
    spotInnerDegrees = ClampValue( spotInnerDegrees, 1.0f, 179.0f, 30.0f );
    if ( spotInnerDegrees > spotOuterDegrees )
        spotInnerDegrees = spotOuterDegrees;
}

/*-------------------------------------------------------------------------*/

bool
SStageLight::operator==( const SStageLight& other ) const
{GUCEF_TRACE;

    return name == other.name && type == other.type && space == other.space && enabled == other.enabled &&
           azimuthDegrees == other.azimuthDegrees && elevationDegrees == other.elevationDegrees && distance == other.distance &&
           colour[ 0 ] == other.colour[ 0 ] && colour[ 1 ] == other.colour[ 1 ] && colour[ 2 ] == other.colour[ 2 ] &&
           intensity == other.intensity && specularFactor == other.specularFactor && range == other.range &&
           spotInnerDegrees == other.spotInnerDegrees && spotOuterDegrees == other.spotOuterDegrees && castShadows == other.castShadows;
}

/*-------------------------------------------------------------------------*/

bool
SStageLight::operator!=( const SStageLight& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
