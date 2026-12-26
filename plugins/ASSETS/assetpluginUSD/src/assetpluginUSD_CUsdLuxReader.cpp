/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#include <math.h>

#include "assetpluginUSD_CUsdLuxReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUsdLuxReader::CUsdLuxReader( CUsdImportContext& context )
    : m_context( &context )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUsdLuxReader::IsLight( const CORE::CString& typeName )
{GUCEF_TRACE;

    return "SphereLight" == typeName || "DiskLight" == typeName || "RectLight" == typeName || "CylinderLight" == typeName ||
           "DistantLight" == typeName || "DomeLight" == typeName || "GeometryLight" == typeName || "PortalLight" == typeName;
}

/*-------------------------------------------------------------------------*/

bool
CUsdLuxReader::GetNumber( const CUsdPrim& prim, const char* name, Float64& out ) const
{GUCEF_TRACE;

    return CUsdAttributeReader::GetReal( prim, CORE::CString( "inputs:" ) + name, out ) || CUsdAttributeReader::GetReal( prim, name, out );
}

/*-------------------------------------------------------------------------*/

bool
CUsdLuxReader::GetFlag( const CUsdPrim& prim, const char* name, bool& out ) const
{GUCEF_TRACE;

    return CUsdAttributeReader::GetBool( prim, CORE::CString( "inputs:" ) + name, out ) || CUsdAttributeReader::GetBool( prim, name, out );
}

/*-------------------------------------------------------------------------*/

void
CUsdLuxReader::GetColour( const CUsdPrim& prim, Float32* colour ) const
{GUCEF_TRACE;

    Float64 value[ 3 ] = { 1.0, 1.0, 1.0 };
    if ( !CUsdAttributeReader::GetVector( prim, "inputs:color", 3, value ) )
        CUsdAttributeReader::GetVector( prim, "color", 3, value );
    bool useTemperature = false;
    Float64 kelvin = 6500.0;
    if ( GetFlag( prim, "enableColorTemperature", useTemperature ) && useTemperature && GetNumber( prim, "colorTemperature", kelvin ) && kelvin > 0.0 )
    {
        // the black body colour of the temperature (an approximation for 1000 K to 40000 K), relative to white
        const Float64 t = ( kelvin < 1000.0 ? 1000.0 : ( kelvin > 40000.0 ? 40000.0 : kelvin ) ) / 100.0;
        Float64 r = 255.0, g = 255.0, b = 255.0;
        if ( t <= 66.0 )
        {
            g = 99.4708025861 * log( t ) - 161.1195681661;
            b = t <= 19.0 ? 0.0 : 138.5177312231 * log( t - 10.0 ) - 305.0447927307;
        }
        else
        {
            r = 329.698727446 * pow( t - 60.0, -0.1332047592 );
            g = 288.1221695283 * pow( t - 60.0, -0.0755148492 );
        }
        r = r < 0.0 ? 0.0 : ( r > 255.0 ? 1.0 : r / 255.0 );
        g = g < 0.0 ? 0.0 : ( g > 255.0 ? 1.0 : g / 255.0 );
        b = b < 0.0 ? 0.0 : ( b > 255.0 ? 1.0 : b / 255.0 );
        value[ 0 ] *= r; value[ 1 ] *= g; value[ 2 ] *= b;
    }
    for ( UInt32 c=0; c<3; ++c )
        colour[ c ] = (Float32) value[ c ];
}

/*-------------------------------------------------------------------------*/

Float32
CUsdLuxReader::GetIntensity( const CUsdPrim& prim ) const
{GUCEF_TRACE;

    Float64 intensity = 1.0;
    Float64 exposure = 0.0;
    GetNumber( prim, "intensity", intensity );
    GetNumber( prim, "exposure", exposure );
    return (Float32) ( intensity * pow( 2.0, exposure ) );
}

/*-------------------------------------------------------------------------*/

bool
CUsdLuxReader::ReadLight( const CUsdPrim& prim, ASSETCONVERTER::CAssetLight& light )
{GUCEF_TRACE;

    const CORE::CString type = prim.GetTypeName();
    const CORE::CString subject = prim.GetPath().GetText();
    if ( "DomeLight" == type )
        return false;
    if ( "GeometryLight" == type || "PortalLight" == type )
    {
        m_context->Skipped( subject, "The " + type + " is not converted" );
        return false;
    }

    light = ASSETCONVERTER::CAssetLight();
    light.name = prim.GetName();
    GetColour( prim, light.colour );
    light.intensity = GetIntensity( prim );
    Float64 value = 0.0;
    if ( "DistantLight" == type )
    {
        light.type = ASSETCONVERTER::LIGHTTYPE_DIRECTIONAL;
        return true;
    }
    if ( "RectLight" == type )
    {
        light.type = ASSETCONVERTER::LIGHTTYPE_RECT;
        light.sourceWidth = 1.0f;
        light.sourceHeight = 1.0f;
        if ( GetNumber( prim, "width", value ) )
            light.sourceWidth = (Float32) value;
        if ( GetNumber( prim, "height", value ) )
            light.sourceHeight = (Float32) value;
        return true;
    }
    if ( "DiskLight" == type )
    {
        Float64 radius = 0.5;
        GetNumber( prim, "radius", radius );
        light.type = ASSETCONVERTER::LIGHTTYPE_RECT;
        light.sourceWidth = (Float32) ( radius * 2.0 );
        light.sourceHeight = (Float32) ( radius * 2.0 );
        m_context->ApproximatedOnce( "disklight", subject, "A disk light is converted to a rect light of the size of the disk" );
        return true;
    }

    // sphere and cylinder lights are point lights; the cone of a shaping API makes a spot light
    Float64 radius = 0.5;
    GetNumber( prim, "radius", radius );
    light.type = ASSETCONVERTER::LIGHTTYPE_POINT;
    light.sourceRadius = (Float32) radius;
    if ( "CylinderLight" == type )
        m_context->ApproximatedOnce( "cylinderlight", subject, "A cylinder light is converted to a point light of the radius of the cylinder" );
    Float64 angle = 0.0;
    if ( GetNumber( prim, "shaping:cone:angle", angle ) && angle > 0.0 && angle < 90.0 )
    {
        Float64 softness = 0.0;
        GetNumber( prim, "shaping:cone:softness", softness );
        softness = softness < 0.0 ? 0.0 : ( softness > 1.0 ? 1.0 : softness );
        const Float64 outer = angle * 3.14159265358979323846 / 180.0;
        light.type = ASSETCONVERTER::LIGHTTYPE_SPOT;
        light.outerConeAngle = (Float32) outer;
        light.innerConeAngle = (Float32) ( outer * ( 1.0 - softness ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdLuxReader::ReadDome( const CUsdPrim& prim )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    const CORE::CString subject = prim.GetPath().GetText();
    if ( m_context->Lookup( CUsdImportContext::CACHE_NODE, "dome light" ) >= 0 )
    {
        m_context->Skipped( subject, "The scene has more than one dome light: only the first one is converted" );
        return false;
    }
    m_context->Remember( CUsdImportContext::CACHE_NODE, "dome light", 1 );
    scene.m_environment.skyIntensity = GetIntensity( prim );
    scene.m_environment.hasAmbient = false;
    CORE::CString file;
    CORE::CString layer;
    if ( !CUsdAttributeReader::GetAsset( prim, "inputs:texture:file", file, layer ) && !CUsdAttributeReader::GetAsset( prim, "texture:file", file, layer ) )
        return true;
    const CORE::CString resolved = m_context->GetStage().GetResolver().Resolve( layer, file );
    if ( resolved.IsNULLOrEmpty() )
    {
        m_context->Warning( subject, "The texture " + file + " of the dome light is not found" );
        return true;
    }
    ASSETCONVERTER::CAssetTexture texture;
    texture.m_name = prim.GetName();
    texture.m_sources.push_back( resolved );
    texture.m_usage = ASSETCONVERTER::TEXTUREUSAGE_HDR;
    scene.m_textures.push_back( texture );
    scene.m_environment.skyTexture = (Int32) scene.m_textures.size() - 1;
    CORE::CString format;
    CUsdAttributeReader::GetText( prim, "inputs:texture:format", format );
    if ( format.IsNULLOrEmpty() || "automatic" == format || "latlong" == format )
        scene.m_environment.skyKind = "equirect";
    else
    {
        scene.m_environment.skyKind = "equirect";
        m_context->Approximated( subject, "The dome light texture has the format " + format + ": it is read as a latitude-longitude map" );
    }
    if ( !m_context->GetStage().GetResolver().IsPackageFile( resolved ) )
    {
        scene.AddDependency( resolved );
        scene.AddReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, resolved, CORE::CString::Empty );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
