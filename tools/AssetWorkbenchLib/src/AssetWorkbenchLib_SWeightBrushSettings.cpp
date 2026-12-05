/*
 *  AssetWorkbenchLib: the settings of the weight paint brush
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

#include "AssetWorkbenchLib_SWeightBrushSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SWeightBrushSettings::SWeightBrushSettings( void )
    : mode( MODE_ADD )
    , falloff( FALLOFF_SMOOTH )
    , radius( 0.0f )
    , strength( 0.5f )
    , value( 1.0f )
    , alongSurface( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
SWeightBrushSettings::Clamp( void )
{GUCEF_TRACE;

    if ( (Int32) mode < 0 || (Int32) mode >= (Int32) MODE_COUNT )
        mode = MODE_ADD;
    if ( (Int32) falloff < 0 || (Int32) falloff >= (Int32) FALLOFF_COUNT )
        falloff = FALLOFF_SMOOTH;
    if ( !( radius > 0.0f ) )
        radius = 0.0f;
    strength = strength > 1.0f ? 1.0f : ( strength > 0.01f ? strength : 0.01f );
    value = value > 1.0f ? 1.0f : ( value > 0.0f ? value : 0.0f );
}

/*-------------------------------------------------------------------------*/

Float32
SWeightBrushSettings::GetFalloffAt( Float32 distance, Float32 brushRadius ) const
{GUCEF_TRACE;

    if ( !( brushRadius > 0.0f ) || distance >= brushRadius )
        return 0.0f;
    const Float32 t = distance > 0.0f ? distance / brushRadius : 0.0f;
    if ( FALLOFF_CONSTANT == falloff )
        return 1.0f;
    if ( FALLOFF_LINEAR == falloff )
        return 1.0f - t;
    return 1.0f - t * t * ( 3.0f - 2.0f * t );
}

/*-------------------------------------------------------------------------*/

const char*
SWeightBrushSettings::GetModeName( EMode mode )
{GUCEF_TRACE;

    switch ( mode )
    {
        case MODE_ADD:          return "Add";
        case MODE_SUBTRACT:     return "Subtract";
        case MODE_SMOOTH:       return "Smooth";
        case MODE_SET:          return "Set value";
        default:                return "Add";
    }
}

/*-------------------------------------------------------------------------*/

const char*
SWeightBrushSettings::GetFalloffName( EFalloff falloff )
{GUCEF_TRACE;

    switch ( falloff )
    {
        case FALLOFF_LINEAR:    return "Linear";
        case FALLOFF_CONSTANT:  return "Constant";
        default:                return "Smooth";
    }
}

/*-------------------------------------------------------------------------*/

bool
SWeightBrushSettings::ParseMode( const CORE::CString& name, EMode& mode )
{GUCEF_TRACE;

    const CORE::CString text = name.Lowercase();
    if ( "add" == text )
        mode = MODE_ADD;
    else if ( "subtract" == text || "sub" == text )
        mode = MODE_SUBTRACT;
    else if ( "smooth" == text )
        mode = MODE_SMOOTH;
    else if ( "set" == text )
        mode = MODE_SET;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
SWeightBrushSettings::ParseFalloff( const CORE::CString& name, EFalloff& falloff )
{GUCEF_TRACE;

    const CORE::CString text = name.Lowercase();
    if ( "smooth" == text )
        falloff = FALLOFF_SMOOTH;
    else if ( "linear" == text )
        falloff = FALLOFF_LINEAR;
    else if ( "constant" == text )
        falloff = FALLOFF_CONSTANT;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
SWeightBrushSettings::IsEqual( const SWeightBrushSettings& other ) const
{GUCEF_TRACE;

    return mode == other.mode && falloff == other.falloff && radius == other.radius && strength == other.strength &&
           value == other.value && alongSurface == other.alongSurface;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
