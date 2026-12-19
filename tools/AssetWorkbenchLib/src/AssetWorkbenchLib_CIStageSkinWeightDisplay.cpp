/*
 *  AssetWorkbenchLib: the skin weights of a model shown on it, and changed while it is shown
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/


#include "AssetWorkbenchLib_CIStageSkinWeightDisplay.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

CIStageSkinWeightDisplay::CIStageSkinWeightDisplay( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIStageSkinWeightDisplay::~CIStageSkinWeightDisplay()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIStageSkinWeightDisplay::GetHeatColour( Float32 weight, Float32& r, Float32& g, Float32& b )
{GUCEF_TRACE;

    // blue at 0, green at a third, yellow at two thirds, red at 1
    const Float32 w = weight > 1.0f ? 1.0f : ( weight > 0.0f ? weight : 0.0f );
    const Float32 stops[ 4 ][ 3 ] = { { 0.10f, 0.20f, 0.85f }, { 0.10f, 0.80f, 0.25f }, { 0.98f, 0.90f, 0.10f }, { 0.92f, 0.12f, 0.08f } };
    const Float32 scaled = w * 3.0f;
    Int32 at = (Int32) scaled;
    if ( at > 2 )
        at = 2;
    const Float32 t = scaled - (Float32) at;
    r = stops[ at ][ 0 ] + ( stops[ at + 1 ][ 0 ] - stops[ at ][ 0 ] ) * t;
    g = stops[ at ][ 1 ] + ( stops[ at + 1 ][ 1 ] - stops[ at ][ 1 ] ) * t;
    b = stops[ at ][ 2 ] + ( stops[ at + 1 ][ 2 ] - stops[ at ][ 2 ] ) * t;
}

/*-------------------------------------------------------------------------*/

void
CIStageSkinWeightDisplay::GetBoneColour( UInt32 bone, Float32& r, Float32& g, Float32& b )
{GUCEF_TRACE;

    // hues a golden ratio apart: neighbouring handles differ well
    Float32 hue = 0.11f + 0.6180339887f * (Float32) bone;
    hue -= (Float32) (Int32) hue;
    const Float32 saturation = 0 == bone % 3 ? 0.55f : 0.80f;
    const Float32 value = 0 == bone % 2 ? 0.95f : 0.75f;
    const Float32 h = hue * 6.0f;
    const Int32 sector = (Int32) h % 6;
    const Float32 f = h - (Float32) (Int32) h;
    const Float32 p = value * ( 1.0f - saturation );
    const Float32 q = value * ( 1.0f - saturation * f );
    const Float32 t = value * ( 1.0f - saturation * ( 1.0f - f ) );
    switch ( sector )
    {
        case 0:  r = value; g = t;     b = p;     break;
        case 1:  r = q;     g = value; b = p;     break;
        case 2:  r = p;     g = value; b = t;     break;
        case 3:  r = p;     g = q;     b = value; break;
        case 4:  r = t;     g = p;     b = value; break;
        default: r = value; g = p;     b = q;     break;
    }
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
