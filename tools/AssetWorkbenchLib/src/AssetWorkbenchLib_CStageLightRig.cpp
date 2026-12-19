/*
 *  AssetWorkbenchLib: the editable light rig of a stage and the rigs the workbench ships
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

#include "AssetWorkbenchLib_CStageLightRig.h"
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CStageLightRig::ClassTypeName = "GUCEF::ASSETWORKBENCH::CStageLightRig";
const CORE::CString CStageLightRig::RigNodeName = "LightRig";
const CORE::CString CStageLightRig::LightListNodeName = "Lights";
const CORE::CString CStageLightRig::LightNodeName = "Light";
const CORE::CString CStageLightRig::NameAttribute = "name";
const CORE::CString CStageLightRig::AmbientAttribute = "ambient";
const CORE::CString CStageLightRig::ShadowsAttribute = "shadows";
const CORE::CString CStageLightRig::ShadowMapSizeAttribute = "shadowMapSize";
const CORE::CString CStageLightRig::TypeAttribute = "type";
const CORE::CString CStageLightRig::SpaceAttribute = "space";
const CORE::CString CStageLightRig::EnabledAttribute = "enabled";
const CORE::CString CStageLightRig::AzimuthAttribute = "azimuthDegrees";
const CORE::CString CStageLightRig::ElevationAttribute = "elevationDegrees";
const CORE::CString CStageLightRig::DistanceAttribute = "distance";
const CORE::CString CStageLightRig::ColourAttribute = "colour";
const CORE::CString CStageLightRig::IntensityAttribute = "intensity";
const CORE::CString CStageLightRig::SpecularFactorAttribute = "specularFactor";
const CORE::CString CStageLightRig::RangeAttribute = "range";
const CORE::CString CStageLightRig::SpotInnerAttribute = "spotInnerDegrees";
const CORE::CString CStageLightRig::SpotOuterAttribute = "spotOuterDegrees";
const CORE::CString CStageLightRig::CastShadowsAttribute = "castShadows";
const UInt32 CStageLightRig::MaxLights;
const UInt32 CStageLightRig::DefaultShadowMapSize;
const UInt32 CStageLightRig::SeededRigCount;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const CORE::CString SeededRigNames[ CStageLightRig::SeededRigCount ] = { "Studio", "Three point", "Flat", "Dim", "Product" };
const char* const LightTypeNames[ SStageLight::LIGHTTYPE_COUNT ] = { "directional", "point", "spot" };
const char* const LightSpaceNames[ SStageLight::LIGHTSPACE_COUNT ] = { "camera", "world" };

/** Per seeded rig: the strength of the fill, key and rim light, the ambient light and how much of the lights the highlights get */
struct SSeededStrengths
{
    Float32 light[ 3 ];
    Float32 ambient;
    Float32 specularFactor;
};

const SSeededStrengths SeededStrengths[ CStageLightRig::SeededRigCount ] =
{
    { { 0.30f, 0.95f, 0.00f }, 0.22f, 0.35f },     // studio
    { { 0.35f, 0.85f, 0.60f }, 0.12f, 0.35f },     // three point
    { { 0.00f, 0.00f, 0.00f }, 1.00f, 0.35f },     // flat: ambient light only
    { { 0.00f, 0.35f, 0.00f }, 0.08f, 0.35f },     // dim
    { { 0.50f, 1.30f, 1.10f }, 0.18f, 0.50f }      // product: for dark materials such as metal, the highlights of light ones burn out
};

CORE::CString
FloatText( Float32 value )
{
    return CORE::Float64ToRoundTripString( (Float64) value );
}

CORE::CString
ColourText( const Float32* colour )
{
    CORE::CString text = FloatText( colour[ 0 ] );
    text += ",";
    text += FloatText( colour[ 1 ] );
    text += ",";
    text += FloatText( colour[ 2 ] );
    return text;
}

Float32
ReadFloat( const CORE::CDataNode& node, const CORE::CString& attribute, Float32 fallback )
{
    const CORE::CString text = node.GetAttributeValueOrChildValueByName( attribute ).AsString( CORE::CString::Empty, true );
    Float64 value = 0.0;
    if ( CORE::TryParseFloat64Invariant( text.Trim( true ).Trim( false ), value ) )
        return (Float32) value;
    return fallback;
}

/** "r,g,b" with channels of 0 to 1, or "#rrggbb"; the colour stays when the text is neither */
void
ReadColour( const CORE::CDataNode& node, const CORE::CString& attribute, Float32* colour )
{
    const CORE::CString text = node.GetAttributeValueOrChildValueByName( attribute ).AsString( CORE::CString::Empty, true );
    if ( text.IsNULLOrEmpty() )
        return;
    if ( 0 == text.HasChar( '#' ) )
    {
        GUI::CColour hex;
        if ( GUI::CColour::FromString( text, hex ) )
        {
            colour[ 0 ] = (Float32) hex.r / 255.0f;
            colour[ 1 ] = (Float32) hex.g / 255.0f;
            colour[ 2 ] = (Float32) hex.b / 255.0f;
        }
        return;
    }
    const CORE::CString::StringVector parts = text.ParseElements( ',', false );
    if ( parts.size() < 3 )
        return;
    Float32 read[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
    {
        Float64 value = 0.0;
        if ( !CORE::TryParseFloat64Invariant( parts[ i ].Trim( true ).Trim( false ), value ) )
            return;
        read[ i ] = (Float32) value;
    }
    for ( UInt32 i=0; i<3; ++i )
        colour[ i ] = read[ i ];
}

Int32
ReadName( const CORE::CDataNode& node, const CORE::CString& attribute, const char* const* names, Int32 count, Int32 fallback )
{
    const CORE::CString text = node.GetAttributeValueOrChildValueByName( attribute ).AsString( CORE::CString::Empty, true );
    for ( Int32 i=0; i<count; ++i )
        if ( text == names[ i ] )
            return i;
    return fallback;
}

void
SaveLight( const SStageLight& light, CORE::CDataNode& node )
{
    const Int32 type = (Int32) light.type >= 0 && (Int32) light.type < (Int32) SStageLight::LIGHTTYPE_COUNT ? (Int32) light.type : 0;
    const Int32 space = (Int32) light.space >= 0 && (Int32) light.space < (Int32) SStageLight::LIGHTSPACE_COUNT ? (Int32) light.space : 0;
    node.SetAttribute( CStageLightRig::NameAttribute, light.name );
    node.SetAttribute( CStageLightRig::TypeAttribute, CORE::CString( LightTypeNames[ type ] ) );
    node.SetAttribute( CStageLightRig::SpaceAttribute, CORE::CString( LightSpaceNames[ space ] ) );
    node.SetAttribute( CStageLightRig::EnabledAttribute, light.enabled );
    node.SetAttribute( CStageLightRig::AzimuthAttribute, FloatText( light.azimuthDegrees ) );
    node.SetAttribute( CStageLightRig::ElevationAttribute, FloatText( light.elevationDegrees ) );
    node.SetAttribute( CStageLightRig::DistanceAttribute, FloatText( light.distance ) );
    node.SetAttribute( CStageLightRig::ColourAttribute, ColourText( light.colour ) );
    node.SetAttribute( CStageLightRig::IntensityAttribute, FloatText( light.intensity ) );
    node.SetAttribute( CStageLightRig::SpecularFactorAttribute, FloatText( light.specularFactor ) );
    node.SetAttribute( CStageLightRig::RangeAttribute, FloatText( light.range ) );
    node.SetAttribute( CStageLightRig::SpotInnerAttribute, FloatText( light.spotInnerDegrees ) );
    node.SetAttribute( CStageLightRig::SpotOuterAttribute, FloatText( light.spotOuterDegrees ) );
    node.SetAttribute( CStageLightRig::CastShadowsAttribute, light.castShadows );
}

void
LoadLight( const CORE::CDataNode& node, SStageLight& light )
{
    light = SStageLight();
    light.name = node.GetAttributeValueOrChildValueByName( CStageLightRig::NameAttribute ).AsString( light.name, true );
    light.type = static_cast< SStageLight::ELightType >( ReadName( node, CStageLightRig::TypeAttribute, LightTypeNames, SStageLight::LIGHTTYPE_COUNT, light.type ) );
    light.space = static_cast< SStageLight::ELightSpace >( ReadName( node, CStageLightRig::SpaceAttribute, LightSpaceNames, SStageLight::LIGHTSPACE_COUNT, light.space ) );
    light.enabled = node.GetAttributeValueOrChildValueByName( CStageLightRig::EnabledAttribute ).AsBool( light.enabled, true );
    light.azimuthDegrees = ReadFloat( node, CStageLightRig::AzimuthAttribute, light.azimuthDegrees );
    light.elevationDegrees = ReadFloat( node, CStageLightRig::ElevationAttribute, light.elevationDegrees );
    light.distance = ReadFloat( node, CStageLightRig::DistanceAttribute, light.distance );
    ReadColour( node, CStageLightRig::ColourAttribute, light.colour );
    light.intensity = ReadFloat( node, CStageLightRig::IntensityAttribute, light.intensity );
    light.specularFactor = ReadFloat( node, CStageLightRig::SpecularFactorAttribute, light.specularFactor );
    light.range = ReadFloat( node, CStageLightRig::RangeAttribute, light.range );
    light.spotInnerDegrees = ReadFloat( node, CStageLightRig::SpotInnerAttribute, light.spotInnerDegrees );
    light.spotOuterDegrees = ReadFloat( node, CStageLightRig::SpotOuterAttribute, light.spotOuterDegrees );
    light.castShadows = node.GetAttributeValueOrChildValueByName( CStageLightRig::CastShadowsAttribute ).AsBool( light.castShadows, true );
    light.Clamp();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStageLightRig::CStageLightRig( void )
    : CORE::CIConfigurable()
    , name()
    , shadows( false )
    , shadowMapSize( DefaultShadowMapSize )
    , lights()
{GUCEF_TRACE;

    ambient[ 0 ] = ambient[ 1 ] = ambient[ 2 ] = 0.2f;
}

/*-------------------------------------------------------------------------*/

CStageLightRig::~CStageLightRig()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CStageLightRig::AddLight( const SStageLight& light )
{GUCEF_TRACE;

    if ( lights.size() >= (size_t) MaxLights )
        return false;
    lights.push_back( light );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStageLightRig::GetSeededRigName( UInt32 index )
{GUCEF_TRACE;

    return index < SeededRigCount ? SeededRigNames[ index ] : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

Int32
CStageLightRig::FindSeededRig( const CORE::CString& rigName )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<SeededRigCount; ++i )
        if ( SeededRigNames[ i ] == rigName )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CStageLightRig::MakeSeeded( UInt32 index, CStageLightRig& rig )
{GUCEF_TRACE;

    if ( index >= SeededRigCount )
        return false;

    // the directions the fill, key and rim light travel in, in camera space: from the lower right, from the upper left and from
    // behind. The fill light stands first: the light of the lights of a scene is added up in their order, and the rounding of
    // the sums, and with it the exact pixels, depends on that order
    static const Float64 directions[ 3 ][ 3 ] = { { -0.6, 0.3, -1.0 }, { 0.5, -0.7, -1.0 }, { 0.2, -0.2, 1.0 } };
    static const Float32 colours[ 3 ][ 3 ] = { { 0.78f, 0.86f, 1.0f }, { 1.0f, 0.97f, 0.92f }, { 1.0f, 1.0f, 1.0f } };
    static const char* const lightNames[ 3 ] = { "Fill", "Key", "Rim" };

    const SSeededStrengths& strengths = SeededStrengths[ index ];
    rig.name = SeededRigNames[ index ];
    rig.ambient[ 0 ] = rig.ambient[ 1 ] = rig.ambient[ 2 ] = strengths.ambient;
    rig.shadows = false;
    rig.shadowMapSize = DefaultShadowMapSize;
    rig.lights.clear();
    for ( UInt32 i=0; i<3; ++i )
    {
        SStageLight light;
        light.name = lightNames[ i ];
        light.SetTravelDirection( directions[ i ][ 0 ], directions[ i ][ 1 ], directions[ i ][ 2 ] );
        for ( UInt32 c=0; c<3; ++c )
            light.colour[ c ] = colours[ i ][ c ];
        light.intensity = strengths.light[ i ];
        light.specularFactor = strengths.specularFactor;
        light.enabled = strengths.light[ i ] > 0.0f;
        rig.lights.push_back( light );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStageLightRig::operator==( const CStageLightRig& other ) const
{GUCEF_TRACE;

    if ( !( name == other.name ) || shadows != other.shadows || shadowMapSize != other.shadowMapSize || lights.size() != other.lights.size() ||
         ambient[ 0 ] != other.ambient[ 0 ] || ambient[ 1 ] != other.ambient[ 1 ] || ambient[ 2 ] != other.ambient[ 2 ] )
        return false;
    for ( size_t i=0; i<lights.size(); ++i )
        if ( lights[ i ] != other.lights[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStageLightRig::operator!=( const CStageLightRig& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CStageLightRig::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    config.SetName( RigNodeName );
    config.SetAttribute( NameAttribute, name );
    config.SetAttribute( AmbientAttribute, ColourText( ambient ) );
    config.SetAttribute( ShadowsAttribute, shadows );
    config.SetAttribute( ShadowMapSizeAttribute, shadowMapSize );
    config.DelChild( LightListNodeName );
    config.DelChild( LightNodeName );
    CORE::CDataNode* list = config.AddChild( LightListNodeName, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return false;
    for ( size_t i=0; i<lights.size(); ++i )
    {
        CORE::CDataNode* node = list->AddChild( LightNodeName, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node )
            return false;
        SaveLight( lights[ i ], *node );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStageLightRig::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    const CORE::CDataNode* node = config.GetName() == RigNodeName ? &config : config.FindChild( RigNodeName );
    if ( GUCEF_NULL == node )
        return false;
    const CORE::CString loadedName = node->GetAttributeValueOrChildValueByName( NameAttribute ).AsString( CORE::CString::Empty, true );
    if ( loadedName.IsNULLOrEmpty() )
        return false;

    CStageLightRig loaded;
    loaded.name = loadedName;
    ReadColour( *node, AmbientAttribute, loaded.ambient );
    for ( UInt32 i=0; i<3; ++i )
        if ( !( loaded.ambient[ i ] >= 0.0f && loaded.ambient[ i ] <= 1.0f ) )
            loaded.ambient[ i ] = loaded.ambient[ i ] > 1.0f ? 1.0f : 0.0f;
    loaded.shadows = node->GetAttributeValueOrChildValueByName( ShadowsAttribute ).AsBool( false, true );
    loaded.shadowMapSize = node->GetAttributeValueOrChildValueByName( ShadowMapSizeAttribute ).AsUInt32( DefaultShadowMapSize, true );
    if ( 1024 != loaded.shadowMapSize && 2048 != loaded.shadowMapSize && 4096 != loaded.shadowMapSize )
        loaded.shadowMapSize = DefaultShadowMapSize;

    const CORE::CDataNode* list = node->FindChild( LightListNodeName );
    const CORE::CDataNode* parent = GUCEF_NULL != list ? list : node;
    bool complete = true;
    CORE::CDataNode::const_iterator i = parent->ConstBegin();
    for ( ; i != parent->ConstEnd(); ++i )
    {
        // the entries of a list are lights whatever a codec calls the members of an array
        if ( GUCEF_NULL == list && !( (*i)->GetName() == LightNodeName ) )
            continue;
        SStageLight light;
        LoadLight( *(*i), light );
        if ( !loaded.AddLight( light ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CStageLightRig: The rig " << loaded.name << " has more than " << MaxLights << " lights, the others are left out" );
            complete = false;
            break;
        }
    }
    *this = loaded;
    return complete;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStageLightRig::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
