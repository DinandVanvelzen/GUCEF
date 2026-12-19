/*
 *  a gas simulation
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

#include "AssetConverterLib_CAssetGasSimulation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
SetVector( CORE::CDataNode& node, const CORE::CString& name, const Float32* values, UInt32 count )
{
    CORE::CDataNode::TVariantVector list;
    for ( UInt32 i=0; i<count; ++i )
        list.push_back( CORE::CVariant( values[ i ] ) );
    node.SetValuesOfChildByName( name, list );
}

void
GetVector( const CORE::CDataNode& node, const CORE::CString& name, Float32* values, UInt32 count )
{
    CORE::CDataNode::TVariantVector list;
    if ( !node.GetValuesOfChildByName( name, list ) )
        return;
    for ( UInt32 i=0; i<count && i<list.size(); ++i )
        values[ i ] = list[ i ].AsFloat32( values[ i ] );
}

Float32
GetFloat( const CORE::CDataNode& node, const char* name, Float32 fallback )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsFloat32( fallback );
}

bool
GetBool( const CORE::CDataNode& node, const char* name, bool fallback )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsBool( fallback );
}

UInt32
GetUInt( const CORE::CDataNode& node, const char* name, UInt32 fallback )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsUInt32( fallback );
}

/** v' = factor * P v */
void
Apply( const Float32 p[ 9 ], Float32* v, Float32 factor )
{
    const Float32 x = v[ 0 ], y = v[ 1 ], z = v[ 2 ];
    for ( UInt32 r=0; r<3; ++r )
        v[ r ] = factor * ( p[ r ] * x + p[ 3 + r ] * y + p[ 6 + r ] * z );
}

/** The per axis values moved to the axes they became, without signs */
void
Permute( const Float32 p[ 9 ], Float32* v )
{
    const Float32 source[ 3 ] = { v[ 0 ], v[ 1 ], v[ 2 ] };
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<3; ++c )
            if ( 0.0f != p[ 3 * c + r ] )
                v[ r ] = source[ c ];
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetGasSimulation::STurbulence::STurbulence( void )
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

CAssetGasSimulation::SSource::SSource( void )
    : sourceParticleSystem( -1 )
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

CAssetGasSimulation::SLight::SLight( void )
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

CAssetGasSimulation::SRampKey::SRampKey( void )
    : t( 0.0f )
{GUCEF_TRACE;

    colour[ 0 ] = colour[ 1 ] = colour[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CAssetGasSimulation::SRampKey::SRampKey( Float32 time, Float32 r, Float32 g, Float32 b )
    : t( time )
{GUCEF_TRACE;

    colour[ 0 ] = r; colour[ 1 ] = g; colour[ 2 ] = b;
}

/*-------------------------------------------------------------------------*/

CAssetGasSimulation::CAssetGasSimulation( void )
    : name()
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
    , dissipationModel( "exponential" )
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
}

/*-------------------------------------------------------------------------*/

void
CAssetGasSimulation::ConvertSpace( const Float32 p[ 9 ], Float32 scale )
{GUCEF_TRACE;

    // lengths and the grid
    Permute( p, extents );
    for ( UInt32 i=0; i<3; ++i )
        extents[ i ] *= scale;
    Apply( p, pivot, scale );
    Apply( p, gravity, scale );
    densityBuoyancy *= scale;
    temperatureBuoyancy *= scale;
    densityGain = scale > 0.0f ? densityGain / scale : densityGain;

    // the open faces follow the axes: a face of the source axis c is a face of the target axis r, the same side when the sign is positive
    bool open[ 6 ] = { false, false, false, false, false, false };
    for ( UInt32 c=0; c<3; ++c )
        for ( UInt32 r=0; r<3; ++r )
        {
            const Float32 sign = p[ 3 * c + r ];
            if ( 0.0f == sign )
                continue;
            open[ 2 * r ] = sign > 0.0f ? openBoundary[ 2 * c ] : openBoundary[ 2 * c + 1 ];
            open[ 2 * r + 1 ] = sign > 0.0f ? openBoundary[ 2 * c + 1 ] : openBoundary[ 2 * c ];
        }
    for ( UInt32 i=0; i<6; ++i )
        openBoundary[ i ] = open[ i ];

    for ( UInt32 t=0; t<2; ++t )
    {
        if ( scale > 0.0f )
            turbulence[ t ].frequency /= scale;
        turbulence[ t ].densityGain *= scale;
        turbulence[ t ].temperatureGain *= scale;
    }
    for ( size_t s=0; s<sources.size(); ++s )
    {
        SSource& source = sources[ s ];
        Apply( p, source.position, scale );
        Apply( p, source.velocity, scale );
        source.radius *= scale;
        if ( scale > 0.0f )
        {
            source.noiseFrequency[ 0 ] /= scale;
            source.noiseFrequency[ 1 ] /= scale;
        }
    }
    for ( UInt32 l=0; l<2; ++l )
    {
        Apply( p, lights[ l ].direction, 1.0f );
        if ( scale > 0.0f )
            lights[ l ].shadowDensity /= scale;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetGasSimulation::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", name );
    SetVector( node, "extents", extents, 3 );
    SetVector( node, "pivot", pivot, 3 );
    node.SetAttribute( "resolutionMaxAxis", resolutionMaxAxis );
    node.SetAttribute( "lightingResMult", lightingResMult );
    node.SetAttribute( "deltaTimeScale", deltaTimeScale );
    node.SetAttribute( "overrideDeltaTime", overrideDeltaTime );
    node.SetAttribute( "staticDeltaTime", staticDeltaTime );
    node.SetAttribute( "densityBuoyancy", densityBuoyancy );
    node.SetAttribute( "temperatureBuoyancy", temperatureBuoyancy );
    SetVector( node, "gravity", gravity, 3 );
    node.SetAttribute( "vorticityConfinement", vorticityConfinement );
    node.SetAttribute( "velocityDissipation", velocityDissipation );
    node.SetAttribute( "densityDissipation", densityDissipation );
    node.SetAttribute( "temperatureDissipation", temperatureDissipation );
    node.SetAttribute( "dissipationModel", dissipationModel );
    node.SetAttribute( "pressureIterations", pressureIterations );
    node.SetAttribute( "pressureRelaxation", pressureRelaxation );
    Float32 open[ 6 ];
    for ( UInt32 i=0; i<6; ++i )
        open[ i ] = openBoundary[ i ] ? 1.0f : 0.0f;
    SetVector( node, "openBoundary", open, 6 );
    SetVector( node, "densityRange", densityRange, 2 );
    SetVector( node, "temperatureRange", temperatureRange, 2 );
    node.SetAttribute( "densityGain", densityGain );
    node.SetAttribute( "densityAlbedo", densityAlbedo );
    node.SetAttribute( "temperatureColourGain", temperatureColourGain );
    node.SetAttribute( "temperatureOpacityGain", temperatureOpacityGain );
    node.SetAttribute( "stepSizeMult", stepSizeMult );
    SetVector( node, "colourTint", colourTint, 4 );

    CORE::CDataNode* turbs = node.AddChild( "turbulence", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 t=0; t<2; ++t )
    {
        const STurbulence& turb = turbulence[ t ];
        CORE::CDataNode* entry = turbs->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "enabled", turb.enabled );
        entry->SetAttribute( "frequency", turb.frequency );
        entry->SetAttribute( "speed", turb.speed );
        entry->SetAttribute( "densityGain", turb.densityGain );
        entry->SetAttribute( "temperatureGain", turb.temperatureGain );
        SetVector( *entry, "densityBand", turb.densityBand, 2 );
        SetVector( *entry, "temperatureBand", turb.temperatureBand, 2 );
        SetVector( *entry, "bias", turb.bias, 3 );
    }
    CORE::CDataNode* list = node.AddChild( "sources", GUCEF_DATATYPE_ARRAY );
    for ( size_t s=0; s<sources.size(); ++s )
    {
        const SSource& src = sources[ s ];
        CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "sourceParticleSystem", src.sourceParticleSystem );
        SetVector( *entry, "position", src.position, 3 );
        entry->SetAttribute( "radius", src.radius );
        entry->SetAttribute( "density", src.density );
        entry->SetAttribute( "temperature", src.temperature );
        SetVector( *entry, "velocity", src.velocity, 3 );
        entry->SetAttribute( "velocityMult", src.velocityMult );
        entry->SetAttribute( "splatCellsDensity", src.splatCellsDensity );
        entry->SetAttribute( "splatCellsTemperature", src.splatCellsTemperature );
        entry->SetAttribute( "splatCellsVelocity", src.splatCellsVelocity );
        entry->SetAttribute( "falloff", src.falloff );
        entry->SetAttribute( "scaleByDt", src.scaleByDt );
        SetVector( *entry, "noiseFrequency", src.noiseFrequency, 2 );
        SetVector( *entry, "noiseSpeed", src.noiseSpeed, 2 );
        SetVector( *entry, "noiseExponent", src.noiseExponent, 2 );
        entry->SetAttribute( "startTime", src.startTime );
        entry->SetAttribute( "duration", src.duration );
    }
    CORE::CDataNode* lightList = node.AddChild( "lights", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 l=0; l<2; ++l )
    {
        const SLight& light = lights[ l ];
        CORE::CDataNode* entry = lightList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "enabled", light.enabled );
        entry->SetAttribute( "fromScene", light.fromScene );
        SetVector( *entry, "direction", light.direction, 3 );
        SetVector( *entry, "colour", light.colour, 3 );
        entry->SetAttribute( "intensity", light.intensity );
        entry->SetAttribute( "shadowDensity", light.shadowDensity );
        entry->SetAttribute( "maxSteps", light.maxSteps );
    }
    CORE::CDataNode* ramp = node.AddChild( "temperatureRamp", GUCEF_DATATYPE_ARRAY );
    for ( size_t k=0; k<temperatureRamp.size(); ++k )
    {
        CORE::CDataNode* entry = ramp->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "t", temperatureRamp[ k ].t );
        SetVector( *entry, "colour", temperatureRamp[ k ].colour, 3 );
    }
    CORE::CDataNode* sourceNode = node.AddChild( source );
    sourceNode->SetName( "source" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetGasSimulation::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetGasSimulation s;
    s.name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    GetVector( node, "extents", s.extents, 3 );
    GetVector( node, "pivot", s.pivot, 3 );
    s.resolutionMaxAxis = GetUInt( node, "resolutionMaxAxis", s.resolutionMaxAxis );
    s.lightingResMult = GetFloat( node, "lightingResMult", s.lightingResMult );
    s.deltaTimeScale = GetFloat( node, "deltaTimeScale", s.deltaTimeScale );
    s.overrideDeltaTime = GetBool( node, "overrideDeltaTime", s.overrideDeltaTime );
    s.staticDeltaTime = GetFloat( node, "staticDeltaTime", s.staticDeltaTime );
    s.densityBuoyancy = GetFloat( node, "densityBuoyancy", s.densityBuoyancy );
    s.temperatureBuoyancy = GetFloat( node, "temperatureBuoyancy", s.temperatureBuoyancy );
    GetVector( node, "gravity", s.gravity, 3 );
    s.vorticityConfinement = GetFloat( node, "vorticityConfinement", s.vorticityConfinement );
    s.velocityDissipation = GetFloat( node, "velocityDissipation", s.velocityDissipation );
    s.densityDissipation = GetFloat( node, "densityDissipation", s.densityDissipation );
    s.temperatureDissipation = GetFloat( node, "temperatureDissipation", s.temperatureDissipation );
    const CORE::CString model = node.GetAttributeValueOrChildValueByName( "dissipationModel" ).AsString();
    if ( !model.IsNULLOrEmpty() )
        s.dissipationModel = model;
    s.pressureIterations = GetUInt( node, "pressureIterations", s.pressureIterations );
    s.pressureRelaxation = GetFloat( node, "pressureRelaxation", s.pressureRelaxation );
    Float32 open[ 6 ] = { 0, 0, 0, 0, 0, 0 };
    GetVector( node, "openBoundary", open, 6 );
    for ( UInt32 i=0; i<6; ++i )
        s.openBoundary[ i ] = open[ i ] > 0.5f;
    GetVector( node, "densityRange", s.densityRange, 2 );
    GetVector( node, "temperatureRange", s.temperatureRange, 2 );
    s.densityGain = GetFloat( node, "densityGain", s.densityGain );
    s.densityAlbedo = GetFloat( node, "densityAlbedo", s.densityAlbedo );
    s.temperatureColourGain = GetFloat( node, "temperatureColourGain", s.temperatureColourGain );
    s.temperatureOpacityGain = GetFloat( node, "temperatureOpacityGain", s.temperatureOpacityGain );
    s.stepSizeMult = GetFloat( node, "stepSizeMult", s.stepSizeMult );
    GetVector( node, "colourTint", s.colourTint, 4 );

    const CORE::CDataNode* turbs = node.FindChild( "turbulence" );
    if ( GUCEF_NULL != turbs )
    {
        UInt32 t = 0;
        for ( const CORE::CDataNode* e = turbs->GetFirstChild(); GUCEF_NULL != e && t < 2; e = e->GetNext(), ++t )
        {
            STurbulence& turb = s.turbulence[ t ];
            turb.enabled = GetBool( *e, "enabled", false );
            turb.frequency = GetFloat( *e, "frequency", turb.frequency );
            turb.speed = GetFloat( *e, "speed", turb.speed );
            turb.densityGain = GetFloat( *e, "densityGain", turb.densityGain );
            turb.temperatureGain = GetFloat( *e, "temperatureGain", turb.temperatureGain );
            GetVector( *e, "densityBand", turb.densityBand, 2 );
            GetVector( *e, "temperatureBand", turb.temperatureBand, 2 );
            GetVector( *e, "bias", turb.bias, 3 );
        }
    }
    const CORE::CDataNode* list = node.FindChild( "sources" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* e = list->GetFirstChild(); GUCEF_NULL != e; e = e->GetNext() )
        {
            SSource src;
            src.sourceParticleSystem = e->GetAttributeValueOrChildValueByName( "sourceParticleSystem" ).AsInt32( -1 );
            GetVector( *e, "position", src.position, 3 );
            src.radius = GetFloat( *e, "radius", src.radius );
            src.density = GetFloat( *e, "density", src.density );
            src.temperature = GetFloat( *e, "temperature", src.temperature );
            GetVector( *e, "velocity", src.velocity, 3 );
            src.velocityMult = GetFloat( *e, "velocityMult", src.velocityMult );
            src.splatCellsDensity = GetUInt( *e, "splatCellsDensity", src.splatCellsDensity );
            src.splatCellsTemperature = GetUInt( *e, "splatCellsTemperature", src.splatCellsTemperature );
            src.splatCellsVelocity = GetUInt( *e, "splatCellsVelocity", src.splatCellsVelocity );
            src.falloff = GetBool( *e, "falloff", src.falloff );
            src.scaleByDt = GetBool( *e, "scaleByDt", src.scaleByDt );
            GetVector( *e, "noiseFrequency", src.noiseFrequency, 2 );
            GetVector( *e, "noiseSpeed", src.noiseSpeed, 2 );
            GetVector( *e, "noiseExponent", src.noiseExponent, 2 );
            src.startTime = GetFloat( *e, "startTime", src.startTime );
            src.duration = GetFloat( *e, "duration", src.duration );
            s.sources.push_back( src );
        }
    }
    const CORE::CDataNode* lightList = node.FindChild( "lights" );
    if ( GUCEF_NULL != lightList )
    {
        UInt32 l = 0;
        for ( const CORE::CDataNode* e = lightList->GetFirstChild(); GUCEF_NULL != e && l < 2; e = e->GetNext(), ++l )
        {
            SLight& light = s.lights[ l ];
            light.enabled = GetBool( *e, "enabled", false );
            light.fromScene = GetBool( *e, "fromScene", false );
            GetVector( *e, "direction", light.direction, 3 );
            GetVector( *e, "colour", light.colour, 3 );
            light.intensity = GetFloat( *e, "intensity", light.intensity );
            light.shadowDensity = GetFloat( *e, "shadowDensity", light.shadowDensity );
            light.maxSteps = GetUInt( *e, "maxSteps", light.maxSteps );
        }
    }
    const CORE::CDataNode* ramp = node.FindChild( "temperatureRamp" );
    if ( GUCEF_NULL != ramp )
    {
        for ( const CORE::CDataNode* e = ramp->GetFirstChild(); GUCEF_NULL != e; e = e->GetNext() )
        {
            SRampKey key;
            key.t = GetFloat( *e, "t", 0.0f );
            GetVector( *e, "colour", key.colour, 3 );
            s.temperatureRamp.push_back( key );
        }
    }
    const CORE::CDataNode* sourceNode = node.FindChild( "source" );
    if ( GUCEF_NULL != sourceNode )
    {
        s.source = *sourceNode;
        s.source.SetName( "source" );
    }
    *this = s;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
