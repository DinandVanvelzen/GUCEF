/*
 *  assetcookerOGRECOMMON: what the cookers of the Ogre lines share: names, script writers and tables without Ogre itself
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
#include <algorithm>

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#include "assetcookerOGRECOMMON_CAssetEffectBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

CAssetEffectBuilder::CAssetEffectBuilder( const ASSETCONVERTER::CAssetScene& scene      ,
                                          ASSETCONVERTER::CConversionReport& report     ,
                                          const CORE::CString& reportSource             ,
                                          TNodeRotationFunction nodeRotation            ,
                                          UInt32 systemCount                            )
    : m_scene( scene )
    , m_report( report )
    , m_reportSource( reportSource )
    , m_rotation( nodeRotation )
    , m_effect()
    , m_systemLayers( systemCount )
    , m_loops( false )
    , m_length( 0.0f )
    , m_hasGas( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetEffectBuilder::~CAssetEffectBuilder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetEffectBuilder::ReadEffectSources( const CORE::CDataNode& sidecar                                               ,
                                        COutputNames& names                                                          ,
                                        const CORE::CString& assetStem                                               ,
                                        const CORE::CString& reportSource                                            ,
                                        ASSETCONVERTER::CConversionReport& report                                    ,
                                        GUCEF::vector< ASSETCONVERTER::CAssetParticleSystem >& particleSystems       ,
                                        CORE::CString::StringVector& templateNames                                   ,
                                        CORE::CString::StringVector& materialNames                                   ,
                                        GUCEF::vector< bool >& soundOnly                                             ,
                                        ASSETCONVERTER::CAssetGasSimulation::TGasSimulationVector& gasSimulations    ,
                                        GUCEF::vector< Int32 >& gasNodes                                             )
{GUCEF_TRACE;

    // the particle systems of the sidecar (the glTF nodes name them by index): a template and a material each
    GUCEF::vector< Int32 > particleNodes;
    if ( !ASSETCONVERTER::CConversionSidecar::ReadParticleSystems( sidecar, particleSystems, particleNodes ) )
        report.AddWarning( reportSource, assetStem, "a particle system of the sidecar cannot be read" );
    if ( !ASSETCONVERTER::CConversionSidecar::ReadGasSimulations( sidecar, gasSimulations, gasNodes ) )
        report.AddWarning( reportSource, assetStem, "a gas simulation of the sidecar cannot be read" );

    // a system that draws nothing but plays sounds for its particles is simulated: a template with a material that draws nothing
    soundOnly.assign( particleSystems.size(), false );
    ASSETCONVERTER::CAssetSoundEmitter::TSoundEmitterVector emitters;
    if ( ASSETCONVERTER::CConversionSidecar::ReadSoundEmitters( sidecar, emitters ) )
    {
        for ( size_t e=0; e<emitters.size(); ++e )
        {
            const Int32 system = emitters[ e ].particleSystem;
            if ( system < 0 || (size_t) system >= particleSystems.size() || ASSETCONVERTER::SOUNDEMITTERTRIGGER_START == emitters[ e ].trigger ||
                 ASSETCONVERTER::PARTICLERENDER_NONE != particleSystems[ (size_t) system ].renderer.mode )
                continue;
            soundOnly[ (size_t) system ] = true;
            particleSystems[ (size_t) system ].renderer.mode = ASSETCONVERTER::PARTICLERENDER_BILLBOARD;
        }
    }

    templateNames.clear();
    materialNames.clear();
    for ( size_t p=0; p<particleSystems.size(); ++p )
    {
        const CORE::CString index = CORE::UInt32ToString( (UInt32) p );
        const CORE::CString name = particleSystems[ p ].name.IsNULLOrEmpty() ? "particles" + index : particleSystems[ p ].name;
        templateNames.push_back( names.MakeMaterialName( name + ".particles", "particles" + index, "particles:" + index ) );
        materialNames.push_back( names.MakeMaterialName( name + ".particles/material", "particles" + index + "/material", "particlematerial:" + index ) );
    }
}

/*-------------------------------------------------------------------------*/

/** Seconds of a particle system in seconds of play: its simulation speed applied */
Float32
CAssetEffectBuilder::PlaySeconds( const ASSETCONVERTER::CAssetParticleSystem& system, Float32 seconds )
{GUCEF_TRACE;

    return seconds / ( system.simulationSpeed > 0.0f ? system.simulationSpeed : 1.0f );
}

/*-------------------------------------------------------------------------*/

/** Whether a system draws itself as particles (a template of the particle script), not as a light or a decal of the effect */
bool
CAssetEffectBuilder::DrawsParticles( const ASSETCONVERTER::CAssetParticleSystem& system )
{GUCEF_TRACE;

    return ASSETCONVERTER::PARTICLERENDER_LIGHT != system.renderer.mode && ASSETCONVERTER::PARTICLERENDER_DECAL != system.renderer.mode;
}

/*-------------------------------------------------------------------------*/

/** The mean size of the particles of a system over their life, in the units of the system */
Float32
CAssetEffectBuilder::MeanParticleSize( const ASSETCONVERTER::CAssetParticleSystem& system )
{GUCEF_TRACE;

    Float32 size = system.startSize.GetAverage();
    if ( system.sizeOverLifetimeEnabled )
    {
        Float32 factor = 0.0f;
        for ( UInt32 i=0; i<8; ++i )
            factor += system.sizeOverLifetime.GetAverageAt( ( (Float32) i + 0.5f ) / 8.0f );
        size *= factor / 8.0f;
    }
    return size > 0.0f ? size : 0.0f;
}

/*-------------------------------------------------------------------------*/

/** The mean colour of the particles of a system over their life */
MATH::TFloat32LinearColour
CAssetEffectBuilder::MeanParticleColour( const ASSETCONVERTER::CAssetParticleSystem& system )
{GUCEF_TRACE;

    Float32 start[ 4 ];
    system.startColour.GetAverageAt( 0.0f, start );
    Float32 overLife[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
    if ( system.colourOverLifetimeEnabled )
    {
        overLife[ 0 ] = overLife[ 1 ] = overLife[ 2 ] = overLife[ 3 ] = 0.0f;
        for ( UInt32 i=0; i<8; ++i )
        {
            Float32 rgba[ 4 ];
            system.colourOverLifetime.GetAverageAt( ( (Float32) i + 0.5f ) / 8.0f, rgba );
            for ( UInt32 c=0; c<4; ++c )
                overLife[ c ] += rgba[ c ] / 8.0f;
        }
    }
    return MATH::TFloat32LinearColour( start[ 0 ] * overLife[ 0 ], start[ 1 ] * overLife[ 1 ], start[ 2 ] * overLife[ 2 ], start[ 3 ] * overLife[ 3 ] );
}

/*-------------------------------------------------------------------------*/

SFX::SEffectLayer
CAssetEffectBuilder::MakeParticleLayer( UInt32 node                                                  ,
                                        const ASSETCONVERTER::CAssetParticleSystem& system           ,
                                        const CORE::CString& templateName                            )
{GUCEF_TRACE;

    SFX::SEffectLayer layer;
    layer.kind = SFX::EFFECTLAYERKIND_PARTICLE;
    layer.attach = SFX::EFFECTATTACH_SOCKET;
    layer.orient = SFX::EFFECTORIENT_ATTACH;
    layer.particleTemplate = templateName;
    layer.worldSpace = ASSETCONVERTER::PARTICLESPACE_WORLD == system.simulationSpace;
    layer.startTime = PlaySeconds( system, system.startDelay.GetAverage() );
    layer.duration = system.looping ? 0.0f : PlaySeconds( system, system.duration );
    layer.particlePrewarm = PlaySeconds( system, system.prewarm );

    const MATH::TFloat32Transform3D transform = ASSETCONVERTER::CSceneMath::Decompose( ASSETCONVERTER::CSceneMath::GetWorld( m_scene, (Int32) node ) );
    layer.offset = transform.position;
    m_rotation( transform, layer.rotation );

    const Float32 scale = ( fabsf( transform.scale.x ) + fabsf( transform.scale.y ) + fabsf( transform.scale.z ) ) / 3.0f;
    layer.size = scale > 0.0f ? scale : 1.0f;
    if ( fabsf( fabsf( transform.scale.x ) - scale ) > 1.0e-3f * scale || fabsf( fabsf( transform.scale.y ) - scale ) > 1.0e-3f * scale ||
         fabsf( fabsf( transform.scale.z ) - scale ) > 1.0e-3f * scale )
        m_report.AddApproximation( m_reportSource, system.name, "the effect scales the system by the mean of the non-uniform scale of its node" );
    return layer;
}

/*-------------------------------------------------------------------------*/

SFX::SEffectLayer
CAssetEffectBuilder::MakeLightOrDecalLayer( UInt32 node                                              ,
                                            const ASSETCONVERTER::CAssetParticleSystem& system       ,
                                            const CORE::CString& materialName                        )
{GUCEF_TRACE;

    SFX::SEffectLayer layer = MakeParticleLayer( node, system, CORE::CString::Empty );
    layer.particleTemplate.Clear();
    layer.particlePrewarm = 0.0f;
    layer.worldSpace = false;
    if ( !system.looping )
        layer.duration = PlaySeconds( system, system.duration + system.startLifetime.GetAverage() );
    const Float32 nodeScale = layer.size;
    const Float32 size = MeanParticleSize( system ) * nodeScale;
    layer.colour = MeanParticleColour( system );
    if ( ASSETCONVERTER::PARTICLERENDER_LIGHT == system.renderer.mode )
    {
        layer.kind = SFX::EFFECTLAYERKIND_LIGHT;
        layer.size = 1.0f;
        layer.lightRange = system.renderer.lightRadius * nodeScale;
        if ( layer.lightRange <= 0.0f )
        {
            layer.lightRange = 1.0f;
            m_report.AddApproximation( m_reportSource, system.name, "the light has no radius: it reaches 1 unit" );
        }
    }
    else
    {
        layer.kind = SFX::EFFECTLAYERKIND_GROUNDDECAL;
        layer.attach = SFX::EFFECTATTACH_GROUND;
        layer.material = materialName;
        layer.size = 0.5f * size;
        if ( layer.size <= 0.0f )
        {
            layer.size = 0.5f;
            m_report.AddApproximation( m_reportSource, system.name, "the particles of the decal have no size: the decal has a radius of 0.5 units" );
        }
    }
    return layer;
}

/*-------------------------------------------------------------------------*/

SFX::SEffectLayer
CAssetEffectBuilder::MakeGasLayer( UInt32 node                                                   ,
                                   const ASSETCONVERTER::CAssetGasSimulation& gas                )
{GUCEF_TRACE;

    SFX::SEffectLayer layer;
    layer.kind = SFX::EFFECTLAYERKIND_GAS;
    layer.attach = SFX::EFFECTATTACH_SOCKET;
    layer.orient = SFX::EFFECTORIENT_ATTACH;
    layer.startTime = 0.0f;
    layer.duration = 0.0f;

    const MATH::TFloat32Transform3D transform = ASSETCONVERTER::CSceneMath::Decompose( ASSETCONVERTER::CSceneMath::GetWorld( m_scene, (Int32) node ) );
    layer.offset = transform.position;
    m_rotation( transform, layer.rotation );

    SFX::CGasDefinition& out = layer.gas;
    for ( UInt32 i=0; i<3; ++i )
    {
        out.m_extents[ i ] = gas.extents[ i ];
        out.m_pivot[ i ] = gas.pivot[ i ];
        out.m_gravity[ i ] = gas.gravity[ i ];
    }
    out.m_resolutionMaxAxis = gas.resolutionMaxAxis;
    out.m_lightingResMult = gas.lightingResMult;
    out.m_deltaTimeScale = gas.deltaTimeScale;
    out.m_overrideDeltaTime = gas.overrideDeltaTime;
    out.m_staticDeltaTime = gas.staticDeltaTime;
    out.m_densityBuoyancy = gas.densityBuoyancy;
    out.m_temperatureBuoyancy = gas.temperatureBuoyancy;
    out.m_vorticityConfinement = gas.vorticityConfinement;
    out.m_velocityDissipation = gas.velocityDissipation;
    out.m_densityDissipation = gas.densityDissipation;
    out.m_temperatureDissipation = gas.temperatureDissipation;
    if ( !SFX::CGasDefinition::StringToDissipationModel( gas.dissipationModel, out.m_dissipationModel ) )
        m_report.AddWarning( m_reportSource, gas.name, "the dissipation model \"" + gas.dissipationModel + "\" is not one of the runtime: the exponential model is used" );
    out.m_pressureIterations = gas.pressureIterations;
    out.m_pressureRelaxation = gas.pressureRelaxation;
    for ( UInt32 i=0; i<6; ++i )
        out.m_openBoundary[ i ] = gas.openBoundary[ i ];
    for ( UInt32 t=0; t<2; ++t )
    {
        const ASSETCONVERTER::CAssetGasSimulation::STurbulence& from = gas.turbulence[ t ];
        SFX::CGasDefinition::STurbulence& to = out.m_turbulence[ t ];
        to.enabled = from.enabled;
        to.frequency = from.frequency;
        to.speed = from.speed;
        to.densityGain = from.densityGain;
        to.temperatureGain = from.temperatureGain;
        for ( UInt32 i=0; i<2; ++i )
        {
            to.densityBand[ i ] = from.densityBand[ i ];
            to.temperatureBand[ i ] = from.temperatureBand[ i ];
        }
        for ( UInt32 i=0; i<3; ++i )
            to.bias[ i ] = from.bias[ i ];
    }
    for ( size_t s=0; s<gas.sources.size(); ++s )
    {
        const ASSETCONVERTER::CAssetGasSimulation::SSource& from = gas.sources[ s ];
        SFX::CGasDefinition::SSource to;
        if ( from.sourceParticleSystem >= 0 )
        {
            if ( (size_t) from.sourceParticleSystem >= m_systemLayers.size() || m_systemLayers[ (size_t) from.sourceParticleSystem ].IsNULLOrEmpty() )
            {
                m_report.AddApproximation( m_reportSource, gas.name, "the gas source of the particle system " + CORE::Int32ToString( from.sourceParticleSystem ) +
                                         " is dropped: the system has no layer in the effect" );
                continue;
            }
            to.particleLayer = m_systemLayers[ (size_t) from.sourceParticleSystem ];
        }
        for ( UInt32 i=0; i<3; ++i )
        {
            to.position[ i ] = from.position[ i ];
            to.velocity[ i ] = from.velocity[ i ];
        }
        to.radius = from.radius;
        to.density = from.density;
        to.temperature = from.temperature;
        to.velocityMult = from.velocityMult;
        to.splatCellsDensity = from.splatCellsDensity;
        to.splatCellsTemperature = from.splatCellsTemperature;
        to.splatCellsVelocity = from.splatCellsVelocity;
        to.falloff = from.falloff;
        to.scaleByDt = from.scaleByDt;
        for ( UInt32 i=0; i<2; ++i )
        {
            to.noiseFrequency[ i ] = from.noiseFrequency[ i ];
            to.noiseSpeed[ i ] = from.noiseSpeed[ i ];
            to.noiseExponent[ i ] = from.noiseExponent[ i ];
        }
        to.startTime = from.startTime;
        to.duration = from.duration;
        out.m_sources.push_back( to );
    }
    for ( UInt32 i=0; i<2; ++i )
    {
        out.m_densityRange[ i ] = gas.densityRange[ i ];
        out.m_temperatureRange[ i ] = gas.temperatureRange[ i ];
    }
    out.m_densityGain = gas.densityGain;
    out.m_densityAlbedo = gas.densityAlbedo;
    out.m_temperatureColourGain = gas.temperatureColourGain;
    out.m_temperatureOpacityGain = gas.temperatureOpacityGain;
    out.m_stepSizeMult = gas.stepSizeMult;
    out.m_temperatureRamp.clear();
    for ( size_t k=0; k<gas.temperatureRamp.size(); ++k )
        out.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( gas.temperatureRamp[ k ].t, gas.temperatureRamp[ k ].colour[ 0 ],
                                                                                     gas.temperatureRamp[ k ].colour[ 1 ], gas.temperatureRamp[ k ].colour[ 2 ] ) );
    for ( UInt32 i=0; i<4; ++i )
        out.m_colourTint[ i ] = gas.colourTint[ i ];
    for ( UInt32 l=0; l<2; ++l )
    {
        const ASSETCONVERTER::CAssetGasSimulation::SLight& from = gas.lights[ l ];
        SFX::CGasDefinition::SLight& to = out.m_lights[ l ];
        to.enabled = from.enabled;
        to.fromScene = from.fromScene;
        for ( UInt32 i=0; i<3; ++i )
        {
            to.direction[ i ] = from.direction[ i ];
            to.colour[ i ] = from.colour[ i ];
        }
        to.intensity = from.intensity;
        to.shadowDensity = from.shadowDensity;
        to.maxSteps = from.maxSteps;
    }

    m_report.AddApproximation( m_reportSource, gas.name, "gas simulated on the CPU at " + CORE::UInt32ToString( SFX::CGasDefinition::DefaultMaxCellsPerAxis ) +
                             " cells per axis by default (the source resolution is " + CORE::UInt32ToString( gas.resolutionMaxAxis ) + "); scene collisions are not part of the gas" );
    return layer;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetEffectBuilder::MakeLayerName( const CORE::CString& baseName ) const
{GUCEF_TRACE;

    CORE::CString name = baseName;
    for ( UInt32 suffix=2; GUCEF_NULL != m_effect.FindLayer( name ); ++suffix )
        name = baseName + "_" + CORE::UInt32ToString( suffix );
    return name;
}

/*-------------------------------------------------------------------------*/

void
CAssetEffectBuilder::AddParticleSystem( UInt32 node                                             ,
                                        UInt32 system                                           ,
                                        const ASSETCONVERTER::CAssetParticleSystem& source      ,
                                        const CORE::CString& templateName                       ,
                                        const CORE::CString& materialName                       ,
                                        const CORE::CString::StringVector& meshes               )
{GUCEF_TRACE;

    const bool drawsParticles = DrawsParticles( source );
    if ( !source.playOnAwake )
    {
        m_report.AddSkipped( m_reportSource, source.name, "the system does not play on awake (a script starts it): it is no layer of the effect" );
        return;
    }
    SFX::SEffectLayer layer = drawsParticles ? MakeParticleLayer( node, source, templateName ) : MakeLightOrDecalLayer( node, source, materialName );
    // the meshes that the renderer of mesh particles draws: loaded with the effect, so that they are there when it plays
    if ( drawsParticles )
        for ( size_t e=0; e<meshes.size(); ++e )
            if ( !meshes[ e ].IsNULLOrEmpty() && std::find( layer.meshes.begin(), layer.meshes.end(), meshes[ e ] ) == layer.meshes.end() )
                layer.meshes.push_back( meshes[ e ] );
    const CORE::CString baseName = source.name.IsNULLOrEmpty() ? CORE::CString( drawsParticles ? "particles" : ( SFX::EFFECTLAYERKIND_LIGHT == layer.kind ? "light" : "decal" ) ) : source.name;
    layer.name = MakeLayerName( baseName );
    if ( system < m_systemLayers.size() )
        m_systemLayers[ system ] = layer.name;
    m_loops = m_loops || source.looping;
    if ( layer.startTime + layer.duration > m_length )
        m_length = layer.startTime + layer.duration;
    m_effect.m_layers.push_back( layer );
}

/*-------------------------------------------------------------------------*/

void
CAssetEffectBuilder::AddGasSimulation( UInt32 node, const ASSETCONVERTER::CAssetGasSimulation& simulation )
{GUCEF_TRACE;

    SFX::SEffectLayer layer = MakeGasLayer( node, simulation );
    layer.name = MakeLayerName( simulation.name.IsNULLOrEmpty() ? CORE::CString( "gas" ) : simulation.name );
    m_effect.m_layers.push_back( layer );
    m_hasGas = true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetEffectBuilder::HasLayers( void ) const
{GUCEF_TRACE;

    return !m_effect.m_layers.empty();
}

/*-------------------------------------------------------------------------*/

bool
CAssetEffectBuilder::HasGas( void ) const
{GUCEF_TRACE;

    return m_hasGas;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CAssetEffectBuilder::GetSystemLayers( void ) const
{GUCEF_TRACE;

    return m_systemLayers;
}

/*-------------------------------------------------------------------------*/

Float32
CAssetEffectBuilder::GetDuration( void ) const
{GUCEF_TRACE;

    return m_loops ? 0.0f : m_length;
}

/*-------------------------------------------------------------------------*/

bool
CAssetEffectBuilder::Serialize( const CORE::CString& id, CORE::CDataNode& document, CORE::CString& problem )
{GUCEF_TRACE;

    m_effect.m_id = id;
    m_effect.m_duration = GetDuration();
    m_effect.m_looping = false;
    return m_effect.Validate( problem ) && m_effect.Serialize( document, CORE::CDataNodeSerializableSettings() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
