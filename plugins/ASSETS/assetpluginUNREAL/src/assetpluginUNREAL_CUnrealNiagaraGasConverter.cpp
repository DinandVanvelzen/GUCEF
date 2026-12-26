/*
 *  assetpluginUNREAL: The Grid3D gas of a NiagaraFluids emitter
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGASCONVERTER_H
#include "assetpluginUNREAL_CUnrealNiagaraGasConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGASCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGASCONVERTER_H ? */

#include "assetpluginUNREAL_CUnrealObjectProperties.h"

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAFLUIDSMATERIALS_H
#include "assetpluginUNREAL_CUnrealNiagaraFluidsMaterials.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAFLUIDSMATERIALS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAFLUIDSMATERIALS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/
namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CUnrealNiagaraValue V;
typedef CUnrealNiagaraEmitterReader TReader;
typedef ASSETCONVERTER::CAssetGasSimulation TGas;

/** Whether the script asset name contains the token, without case */
bool
Matches( const CORE::CString& scriptName, const char* token )
{
    return scriptName.Lowercase().HasSubstr( CORE::CString( token ).Lowercase() ) >= 0;
}

/** The input name without the markers GetInputNames puts in front ("*" linked by the stack, "?" a pin default) and the value behind a "=" */
CORE::CString
CleanInputName( const CORE::CString& name )
{
    CORE::CString clean = name;
    if ( !clean.IsNULLOrEmpty() && ( '*' == clean.C_String()[ 0 ] || '?' == clean.C_String()[ 0 ] ) )
        clean = clean.SubstrFromRange( 1, clean.Length() );
    const Int32 equals = clean.HasChar( '=', false );
    return equals < 0 ? clean : clean.SubstrFromRange( 0, (UInt32) equals );
}

/** The value of an input of the modules whose script name has the token, the first one that has a known value */
bool
FindInput( const TReader& emitter, const char* scriptToken, const char* input, V& value )
{
    const TReader::TModuleVector& modules = emitter.GetModules();
    for ( size_t m=0; m<modules.size(); ++m )
    {
        if ( !Matches( modules[ m ].scriptName, scriptToken ) || !emitter.HasInput( modules[ m ].functionName, input ) )
            continue;
        value = emitter.GetInput( modules[ m ].functionName, input );
        if ( value.known )
            return true;
    }
    return false;
}

bool
FindFloat( const TReader& emitter, const char* scriptToken, const char* input, Float32& out, CORE::CString::StringVector& missing )
{
    V value;
    if ( FindInput( emitter, scriptToken, input, value ) )
    {
        out = value.GetAverage( 0 );
        return true;
    }
    missing.push_back( CORE::CString( scriptToken ) + "." + input );
    return false;
}

/** The first input of the modules of the token whose name contains every word, without case, with a known value */
bool
FindInputByWords( const TReader& emitter, const char* scriptToken, const char* const* words, V& value, CORE::CString& matched )
{
    const TReader::TModuleVector& modules = emitter.GetModules();
    for ( size_t m=0; m<modules.size(); ++m )
    {
        if ( !Matches( modules[ m ].scriptName, scriptToken ) )
            continue;
        CORE::CString::StringVector names;
        emitter.GetInputNames( modules[ m ].functionName, names );
        for ( size_t n=0; n<names.size(); ++n )
        {
            const CORE::CString name = CleanInputName( names[ n ] );
            bool all = true;
            for ( UInt32 w=0; GUCEF_NULL != words[ w ]; ++w )
                all = all && name.Lowercase().HasSubstr( CORE::CString( words[ w ] ).Lowercase() ) >= 0;
            if ( !all )
                continue;
            value = emitter.GetInput( modules[ m ].functionName, name );
            if ( value.known )
            {
                matched = name;
                return true;
            }
        }
    }
    return false;
}

/** The inputs of the modules of the token whose name contains the word, each with a known value, in the order listed */
void
FindAllInputsByWord( const TReader& emitter, const char* scriptToken, const char* word, GUCEF::vector< Float32 >& values, CORE::CString::StringVector& names )
{
    const TReader::TModuleVector& modules = emitter.GetModules();
    for ( size_t m=0; m<modules.size(); ++m )
    {
        if ( !Matches( modules[ m ].scriptName, scriptToken ) )
            continue;
        CORE::CString::StringVector listed;
        emitter.GetInputNames( modules[ m ].functionName, listed );
        for ( size_t n=0; n<listed.size(); ++n )
        {
            const CORE::CString name = CleanInputName( listed[ n ] );
            if ( name.Lowercase().HasSubstr( CORE::CString( word ).Lowercase() ) < 0 )
                continue;
            const V value = emitter.GetInput( modules[ m ].functionName, name );
            if ( value.known )
            {
                values.push_back( value.GetAverage( 0 ) );
                names.push_back( name );
            }
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealNiagaraGasConverter::IsGasEmitter( const CUnrealNiagaraEmitterReader& emitter )
{GUCEF_TRACE;

    return GUCEF_NULL != emitter.FindModule( "Grid3D_GAS_CONTROLS_SPAWN" );
}

/*-------------------------------------------------------------------------*/

const char* const*
CUnrealNiagaraGasConverter::GetTemplateStages( void )
{GUCEF_TRACE;

    static const char* const names[] =
    {
        "Init Scalar Grid", "Init Sim Grid", "Init RasterGrid", "Init Lighting Grid", "Compute Curl", "Scatter Particles into RasterGrid",
        "Pre Sim Velocity", "Sourcing", "Advect Velocity", "Compute Divergence", "Solve Pressure", "Project Pressure", "Advect Scalars",
        "Debug Slice Prep", "Compute Lighting", "Post Sim Scalars", GUCEF_NULL
    };
    return names;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealNiagaraGasConverter::FindSourceEmitter( const CUnrealNiagaraEmitterReader& emitter )
{GUCEF_TRACE;

    // the ParticleRead data interface held by one of the inputs of the scatter module names the emitter of the particles
    const TReader::TModuleVector& modules = emitter.GetModules();
    for ( size_t m=0; m<modules.size(); ++m )
    {
        if ( !Matches( modules[ m ].scriptName, "ParticleScatterSource" ) )
            continue;
        CORE::CString::StringVector names;
        emitter.GetInputNames( modules[ m ].functionName, names );
        for ( size_t n=0; n<names.size(); ++n )
        {
            const Int32 dataInterface = emitter.FindDataInterface( modules[ m ].functionName, CleanInputName( names[ n ] ) );
            const CORE::CDataNode* props = dataInterface >= 0 ? emitter.GetExportProperties( (UInt32) dataInterface ) : GUCEF_NULL;
            if ( GUCEF_NULL != props && GUCEF_NULL != props->FindChild( "EmitterName" ) &&
                 emitter.GetPackage()->GetClassName( emitter.GetPackage()->GetExports()[ (size_t) dataInterface ] ).HasSubstr( "ParticleRead" ) >= 0 )
                return props->FindChild( "EmitterName" )->GetValue().AsString( CORE::CString::Empty, true );
        }
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraGasConverter::AddToScene( const CUnrealNiagaraEmitterReader& emitter, const CUnrealNiagaraParameterStore& user, const CORE::CString& subject, const CORE::CString& nodeName,
                                        UInt32 parentNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, TPendingSourceVector& pending )
{GUCEF_TRACE;

    // the volume material is the override material of the mesh renderer of the emitter; the renderer is the volume box
    // of the gas, it has no particle system of its own
    CORE::CString material;
    for ( size_t r=0; r<emitter.GetRenderers().size() && material.IsNULLOrEmpty(); ++r )
    {
        const CORE::CDataNode* props = emitter.GetExportProperties( emitter.GetRenderers()[ r ] );
        if ( GUCEF_NULL != props && "NiagaraMeshRendererProperties" == emitter.GetPackage()->GetClassName( emitter.GetPackage()->GetExports()[ emitter.GetRenderers()[ r ] ] ) )
        {
            CUnrealObjectProperties renderer( *props );
            material = renderer.GetString( "OverrideMaterials/0/ExplicitMat" );
        }
    }

    TGas gas;
    CORE::CString sourceEmitter;
    CORE::CString::StringVector notes;
    CORE::CString refusal;
    if ( !Convert( emitter, user, material, gas, sourceEmitter, notes, refusal ) )
    {
        report.AddSkipped( "unreal", subject, "the Grid3D gas is not converted: " + refusal );
        return false;
    }
    gas.name = nodeName;
    scene.m_gasSimulations.push_back( gas );
    const UInt32 node = scene.AddNode( nodeName, (Int32) parentNode );
    scene.m_nodes[ node ].gasSimulation = (Int32) scene.m_gasSimulations.size() - 1;
    if ( !sourceEmitter.IsNULLOrEmpty() )
    {
        SPendingSource source;
        source.gas = (UInt32) scene.m_gasSimulations.size() - 1;
        source.emitterName = sourceEmitter;
        pending.push_back( source );
    }
    report.AddInfo( "unreal", subject, "Niagara Grid3D gas: " + CORE::UInt32ToString( (UInt32) emitter.GetModules().size() ) + " modules, " +
                    CORE::UInt32ToString( (UInt32) emitter.GetSimulationStages().size() ) + " simulation stages, one gas simulation" );
    for ( size_t n=0; n<notes.size(); ++n )
        report.AddApproximation( "unreal", subject, notes[ n ] );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraGasConverter::ResolveSources( UInt32 parentNode, const TPendingSourceVector& pending, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, const CORE::CString& subject )
{GUCEF_TRACE;

    for ( size_t p=0; p<pending.size(); ++p )
    {
        // the particle system of the emitter: the node below the system node named like the emitter, or like it with a renderer suffix
        Int32 system = -1;
        for ( size_t n=0; n<scene.m_nodes.size() && system < 0; ++n )
        {
            const ASSETCONVERTER::CAssetNode& node = scene.m_nodes[ n ];
            if ( node.parent != (Int32) parentNode || node.particleSystem < 0 )
                continue;
            if ( node.name == pending[ p ].emitterName || 0 == node.name.HasSubstr( pending[ p ].emitterName + "_" ) )
                system = node.particleSystem;
        }
        ASSETCONVERTER::CAssetGasSimulation& gas = scene.m_gasSimulations[ pending[ p ].gas ];
        if ( system < 0 )
        {
            // the sphere source stays the only source
            if ( gas.sources.size() > 1 )
                gas.sources.pop_back();
            report.AddApproximation( "unreal", subject, "the emitter " + pending[ p ].emitterName + " that feeds the gas has no particle system in the scene: the gas has the sphere source only" );
            continue;
        }
        if ( gas.sources.size() > 1 )
            gas.sources[ 1 ].sourceParticleSystem = system;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraGasConverter::Convert( const CUnrealNiagaraEmitterReader& emitter, const CUnrealNiagaraParameterStore& user, const CORE::CString& material,
                                     ASSETCONVERTER::CAssetGasSimulation& out, CORE::CString& sourceEmitter, CORE::CString::StringVector& notes, CORE::CString& refusal )
{GUCEF_TRACE;

    sourceEmitter.Clear();
    TGas gas;
    gas.name = emitter.GetName();

    // the size of the grid: the user parameter, in the units of the pack
    Float32 size[ 3 ] = { 0.0f, 0.0f, 0.0f };
    const CUnrealNiagaraParameterStore::SParameter* worldSize = user.Find( "User.WorldSpaceSize" );
    if ( GUCEF_NULL != worldSize )
    {
        const UInt32 components = CUnrealNiagaraParameterStore::GetComponentCount( worldSize->typeName );
        if ( components >= 3 )
            user.GetFloats( "User.WorldSpaceSize", 3, size );
        else
        if ( 1 == components && user.GetFloats( "User.WorldSpaceSize", 1, size ) )
            size[ 1 ] = size[ 2 ] = size[ 0 ];
    }
    if ( !( size[ 0 ] > 0.0f && size[ 1 ] > 0.0f && size[ 2 ] > 0.0f ) )
    {
        refusal = "the grid size is not in the package: the user parameter WorldSpaceSize has no stored value, so the extents of the volume are unknown (VERIFY-G2)";
        return false;
    }
    for ( UInt32 i=0; i<3; ++i )
        gas.extents[ i ] = size[ i ];

    CORE::CString::StringVector missing;
    Float32 value = 0.0f;
    if ( FindFloat( emitter, "CONTROLS_SPAWN", "Delta Time Scale", value, missing ) )
        gas.deltaTimeScale = value;
    if ( FindFloat( emitter, "CONTROLS_SPAWN", "Static Delta Time", value, missing ) )
        gas.staticDeltaTime = value;
    V flag;
    if ( FindInput( emitter, "CONTROLS_SPAWN", "Override Delta Time", flag ) )
        gas.overrideDeltaTime = flag.GetAverage( 0 ) > 0.5f;
    if ( FindFloat( emitter, "CONTROLS_SPAWN", "Density Buoyancy", value, missing ) )
        gas.densityBuoyancy = value;
    if ( FindFloat( emitter, "CONTROLS_SPAWN", "Temperature Buoyancy", value, missing ) )
        gas.temperatureBuoyancy = value;
    if ( FindFloat( emitter, "CONTROLS_SPAWN", "Density Dissipation", value, missing ) )
        gas.densityDissipation = value;
    if ( FindFloat( emitter, "CONTROLS_SPAWN", "Temperature Dissipation", value, missing ) )
        gas.temperatureDissipation = value;
    if ( FindFloat( emitter, "CONTROLS_SPAWN", "Velocity Dissipation", value, missing ) )
        gas.velocityDissipation = value;
    if ( FindFloat( emitter, "CONTROLS_SPAWN", "Vorticity Confinement", value, missing ) )
        gas.vorticityConfinement = value;
    if ( FindFloat( emitter, "CONTROLS_SPAWN", "Pressure Solve Iterations", value, missing ) )
        gas.pressureIterations = (UInt32) ( value + 0.5f );
    if ( FindFloat( emitter, "CONTROLS_SPAWN", "Pressure Relaxation", value, missing ) )
        gas.pressureRelaxation = value;
    if ( FindFloat( emitter, "CONTROLS_SPAWN", "Lighting Res Mult", value, missing ) )
        gas.lightingResMult = value;

    // the resolution of the quality level; the constant of the SetResolution module is the value before the quality level takes over
    V resolution;
    if ( FindInput( emitter, "SCALABILITY", "Resolution Max Axis", resolution ) )
    {
        gas.resolutionMaxAxis = (UInt32) ( resolution.GetAverage( 0 ) + 0.5f );
        V setResolution;
        if ( FindInput( emitter, "SetResolution", "NumCellsMaxAxis", setResolution ) && (UInt32) ( setResolution.GetAverage( 0 ) + 0.5f ) != gas.resolutionMaxAxis )
            notes.push_back( "the grid resolution is the quality level value of the scalability module (" + CORE::UInt32ToString( gas.resolutionMaxAxis ) +
                             " cells on the longest axis); the SetResolution module holds " + CORE::UInt32ToString( (UInt32) ( setResolution.GetAverage( 0 ) + 0.5f ) ) );
    }
    else
    if ( FindInput( emitter, "SetResolution", "NumCellsMaxAxis", resolution ) )
        gas.resolutionMaxAxis = (UInt32) ( resolution.GetAverage( 0 ) + 0.5f );
    else
        missing.push_back( "SCALABILITY.Resolution Max Axis" );

    // the sphere source of the init module; the noise inputs are recognised by the words in their names
    TGas::SSource sphere;
    sphere.sourceParticleSystem = -1;
    if ( FindFloat( emitter, "Gas_Init", "Emit Radius", value, missing ) )
        sphere.radius = value;
    if ( FindFloat( emitter, "Gas_Init", "Density", value, missing ) )
        sphere.density = value;
    if ( FindFloat( emitter, "Gas_Init", "Temperature", value, missing ) )
        sphere.temperature = value;
    GUCEF::vector< Float32 > frequencies, speeds;
    CORE::CString::StringVector frequencyNames, speedNames;
    FindAllInputsByWord( emitter, "Gas_Init", "Freq", frequencies, frequencyNames );
    FindAllInputsByWord( emitter, "Gas_Init", "Speed", speeds, speedNames );
    for ( size_t i=0; i<2 && i<frequencies.size(); ++i )
        sphere.noiseFrequency[ i ] = frequencies[ i ];
    for ( size_t i=0; i<2 && i<speeds.size(); ++i )
        sphere.noiseSpeed[ i ] = speeds[ i ];
    if ( !frequencies.empty() || !speeds.empty() )
        notes.push_back( "the noise of the init sphere is read from inputs recognised by the words Freq and Speed in their names (their names are not documented): " +
                         ( frequencyNames.empty() ? CORE::CString::Empty : frequencyNames[ 0 ] ) + ( speedNames.empty() ? CORE::CString::Empty : ", " + speedNames[ 0 ] ) );
    gas.sources.push_back( sphere );

    // the source particles: the scatter module, its splat sizes and the emitter its ParticleRead interface names
    TGas::SSource particles;
    bool scatter = false;
    const TReader::TModuleVector& modules = emitter.GetModules();
    for ( size_t m=0; m<modules.size() && !scatter; ++m )
    {
        if ( !Matches( modules[ m ].scriptName, "ParticleScatterSource" ) )
            continue;
        scatter = true;
        V found;
        CORE::CString matched;
        static const char* const densityWords[] = { "density", "size", GUCEF_NULL };
        static const char* const temperatureWords[] = { "temperature", "size", GUCEF_NULL };
        static const char* const velocityWords[] = { "velocity", "size", GUCEF_NULL };
        static const char* const multWords[] = { "velocity", "mult", GUCEF_NULL };
        static const char* const falloffWords[] = { "falloff", GUCEF_NULL };
        static const char* const dtWords[] = { "dt", GUCEF_NULL };
        if ( FindInputByWords( emitter, "ParticleScatterSource", densityWords, found, matched ) )
            particles.splatCellsDensity = (UInt32) ( found.GetAverage( 0 ) + 0.5f );
        if ( FindInputByWords( emitter, "ParticleScatterSource", temperatureWords, found, matched ) )
            particles.splatCellsTemperature = (UInt32) ( found.GetAverage( 0 ) + 0.5f );
        if ( FindInputByWords( emitter, "ParticleScatterSource", velocityWords, found, matched ) )
            particles.splatCellsVelocity = (UInt32) ( found.GetAverage( 0 ) + 0.5f );
        if ( FindInputByWords( emitter, "ParticleScatterSource", multWords, found, matched ) )
            particles.velocityMult = found.GetAverage( 0 );
        if ( FindInputByWords( emitter, "ParticleScatterSource", falloffWords, found, matched ) )
            particles.falloff = found.GetAverage( 0 ) > 0.5f;
        if ( FindInputByWords( emitter, "ParticleScatterSource", dtWords, found, matched ) )
            particles.scaleByDt = found.GetAverage( 0 ) > 0.5f;

        sourceEmitter = FindSourceEmitter( emitter );
        if ( sourceEmitter.IsNULLOrEmpty() )
            notes.push_back( "the scatter module has no ParticleRead interface with an emitter name: the gas has the sphere source only" );
    }
    if ( scatter && !sourceEmitter.IsNULLOrEmpty() )
        gas.sources.push_back( particles );

    // the volume material: its ramp is engine content
    if ( !material.IsNULLOrEmpty() )
    {
        if ( CUnrealNiagaraFluidsMaterials::Apply( material, gas ) )
            notes.push_back( "the colour ramp of the volume material " + material + " is the engine default of the NiagaraFluids instance (the material is engine content, VERIFY-G7)" );
        else
            notes.push_back( "the volume material " + material + " is engine content that is not in the table of known NiagaraFluids instances: the colour ramp is the default of the gas definition" );
    }

    // the directional lights are the scene lights of the user parameters
    if ( GUCEF_NULL != user.Find( "User.DirectionalLight1" ) )
    {
        gas.lights[ 0 ].enabled = true;
        gas.lights[ 0 ].fromScene = true;
    }
    if ( GUCEF_NULL != user.Find( "User.DirectionalLight2" ) )
    {
        gas.lights[ 1 ].enabled = true;
        gas.lights[ 1 ].fromScene = true;
    }

    // the stages of the emitter against the template
    const TReader::TSimulationStageVector& stages = emitter.GetSimulationStages();
    const char* const* expected = GetTemplateStages();
    for ( UInt32 e=0; GUCEF_NULL != expected[ e ]; ++e )
    {
        bool found = false;
        for ( size_t s=0; s<stages.size() && !found; ++s )
            found = stages[ s ].enabled && stages[ s ].name.Equals( expected[ e ], false );
        if ( !found )
            notes.push_back( CORE::CString( "the stage \"" ) + expected[ e ] + "\" of the gas template is not in the emitter: the runtime solver runs its own step for it" );
    }
    for ( size_t s=0; s<stages.size(); ++s )
    {
        bool known = false;
        for ( UInt32 e=0; GUCEF_NULL != expected[ e ] && !known; ++e )
            known = stages[ s ].name.Equals( expected[ e ], false );
        if ( !known )
            notes.push_back( "the stage \"" + stages[ s ].name + "\" is not a stage of the gas template: it is not carried" );
        else
        if ( !stages[ s ].modulesFound )
            notes.push_back( "the stage \"" + stages[ s ].name + "\" has no script in the graph of the emitter" );
        if ( stages[ s ].matchedByOrder )
            notes.push_back( "the script of the stage \"" + stages[ s ].name + "\" has no usage id: its modules are those of the stage output at the same position" );
    }
    if ( !gas.pressureIterations )
        gas.pressureIterations = 8;

    // what the package does not tell
    if ( !missing.empty() )
    {
        CORE::CString text = "inputs without a stored value keep the defaults of the gas definition: ";
        for ( size_t i=0; i<missing.size(); ++i )
            text += ( 0 == i ? "" : ", " ) + missing[ i ];
        notes.push_back( text );
    }
    notes.push_back( "the render inputs (density and temperature ranges and gains, step size, light colours and shadow settings, the two turbulence modules) have no stored values in the controls module that holds them: the defaults of the gas definition are used (VERIFY-G1)" );
    notes.push_back( "the buoyancy values are carried unchanged and drive force = temperatureBuoyancy * T - densityBuoyancy * D of the runtime; the sign convention of the engine module is not documented (VERIFY-G4), nor is its dissipation formula (VERIFY-G6): the runtime uses " + gas.dissipationModel );
    notes.push_back( "scene collisions (static meshes, mesh distance fields, collider velocity) are not carried: the volume does not interact with the scene" );
    out = gas;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/
}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
