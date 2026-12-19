/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefSFX_CGasDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
IsFinite( Float32 value )
{
    return value == value && ( value - value ) == 0.0f;
}

bool
AreFinite( const Float32* values, UInt32 count )
{
    for ( UInt32 i=0; i<count; ++i )
        if ( !IsFinite( values[ i ] ) )
            return false;
    return true;
}

Float32
ReadFloat( const CORE::CDataNode& node, const char* name, Float32 defaultValue )
{
    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CORE::CString( name ) );
    return value.IsNULL() ? defaultValue : value.AsFloat32( defaultValue, true );
}

UInt32
ReadUInt32( const CORE::CDataNode& node, const char* name, UInt32 defaultValue )
{
    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CORE::CString( name ) );
    return value.IsNULL() ? defaultValue : value.AsUInt32( defaultValue, true );
}

bool
ReadBool( const CORE::CDataNode& node, const char* name, bool defaultValue )
{
    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CORE::CString( name ) );
    return value.IsNULL() ? defaultValue : value.AsBool( defaultValue, true );
}

CORE::CString
ReadString( const CORE::CDataNode& node, const char* name )
{
    return node.GetAttributeValueOrChildValueByName( CORE::CString( name ) ).AsString( CORE::CString::Empty, true );
}

bool
WriteFloats( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count )
{
    CORE::CDataNode* arrayNode = node.AddChild( CORE::CString( name ), GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == arrayNode )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        CORE::CDataNode* element = arrayNode->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 );
        if ( GUCEF_NULL == element )
            return false;
        element->SetValue( CORE::CVariant( values[ i ] ) );
    }
    return true;
}

/** Reads the children of the array member 'name' as numbers; the values are unchanged unless exactly 'count' were read */
bool
ReadFloats( const CORE::CDataNode& node, const char* name, Float32* values, UInt32 count )
{
    const CORE::CDataNode* arrayNode = node.FindChild( CORE::CString( name ) );
    if ( GUCEF_NULL == arrayNode )
        return true;
    GUCEF::vector< Float32 > parsed;
    CORE::CDataNode::const_iterator i = arrayNode->ConstBegin();
    while ( i != arrayNode->ConstEnd() )
    {
        const CORE::CVariant& value = (*i)->GetValue();
        if ( value.IsNULL() )
            return false;
        parsed.push_back( value.AsFloat32( 0.0f, true ) );
        ++i;
    }
    if ( parsed.size() != count )
        return false;
    for ( UInt32 k=0; k<count; ++k )
        values[ k ] = parsed[ k ];
    return true;
}

bool
WriteBools( CORE::CDataNode& node, const char* name, const bool* values, UInt32 count )
{
    CORE::CDataNode* arrayNode = node.AddChild( CORE::CString( name ), GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == arrayNode )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        CORE::CDataNode* element = arrayNode->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_BOOLEAN_INT32 );
        if ( GUCEF_NULL == element )
            return false;
        element->SetValue( CORE::CVariant( values[ i ] ) );
    }
    return true;
}

bool
ReadBools( const CORE::CDataNode& node, const char* name, bool* values, UInt32 count )
{
    const CORE::CDataNode* arrayNode = node.FindChild( CORE::CString( name ) );
    if ( GUCEF_NULL == arrayNode )
        return true;
    GUCEF::vector< bool > parsed;
    CORE::CDataNode::const_iterator i = arrayNode->ConstBegin();
    while ( i != arrayNode->ConstEnd() )
    {
        const CORE::CVariant& value = (*i)->GetValue();
        if ( value.IsNULL() )
            return false;
        parsed.push_back( value.AsBool( false, true ) );
        ++i;
    }
    if ( parsed.size() != count )
        return false;
    for ( UInt32 k=0; k<count; ++k )
        values[ k ] = parsed[ k ];
    return true;
}

Float32
Clamp01( Float32 v )
{
    return v < 0.0f ? 0.0f : ( v > 1.0f ? 1.0f : v );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGasDefinition::STurbulence::STurbulence( void )
    : enabled( false )
    , frequency( 1.0f )
    , speed( 0.0f )
    , densityGain( 0.0f )
    , temperatureGain( 0.0f )
{GUCEF_TRACE;

    densityBand[ 0 ] = 0.0f; densityBand[ 1 ] = 1.0f;
    temperatureBand[ 0 ] = 0.0f; temperatureBand[ 1 ] = 1.0f;
    bias[ 0 ] = bias[ 1 ] = bias[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CGasDefinition::SSource::SSource( void )
    : particleLayer()
    , radius( 0.1f )
    , density( 0.0f )
    , temperature( 0.0f )
    , velocityMult( 1.0f )
    , splatCellsDensity( 1 )
    , splatCellsTemperature( 1 )
    , splatCellsVelocity( 1 )
    , falloff( true )
    , scaleByDt( true )
    , startTime( 0.0f )
    , duration( 0.0f )
{GUCEF_TRACE;

    position[ 0 ] = position[ 1 ] = position[ 2 ] = 0.0f;
    velocity[ 0 ] = velocity[ 1 ] = velocity[ 2 ] = 0.0f;
    noiseFrequency[ 0 ] = noiseFrequency[ 1 ] = 0.0f;
    noiseSpeed[ 0 ] = noiseSpeed[ 1 ] = 0.0f;
    noiseExponent[ 0 ] = noiseExponent[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CGasDefinition::SLight::SLight( void )
    : enabled( false )
    , fromScene( false )
    , intensity( 1.0f )
    , shadowDensity( 1.0f )
    , maxSteps( 16 )
{GUCEF_TRACE;

    direction[ 0 ] = 0.0f; direction[ 1 ] = 1.0f; direction[ 2 ] = 0.0f;
    colour[ 0 ] = colour[ 1 ] = colour[ 2 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

CGasDefinition::SRampKey::SRampKey( void )
    : t( 0.0f )
{GUCEF_TRACE;

    colour[ 0 ] = colour[ 1 ] = colour[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CGasDefinition::SRampKey::SRampKey( Float32 time, Float32 r, Float32 g, Float32 b )
    : t( time )
{GUCEF_TRACE;

    colour[ 0 ] = r; colour[ 1 ] = g; colour[ 2 ] = b;
}

/*-------------------------------------------------------------------------*/

CGasDefinition::CGasDefinition( void )
    : CORE::CIDataNodeSerializable()
    , resolutionMaxAxis( 32 )
    , lightingResMult( 0.5f )
    , deltaTimeScale( 1.0f )
    , overrideDeltaTime( false )
    , staticDeltaTime( 1.0f / 60.0f )
    , densityBuoyancy( 0.0f )
    , temperatureBuoyancy( 0.0f )
    , vorticityConfinement( 0.0f )
    , velocityDissipation( 0.0f )
    , densityDissipation( 0.0f )
    , temperatureDissipation( 0.0f )
    , dissipationModel( GASDISSIPATION_EXPONENTIAL )
    , pressureIterations( 8 )
    , pressureRelaxation( 0.9f )
    , densityGain( 1.0f )
    , densityAlbedo( 0.5f )
    , temperatureColourGain( 1.0f )
    , temperatureOpacityGain( 0.0f )
    , stepSizeMult( 1.0f )
{GUCEF_TRACE;

    extents[ 0 ] = extents[ 1 ] = extents[ 2 ] = 1.0f;
    pivot[ 0 ] = pivot[ 1 ] = pivot[ 2 ] = 0.0f;
    gravity[ 0 ] = gravity[ 1 ] = gravity[ 2 ] = 0.0f;
    for ( UInt32 i=0; i<6; ++i )
        openBoundary[ i ] = false;
    densityRange[ 0 ] = 0.0f; densityRange[ 1 ] = 1.0f;
    temperatureRange[ 0 ] = 0.0f; temperatureRange[ 1 ] = 1.0f;
    colourTint[ 0 ] = colourTint[ 1 ] = colourTint[ 2 ] = colourTint[ 3 ] = 1.0f;
    // the colours of a fire: black, dark red, orange, yellow, pale yellow
    temperatureRamp.push_back( SRampKey( 0.0f, 0.0f, 0.0f, 0.0f ) );
    temperatureRamp.push_back( SRampKey( 0.25f, 0.5f, 0.05f, 0.0f ) );
    temperatureRamp.push_back( SRampKey( 0.5f, 1.0f, 0.35f, 0.05f ) );
    temperatureRamp.push_back( SRampKey( 0.8f, 1.0f, 0.75f, 0.3f ) );
    temperatureRamp.push_back( SRampKey( 1.0f, 1.0f, 1.0f, 0.85f ) );
}

/*-------------------------------------------------------------------------*/

CGasDefinition::CGasDefinition( const CGasDefinition& src )
    : CORE::CIDataNodeSerializable( src )
{GUCEF_TRACE;

    *this = src;
}

/*-------------------------------------------------------------------------*/

CGasDefinition::~CGasDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGasDefinition&
CGasDefinition::operator=( const CGasDefinition& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        for ( UInt32 i=0; i<3; ++i )
        {
            extents[ i ] = src.extents[ i ];
            pivot[ i ] = src.pivot[ i ];
            gravity[ i ] = src.gravity[ i ];
        }
        resolutionMaxAxis = src.resolutionMaxAxis;
        lightingResMult = src.lightingResMult;
        deltaTimeScale = src.deltaTimeScale;
        overrideDeltaTime = src.overrideDeltaTime;
        staticDeltaTime = src.staticDeltaTime;
        densityBuoyancy = src.densityBuoyancy;
        temperatureBuoyancy = src.temperatureBuoyancy;
        vorticityConfinement = src.vorticityConfinement;
        velocityDissipation = src.velocityDissipation;
        densityDissipation = src.densityDissipation;
        temperatureDissipation = src.temperatureDissipation;
        dissipationModel = src.dissipationModel;
        pressureIterations = src.pressureIterations;
        pressureRelaxation = src.pressureRelaxation;
        for ( UInt32 i=0; i<6; ++i )
            openBoundary[ i ] = src.openBoundary[ i ];
        for ( UInt32 i=0; i<TurbulenceCount; ++i )
            turbulence[ i ] = src.turbulence[ i ];
        sources = src.sources;
        for ( UInt32 i=0; i<2; ++i )
        {
            densityRange[ i ] = src.densityRange[ i ];
            temperatureRange[ i ] = src.temperatureRange[ i ];
        }
        densityGain = src.densityGain;
        densityAlbedo = src.densityAlbedo;
        temperatureColourGain = src.temperatureColourGain;
        temperatureOpacityGain = src.temperatureOpacityGain;
        stepSizeMult = src.stepSizeMult;
        temperatureRamp = src.temperatureRamp;
        for ( UInt32 i=0; i<4; ++i )
            colourTint[ i ] = src.colourTint[ i ];
        for ( UInt32 i=0; i<LightCount; ++i )
            lights[ i ] = src.lights[ i ];
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CGasDefinition::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        if ( !IsFinite( extents[ i ] ) || !( extents[ i ] > 0.0f ) )
        {
            problem = "the gas grid has an extent that is not above zero";
            return false;
        }
    }
    if ( !AreFinite( pivot, 3 ) || !AreFinite( gravity, 3 ) )
    {
        problem = "the gas grid has a pivot or gravity that is not a finite number";
        return false;
    }
    if ( resolutionMaxAxis < 4 )
    {
        problem = "the gas grid has fewer than 4 cells along its longest axis";
        return false;
    }
    if ( !IsFinite( lightingResMult ) || !( lightingResMult > 0.0f ) )
    {
        problem = "the gas lighting resolution factor is not above zero";
        return false;
    }
    if ( (UInt32) dissipationModel >= (UInt32) GASDISSIPATION_COUNT )
    {
        problem = "the gas has an unknown dissipation model";
        return false;
    }
    const Float32 scalars[] = { deltaTimeScale, staticDeltaTime, densityBuoyancy, temperatureBuoyancy, vorticityConfinement,
                                velocityDissipation, densityDissipation, temperatureDissipation, pressureRelaxation,
                                densityGain, densityAlbedo, temperatureColourGain, temperatureOpacityGain, stepSizeMult };
    if ( !AreFinite( scalars, sizeof( scalars ) / sizeof( scalars[ 0 ] ) ) || !AreFinite( densityRange, 2 ) ||
         !AreFinite( temperatureRange, 2 ) || !AreFinite( colourTint, 4 ) )
    {
        problem = "a value of the gas is not a finite number";
        return false;
    }
    if ( deltaTimeScale < 0.0f || staticDeltaTime < 0.0f || velocityDissipation < 0.0f || densityDissipation < 0.0f || temperatureDissipation < 0.0f )
    {
        problem = "the gas has a negative time step factor or dissipation rate";
        return false;
    }
    if ( !( pressureRelaxation > 0.0f ) || !( stepSizeMult > 0.0f ) )
    {
        problem = "the gas pressure relaxation or step size is not above zero";
        return false;
    }
    for ( UInt32 t=0; t<TurbulenceCount; ++t )
    {
        const STurbulence& turb = turbulence[ t ];
        const Float32 values[] = { turb.frequency, turb.speed, turb.densityGain, turb.temperatureGain, turb.densityBand[ 0 ], turb.densityBand[ 1 ],
                                  turb.temperatureBand[ 0 ], turb.temperatureBand[ 1 ], turb.bias[ 0 ], turb.bias[ 1 ], turb.bias[ 2 ] };
        if ( !AreFinite( values, sizeof( values ) / sizeof( values[ 0 ] ) ) )
        {
            problem = "a turbulence of the gas has a value that is not a finite number";
            return false;
        }
    }
    for ( size_t s=0; s<sources.size(); ++s )
    {
        const SSource& source = sources[ s ];
        const Float32 values[] = { source.position[ 0 ], source.position[ 1 ], source.position[ 2 ], source.radius, source.density, source.temperature,
                                  source.velocity[ 0 ], source.velocity[ 1 ], source.velocity[ 2 ], source.velocityMult, source.startTime, source.duration,
                                  source.noiseFrequency[ 0 ], source.noiseFrequency[ 1 ], source.noiseSpeed[ 0 ], source.noiseSpeed[ 1 ],
                                  source.noiseExponent[ 0 ], source.noiseExponent[ 1 ] };
        if ( !AreFinite( values, sizeof( values ) / sizeof( values[ 0 ] ) ) )
        {
            problem = CORE::CString( "a gas source has a value that is not a finite number" );
            return false;
        }
        if ( source.particleLayer.IsNULLOrEmpty() && !( source.radius > 0.0f ) )
        {
            problem = "a gas sphere source has a radius that is not above zero";
            return false;
        }
    }
    for ( UInt32 i=0; i<LightCount; ++i )
    {
        const SLight& light = lights[ i ];
        const Float32 values[] = { light.direction[ 0 ], light.direction[ 1 ], light.direction[ 2 ], light.colour[ 0 ], light.colour[ 1 ], light.colour[ 2 ],
                                  light.intensity, light.shadowDensity };
        if ( !AreFinite( values, sizeof( values ) / sizeof( values[ 0 ] ) ) )
        {
            problem = "a gas light has a value that is not a finite number";
            return false;
        }
        if ( light.enabled && !light.fromScene &&
             light.direction[ 0 ] * light.direction[ 0 ] + light.direction[ 1 ] * light.direction[ 1 ] + light.direction[ 2 ] * light.direction[ 2 ] < 1.0e-12f )
        {
            problem = "an enabled gas light has no direction";
            return false;
        }
    }
    for ( size_t k=0; k<temperatureRamp.size(); ++k )
    {
        if ( !IsFinite( temperatureRamp[ k ].t ) || !AreFinite( temperatureRamp[ k ].colour, 3 ) )
        {
            problem = "a key of the gas temperature ramp is not a finite number";
            return false;
        }
        if ( k > 0 && !( temperatureRamp[ k ].t > temperatureRamp[ k - 1 ].t ) )
        {
            problem = "the keys of the gas temperature ramp do not rise";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CGasDefinition::GetTimeStep( Float32 frameDt ) const
{GUCEF_TRACE;

    return ( overrideDeltaTime ? staticDeltaTime : frameDt ) * deltaTimeScale;
}

/*-------------------------------------------------------------------------*/

void
CGasDefinition::GetRampColour( Float32 t, Float32 rgb[ 3 ] ) const
{GUCEF_TRACE;

    rgb[ 0 ] = rgb[ 1 ] = rgb[ 2 ] = 0.0f;
    if ( temperatureRamp.empty() )
        return;
    t = Clamp01( t );
    if ( t <= temperatureRamp.front().t )
    {
        for ( UInt32 c=0; c<3; ++c )
            rgb[ c ] = temperatureRamp.front().colour[ c ];
        return;
    }
    for ( size_t k=1; k<temperatureRamp.size(); ++k )
    {
        if ( t <= temperatureRamp[ k ].t )
        {
            const SRampKey& a = temperatureRamp[ k - 1 ];
            const SRampKey& b = temperatureRamp[ k ];
            const Float32 f = ( t - a.t ) / ( b.t - a.t );
            for ( UInt32 c=0; c<3; ++c )
                rgb[ c ] = a.colour[ c ] + f * ( b.colour[ c ] - a.colour[ c ] );
            return;
        }
    }
    for ( UInt32 c=0; c<3; ++c )
        rgb[ c ] = temperatureRamp.back().colour[ c ];
}

/*-------------------------------------------------------------------------*/

bool
CGasDefinition::Serialize( CORE::CDataNode& node                        ,
                           const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GasDefinition: Cannot write an invalid gas: " << problem );
        return false;
    }

    bool ok = WriteFloats( node, "extents", extents, 3 ) && WriteFloats( node, "pivot", pivot, 3 ) && WriteFloats( node, "gravity", gravity, 3 );
    ok = ok && node.SetAttribute( "resolutionMaxAxis", resolutionMaxAxis ) && node.SetAttribute( "lightingResMult", lightingResMult );
    ok = ok && node.SetAttribute( "deltaTimeScale", deltaTimeScale ) && node.SetAttribute( "overrideDeltaTime", overrideDeltaTime );
    ok = ok && node.SetAttribute( "staticDeltaTime", staticDeltaTime );
    ok = ok && node.SetAttribute( "densityBuoyancy", densityBuoyancy ) && node.SetAttribute( "temperatureBuoyancy", temperatureBuoyancy );
    ok = ok && node.SetAttribute( "vorticityConfinement", vorticityConfinement );
    ok = ok && node.SetAttribute( "velocityDissipation", velocityDissipation ) && node.SetAttribute( "densityDissipation", densityDissipation );
    ok = ok && node.SetAttribute( "temperatureDissipation", temperatureDissipation );
    ok = ok && node.SetAttribute( "dissipationModel", CORE::CString( DissipationModelToString( dissipationModel ) ) );
    ok = ok && node.SetAttribute( "pressureIterations", pressureIterations ) && node.SetAttribute( "pressureRelaxation", pressureRelaxation );
    ok = ok && WriteBools( node, "openBoundary", openBoundary, 6 );
    ok = ok && WriteFloats( node, "densityRange", densityRange, 2 ) && WriteFloats( node, "temperatureRange", temperatureRange, 2 );
    ok = ok && node.SetAttribute( "densityGain", densityGain ) && node.SetAttribute( "densityAlbedo", densityAlbedo );
    ok = ok && node.SetAttribute( "temperatureColourGain", temperatureColourGain ) && node.SetAttribute( "temperatureOpacityGain", temperatureOpacityGain );
    ok = ok && node.SetAttribute( "stepSizeMult", stepSizeMult ) && WriteFloats( node, "colourTint", colourTint, 4 );
    if ( !ok )
        return false;

    CORE::CDataNode* turbulenceNode = node.AddChild( "turbulence", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* sourcesNode = node.AddChild( "sources", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* lightsNode = node.AddChild( "lights", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* rampNode = node.AddChild( "temperatureRamp", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == turbulenceNode || GUCEF_NULL == sourcesNode || GUCEF_NULL == lightsNode || GUCEF_NULL == rampNode )
        return false;

    for ( UInt32 t=0; t<TurbulenceCount; ++t )
    {
        const STurbulence& turb = turbulence[ t ];
        CORE::CDataNode* entry = turbulenceNode->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == entry ||
             !entry->SetAttribute( "enabled", turb.enabled ) || !entry->SetAttribute( "frequency", turb.frequency ) || !entry->SetAttribute( "speed", turb.speed ) ||
             !entry->SetAttribute( "densityGain", turb.densityGain ) || !entry->SetAttribute( "temperatureGain", turb.temperatureGain ) ||
             !WriteFloats( *entry, "densityBand", turb.densityBand, 2 ) || !WriteFloats( *entry, "temperatureBand", turb.temperatureBand, 2 ) ||
             !WriteFloats( *entry, "bias", turb.bias, 3 ) )
            return false;
    }
    for ( size_t s=0; s<sources.size(); ++s )
    {
        const SSource& source = sources[ s ];
        CORE::CDataNode* entry = sourcesNode->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == entry ||
             !entry->SetAttribute( "particleLayer", source.particleLayer ) || !WriteFloats( *entry, "position", source.position, 3 ) ||
             !entry->SetAttribute( "radius", source.radius ) || !entry->SetAttribute( "density", source.density ) ||
             !entry->SetAttribute( "temperature", source.temperature ) || !WriteFloats( *entry, "velocity", source.velocity, 3 ) ||
             !entry->SetAttribute( "velocityMult", source.velocityMult ) || !entry->SetAttribute( "splatCellsDensity", source.splatCellsDensity ) ||
             !entry->SetAttribute( "splatCellsTemperature", source.splatCellsTemperature ) || !entry->SetAttribute( "splatCellsVelocity", source.splatCellsVelocity ) ||
             !entry->SetAttribute( "falloff", source.falloff ) || !entry->SetAttribute( "scaleByDt", source.scaleByDt ) ||
             !WriteFloats( *entry, "noiseFrequency", source.noiseFrequency, 2 ) || !WriteFloats( *entry, "noiseSpeed", source.noiseSpeed, 2 ) ||
             !WriteFloats( *entry, "noiseExponent", source.noiseExponent, 2 ) || !entry->SetAttribute( "startTime", source.startTime ) ||
             !entry->SetAttribute( "duration", source.duration ) )
            return false;
    }
    for ( UInt32 l=0; l<LightCount; ++l )
    {
        const SLight& light = lights[ l ];
        CORE::CDataNode* entry = lightsNode->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == entry ||
             !entry->SetAttribute( "enabled", light.enabled ) || !entry->SetAttribute( "fromScene", light.fromScene ) ||
             !WriteFloats( *entry, "direction", light.direction, 3 ) || !WriteFloats( *entry, "colour", light.colour, 3 ) ||
             !entry->SetAttribute( "intensity", light.intensity ) || !entry->SetAttribute( "shadowDensity", light.shadowDensity ) ||
             !entry->SetAttribute( "maxSteps", light.maxSteps ) )
            return false;
    }
    for ( size_t k=0; k<temperatureRamp.size(); ++k )
    {
        const Float32 key[ 4 ] = { temperatureRamp[ k ].t, temperatureRamp[ k ].colour[ 0 ], temperatureRamp[ k ].colour[ 1 ], temperatureRamp[ k ].colour[ 2 ] };
        CORE::CDataNode* entry = rampNode->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
        for ( UInt32 c=0; c<4 && GUCEF_NULL != entry; ++c )
        {
            CORE::CDataNode* element = entry->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 );
            if ( GUCEF_NULL == element )
                return false;
            element->SetValue( CORE::CVariant( key[ c ] ) );
        }
        if ( GUCEF_NULL == entry )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGasDefinition::Deserialize( const CORE::CDataNode& node                  ,
                             const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    CGasDefinition parsed;
    bool ok = ReadFloats( node, "extents", parsed.extents, 3 ) && ReadFloats( node, "pivot", parsed.pivot, 3 ) && ReadFloats( node, "gravity", parsed.gravity, 3 );
    ok = ok && ReadBools( node, "openBoundary", parsed.openBoundary, 6 ) && ReadFloats( node, "densityRange", parsed.densityRange, 2 );
    ok = ok && ReadFloats( node, "temperatureRange", parsed.temperatureRange, 2 ) && ReadFloats( node, "colourTint", parsed.colourTint, 4 );
    if ( !ok )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GasDefinition: A vector of the gas has the wrong number of elements" );
        return false;
    }
    parsed.resolutionMaxAxis = ReadUInt32( node, "resolutionMaxAxis", parsed.resolutionMaxAxis );
    parsed.lightingResMult = ReadFloat( node, "lightingResMult", parsed.lightingResMult );
    parsed.deltaTimeScale = ReadFloat( node, "deltaTimeScale", parsed.deltaTimeScale );
    parsed.overrideDeltaTime = ReadBool( node, "overrideDeltaTime", parsed.overrideDeltaTime );
    parsed.staticDeltaTime = ReadFloat( node, "staticDeltaTime", parsed.staticDeltaTime );
    parsed.densityBuoyancy = ReadFloat( node, "densityBuoyancy", parsed.densityBuoyancy );
    parsed.temperatureBuoyancy = ReadFloat( node, "temperatureBuoyancy", parsed.temperatureBuoyancy );
    parsed.vorticityConfinement = ReadFloat( node, "vorticityConfinement", parsed.vorticityConfinement );
    parsed.velocityDissipation = ReadFloat( node, "velocityDissipation", parsed.velocityDissipation );
    parsed.densityDissipation = ReadFloat( node, "densityDissipation", parsed.densityDissipation );
    parsed.temperatureDissipation = ReadFloat( node, "temperatureDissipation", parsed.temperatureDissipation );
    const CORE::CString model = ReadString( node, "dissipationModel" );
    if ( !model.IsNULLOrEmpty() && !StringToDissipationModel( model, parsed.dissipationModel ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GasDefinition: The dissipation model \"" << model << "\" is not known" );
        return false;
    }
    parsed.pressureIterations = ReadUInt32( node, "pressureIterations", parsed.pressureIterations );
    parsed.pressureRelaxation = ReadFloat( node, "pressureRelaxation", parsed.pressureRelaxation );
    parsed.densityGain = ReadFloat( node, "densityGain", parsed.densityGain );
    parsed.densityAlbedo = ReadFloat( node, "densityAlbedo", parsed.densityAlbedo );
    parsed.temperatureColourGain = ReadFloat( node, "temperatureColourGain", parsed.temperatureColourGain );
    parsed.temperatureOpacityGain = ReadFloat( node, "temperatureOpacityGain", parsed.temperatureOpacityGain );
    parsed.stepSizeMult = ReadFloat( node, "stepSizeMult", parsed.stepSizeMult );

    const CORE::CDataNode* turbulenceNode = node.FindChild( "turbulence" );
    if ( GUCEF_NULL != turbulenceNode )
    {
        UInt32 t = 0;
        CORE::CDataNode::const_iterator i = turbulenceNode->ConstBegin();
        while ( i != turbulenceNode->ConstEnd() && t < TurbulenceCount )
        {
            const CORE::CDataNode& entry = *(*i);
            STurbulence& turb = parsed.turbulence[ t ];
            turb.enabled = ReadBool( entry, "enabled", turb.enabled );
            turb.frequency = ReadFloat( entry, "frequency", turb.frequency );
            turb.speed = ReadFloat( entry, "speed", turb.speed );
            turb.densityGain = ReadFloat( entry, "densityGain", turb.densityGain );
            turb.temperatureGain = ReadFloat( entry, "temperatureGain", turb.temperatureGain );
            if ( !ReadFloats( entry, "densityBand", turb.densityBand, 2 ) || !ReadFloats( entry, "temperatureBand", turb.temperatureBand, 2 ) ||
                 !ReadFloats( entry, "bias", turb.bias, 3 ) )
                return false;
            ++t;
            ++i;
        }
    }
    const CORE::CDataNode* sourcesNode = node.FindChild( "sources" );
    if ( GUCEF_NULL != sourcesNode )
    {
        CORE::CDataNode::const_iterator i = sourcesNode->ConstBegin();
        while ( i != sourcesNode->ConstEnd() )
        {
            const CORE::CDataNode& entry = *(*i);
            SSource source;
            source.particleLayer = ReadString( entry, "particleLayer" );
            source.radius = ReadFloat( entry, "radius", source.radius );
            source.density = ReadFloat( entry, "density", source.density );
            source.temperature = ReadFloat( entry, "temperature", source.temperature );
            source.velocityMult = ReadFloat( entry, "velocityMult", source.velocityMult );
            source.splatCellsDensity = ReadUInt32( entry, "splatCellsDensity", source.splatCellsDensity );
            source.splatCellsTemperature = ReadUInt32( entry, "splatCellsTemperature", source.splatCellsTemperature );
            source.splatCellsVelocity = ReadUInt32( entry, "splatCellsVelocity", source.splatCellsVelocity );
            source.falloff = ReadBool( entry, "falloff", source.falloff );
            source.scaleByDt = ReadBool( entry, "scaleByDt", source.scaleByDt );
            source.startTime = ReadFloat( entry, "startTime", source.startTime );
            source.duration = ReadFloat( entry, "duration", source.duration );
            if ( !ReadFloats( entry, "position", source.position, 3 ) || !ReadFloats( entry, "velocity", source.velocity, 3 ) ||
                 !ReadFloats( entry, "noiseFrequency", source.noiseFrequency, 2 ) || !ReadFloats( entry, "noiseSpeed", source.noiseSpeed, 2 ) ||
                 !ReadFloats( entry, "noiseExponent", source.noiseExponent, 2 ) )
                return false;
            parsed.sources.push_back( source );
            ++i;
        }
    }
    const CORE::CDataNode* lightsNode = node.FindChild( "lights" );
    if ( GUCEF_NULL != lightsNode )
    {
        UInt32 l = 0;
        CORE::CDataNode::const_iterator i = lightsNode->ConstBegin();
        while ( i != lightsNode->ConstEnd() && l < LightCount )
        {
            const CORE::CDataNode& entry = *(*i);
            SLight& light = parsed.lights[ l ];
            light.enabled = ReadBool( entry, "enabled", light.enabled );
            light.fromScene = ReadBool( entry, "fromScene", light.fromScene );
            light.intensity = ReadFloat( entry, "intensity", light.intensity );
            light.shadowDensity = ReadFloat( entry, "shadowDensity", light.shadowDensity );
            light.maxSteps = ReadUInt32( entry, "maxSteps", light.maxSteps );
            if ( !ReadFloats( entry, "direction", light.direction, 3 ) || !ReadFloats( entry, "colour", light.colour, 3 ) )
                return false;
            ++l;
            ++i;
        }
    }
    const CORE::CDataNode* rampNode = node.FindChild( "temperatureRamp" );
    if ( GUCEF_NULL != rampNode )
    {
        parsed.temperatureRamp.clear();
        CORE::CDataNode::const_iterator i = rampNode->ConstBegin();
        while ( i != rampNode->ConstEnd() )
        {
            Float32 key[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            const CORE::CDataNode& entry = *(*i);
            UInt32 n = 0;
            CORE::CDataNode::const_iterator e = entry.ConstBegin();
            for ( ; e != entry.ConstEnd() && n < 4; ++e, ++n )
                key[ n ] = (*e)->GetValue().AsFloat32( 0.0f, true );
            if ( 4 != n || e != entry.ConstEnd() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GasDefinition: A key of the temperature ramp is not [ t, r, g, b ]" );
                return false;
            }
            parsed.temperatureRamp.push_back( SRampKey( key[ 0 ], key[ 1 ], key[ 2 ], key[ 3 ] ) );
            ++i;
        }
    }

    CORE::CString problem;
    if ( !parsed.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GasDefinition: Invalid gas: " << problem );
        return false;
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CGasDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CGasDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGasDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::SFX::CGasDefinition";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

const char*
CGasDefinition::DissipationModelToString( TGasDissipationModel model )
{GUCEF_TRACE;

    switch ( model )
    {
        case GASDISSIPATION_EXPONENTIAL:    return "exponential";
        case GASDISSIPATION_RECIPROCAL:     return "reciprocal";
        case GASDISSIPATION_LINEAR:         return "linear";
        default:                            return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CGasDefinition::StringToDissipationModel( const CORE::CString& str, TGasDissipationModel& model )
{GUCEF_TRACE;

    const CORE::CString lower = str.Lowercase();
    for ( UInt32 m=0; m<(UInt32) GASDISSIPATION_COUNT; ++m )
    {
        if ( lower == CORE::CString( DissipationModelToString( (TGasDissipationModel) m ) ) )
        {
            model = (TGasDissipationModel) m;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
