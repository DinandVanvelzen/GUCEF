/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACESETTINGS_H
#include "gucefGEOMETRY_CSteppedSurfaceSettings.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACESETTINGS_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACESETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

Float32
Clamp( Float32 value, Float32 lowest, Float32 highest )
{GUCEF_TRACE;

    // written such that a value that is not a number gives the lowest
    return value > lowest ? ( value < highest ? value : highest ) : lowest;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSteppedSurfaceSettings::CSteppedSurfaceSettings( void )
    : m_seed( 1 )
    , m_occlusionRadius( MaxOcclusionRadius )
    , m_smoothingLimit( 0.12f )
    , m_reliefHeight( 0.08f )
    , m_reliefWavelength( 5.0f )
    , m_liquidReliefFactor( 0.3f )
    , m_edgeNoise( 0.15f )
    , m_edgeNoiseWavelength( 7.0f )
    , m_lipDrop( 0.12f )
    , m_screeHeight( 0.08f )
    , m_wallInward( 0.5f )
    , m_wallOutward( 0.5f )
    , m_wallClearHeight( 3.0f )
    , m_wallNoiseWavelength( 3.0f )
    , m_strataPeriod( 4.0f )
    , m_wallRowHeight( 0.75f )
    , m_footDepth( 0.5f )
    , m_skirtDepth( 0.5f )
    , m_voidDepth( 30.0f )
    , m_liquidStep( 0.5f )
    , m_deckThickness( 0.4f )
    , m_deckBeamWidth( 0.3f )
    , m_deckBeamHeight( 0.2f )
{GUCEF_TRACE;

    static const Float32 strata[ StrataCount ] = { 0.9f, 1.0f, 0.8f, -0.2f, -0.9f, -1.0f, -0.4f, 0.5f, 0.6f, 0.4f, -0.5f, -0.6f, 0.3f, 0.7f, 0.2f, 0.0f };
    for ( UInt32 i=0; i<StrataCount; ++i )
        m_strata[ i ] = strata[ i ];
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetSeed( UInt32 seed )
{GUCEF_TRACE;

    m_seed = seed;
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetOcclusionRadius( UInt32 cells )
{GUCEF_TRACE;

    m_occlusionRadius = cells < (UInt32) MaxOcclusionRadius ? cells : (UInt32) MaxOcclusionRadius;
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetStrata( UInt32 index, Float32 value )
{GUCEF_TRACE;

    if ( index < StrataCount )
        m_strata[ index ] = Clamp( value, -1.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetSmoothingLimit( Float32 value )
{GUCEF_TRACE;

    m_smoothingLimit = Clamp( value, 0.0f, 0.15f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetReliefHeight( Float32 value )
{GUCEF_TRACE;

    m_reliefHeight = Clamp( value, 0.0f, 0.1f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetReliefWavelength( Float32 value )
{GUCEF_TRACE;

    m_reliefWavelength = Clamp( value, 1.0f, 1000.0f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetLiquidReliefFactor( Float32 value )
{GUCEF_TRACE;

    m_liquidReliefFactor = Clamp( value, 0.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetEdgeNoise( Float32 value )
{GUCEF_TRACE;

    m_edgeNoise = Clamp( value, 0.0f, 0.35f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetEdgeNoiseWavelength( Float32 value )
{GUCEF_TRACE;

    m_edgeNoiseWavelength = Clamp( value, 2.0f, 1000.0f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetLipDrop( Float32 value )
{GUCEF_TRACE;

    m_lipDrop = Clamp( value, 0.0f, 0.2f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetScreeHeight( Float32 value )
{GUCEF_TRACE;

    m_screeHeight = Clamp( value, 0.0f, 0.1f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetWallInward( Float32 value )
{GUCEF_TRACE;

    m_wallInward = Clamp( value, 0.0f, 0.5f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetWallOutward( Float32 value )
{GUCEF_TRACE;

    m_wallOutward = Clamp( value, 0.0f, 0.5f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetWallClearHeight( Float32 value )
{GUCEF_TRACE;

    m_wallClearHeight = Clamp( value, 3.0f, 1000.0f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetWallNoiseWavelength( Float32 value )
{GUCEF_TRACE;

    m_wallNoiseWavelength = Clamp( value, 0.5f, 1000.0f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetStrataPeriod( Float32 value )
{GUCEF_TRACE;

    m_strataPeriod = Clamp( value, 0.5f, 1000.0f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetWallRowHeight( Float32 value )
{GUCEF_TRACE;

    m_wallRowHeight = Clamp( value, 0.1f, 1000.0f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetFootDepth( Float32 value )
{GUCEF_TRACE;

    m_footDepth = Clamp( value, 0.0f, 10.0f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetSkirtDepth( Float32 value )
{GUCEF_TRACE;

    m_skirtDepth = Clamp( value, 0.0f, 10.0f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetVoidDepth( Float32 value )
{GUCEF_TRACE;

    m_voidDepth = Clamp( value, 1.0f, 1000.0f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetLiquidStep( Float32 value )
{GUCEF_TRACE;

    m_liquidStep = Clamp( value, 0.0f, 1000.0f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetDeckThickness( Float32 value )
{GUCEF_TRACE;

    m_deckThickness = Clamp( value, 0.01f, 10.0f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetDeckBeamWidth( Float32 value )
{GUCEF_TRACE;

    m_deckBeamWidth = Clamp( value, 0.0f, 0.5f );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceSettings::SetDeckBeamHeight( Float32 value )
{GUCEF_TRACE;

    m_deckBeamHeight = Clamp( value, 0.0f, 0.25f );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
