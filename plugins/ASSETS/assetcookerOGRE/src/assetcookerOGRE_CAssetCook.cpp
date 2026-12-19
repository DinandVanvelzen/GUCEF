/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#include "OgreDefaultHardwareBufferManager.h"
#include "OgreMatrix3.h"

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "assetcookerOGRE_CMaterialScriptWriter.h"
#include "assetcookerOGRE_CSkeletonCooker.h"
#include "assetcookerOGRE_CMeshCooker.h"
#include "assetcookerOGRE_CLodCooker.h"
#include "assetcookerOGRE_CImpostorCook.h"
#include "assetcookerOGRE_CMeshLodDocument.h"
#include "assetcookerOGRE_CDotSceneWriter.h"
#include "assetcookerOGRE_CCollisionWriter.h"
#include "assetcookerOGRE_CAudioCook.h"
#include "assetcookerOGRE_CFoliageCook.h"
#include "assetcookerOGRE_CRuntimeVirtualTextureCook.h"
#include "assetcookerOGRE_CInstanceExpansionCook.h"
#include "assetcookerOGRE_CSequenceCook.h"
#include "assetcookerOGRE_CSceneLookCook.h"
#include "assetcookerOGRE_CBakedLightingCook.h"
#include "assetcookerOGRE_CMaterialGraphCook.h"
#include "assetcookerOGRE_CWindSourceCook.h"
#include "assetcookerOGRE_CDataObjectCook.h"
#include "assetcookerOGRE_CTerrainCooker.h"
#include "assetcookerOGRE_CParticleScriptWriter.h"
#include "assetcookerOGRE_CSceneMath.h"
#include "AssetConverterLib_CConversionSidecar.h"

#ifndef GUCEF_SFX_CEFFECTDEFINITION_H
#include "gucefSFX_CEffectDefinition.h"
#define GUCEF_SFX_CEFFECTDEFINITION_H
#endif /* GUCEF_SFX_CEFFECTDEFINITION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CLIGHTPROFILECOOK_H
#include "assetcookerOGRE_CLightProfileCook.h"
#define GUCEF_ASSETCOOKER_OGRE_CLIGHTPROFILECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CLIGHTPROFILECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CRIGLOGICCOOK_H
#include "assetcookerOGRE_CRigLogicCook.h"
#define GUCEF_ASSETCOOKER_OGRE_CRIGLOGICCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CRIGLOGICCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CCLOTHCOOK_H
#include "assetcookerOGRE_CClothCook.h"
#define GUCEF_ASSETCOOKER_OGRE_CCLOTHCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CCLOTHCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CHAIRCOOK_H
#include "assetcookerOGRE_CHairCook.h"
#define GUCEF_ASSETCOOKER_OGRE_CHAIRCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CHAIRCOOK_H ? */

#include "assetcookerOGRE_CAssetCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "ogre";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Seconds of a particle system in seconds of play: its simulation speed applied */
static Float32
PlaySeconds( const ASSETCONVERTER::CAssetParticleSystem& system, Float32 seconds )
{GUCEF_TRACE;

    return seconds / ( system.simulationSpeed > 0.0f ? system.simulationSpeed : 1.0f );
}

/*-------------------------------------------------------------------------*/

/** Degrees of an angle, with rounding noise near 0 written as 0 */
static Float32
CleanDegrees( const Ogre::Radian& angle )
{GUCEF_TRACE;

    const Float32 degrees = angle.valueDegrees();
    return fabsf( degrees ) < 1.0e-4f ? 0.0f : degrees;
}

/*-------------------------------------------------------------------------*/

/**
 *  The particle layer of a system on a node of the scene: on the base of the target (the scene root), placed and turned
 *  as the node is below the root, starting after the start delay of the system, for its duration unless it loops
 */
static SFX::SEffectLayer
MakeParticleLayer( const ASSETCONVERTER::CAssetScene& scene                     ,
                   UInt32 node                                                  ,
                   const ASSETCONVERTER::CAssetParticleSystem& system           ,
                   const CORE::CString& templateName                            ,
                   ASSETCONVERTER::CConversionReport& report                    )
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

    const CSceneMath::STrs trs = CSceneMath::Decompose( CSceneMath::GetWorld( scene, (Int32) node ) );
    layer.offset = MATH::TFloat32Vector3D( trs.position.x, trs.position.y, trs.position.z );
    Ogre::Matrix3 rotation;
    trs.rotation.ToRotationMatrix( rotation );
    Ogre::Radian yaw, pitch, roll;
    rotation.ToEulerAnglesYXZ( yaw, pitch, roll );
    layer.rotation = MATH::TFloat32Vector3D( CleanDegrees( pitch ), CleanDegrees( yaw ), CleanDegrees( roll ) );

    const Float32 scale = ( fabsf( trs.scale.x ) + fabsf( trs.scale.y ) + fabsf( trs.scale.z ) ) / 3.0f;
    layer.size = scale > 0.0f ? scale : 1.0f;
    if ( fabsf( fabsf( trs.scale.x ) - scale ) > 1.0e-3f * scale || fabsf( fabsf( trs.scale.y ) - scale ) > 1.0e-3f * scale ||
         fabsf( fabsf( trs.scale.z ) - scale ) > 1.0e-3f * scale )
        report.AddApproximation( SourceName, system.name, "the effect scales the system by the mean of the non-uniform scale of its node" );
    return layer;
}

/*-------------------------------------------------------------------------*/

/**
 *  The gas layer of a gas simulation on a node: the values of the simulation as the gas definition of the runtime, placed and
 *  turned as the node is below the root, for as long as the effect plays. A source that names a particle system is a source of
 *  the layer of that system ('systemLayers' holds the layer name of every system, empty when it has none: the source is then
 *  dropped, with a report line).
 */
static SFX::SEffectLayer
MakeGasLayer( const ASSETCONVERTER::CAssetScene& scene                      ,
              UInt32 node                                                   ,
              const ASSETCONVERTER::CAssetGasSimulation& gas                ,
              const CORE::CString::StringVector& systemLayers               ,
              ASSETCONVERTER::CConversionReport& report                     )
{GUCEF_TRACE;

    SFX::SEffectLayer layer;
    layer.kind = SFX::EFFECTLAYERKIND_GAS;
    layer.attach = SFX::EFFECTATTACH_SOCKET;
    layer.orient = SFX::EFFECTORIENT_ATTACH;
    layer.startTime = 0.0f;
    layer.duration = 0.0f;

    const CSceneMath::STrs trs = CSceneMath::Decompose( CSceneMath::GetWorld( scene, (Int32) node ) );
    layer.offset = MATH::TFloat32Vector3D( trs.position.x, trs.position.y, trs.position.z );
    Ogre::Matrix3 rotation;
    trs.rotation.ToRotationMatrix( rotation );
    Ogre::Radian yaw, pitch, roll;
    rotation.ToEulerAnglesYXZ( yaw, pitch, roll );
    layer.rotation = MATH::TFloat32Vector3D( CleanDegrees( pitch ), CleanDegrees( yaw ), CleanDegrees( roll ) );

    SFX::CGasDefinition& out = layer.gas;
    for ( UInt32 i=0; i<3; ++i )
    {
        out.extents[ i ] = gas.extents[ i ];
        out.pivot[ i ] = gas.pivot[ i ];
        out.gravity[ i ] = gas.gravity[ i ];
    }
    out.resolutionMaxAxis = gas.resolutionMaxAxis;
    out.lightingResMult = gas.lightingResMult;
    out.deltaTimeScale = gas.deltaTimeScale;
    out.overrideDeltaTime = gas.overrideDeltaTime;
    out.staticDeltaTime = gas.staticDeltaTime;
    out.densityBuoyancy = gas.densityBuoyancy;
    out.temperatureBuoyancy = gas.temperatureBuoyancy;
    out.vorticityConfinement = gas.vorticityConfinement;
    out.velocityDissipation = gas.velocityDissipation;
    out.densityDissipation = gas.densityDissipation;
    out.temperatureDissipation = gas.temperatureDissipation;
    if ( !SFX::CGasDefinition::StringToDissipationModel( gas.dissipationModel, out.dissipationModel ) )
        report.AddWarning( SourceName, gas.name, "the dissipation model \"" + gas.dissipationModel + "\" is not one of the runtime: the exponential model is used" );
    out.pressureIterations = gas.pressureIterations;
    out.pressureRelaxation = gas.pressureRelaxation;
    for ( UInt32 i=0; i<6; ++i )
        out.openBoundary[ i ] = gas.openBoundary[ i ];
    for ( UInt32 t=0; t<2; ++t )
    {
        const ASSETCONVERTER::CAssetGasSimulation::STurbulence& from = gas.turbulence[ t ];
        SFX::CGasDefinition::STurbulence& to = out.turbulence[ t ];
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
            if ( (size_t) from.sourceParticleSystem >= systemLayers.size() || systemLayers[ (size_t) from.sourceParticleSystem ].IsNULLOrEmpty() )
            {
                report.AddApproximation( SourceName, gas.name, "the gas source of the particle system " + CORE::Int32ToString( from.sourceParticleSystem ) +
                                         " is dropped: the system has no layer in the effect" );
                continue;
            }
            to.particleLayer = systemLayers[ (size_t) from.sourceParticleSystem ];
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
        out.sources.push_back( to );
    }
    for ( UInt32 i=0; i<2; ++i )
    {
        out.densityRange[ i ] = gas.densityRange[ i ];
        out.temperatureRange[ i ] = gas.temperatureRange[ i ];
    }
    out.densityGain = gas.densityGain;
    out.densityAlbedo = gas.densityAlbedo;
    out.temperatureColourGain = gas.temperatureColourGain;
    out.temperatureOpacityGain = gas.temperatureOpacityGain;
    out.stepSizeMult = gas.stepSizeMult;
    out.temperatureRamp.clear();
    for ( size_t k=0; k<gas.temperatureRamp.size(); ++k )
        out.temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( gas.temperatureRamp[ k ].t, gas.temperatureRamp[ k ].colour[ 0 ],
                                                                                     gas.temperatureRamp[ k ].colour[ 1 ], gas.temperatureRamp[ k ].colour[ 2 ] ) );
    for ( UInt32 i=0; i<4; ++i )
        out.colourTint[ i ] = gas.colourTint[ i ];
    for ( UInt32 l=0; l<2; ++l )
    {
        const ASSETCONVERTER::CAssetGasSimulation::SLight& from = gas.lights[ l ];
        SFX::CGasDefinition::SLight& to = out.lights[ l ];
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

    report.AddApproximation( SourceName, gas.name, "gas simulated on the CPU at " + CORE::UInt32ToString( SFX::CGasDefinition::DefaultMaxCellsPerAxis ) +
                             " cells per axis by default (the source resolution is " + CORE::UInt32ToString( gas.resolutionMaxAxis ) + "); scene collisions are not part of the gas" );
    return layer;
}

/*-------------------------------------------------------------------------*/

/** Whether a system draws itself as particles (a template of the particle script), not as a light or a decal of the effect */
static bool
DrawsParticles( const ASSETCONVERTER::CAssetParticleSystem& system )
{GUCEF_TRACE;

    return ASSETCONVERTER::PARTICLERENDER_LIGHT != system.renderer.mode && ASSETCONVERTER::PARTICLERENDER_DECAL != system.renderer.mode;
}

/*-------------------------------------------------------------------------*/

/** The mean size of the particles of a system over their life, in the units of the system */
static Float32
MeanParticleSize( const ASSETCONVERTER::CAssetParticleSystem& system )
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
static MATH::TFloat32LinearColour
MeanParticleColour( const ASSETCONVERTER::CAssetParticleSystem& system )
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

/**
 *  The layer of a system that draws lights or decals: one light at the node, or one decal on the ground below it, for as
 *  long as the system emits plus the mean life of its particles. The light has the mean colour of the particles and the
 *  light radius of the system as its range; the decal a radius of half their mean size and the material of
 *  the system.
 */
static SFX::SEffectLayer
MakeLightOrDecalLayer( const ASSETCONVERTER::CAssetScene& scene                 ,
                       UInt32 node                                              ,
                       const ASSETCONVERTER::CAssetParticleSystem& system       ,
                       const CORE::CString& materialName                        ,
                       ASSETCONVERTER::CConversionReport& report                )
{GUCEF_TRACE;

    SFX::SEffectLayer layer = MakeParticleLayer( scene, node, system, CORE::CString::Empty, report );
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
            report.AddApproximation( SourceName, system.name, "the light has no radius: it reaches 1 unit" );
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
            report.AddApproximation( SourceName, system.name, "the particles of the decal have no size: the decal has a radius of 0.5 units" );
        }
    }
    return layer;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetCook::CAssetCook( const ASSETCONVERTER::CCookSettings& settings       ,
                        const ASSETCONVERTER::CCookSettings::SAsset& asset  ,
                        const CORE::CString& profileDir                     ,
                        CTextureCooker& textures                            ,
                        CMaterialNameRegistry* materialNames                ,
                        ASSETCONVERTER::CConversionReport& report           )
    : m_settings( settings )
    , m_asset( asset )
    , m_profileDir( ASSETCONVERTER::CVfsPaths::Normalize( profileDir ) )
    , m_textures( textures )
    , m_report( report )
    , m_names( settings.resourcePath, settings.variantFolder, asset.assetPath, materialNames )
    , m_scene( GUCEF_NULL )
    , m_materialNames()
    , m_defaultMaterialName()
    , m_materialScript()
    , m_skeletons()
    , m_skeletonNames()
    , m_meshes()
    , m_lodFacts()
    , m_impostor( GUCEF_NULL )
    , m_ok( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetCook::~CAssetCook()
{GUCEF_TRACE;

    for ( size_t i=0; i<m_skeletons.size(); ++i )
        GUCEF_DELETE m_skeletons[ i ];
    m_skeletons.clear();
    GUCEF_DELETE m_impostor;
    m_impostor = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetCook::ToVfsPath( const CORE::CString& name ) const
{GUCEF_TRACE;

    return ASSETCONVERTER::CVfsPaths::Join( m_profileDir, COutputNames::ToOutputPath( name, m_settings.resourcePath ) );
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::AddFile( const CORE::CString& name, const CORE::CString::StringVector& referenceNames )
{GUCEF_TRACE;

    CORE::CString::StringVector references;
    for ( size_t i=0; i<referenceNames.size(); ++i )
        if ( !referenceNames[ i ].IsNULLOrEmpty() )
            references.push_back( ToVfsPath( referenceNames[ i ] ) );
    m_report.AddOutputFile( ToVfsPath( name ), references, m_settings.profile.name );
}

/*-------------------------------------------------------------------------*/

bool
CAssetCook::WriteText( const CORE::CString& name, const CORE::CString& text )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString path = ToVfsPath( name );
    vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
    CORE::CDynamicBuffer bytes;
    bytes.CopyFrom( ( text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 ), text.C_String() );
    if ( !vfs.StoreAsFile( path, bytes, 0, true ) )
    {
        m_report.AddError( SourceName, path, "the file cannot be written" );
        m_ok = false;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCook::WriteFoliageFile( void* context, const CORE::CString& name, const CORE::CDynamicBuffer& bytes, const CORE::CString::StringVector& references )
{GUCEF_TRACE;

    CAssetCook* cook = static_cast< CAssetCook* >( context );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString path = cook->ToVfsPath( name );
    vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
    if ( !vfs.StoreAsFile( path, bytes, 0, true ) )
    {
        cook->m_report.AddError( SourceName, path, "the file cannot be written" );
        cook->m_ok = false;
        return false;
    }
    cook->AddFile( name, references );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCook::WriteDataObjectFile( void* context, const CORE::CString& name, const CORE::CDynamicBuffer& bytes, const CORE::CString::StringVector& references )
{GUCEF_TRACE;

    return WriteFoliageFile( context, name, bytes, references );
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::ReportFile( void* context, const CORE::CString& name, const CORE::CString::StringVector& references )
{GUCEF_TRACE;

    static_cast< CAssetCook* >( context )->AddFile( name, references );
}

/*-------------------------------------------------------------------------*/

GUCEF::vector< ASSETCONVERTER::CAssetLodGroup >
CAssetCook::MergeLodGroups( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& sidecar ) const
{GUCEF_TRACE;

    // the groups of the scene; the generated levels and settings come from the sidecar when the scene (read from glTF) holds none
    GUCEF::vector< ASSETCONVERTER::CAssetLodGroup > groups( scene.lodGroups );
    GUCEF::vector< ASSETCONVERTER::CAssetLodGroup > fromSidecar;
    if ( !ASSETCONVERTER::CConversionSidecar::ReadLodGroups( sidecar, scene, fromSidecar ) )
        return groups;
    for ( size_t s=0; s<fromSidecar.size(); ++s )
    {
        if ( !fromSidecar[ s ].HasGeneration() )
            continue;
        bool merged = false;
        for ( size_t g=0; g<groups.size() && !merged; ++g )
            if ( !groups[ g ].levels.empty() && groups[ g ].levels[ 0 ].node == fromSidecar[ s ].levels[ 0 ].node )
            {
                merged = true;
                if ( !groups[ g ].HasGeneration() )
                {
                    groups[ g ].generated = fromSidecar[ s ].generated;
                    groups[ g ].autoScreenSize = fromSidecar[ s ].autoScreenSize;
                    groups[ g ].sourceGroup = fromSidecar[ s ].sourceGroup;
                    groups[ g ].nanite = fromSidecar[ s ].nanite;
                    groups[ g ].extras = fromSidecar[ s ].extras;
                }
            }
        if ( !merged )
            groups.push_back( fromSidecar[ s ] );
    }
    return groups;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetCook::GenerateAutoLevels( UInt32 mesh, Ogre::MeshPtr& cooked, CLodCooker::TLevelVector& table )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetScene& scene = *m_scene;
    ASSETCONVERTER::CAssetLodGroup::TGeneratedVector generated;
    bool autoScreenSize = true;
    GUCEF::map< UInt32, ASSETCONVERTER::CAssetLodGroup >::const_iterator group = m_generatedLodOfMesh.find( mesh );
    if ( group != m_generatedLodOfMesh.end() )
    {
        generated = (*group).second.generated;
        autoScreenSize = (*group).second.autoScreenSize;
    }
    if ( generated.empty() )
    {
        // no levels at all: a mesh with continuous detail in the source, or one that is heavy enough, gets a chain
        UInt32 vertices = 0, triangles = 0;
        CLodCooker::CountGeometry( cooked, vertices, triangles );
        const UInt32 minTriangles = m_settings.settings.GetAttributeValueOrChildValueByName( "autoLodMinTriangles" ).AsUInt32( 2000 );
        const bool nanite = group != m_generatedLodOfMesh.end() && (*group).second.nanite;
        if ( !nanite && triangles <= minTriangles )
            return 0;
        CLodCooker::NaniteChain( triangles, 8.0f, 500, 6, generated );
        autoScreenSize = true;
    }
    if ( generated.empty() )
        return 0;
    return CLodCooker::GenerateFromSettings( cooked, generated, autoScreenSize, 100.0f, m_settings.profile.lodBias, table, m_report );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetCook::CookMesh( UInt32 mesh, Int32 skin, const TUInt32Vector& manualLevelNodes, const GUCEF::vector< Float32 >& manualLevelHeights, const GUCEF::vector< Float32 >& manualLevelHysteresis, UInt32 droppedLevels )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetScene& scene = *m_scene;
    for ( size_t i=0; i<m_meshes.size(); ++i )
        if ( m_meshes[ i ].mesh == mesh && m_meshes[ i ].skin == skin )
            return m_meshes[ i ].name;

    const CORE::CString name = m_names.MakeFileName( scene.meshes[ mesh ].name, "mesh", "mesh" + CORE::UInt32ToString( mesh ) );
    SCookedMesh cooked;
    cooked.mesh = mesh;
    cooked.skin = skin;
    cooked.name = name;
    const size_t cookedIndex = m_meshes.size();
    m_meshes.push_back( cooked );

    // the manual levels: the meshes of the other levels, cooked first
    CLodCooker::TLevelVector levels;
    CORE::CString::StringVector references;
    for ( size_t l=0; l<manualLevelNodes.size(); ++l )
    {
        const Int32 levelMesh = scene.nodes[ manualLevelNodes[ l ] ].mesh;
        if ( levelMesh < 0 || (UInt32) levelMesh == mesh )
        {
            m_report.AddInfo( SourceName, scene.nodes[ manualLevelNodes[ l ] ].name, "the LOD level shows no other mesh than the first level: left out" );
            continue;
        }
        CLodCooker::SLevel level;
        level.screenRelativeHeight = manualLevelHeights[ l ];
        level.hysteresis = l < manualLevelHysteresis.size() ? manualLevelHysteresis[ l ] : 0.0f;
        level.manualMeshName = CookMesh( (UInt32) levelMesh, skin, TUInt32Vector(), GUCEF::vector< Float32 >(), GUCEF::vector< Float32 >(), 0 );
        if ( level.manualMeshName.IsNULLOrEmpty() )
            continue;
        levels.push_back( level );
        references.push_back( level.manualMeshName );
    }

    // the nodes that show the mesh, whose weight channels animate its poses
    TUInt32Vector users;
    for ( size_t n=0; n<scene.nodes.size(); ++n )
        if ( scene.nodes[ n ].mesh == (Int32) mesh )
            users.push_back( (UInt32) n );

    Ogre::SkeletonPtr skeleton;
    if ( skin >= 0 && (size_t) skin < m_skeletons.size() && GUCEF_NULL != m_skeletons[ skin ] )
        skeleton = m_skeletons[ skin ]->GetSkeleton();
    if ( skin >= 0 && !skeleton )
    {
        // the skeleton was refused or failed (its own error says why): the mesh is not written as a mesh without a skin
        m_report.AddError( SourceName, scene.meshes[ mesh ].name, "the mesh is skinned and its skeleton was not cooked: it is not cooked without its skin" );
        m_ok = false;
        m_meshes[ cookedIndex ].name.Clear();
        return CORE::CString::Empty;
    }

    // the mesh is only written: its buffers are in memory, whatever render system there is and whichever thread this is (declared before
    // the cooker, so that it outlives the mesh)
    Ogre::DefaultHardwareBufferManagerBase buffers;
    CMeshCooker cooker( scene, m_report );
    cooker.SetBufferManager( &buffers );
    if ( !cooker.Build( mesh, name, m_materialNames, m_defaultMaterialName, skeleton ? skin : -1, skeleton, users ) )
    {
        m_ok = false;
        m_meshes[ cookedIndex ].name.Clear();
        return CORE::CString::Empty;
    }

    // the levels that the cooked levels of the mesh come from: the manual levels, the reduction table of the pack or the one of the LOD settings of the asset
    UInt32 lodLevels = 0;
    CLodCooker::TLevelVector sourceLevels;
    if ( !levels.empty() )
    {
        sourceLevels = levels;
        lodLevels = CLodCooker::ApplyManualLevels( cooker.GetMesh(), levels, m_settings.profile.lodBias, m_report );
    }
    else
    if ( m_settings.lodPolicy.Equals( "generate", false ) && manualLevelNodes.empty() )
    {
        // the table of the pack, or the default; the reduction of the LOD settings of the asset takes the place of the default table
        CORE::CString method;
        CLodCooker::ReadReductionTable( m_settings.lodSettings, sourceLevels, method );
        if ( m_lodFacts.IsPresent() && GUCEF_NULL == m_settings.lodSettings.FindChild( "levels" ) )
        {
            UInt32 vertices = 0, triangles = 0;
            CLodCooker::CountGeometry( cooker.GetMesh(), vertices, triangles );
            CORE::CString::StringVector notes;
            const UInt32 firstLod = m_lodFacts.GetMinLod( m_settings.profile ) + 1;
            CLodCooker::TLevelVector factLevels;
            if ( m_lodFacts.BuildReductionTable( m_settings.profile, firstLod, vertices, triangles, factLevels, notes ) > 0 )
            {
                sourceLevels = factLevels;
                for ( size_t n=0; n<notes.size(); ++n )
                    m_report.AddApproximation( SourceName, scene.meshes[ mesh ].name, notes[ n ] );
                if ( firstLod > 1 )
                    m_report.AddApproximation( SourceName, scene.meshes[ mesh ].name, "MinLod " + CORE::UInt32ToString( firstLod - 1 ) + " of the LOD settings: the mesh has no source levels to leave out, so it keeps its full detail and the generated levels of the LODs up to the MinLod are not made" );
            }
        }
        lodLevels = CLodCooker::GenerateLevels( cooker.GetMesh(), sourceLevels, method, m_settings.profile.lodBias, m_report );
    }
    else
    if ( m_settings.lodPolicy.Equals( "auto", false ) && manualLevelNodes.empty() && m_secondaryLevelMeshes.find( mesh ) == m_secondaryLevelMeshes.end() )
        lodLevels = GenerateAutoLevels( mesh, cooker.GetMesh(), sourceLevels );
    if ( lodLevels > 0 )
        m_report.AddInfo( SourceName, scene.meshes[ mesh ].name, CORE::UInt32ToString( lodLevels ) + ( levels.empty() ? " generated" : " manual" ) + " level(s) of detail" );

    // the impostor: the last manual level of the mesh, below the levels it has. The meshes that are a level of another mesh get none, nor do skinned meshes
    if ( GUCEF_NULL != m_impostor && m_impostor->GetSettings().enabled && skin < 0 && m_secondaryLevelMeshes.find( mesh ) == m_secondaryLevelMeshes.end() )
    {
        CORE::CString impostorMesh;
        const CImpostorCook::EOutcome outcome = m_impostor->Cook( mesh, name, impostorMesh );
        if ( CImpostorCook::OUTCOME_FAILED == outcome )
        {
            m_ok = false;
        }
        else
        if ( CImpostorCook::OUTCOME_MADE == outcome )
        {
            CLodCooker::TLevelVector applied;
            CLodCooker::SelectAppliedLevels( cooker.GetMesh(), sourceLevels, m_settings.profile.lodBias, applied );
            const Float32 lastHeight = applied.empty() ? 0.0f : applied.back().screenRelativeHeight;
            CLodCooker::SLevel level;
            level.screenRelativeHeight = m_impostor->GetSettings().screenRelativeHeight;
            if ( !applied.empty() && !( level.screenRelativeHeight < lastHeight ) )
            {
                level.screenRelativeHeight = 0.5f * lastHeight;
                m_report.AddInfo( SourceName, scene.meshes[ mesh ].name, "the impostor takes over below the last level of detail, at the screen relative height " + CORE::FloatToString( level.screenRelativeHeight ) + " (the setting is not below that level)" );
            }
            level.manualMeshName = impostorMesh;
            if ( CLodCooker::AppendManualLevel( cooker.GetMesh(), level, lastHeight, m_settings.profile.lodBias, m_report ) )
            {
                sourceLevels = applied;
                sourceLevels.push_back( level );
                references.push_back( impostorMesh );
                ++lodLevels;
            }
            else
            {
                m_ok = false;
            }
        }
    }

    // the side data of the levels: the hysteresis per level and the first source LOD that the mesh shows
    CORE::CDataNode lodDocument;
    CORE::CString lodDocumentName;
    if ( lodLevels > 0 || droppedLevels > 0 )
    {
        CLodCooker::TLevelVector appliedLevels;
        CLodCooker::SelectAppliedLevels( cooker.GetMesh(), sourceLevels, m_settings.profile.lodBias, appliedLevels );
        if ( CMeshLodDocument::Build( droppedLevels, appliedLevels, lodDocument ) )
            lodDocumentName = ( name.EndsWith( ".mesh" ) ? name.SubstrFromRange( 0, name.Length() - 5 ) : name ) + ".meshlod.json";
    }

    if ( !cooker.Save( ToVfsPath( name ) ) )
    {
        m_ok = false;
        m_meshes[ cookedIndex ].name.Clear();
        return CORE::CString::Empty;
    }
    references.push_back( m_materialScript );
    if ( skeleton && skin >= 0 && (size_t) skin < m_skeletonNames.size() )
        references.push_back( m_skeletonNames[ skin ] );
    AddFile( name, references );
    if ( !lodDocumentName.IsNULLOrEmpty() )
    {
        VFS::CVFS& lodVfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString lodPath = ToVfsPath( lodDocumentName );
        lodVfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( lodPath ) );
        if ( ASSETCONVERTER::CCanonicalJson::Store( lodPath, lodDocument ) )
        {
            CORE::CString::StringVector lodReferences;
            lodReferences.push_back( name );
            AddFile( lodDocumentName, lodReferences );
        }
        else
        {
            m_report.AddError( SourceName, lodDocumentName, "the LOD data of the mesh cannot be written" );
            m_ok = false;
        }
    }
    return name;
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::ReadPrefabs( const CORE::CDataNode& sidecar, GUCEF::vector< ASSETCONVERTER::CAssetPrefab >& prefabs ) const
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetScene& scene = *m_scene;
    const CORE::CDataNode* list = sidecar.FindChild( "prefabs" );
    if ( GUCEF_NULL == list )
        return;
    CORE::CDataNode::const_iterator i = list->ConstBegin();
    while ( i != list->ConstEnd() )
    {
        const CORE::CDataNode& entry = *(*i);
        ++i;
        const Int32 root = scene.FindNode( entry.GetAttributeValueOrChildValueByName( "root" ).AsString() );
        if ( root < 0 )
        {
            m_report.AddWarning( SourceName, entry.GetAttributeValueOrChildValueByName( "name" ).AsString(), "the root node of the prefab is not in the intermediate: no DotScene for it" );
            continue;
        }
        ASSETCONVERTER::CAssetPrefab prefab;
        prefab.name = entry.GetAttributeValueOrChildValueByName( "name" ).AsString();
        prefab.rootNode = (UInt32) root;
        const CORE::CDataNode* instances = entry.FindChild( "instances" );
        if ( GUCEF_NULL != instances )
        {
            CORE::CDataNode::const_iterator k = instances->ConstBegin();
            while ( k != instances->ConstEnd() )
            {
                const Int32 node = scene.FindNode( (*k)->GetAttributeValueOrChildValueByName( "node" ).AsString() );
                if ( node >= 0 )
                {
                    ASSETCONVERTER::CAssetPrefabInstance instance;
                    instance.node = (UInt32) node;
                    instance.sourcePrefab = (*k)->GetAttributeValueOrChildValueByName( "sourcePrefab" ).AsString();
                    const CORE::CDataNode* overrides = (*k)->FindChild( "overrides" );
                    if ( GUCEF_NULL != overrides )
                        instance.overrides = *overrides;
                    prefab.instances.push_back( instance );
                }
                ++k;
            }
        }
        prefabs.push_back( prefab );
    }
}

/*-------------------------------------------------------------------------*/

namespace {

/** A material of the cooked script for the submeshes of a mesh with the GUCEF skinning */
struct SSkinnedVariant
{
    CORE::CString name;
    Int32 material;
    CMeshCooker::SSkinningPlan plan;
};
}

/*-------------------------------------------------------------------------*/

bool
CAssetCook::Cook( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    m_scene = &scene;
    m_ok = true;
    const CORE::CString stem = m_names.GetAssetStem();

    // the levels of detail: per first level the nodes of the other levels; those nodes are not shown on their own. The MinLod of the LOD
    // settings of the asset leaves out the levels in front of it: the level at the MinLod is the first level then
    GUCEF::map< UInt32, TUInt32Vector > levelNodes;
    GUCEF::map< UInt32, GUCEF::vector< Float32 > > levelHeights;
    GUCEF::map< UInt32, GUCEF::vector< Float32 > > levelHysteresis;
    GUCEF::map< UInt32, UInt32 > droppedLevels;
    GUCEF::set< UInt32 > secondaryLevels;
    const bool noLod = m_settings.lodPolicy.Equals( "none", false );
    m_lodFacts.Read( sidecar );
    {
        // the impostors of the LOD rules ("lod": { "impostor": { ... } })
        GUCEF_DELETE m_impostor;
        m_impostor = GUCEF_NEW CImpostorCook( scene, m_names, m_textures, m_profileDir, m_settings.resourcePath, m_report );
        CImpostorCook::SSettings impostorSettings;
        CORE::CString impostorProblem;
        if ( !impostorSettings.Read( m_settings.lodSettings, impostorProblem ) )
        {
            m_report.AddWarning( SourceName, stem, "the impostor settings of the LOD rules are refused: " + impostorProblem + ": no impostors are made" );
            impostorSettings.enabled = false;
        }
        if ( impostorSettings.enabled && noLod )
        {
            m_report.AddSkipped( SourceName, stem, "LOD policy none: no impostors are made" );
            impostorSettings.enabled = false;
        }
        m_impostor->SetSettings( impostorSettings );
        m_impostor->SetCodec( m_settings.settings.GetAttributeValueOrChildValueByName( CDataObjectCook::CodecSetting ).AsString( CDataObjectCook::DefaultCodec ) );
        m_impostor->SetFileSink( &CAssetCook::WriteFoliageFile, this );
        m_impostor->SetReferenceSink( &CAssetCook::ReportFile, this );
    }
    const UInt32 minLod = m_lodFacts.GetMinLod( m_settings.profile );
    m_generatedLodOfMesh.clear();
    m_secondaryLevelMeshes.clear();
    const bool autoLod = m_settings.lodPolicy.Equals( "auto", false );
    const GUCEF::vector< ASSETCONVERTER::CAssetLodGroup > lodGroups = MergeLodGroups( scene, sidecar );
    for ( size_t g=0; g<lodGroups.size(); ++g )
    {
        const ASSETCONVERTER::CAssetLodGroup& group = lodGroups[ g ];
        if ( group.levels.empty() || group.levels[ 0 ].node >= scene.nodes.size() )
            continue;
        if ( autoLod && group.HasGeneration() && scene.nodes[ group.levels[ 0 ].node ].mesh >= 0 )
        {
            const UInt32 firstMesh = (UInt32) scene.nodes[ group.levels[ 0 ].node ].mesh;
            m_generatedLodOfMesh[ firstMesh ] = group;
            if ( !group.generated.empty() && group.levels.size() > 1 )
                m_report.AddSkipped( SourceName, group.name, "the source mixes authored levels after the first with generated levels: the generated levels are not made" );
            if ( group.nanite )
                m_report.AddInfo( SourceName, group.name, "the source renders the mesh with continuous detail (Nanite): a chain of generated levels takes its place" );
        }

        // the fade between the levels of a source group (Unity: fade mode, animated cross fading, transition widths): the runtime
        // switches levels by the screen size and the hysteresis only, it has no fade between levels
        const CORE::CString fadeMode = group.extras.GetAttributeValueOrChildValueByName( "fadeMode" ).AsString();
        if ( !fadeMode.IsNULLOrEmpty() && group.levels.size() > 1 )
        {
            CORE::CString detail;
            if ( group.extras.IsAttribute( "animateCrossFading" ) )
                detail += CORE::CString( group.extras.GetAttributeValueOrChildValueByName( "animateCrossFading" ).AsBool( false ) ? ", animated over time" : ", driven by the screen size" );
            const CORE::CDataNode* widths = group.extras.FindChild( "fadeTransitionWidths" );
            if ( GUCEF_NULL != widths && widths->HasChildren() )
                detail += ", with transition widths";
            m_report.AddSkipped( SourceName, group.name, "the " + fadeMode + " fade between the levels of the group" + detail + " is not cooked: the runtime has no fade between levels, the levels switch without a fade" );
        }
        if ( group.levels.size() < 2 )
            continue;
        size_t first = minLod < group.levels.size() - 1 ? (size_t) minLod : group.levels.size() - 1;
        while ( first > 0 && group.levels[ first ].node >= scene.nodes.size() )
            --first;
        for ( size_t l=0; l<first; ++l )
            if ( group.levels[ l ].node < scene.nodes.size() )
                secondaryLevels.insert( group.levels[ l ].node );
        const UInt32 firstNode = group.levels[ first ].node;
        if ( first > 0 )
        {
            droppedLevels[ firstNode ] = (UInt32) first;
            m_report.AddInfo( SourceName, group.name, "MinLod " + CORE::UInt32ToString( minLod ) + " of the LOD settings: the first " + CORE::UInt32ToString( (UInt32) first ) + " level(s) of the group are left out" );
        }
        for ( size_t l=first+1; l<group.levels.size(); ++l )
        {
            if ( group.levels[ l ].node >= scene.nodes.size() )
                continue;
            secondaryLevels.insert( group.levels[ l ].node );
            if ( scene.nodes[ group.levels[ l ].node ].mesh >= 0 )
                m_secondaryLevelMeshes.insert( (UInt32) scene.nodes[ group.levels[ l ].node ].mesh );
            if ( !noLod )
            {
                levelNodes[ firstNode ].push_back( group.levels[ l ].node );
                Float32 levelHeight = group.levels[ l ].screenRelativeHeight;
                const Int32 firstMesh = scene.nodes[ firstNode ].mesh;
                const Int32 levelMesh = scene.nodes[ group.levels[ l ].node ].mesh;
                if ( autoLod && levelHeight <= 0.0f && group.autoScreenSize && firstMesh >= 0 && levelMesh >= 0 )
                {
                    // the source computes the screen size of a level without one from its deviation, with the default pixel error
                    levelHeight = CLodCooker::AuthoredLevelHeight( scene.meshes[ (size_t) firstMesh ], scene.meshes[ (size_t) levelMesh ], 8.0f, 100.0f );
                    if ( l > 0 && levelHeights[ firstNode ].size() > 0 && levelHeight >= levelHeights[ firstNode ].back() )
                        levelHeight = levelHeights[ firstNode ].back() * 0.999f;
                    m_report.AddInfo( SourceName, group.name, "level " + CORE::UInt32ToString( (UInt32) l ) + " states no screen size: " + CORE::FloatToString( levelHeight ) + " from its deviation as the source computes it" );
                }
                levelHeights[ firstNode ].push_back( levelHeight );
                levelHysteresis[ firstNode ].push_back( m_lodFacts.GetHysteresis( (UInt32) l ) );
            }
        }
        if ( noLod )
            m_report.AddSkipped( SourceName, group.name, "LOD policy none: only the first level of the group is cooked" );
    }

    // the materials, all in one script
    bool needsDefault = false;
    for ( size_t m=0; m<scene.meshes.size(); ++m )
        for ( size_t s=0; s<scene.meshes[ m ].subMeshes.size(); ++s )
            needsDefault = needsDefault || scene.meshes[ m ].subMeshes[ s ].materialIndex < 0 || (size_t) scene.meshes[ m ].subMeshes[ s ].materialIndex >= scene.materials.size();
    for ( size_t m=0; m<scene.materials.size(); ++m )
        m_materialNames.push_back( m_names.MakeMaterialName( scene.materials[ m ].name, "material" + CORE::UInt32ToString( (UInt32) m ), "material:" + CORE::UInt32ToString( (UInt32) m ) ) );
    if ( needsDefault )
        m_defaultMaterialName = m_names.MakeMaterialName( "Default", "Default", "default" );

    // the outfits that are worn: the intermediate says which, the pack setting "hiddenFaceSets" (a list of names, or "none") chooses
    // others. The triangles of the body that a set hides keep their place in the mesh with a material variant per material and sets
    ASSETCONVERTER::CAssetHiddenFaceSet::THiddenFaceSetVector hiddenFaceSets( scene.hiddenFaceSets );
    CORE::CString::StringVector chosenSets;
    if ( !hiddenFaceSets.empty() && m_settings.settings.GetStringListByName( "hiddenFaceSets", chosenSets ) )
    {
        CORE::CString::StringVector unknown;
        ASSETCONVERTER::CAssetHiddenFaceSet::Activate( hiddenFaceSets, chosenSets, unknown );
        for ( size_t u=0; u<unknown.size(); ++u )
            m_report.AddWarning( SourceName, stem, "the setting hiddenFaceSets names " + unknown[ u ] + ", which is not a hidden face set of the asset" );
    }
    const UInt32 activeSets = ASSETCONVERTER::CAssetHiddenFaceSet::GetActiveMask( hiddenFaceSets );
    TMaterialVariantVector hiddenVariants;
    for ( size_t m=0; m<scene.meshes.size(); ++m )
        for ( size_t s=0; s<scene.meshes[ m ].subMeshes.size(); ++s )
        {
            const ASSETCONVERTER::CAssetSubMesh& subMesh = scene.meshes[ m ].subMeshes[ s ];
            if ( 0 == subMesh.hiddenBy )
                continue;
            const Int32 material = subMesh.materialIndex >= 0 && (size_t) subMesh.materialIndex < scene.materials.size() ? subMesh.materialIndex : -1;
            bool known = false;
            for ( size_t v=0; v<hiddenVariants.size() && !known; ++v )
                known = hiddenVariants[ v ].first == material && hiddenVariants[ v ].second == subMesh.hiddenBy;
            if ( !known )
                hiddenVariants.push_back( TMaterialVariant( material, subMesh.hiddenBy ) );
        }
    if ( !hiddenFaceSets.empty() )
        m_report.AddInfo( SourceName, stem, "hidden face sets: " + ASSETCONVERTER::CAssetHiddenFaceSet::NamesOf( hiddenFaceSets, 0xFFFFFFFF, ", " ) + "; worn (their faces of the body are not drawn): " +
                          ( 0 == activeSets ? CORE::CString( "none" ) : ASSETCONVERTER::CAssetHiddenFaceSet::NamesOf( hiddenFaceSets, activeSets, ", " ) ) + "; " +
                          CORE::UInt32ToString( (UInt32) hiddenVariants.size() ) + " material variant(s) for the hidden triangles" );

    // the meshes with a vertex of more than 4 influences take the GUCEF skinning (CMeshCooker::PlanSkinning): their submeshes get a material variant
    // that says so. A mesh that cannot be planned is refused by CMeshCooker when it is cooked
    GUCEF::vector< SSkinnedVariant > skinnedVariants;
    for ( size_t m=0; m<scene.meshes.size(); ++m )
    {
        UInt32 skeletonBones = 0;
        bool hasSkin = false;
        for ( size_t n=0; n<scene.nodes.size(); ++n )
        {
            const ASSETCONVERTER::CAssetNode& node = scene.nodes[ n ];
            if ( node.mesh != (Int32) m || node.skin < 0 || (size_t) node.skin >= scene.skins.size() )
                continue;
            hasSkin = true;
            skeletonBones = std::max( skeletonBones, (UInt32) scene.skins[ node.skin ].joints.size() );
        }
        if ( !hasSkin )
            continue;
        ASSETCONVERTER::CAssetMesh merged;
        CMeshCooker::MergeSubMeshesByMaterial( scene.meshes[ m ], merged );
        CMeshCooker::TSkinningPlanVector plans;
        CORE::CString problem;
        if ( !CMeshCooker::PlanSkinning( scene, merged, skeletonBones, plans, problem ) )
            continue;
        for ( size_t s=0; s<plans.size(); ++s )
        {
            if ( 0 == plans[ s ].influences )
                continue;
            const Int32 material = merged.subMeshes[ s ].materialIndex >= 0 && (size_t) merged.subMeshes[ s ].materialIndex < scene.materials.size() ? merged.subMeshes[ s ].materialIndex : -1;
            const CORE::CString baseName = material >= 0 ? m_materialNames[ (size_t) material ] : m_defaultMaterialName;
            const CORE::CString variantName = CMeshCooker::GetSkinnedMaterialName( baseName, plans[ s ], merged.subMeshes[ s ].GetUvSetCount() );
            bool known = false;
            for ( size_t v=0; v<skinnedVariants.size() && !known; ++v )
                known = skinnedVariants[ v ].name == variantName;
            if ( !known )
            {
                SSkinnedVariant variant;
                variant.name = variantName;
                variant.material = material;
                variant.plan = plans[ s ];
                skinnedVariants.push_back( variant );
            }
        }
    }

    // the particle systems of the sidecar (the glTF nodes name them by index): a template and a material each
    GUCEF::vector< ASSETCONVERTER::CAssetParticleSystem > particleSystems;
    GUCEF::vector< Int32 > particleNodes;
    if ( !ASSETCONVERTER::CConversionSidecar::ReadParticleSystems( sidecar, particleSystems, particleNodes ) )
        m_report.AddWarning( SourceName, stem, "a particle system of the sidecar cannot be read" );
    ASSETCONVERTER::CAssetGasSimulation::TGasSimulationVector gasSimulations;
    GUCEF::vector< Int32 > gasNodes;
    if ( !ASSETCONVERTER::CConversionSidecar::ReadGasSimulations( sidecar, gasSimulations, gasNodes ) )
        m_report.AddWarning( SourceName, stem, "a gas simulation of the sidecar cannot be read" );
    // a system that draws nothing but plays sounds for its particles is simulated: a template with a material that draws nothing
    GUCEF::vector< bool > soundOnly( particleSystems.size(), false );
    {
        ASSETCONVERTER::CAssetSoundEmitter::TSoundEmitterVector emitters;
        if ( ASSETCONVERTER::CConversionSidecar::ReadSoundEmitters( sidecar, emitters ) )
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
    CORE::CString::StringVector particleTemplates;
    CORE::CString::StringVector particleMaterials;
    for ( size_t p=0; p<particleSystems.size(); ++p )
    {
        const CORE::CString name = particleSystems[ p ].name.IsNULLOrEmpty() ? "particles" + CORE::UInt32ToString( (UInt32) p ) : particleSystems[ p ].name;
        particleTemplates.push_back( m_names.MakeMaterialName( name + ".particles", "particles" + CORE::UInt32ToString( (UInt32) p ), "particles:" + CORE::UInt32ToString( (UInt32) p ) ) );
        particleMaterials.push_back( m_names.MakeMaterialName( name + ".particles/material", "particles" + CORE::UInt32ToString( (UInt32) p ) + "/material", "particlematerial:" + CORE::UInt32ToString( (UInt32) p ) ) );
    }

    // the meshes of the mesh particle systems: each entry cooked, and a material per submesh of it that draws the submesh per particle
    GUCEF::vector< CParticleScriptWriter::TMeshOutputVector > particleMeshOutputs( particleSystems.size() );
    struct SMeshParticleVariant
    {
        CORE::CString name;
        Int32 material;
        UInt32 texCoord;
        bool vertexColours;
        bool mirrored;
        UInt32 system;
    };
    GUCEF::vector< SMeshParticleVariant > meshParticleVariants;
    for ( size_t p=0; p<particleSystems.size(); ++p )
    {
        const ASSETCONVERTER::CAssetParticleSystem& system = particleSystems[ p ];
        if ( ASSETCONVERTER::PARTICLERENDER_MESH != system.renderer.mode || soundOnly[ p ] )
            continue;
        const ASSETCONVERTER::CAssetParticleSystem::SMeshParticles& settings = system.meshParticles;
        particleMeshOutputs[ p ].resize( settings.meshes.size() );
        for ( size_t e=0; e<settings.meshes.size(); ++e )
        {
            const ASSETCONVERTER::CAssetParticleSystem::SMeshEntry& entry = settings.meshes[ e ];
            if ( entry.mesh < 0 || (size_t) entry.mesh >= scene.meshes.size() )
            {
                m_report.AddWarning( SourceName, system.name, "entry " + CORE::UInt32ToString( (UInt32) e ) + " of the mesh particles has no mesh: it is not written" );
                continue;
            }
            ASSETCONVERTER::CAssetMesh merged;
            CMeshCooker::MergeSubMeshesByMaterial( scene.meshes[ (size_t) entry.mesh ], merged );
            // the instance record takes five (six with the blend) texture coordinate sets after the first free one: a mesh that
            // leaves no room cannot be drawn per particle in one pass
            UInt32 texCoord = 1;
            for ( size_t s=0; s<merged.subMeshes.size(); ++s )
                texCoord = std::max( texCoord, merged.subMeshes[ s ].GetUvSetCount() );
            const UInt32 needed = texCoord + ( settings.subUvBlend ? 6 : 5 );
            if ( needed > 8 )
            {
                m_report.AddError( SourceName, scene.meshes[ (size_t) entry.mesh ].name, "the mesh of the mesh particles of " + system.name + " uses " + CORE::UInt32ToString( texCoord ) +
                                   " texture coordinate sets: the instance record of the particles needs " + CORE::UInt32ToString( settings.subUvBlend ? 6 : 5 ) + " more of the 8 that a vertex can have: the entry is not written" );
                m_ok = false;
                continue;
            }
            const CORE::CString meshName = CookMesh( (UInt32) entry.mesh, -1, TUInt32Vector(), GUCEF::vector< Float32 >(), GUCEF::vector< Float32 >(), 0 );
            if ( meshName.IsNULLOrEmpty() )
                continue;
            const bool mirrored = entry.scale[ 0 ] * entry.scale[ 1 ] * entry.scale[ 2 ] < 0.0f;
            particleMeshOutputs[ p ][ e ].file = meshName;
            for ( size_t s=0; s<merged.subMeshes.size(); ++s )
            {
                SMeshParticleVariant variant;
                variant.material = merged.subMeshes[ s ].materialIndex >= 0 && (size_t) merged.subMeshes[ s ].materialIndex < scene.materials.size() ? merged.subMeshes[ s ].materialIndex : -1;
                if ( !settings.overrideMaterials.empty() )
                {
                    const Int32 over = settings.overrideMaterials.size() == 1 ? settings.overrideMaterials[ 0 ] : ( s < settings.overrideMaterials.size() ? settings.overrideMaterials[ s ] : -1 );
                    if ( over >= 0 && (size_t) over < scene.materials.size() )
                        variant.material = over;
                }
                else
                if ( system.renderer.material >= 0 && (size_t) system.renderer.material < scene.materials.size() )
                    variant.material = system.renderer.material;
                variant.texCoord = texCoord;
                variant.vertexColours = !merged.subMeshes[ s ].colours.empty();
                variant.mirrored = mirrored;
                variant.system = (UInt32) p;
                const CORE::CString id = CORE::UInt32ToString( (UInt32) p ) + "." + CORE::UInt32ToString( (UInt32) e ) + "." + CORE::UInt32ToString( (UInt32) s );
                variant.name = m_names.MakeMaterialName( particleMaterials[ p ] + "/mesh" + id, "particles" + id + "/mesh", "particlemesh:" + id );
                particleMeshOutputs[ p ][ e ].materials.push_back( variant.name );
                meshParticleVariants.push_back( variant );
            }
        }
    }

    if ( !scene.materials.empty() || needsDefault || !particleSystems.empty() )
    {
        m_materialScript = m_names.MakeFileName( stem, "material", "asset" );
        CMaterialScriptWriter script( scene, m_textures, m_settings.profile, m_report );
        // the graphs of the materials: .gupmatgraph and .gupmpc files in the codec of the cook setting
        CMaterialGraphCook graphs( scene, m_names, m_textures, m_report );
        graphs.SetCodec( m_settings.settings.GetAttributeValueOrChildValueByName( CDataObjectCook::CodecSetting ).AsString( CDataObjectCook::DefaultCodec ) );
        graphs.SetFileSink( &CAssetCook::WriteFoliageFile, this );
        if ( scene.parameterCollections.empty() )
        {
            GUCEF::vector< ASSETCONVERTER::CAssetParameterCollection > collections;
            if ( ASSETCONVERTER::CConversionSidecar::ReadParameterCollections( sidecar, collections ) )
                graphs.SetParameterCollections( collections );
        }
        if ( scene.subsurfaceProfiles.empty() )
        {
            GUCEF::vector< ASSETCONVERTER::CAssetSubsurfaceProfile > profiles;
            if ( ASSETCONVERTER::CConversionSidecar::ReadSubsurfaceProfiles( sidecar, profiles ) )
                graphs.SetSubsurfaceProfiles( profiles );
        }
        script.SetGraphCook( &graphs );
        script.SetSubsurfaceSplitAvailable( m_settings.settings.GetAttributeValueOrChildValueByName( CMaterialScriptWriter::SubsurfaceSplitSetting ).AsBool( false ) );
        for ( size_t m=0; m<scene.materials.size(); ++m )
            script.AddMaterial( m_materialNames[ m ], scene.materials[ m ] );
        if ( needsDefault )
        {
            ASSETCONVERTER::CAssetMaterial fallback;
            fallback.name = "Default";
            script.AddMaterial( m_defaultMaterialName, fallback );
        }
        for ( size_t v=0; v<hiddenVariants.size(); ++v )
        {
            const Int32 material = hiddenVariants[ v ].first;
            const UInt32 hiddenBy = hiddenVariants[ v ].second;
            const CORE::CString baseName = material >= 0 ? m_materialNames[ (size_t) material ] : m_defaultMaterialName;
            const CORE::CString variantName = CMeshCooker::GetHiddenFaceMaterialName( baseName, scene, hiddenBy );
            if ( 0 != ( hiddenBy & activeSets ) )
            {
                script.AddHiddenMaterial( variantName, "the triangles of " + baseName + " that the outfit " + ASSETCONVERTER::CAssetHiddenFaceSet::NamesOf( hiddenFaceSets, hiddenBy & activeSets, " and " ) +
                                          " hides: not drawn while it is worn (give the submeshes the material " + baseName + " to show them)" );
            }
            else
            {
                ASSETCONVERTER::CAssetMaterial shown;
                if ( material >= 0 )
                    shown = scene.materials[ (size_t) material ];
                script.AddMaterial( variantName, shown );
            }
        }
        for ( size_t v=0; v<skinnedVariants.size(); ++v )
        {
            ASSETCONVERTER::CAssetMaterial source;
            if ( skinnedVariants[ v ].material >= 0 )
                source = scene.materials[ (size_t) skinnedVariants[ v ].material ];
            else
                source.name = "Default";
            script.AddSkinnedMaterial( skinnedVariants[ v ].name, source, CMeshCooker::GetSkinningScript( skinnedVariants[ v ].plan ) );
        }
        for ( size_t p=0; p<particleSystems.size(); ++p )
        {
            if ( soundOnly[ p ] )
                script.AddHiddenMaterial( particleMaterials[ p ], "the particles of " + particleSystems[ p ].name + " draw nothing: they are simulated for the sounds they play" );
            else
            if ( ASSETCONVERTER::PARTICLERENDER_NONE != particleSystems[ p ].renderer.mode && ASSETCONVERTER::PARTICLERENDER_LIGHT != particleSystems[ p ].renderer.mode )
                script.AddParticleMaterial( particleMaterials[ p ], particleSystems[ p ] );
        }
        for ( size_t v=0; v<meshParticleVariants.size(); ++v )
            script.AddMeshParticleMaterial( meshParticleVariants[ v ].name, meshParticleVariants[ v ].material, particleSystems[ meshParticleVariants[ v ].system ],
                                            meshParticleVariants[ v ].texCoord, meshParticleVariants[ v ].vertexColours, meshParticleVariants[ v ].mirrored );
        CORE::CString::StringVector textureNames;
        for ( size_t r=0; r<script.GetReferences().size(); ++r )
        {
            CORE::CString relative;
            if ( m_textures.ToResourceName( script.GetReferences()[ r ], relative ) )
            {
                textureNames.push_back( relative );
                AddFile( relative, CORE::CString::StringVector() );
            }
        }
        textureNames.insert( textureNames.end(), script.GetGraphFiles().begin(), script.GetGraphFiles().end() );
        if ( WriteText( m_materialScript, script.GetText() ) )
            AddFile( m_materialScript, textureNames );
    }

    // a skeleton per skin
    for ( size_t s=0; s<scene.skins.size(); ++s )
    {
        CSkeletonCooker* cooker = GUCEF_NEW CSkeletonCooker( scene, m_report );
        const CORE::CString skinName = scene.skins[ s ].name.IsNULLOrEmpty() ? stem : scene.skins[ s ].name;
        const CORE::CString name = m_names.MakeFileName( skinName, "skeleton", "skeleton" );
        if ( cooker->Build( (UInt32) s, name ) && cooker->Save( ToVfsPath( name ) ) )
        {
            AddFile( name, CORE::CString::StringVector() );
            m_skeletons.push_back( cooker );
            m_skeletonNames.push_back( name );
        }
        else
        {
            m_ok = false;
            GUCEF_DELETE cooker;
            m_skeletons.push_back( GUCEF_NULL );
            m_skeletonNames.push_back( CORE::CString::Empty );
        }
    }

    // the meshes the nodes show
    CDotSceneWriter dotScene( scene, m_report );
    dotScene.SetMaterialNames( m_materialNames );
    for ( size_t n=0; n<scene.nodes.size(); ++n )
    {
        const ASSETCONVERTER::CAssetNode& node = scene.nodes[ n ];
        if ( secondaryLevels.find( (UInt32) n ) != secondaryLevels.end() )
        {
            dotScene.Exclude( (UInt32) n );
            continue;
        }
        if ( node.mesh < 0 || (size_t) node.mesh >= scene.meshes.size() )
            continue;
        bool skinnedMesh = false;
        for ( size_t s=0; s<scene.meshes[ node.mesh ].subMeshes.size(); ++s )
            skinnedMesh = skinnedMesh || scene.meshes[ node.mesh ].subMeshes[ s ].IsSkinned();
        const Int32 skin = ( skinnedMesh && node.skin >= 0 && (size_t) node.skin < scene.skins.size() ) ? node.skin : -1;
        const CORE::CString meshName = CookMesh( (UInt32) node.mesh, skin, levelNodes[ (UInt32) n ], levelHeights[ (UInt32) n ], levelHysteresis[ (UInt32) n ], droppedLevels[ (UInt32) n ] );
        if ( !meshName.IsNULLOrEmpty() )
        {
            dotScene.SetEntity( (UInt32) n, meshName, skin >= 0 );
            // the outfits that hide submeshes of the mesh, and those of them that are worn: for applications that switch outfits
            UInt32 meshSets = 0;
            for ( size_t s=0; s<scene.meshes[ node.mesh ].subMeshes.size(); ++s )
                meshSets |= scene.meshes[ node.mesh ].subMeshes[ s ].hiddenBy;
            if ( 0 != meshSets )
            {
                dotScene.SetEntityProperty( (UInt32) n, "gucefHiddenFaceSets", ASSETCONVERTER::CAssetHiddenFaceSet::NamesOf( hiddenFaceSets, meshSets, "+" ) );
                dotScene.SetEntityProperty( (UInt32) n, "gucefActiveHiddenFaceSets", ASSETCONVERTER::CAssetHiddenFaceSet::NamesOf( hiddenFaceSets, meshSets & activeSets, "+" ) );
            }
        }
    }

    // the particle script: every system as a template; the systems that only a sub-emitter starts are not attached
    UInt32 particleCount = 0;
    CORE::CString visualEffectId;
    CORE::CString visualEffectFile;
    Float32 visualEffectDuration = 0.0f;
    CORE::CString::StringVector systemLayers( particleSystems.size() );     // the layer of the visual effect of each system
    if ( !particleSystems.empty() || !gasSimulations.empty() )
    {
        CParticleScriptWriter particles( scene, m_report );
        GUCEF::vector< bool > written( particleSystems.size(), false );
        bool lightsOrDecals = false;
        for ( size_t p=0; p<particleSystems.size(); ++p )
        {
            if ( DrawsParticles( particleSystems[ p ] ) )
                written[ p ] = particles.AddSystem( particleTemplates[ p ], particleMaterials[ p ], particleSystems[ p ], &particleMeshOutputs[ p ] );
            else
                written[ p ] = lightsOrDecals = true;
        }
        particleCount = particles.GetSystemCount();
        CORE::CString particleName;
        if ( particleCount > 0 )
        {
            particleName = m_names.MakeFileName( stem, "particle", "asset" );
            CORE::CString::StringVector references;
            if ( !m_materialScript.IsNULLOrEmpty() )
                references.push_back( m_materialScript );
            for ( size_t p=0; p<particleMeshOutputs.size(); ++p )
                for ( size_t e=0; e<particleMeshOutputs[ p ].size(); ++e )
                    if ( !particleMeshOutputs[ p ][ e ].file.IsNULLOrEmpty() && written[ p ] )
                        references.push_back( particleMeshOutputs[ p ][ e ].file );
            if ( WriteText( particleName, particles.GetText() ) )
                AddFile( particleName, references );
        }
        // the effect of the asset: a particle layer per attached system that plays on its own
        SFX::CEffectDefinition effect;
        bool loops = false;
        Float32 length = 0.0f;
        for ( size_t n=0; n<scene.nodes.size(); ++n )
        {
            const Int32 system = scene.nodes[ n ].particleSystem;
            if ( system < 0 || (size_t) system >= particleSystems.size() || !written[ system ] )
                continue;
            if ( ASSETCONVERTER::CAssetParticleSystem::IsSubEmitter( particleSystems, (UInt32) system ) )
            {
                m_report.AddSkipped( SourceName, particleSystems[ system ].name, "the system is a sub-emitter: its template is written but it is not attached to its node" );
                continue;
            }
            const ASSETCONVERTER::CAssetParticleSystem& source = particleSystems[ system ];
            const bool drawsParticles = DrawsParticles( source );
            if ( drawsParticles )
                dotScene.SetParticleSystem( (UInt32) n, particleTemplates[ system ], PlaySeconds( source, source.prewarm ),
                                            PlaySeconds( source, source.startDelay.GetAverage() ), source.playOnAwake );
            if ( !source.playOnAwake )
            {
                m_report.AddSkipped( SourceName, source.name, "the system does not play on awake (a script starts it): it is no layer of the effect" );
                continue;
            }
            SFX::SEffectLayer layer = drawsParticles ? MakeParticleLayer( scene, (UInt32) n, source, particleTemplates[ system ], m_report ) :
                                                                    MakeLightOrDecalLayer( scene, (UInt32) n, source, particleMaterials[ system ], m_report );
            // the meshes that the gucef_mesh renderer draws: loaded with the effect, so that they are there when it plays
            if ( drawsParticles )
                for ( size_t e=0; e<particleMeshOutputs[ system ].size(); ++e )
                {
                    const CORE::CString& meshFile = particleMeshOutputs[ system ][ e ].file;
                    if ( meshFile.IsNULLOrEmpty() || std::find( layer.meshes.begin(), layer.meshes.end(), meshFile ) != layer.meshes.end() )
                        continue;
                    layer.meshes.push_back( meshFile );
                }
            const CORE::CString baseName = source.name.IsNULLOrEmpty() ? CORE::CString( drawsParticles ? "particles" : ( SFX::EFFECTLAYERKIND_LIGHT == layer.kind ? "light" : "decal" ) ) : source.name;
            layer.name = baseName;
            for ( UInt32 suffix=2; GUCEF_NULL != effect.FindLayer( layer.name ); ++suffix )
                layer.name = baseName + "_" + CORE::UInt32ToString( suffix );
            systemLayers[ system ] = layer.name;
            loops = loops || source.looping;
            if ( layer.startTime + layer.duration > length )
                length = layer.startTime + layer.duration;
            effect.layers.push_back( layer );
        }
        // the gas of the nodes: a gas layer each, after the layers of the particle systems it takes its sources from
        bool hasGas = false;
        // (the sidecar names the node of each gas simulation: the glTF scene does not carry the index)
        for ( size_t g=0; g<gasSimulations.size() && g<gasNodes.size(); ++g )
        {
            const Int32 node = gasNodes[ g ];
            if ( node < 0 || (size_t) node >= scene.nodes.size() )
                continue;
            SFX::SEffectLayer layer = MakeGasLayer( scene, (UInt32) node, gasSimulations[ g ], systemLayers, m_report );
            const CORE::CString baseName = gasSimulations[ g ].name.IsNULLOrEmpty() ? CORE::CString( "gas" ) : gasSimulations[ g ].name;
            layer.name = baseName;
            for ( UInt32 suffix=2; GUCEF_NULL != effect.FindLayer( layer.name ); ++suffix )
                layer.name = baseName + "_" + CORE::UInt32ToString( suffix );
            effect.layers.push_back( layer );
            hasGas = true;
        }
        if ( ( particleCount > 0 || lightsOrDecals || hasGas ) && !effect.layers.empty() )
        {
            effect.id = m_names.MakeMaterialName( "effect", "effect", "effect" );
            effect.duration = loops ? 0.0f : length;
            effect.looping = false;
            CORE::CString problem;
            CORE::CDataNode document;
            const CORE::CString effectName = m_names.MakeFileName( stem, "gupvfx", "asset.effect" );
            if ( !effect.Validate( problem ) || !effect.Serialize( document, CORE::CDataNodeSerializableSettings() ) )
            {
                m_report.AddError( SourceName, effectName, "the effect cannot be made: " + problem );
                m_ok = false;
            }
            else
            if ( ASSETCONVERTER::CCanonicalJson::Store( ToVfsPath( effectName ), document ) )
            {
                CORE::CString::StringVector references;
                if ( !particleName.IsNULLOrEmpty() )
                    references.push_back( particleName );
                if ( lightsOrDecals && !m_materialScript.IsNULLOrEmpty() )
                    references.push_back( m_materialScript );
                AddFile( effectName, references );
                visualEffectId = effect.id;
                visualEffectFile = effectName;
                visualEffectDuration = effect.duration;
            }
            else
            {
                m_report.AddError( SourceName, effectName, "the effect cannot be written" );
                m_ok = false;
            }
        }
    }

    // the sounds of the asset: the cooked audio files with an audio effect each, and a special effect that plays the sounds with the visual effect
    ASSETCONVERTER::CAssetAudioEffect::TAudioEffectVector audioEffects;
    ASSETCONVERTER::CAssetSoundEmitter::TSoundEmitterVector soundEmitters;
    if ( !ASSETCONVERTER::CConversionSidecar::ReadAudioEffects( sidecar, audioEffects ) ||
         !ASSETCONVERTER::CConversionSidecar::ReadSoundEmitters( sidecar, soundEmitters ) )
        m_report.AddWarning( SourceName, stem, "an audio effect or sound emitter of the sidecar cannot be read" );
    TCookedAudioEffectVector cookedAudio;
    if ( !audioEffects.empty() )
    {
        CAudioCook audio( m_settings, m_profileDir, m_names, m_report );
        if ( !audio.CookEffects( audioEffects, cookedAudio ) )
            m_ok = false;
        if ( !soundEmitters.empty() )
        {
            CORE::CString specialEffectFile;
            audio.CookSpecialEffect( stem, soundEmitters, cookedAudio, visualEffectId, visualEffectFile, visualEffectDuration,
                                    visualEffectId.IsNULLOrEmpty() ? CORE::CString::StringVector() : systemLayers, specialEffectFile );
        }
    }

    // the foliage: the placement rules and the instance batches, whose nodes name their batch in the scene
    CFoliageCook foliage( scene, m_names, m_settings.resourcePath, m_report );
    foliage.SetSidecar( sidecar );
    foliage.SetCodec( m_settings.settings.GetAttributeValueOrChildValueByName( CDataObjectCook::CodecSetting ).AsString( CDataObjectCook::DefaultCodec ) );
    CInstanceExpansionCook expansion( scene, m_names, m_settings.resourcePath, m_report );
    expansion.SetSettings( m_settings.settings );
    expansion.SetSidecar( sidecar );
    foliage.SetBatchFileWanted( expansion.IsBatchFileWanted() );
    if ( !foliage.Cook( m_materialNames, dotScene, &CAssetCook::WriteFoliageFile, this ) )
        m_ok = false;

    // the data objects: one file each, by the cook step of their kind or as the generic container
    {
        CDataObjectCook dataObjects( scene, m_names, m_settings, m_asset.assetPath, m_report );
        dataObjects.SetSidecar( sidecar );
        if ( !dataObjects.Cook( &CAssetCook::WriteDataObjectFile, this ) )
            m_ok = false;
    }

    // the terrains: a definition with its heights, blend images and layer textures each, named by the property "terrain" of their node
    CORE::CString::StringVector terrainFiles;
    {
        GUCEF::vector< ASSETCONVERTER::CAssetTerrain > terrains;
        GUCEF::vector< Int32 > terrainNodes;
        if ( !ASSETCONVERTER::CConversionSidecar::ReadTerrains( sidecar, terrains, terrainNodes ) )
            m_report.AddWarning( SourceName, stem, "a terrain of the sidecar cannot be read" );
        if ( terrains.empty() && !scene.terrains.empty() )
        {
            terrains = scene.terrains;
            terrainNodes.assign( terrains.size(), -1 );
        }
        if ( !terrains.empty() )
        {
            CTerrainCooker terrainCook( m_names, m_textures, m_settings.resourcePath, m_report );
            terrainCook.SetMaxLayers( m_settings.settings.GetAttributeValueOrChildValueByName( "terrainMaxLayers" ).AsUInt32( CTerrainCooker::DefaultMaxLayers ) );
            terrainCook.SetTextureArraySize( m_settings.settings.GetAttributeValueOrChildValueByName( "terrainTextureArraySize" ).AsUInt32( 0 ) );
            terrainCook.SetCompositeTexelsPerQuad( m_settings.settings.GetAttributeValueOrChildValueByName( "terrainCompositeTexelsPerQuad" ).AsUInt32( 2 ) );
            terrainCook.SetFormatVersion( m_settings.settings.GetAttributeValueOrChildValueByName( "terrainFormatVersion" ).AsUInt32( 2 ) );
            terrainCook.SetGraphCodec( m_settings.settings.GetAttributeValueOrChildValueByName( CDataObjectCook::CodecSetting ).AsString( CDataObjectCook::DefaultCodec ) );
            if ( scene.parameterCollections.empty() )
            {
                GUCEF::vector< ASSETCONVERTER::CAssetParameterCollection > collections;
                if ( ASSETCONVERTER::CConversionSidecar::ReadParameterCollections( sidecar, collections ) )
                    terrainCook.SetParameterCollections( collections );
            }
            for ( size_t t=0; t<terrains.size(); ++t )
            {
                Int32 node = terrainNodes[ t ];
                if ( node < 0 || (size_t) node >= scene.nodes.size() )
                {
                    node = -1;
                    for ( size_t n=0; n<scene.nodes.size() && node < 0; ++n )
                        if ( scene.nodes[ n ].terrain == (Int32) t )
                            node = (Int32) n;
                }
                CORE::CString definitionName;
                CORE::CString::StringVector files;
                if ( !terrainCook.Cook( terrains[ t ], scene, foliage.GetFoliageFile(), foliage.GetGrassTypes(), definitionName, files,
                                        &CAssetCook::WriteFoliageFile, &CAssetCook::ReportFile, this ) )
                {
                    m_ok = false;
                    continue;
                }
                terrainFiles.push_back( definitionName );
                if ( node < 0 )
                {
                    m_report.AddWarning( SourceName, terrains[ t ].name, "the node of the terrain is not in the intermediate: the DotScene does not name its definition" );
                    continue;
                }
                dotScene.SetNodeProperty( (UInt32) node, "str", "terrain", definitionName );
                const Float32* offset = terrainCook.GetOffset();
                if ( 0.0f != offset[ 0 ] )
                    dotScene.SetNodeProperty( (UInt32) node, "float", "terrainOffsetX", CORE::FloatToString( offset[ 0 ] ) );
                if ( 0.0f != offset[ 1 ] )
                    dotScene.SetNodeProperty( (UInt32) node, "float", "terrainOffsetZ", CORE::FloatToString( offset[ 1 ] ) );
            }
        }
    }

    // the scene of the asset and of its prefabs
    GUCEF::vector< ASSETCONVERTER::CAssetPrefab > prefabs;
    ReadPrefabs( sidecar, prefabs );
    const ASSETCONVERTER::CAssetPrefab* wholeAsset = GUCEF_NULL;
    if ( 1 == prefabs.size() && 1 == scene.rootNodes.size() && prefabs[ 0 ].rootNode == scene.rootNodes[ 0 ] )
        wholeAsset = &prefabs[ 0 ];
    else
    {
        // a level with templates (embedded meshes, baked spline meshes): the asset is the one root that is no template root
        Int32 assetRoot = -1;
        UInt32 assetRoots = 0;
        for ( size_t r=0; r<scene.rootNodes.size(); ++r )
            if ( !scene.nodes[ scene.rootNodes[ r ] ].extras.IsAttribute( "gucefTemplates" ) )
            {
                assetRoot = (Int32) scene.rootNodes[ r ];
                ++assetRoots;
            }
        if ( 1 == assetRoots && (size_t) assetRoots != scene.rootNodes.size() )
            for ( size_t p=0; p<prefabs.size() && GUCEF_NULL == wholeAsset; ++p )
                if ( (Int32) prefabs[ p ].rootNode == assetRoot )
                    wholeAsset = &prefabs[ p ];
    }

    // the level: the lights as the sidecar keeps them, the environment, the meshes of other assets, and the templates left out
    CORE::CString::StringVector skyFiles;
    CORE::CString::StringVector notMeshAssets;
    ASSETCONVERTER::CAssetEnvironment lookEnvironment;
    bool skyTextureRegistered = false;
    {
        GUCEF::vector< ASSETCONVERTER::CAssetLight > sidecarLights;
        if ( ASSETCONVERTER::CConversionSidecar::ReadLights( sidecar, sidecarLights ) && sidecarLights.size() == scene.lights.size() )
            dotScene.SetLights( sidecarLights );

        // the decals of the scene, else those of the sidecar (the glTF nodes hold their index)
        ASSETCONVERTER::CAssetDecal::TDecalVector decals( scene.decals );
        if ( decals.empty() && !ASSETCONVERTER::CConversionSidecar::ReadDecals( sidecar, decals ) )
            m_report.AddWarning( SourceName, stem, "a decal of the sidecar cannot be read" );
        dotScene.SetDecals( decals );
        CWindSourceCook::Apply( scene, dotScene, m_report );

        ASSETCONVERTER::CAssetEnvironment environment;
        GUCEF::vector< ASSETCONVERTER::CAssetCamera > sidecarCameras;
        if ( ASSETCONVERTER::CConversionSidecar::ReadCameras( sidecar, sidecarCameras ) && sidecarCameras.size() == scene.cameras.size() )
            dotScene.SetCameras( sidecarCameras );

        ASSETCONVERTER::CConversionSidecar::ReadEnvironment( sidecar, environment );
        if ( environment.IsEmpty() )
        {
            environment = scene.environment;
        }
        else
        {
            // the node indices of the model that wrote the sidecar are not those of the intermediate read back: the sun is found by name
            const CORE::CDataNode* entry = sidecar.FindChild( "environment" );
            if ( GUCEF_NULL != entry && entry->IsAttribute( "sunNodeName" ) )
                environment.sunNode = scene.FindNode( entry->GetAttributeValue( "sunNodeName" ).AsString() );
        }
        if ( !environment.IsEmpty() )
        {
            CORE::CString skyName;
            if ( environment.skyTexture >= 0 && (size_t) environment.skyTexture < scene.textures.size() )
            {
                const ASSETCONVERTER::CAssetTexture& sky = scene.textures[ environment.skyTexture ];
                if ( m_textures.Cook( sky, skyName, m_report ) )
                {
                    if ( sky.IsCube() )
                        CTextureCooker::GetCubeFaceNames( skyName, skyFiles );
                    else
                        skyFiles.push_back( skyName );
                    for ( size_t f=0; f<skyFiles.size(); ++f )
                        AddFile( skyFiles[ f ], CORE::CString::StringVector() );
                }
                else
                {
                    skyName.Clear();
                }
            }
            dotScene.SetEnvironment( environment, skyName );
            lookEnvironment = environment;
            skyTextureRegistered = !skyName.IsNULLOrEmpty();
        }

        // an instance of an asset that is a nested prefab is no mesh
        ASSETCONVERTER::CAssetReference::TReferenceVector relations;
        if ( ASSETCONVERTER::CConversionSidecar::ReadRelations( sidecar, relations ) )
            for ( size_t r=0; r<relations.size(); ++r )
                if ( relations[ r ].kind == ASSETCONVERTER::CAssetReference::KindInstancesPrefab )
                    notMeshAssets.push_back( relations[ r ].target );
        dotScene.SetReferencedMeshes( m_settings.resourcePath, notMeshAssets );

        for ( size_t r=0; r<scene.rootNodes.size(); ++r )
            if ( scene.nodes[ scene.rootNodes[ r ] ].extras.IsAttribute( "gucefTemplates" ) )
                dotScene.ExcludeFromScene( scene.rootNodes[ r ] );
    }

    // the light profiles: a .gupies file per profile and the "lightProfile" user data of the lights that use one (the scene file lists the files as references)
    {
        const bool hasLightProfiles = !scene.lightProfiles.empty() || GUCEF_NULL != sidecar.FindChild( "lightProfiles" );
        if ( hasLightProfiles )
        {
            CLightProfileCook profiles( scene, m_names, m_report );
            profiles.SetSidecar( sidecar );
            profiles.SetCodec( m_settings.settings.GetAttributeValueOrChildValueByName( CDataObjectCook::CodecSetting ).AsString( CDataObjectCook::DefaultCodec ) );
            if ( !profiles.Cook( stem, dotScene, &CAssetCook::WriteFoliageFile, this ) )
                m_ok = false;
        }
    }

    // the rig logic: a .guprig.<codec> file per rig that the runtime can evaluate
    {
        const bool hasRigLogic = !scene.rigLogics.empty();
        if ( hasRigLogic )
        {
            CRigLogicCook rigLogic( scene, m_names, m_report );
            rigLogic.SetSidecar( sidecar );
            rigLogic.SetCodec( m_settings.settings.GetAttributeValueOrChildValueByName( CDataObjectCook::CodecSetting ).AsString( CDataObjectCook::DefaultCodec ) );
            if ( !rigLogic.Cook( stem, dotScene, &CAssetCook::WriteFoliageFile, this ) )
                m_ok = false;
        }
    }

    // the cloth: a .gupcloth.<codec> file per garment simulation, named by the node property gucefCloth of the node that shows the garment
    {
        const bool hasCloth = !scene.cloths.empty();
        if ( hasCloth )
        {
            CClothCook cloth( scene, m_names, m_report );
            cloth.SetSidecar( sidecar );
            cloth.SetCodec( m_settings.settings.GetAttributeValueOrChildValueByName( CDataObjectCook::CodecSetting ).AsString( CDataObjectCook::DefaultCodec ) );
            if ( !cloth.Cook( stem, dotScene, &CAssetCook::WriteFoliageFile, this ) )
                m_ok = false;
        }
    }

    // the hair: a .guphair.<codec> file per groom, named by the node property gucefHair of the node that shows the character
    {
        const bool hasHair = !scene.grooms.empty();
        if ( hasHair )
        {
            CHairCook hair( scene, m_names, m_report );
            hair.SetSidecar( sidecar );
            hair.SetCodec( m_settings.settings.GetAttributeValueOrChildValueByName( CDataObjectCook::CodecSetting ).AsString( CDataObjectCook::DefaultCodec ) );
            if ( !hair.Cook( stem, dotScene, &CAssetCook::WriteFoliageFile, this ) )
                m_ok = false;
        }
    }

    // the instance expansion and the sequences name nodes of the scene file: the names the writer gives them are found first
    CORE::CString::StringVector expansionFiles;
    CORE::CString::StringVector sequenceFiles;
    CORE::CString lookFile;
    CORE::CString bakedLightingFile;
    {
        const bool expandBatches = expansion.IsExpansionWanted() && !scene.instanceBatches.empty();
        const bool hasSequences = !scene.sequences.empty() || GUCEF_NULL != sidecar.FindChild( "sequences" );
        const bool hasLook = !lookEnvironment.IsEmpty() || !scene.lookVolumes.empty() || GUCEF_NULL != sidecar.FindChild( "lookVolumes" );
        const bool hasBakedLighting = GUCEF_NULL != sidecar.FindChild( "bakedLighting" );
        const bool hasVolumes = !scene.runtimeVirtualTextureVolumes.empty() || GUCEF_NULL != sidecar.FindChild( "runtimeVirtualTextureVolumes" );
        if ( expandBatches || hasSequences || hasLook || hasBakedLighting || hasVolumes )
        {
            const CDotSceneWriter::TNameMap nodeNames = dotScene.PreviewNodeNames( scene.rootNodes, wholeAsset, -1 );

            if ( expandBatches )
            {
                // the meshes of this scene that batches show: cooked now when no node shows them
                // (the mesh of a batch is part of its sidecar data: the transforms of the glTF file carry no mesh)
                CORE::CString::StringVector sceneMeshNames( scene.meshes.size() );
                ASSETCONVERTER::CAssetInstanceBatch::TInstanceBatchVector batchMetadata;
                ASSETCONVERTER::CConversionSidecar::ReadInstanceBatches( sidecar, batchMetadata );
                for ( size_t b=0; b<batchMetadata.size() && b<scene.instanceBatches.size(); ++b )
                {
                    const Int32 mesh = batchMetadata[ b ].mesh;
                    if ( mesh >= 0 && (size_t) mesh < scene.meshes.size() && sceneMeshNames[ mesh ].IsNULLOrEmpty() )
                        sceneMeshNames[ mesh ] = CookMesh( (UInt32) mesh, -1, TUInt32Vector(), GUCEF::vector< Float32 >(), GUCEF::vector< Float32 >(), 0 );
                }
                expansion.SetSceneMeshNames( sceneMeshNames );
                expansion.SetNotMeshAssets( notMeshAssets );
                expansion.SetNodeNames( nodeNames );
                if ( !expansion.Cook( m_materialNames, dotScene, &CAssetCook::WriteFoliageFile, this ) )
                    m_ok = false;
                expansionFiles = expansion.GetFiles();
            }

            if ( hasSequences )
            {
                CSequenceCook sequences( scene, m_names, m_settings.resourcePath, m_report );
                sequences.SetSidecar( sidecar );
                sequences.SetCodec( m_settings.settings.GetAttributeValueOrChildValueByName( CDataObjectCook::CodecSetting ).AsString( CDataObjectCook::DefaultCodec ) );
                sequences.SetNodeNames( nodeNames );
                CORE::CString::StringVector effectFiles;
                for ( size_t e=0; e<cookedAudio.size(); ++e )
                    effectFiles.push_back( cookedAudio[ e ].fileName );
                sequences.SetAudioEffectFiles( effectFiles );
                if ( !sequences.Cook( stem, dotScene, &CAssetCook::WriteFoliageFile, this ) )
                    m_ok = false;
                sequenceFiles = sequences.GetFiles();
            }

            if ( hasLook )
            {
                CSceneLookCook look( scene, m_names, m_textures, m_report );
                look.SetSidecar( sidecar );
                look.SetCodec( m_settings.settings.GetAttributeValueOrChildValueByName( CDataObjectCook::CodecSetting ).AsString( CDataObjectCook::DefaultCodec ) );
                look.SetEnvironment( lookEnvironment );
                look.SetNodeNames( nodeNames );
                look.SetSkyTextureRegistered( skyTextureRegistered );
                if ( !look.Cook( stem, dotScene, &CAssetCook::WriteFoliageFile, &CAssetCook::ReportFile, this ) )
                    m_ok = false;
                lookFile = look.GetFile();
            }

            if ( hasVolumes )
            {
                CRuntimeVirtualTextureCook volumes( scene, m_report );
                volumes.SetSidecar( sidecar );
                volumes.SetNodeNames( nodeNames );
                volumes.Cook( dotScene );
            }

            if ( hasBakedLighting )
            {
                CBakedLightingCook bakedLighting( scene, m_names, m_textures, m_report );
                bakedLighting.SetSidecar( sidecar );
                bakedLighting.SetCodec( m_settings.settings.GetAttributeValueOrChildValueByName( CDataObjectCook::CodecSetting ).AsString( CDataObjectCook::DefaultCodec ) );
                bakedLighting.SetNodeNames( nodeNames );
                bakedLighting.SetIntermediateFiles( m_asset.files );
                if ( !bakedLighting.Cook( stem, dotScene, &CAssetCook::WriteFoliageFile, &CAssetCook::ReportFile, this ) )
                    m_ok = false;
                bakedLightingFile = bakedLighting.GetFile();
            }
        }
    }

    const CORE::CString sceneName = m_names.MakeFileName( stem, "scene", "asset" );
    const CORE::CString sceneText = dotScene.Write( scene.rootNodes, wholeAsset, -1 );
    const CDotSceneWriter::TNameMap nodeNames = dotScene.GetNodeNames();
    if ( WriteText( sceneName, sceneText ) )
    {
        CORE::CString::StringVector sceneReferences = dotScene.GetReferences();
        sceneReferences.insert( sceneReferences.end(), foliage.GetFiles().begin(), foliage.GetFiles().end() );
        sceneReferences.insert( sceneReferences.end(), expansionFiles.begin(), expansionFiles.end() );
        sceneReferences.insert( sceneReferences.end(), sequenceFiles.begin(), sequenceFiles.end() );
        sceneReferences.insert( sceneReferences.end(), terrainFiles.begin(), terrainFiles.end() );
        sceneReferences.insert( sceneReferences.end(), skyFiles.begin(), skyFiles.end() );
        if ( !lookFile.IsNULLOrEmpty() )
            sceneReferences.push_back( lookFile );
        if ( !bakedLightingFile.IsNULLOrEmpty() )
            sceneReferences.push_back( bakedLightingFile );
        AddFile( sceneName, sceneReferences );
    }
    for ( size_t p=0; p<prefabs.size(); ++p )
    {
        if ( &prefabs[ p ] == wholeAsset )
            continue;
        TUInt32Vector roots;
        roots.push_back( prefabs[ p ].rootNode );
        const CORE::CString prefabName = m_names.MakeFileName( COutputNames::PrefabSceneStem( prefabs[ p ].name ), "scene", "prefab" + CORE::UInt32ToString( (UInt32) p ) );
        const CORE::CString text = dotScene.Write( roots, &prefabs[ p ], (Int32) prefabs[ p ].rootNode );
        if ( WriteText( prefabName, text ) )
            AddFile( prefabName, dotScene.GetReferences() );
    }

    // the colliders
    const UInt32 colliders = CCollisionWriter::CountColliders( scene );
    if ( colliders > 0 )
    {
        if ( m_settings.colliderPolicy.Equals( "none", false ) )
        {
            m_report.AddSkipped( SourceName, stem, "collider policy none: " + CORE::UInt32ToString( colliders ) + " collider(s) not written" );
        }
        else
        {
            const CORE::CString collisionName = m_names.MakeFileName( stem + ".collision", "json", "asset.collision" );
            const CORE::CString meshFileName = m_names.MakeFileName( stem + ".collision", "bin", "asset.collision" );
            CORE::CDataNode document;
            CORE::CDynamicBuffer meshData;
            CCollisionWriter::Build( scene, m_asset.assetPath, sceneName, meshFileName, nodeNames, document, meshData );
            CORE::CString::StringVector references;
            references.push_back( sceneName );
            if ( meshData.GetDataSize() > 0 )
            {
                VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
                const CORE::CString meshPath = ToVfsPath( meshFileName );
                vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( meshPath ) );
                if ( vfs.StoreAsFile( meshPath, meshData, 0, true ) )
                {
                    AddFile( meshFileName, CORE::CString::StringVector() );
                    references.push_back( meshFileName );
                }
                else
                {
                    m_report.AddError( SourceName, meshFileName, "the meshes of the colliders cannot be written" );
                    m_ok = false;
                }
            }
            if ( ASSETCONVERTER::CCanonicalJson::Store( ToVfsPath( collisionName ), document ) )
            {
                AddFile( collisionName, references );
            }
            else
            {
                m_report.AddError( SourceName, collisionName, "the colliders cannot be written" );
                m_ok = false;
            }
        }
    }

    UInt32 meshCount = 0;
    for ( size_t i=0; i<m_meshes.size(); ++i )
        if ( !m_meshes[ i ].name.IsNULLOrEmpty() )
            ++meshCount;
    m_report.AddInfo( SourceName, stem, "cooked for Ogre 1.x: " + CORE::UInt32ToString( meshCount ) + " mesh(es), " + CORE::UInt32ToString( (UInt32) scene.skins.size() ) + " skeleton(s), " +
                      CORE::UInt32ToString( (UInt32) scene.materials.size() ) + " material(s), " + CORE::UInt32ToString( (UInt32) prefabs.size() ) + " prefab(s), " + CORE::UInt32ToString( colliders ) + " collider(s), " +
                      CORE::UInt32ToString( particleCount ) + " particle system(s)" );
    m_scene = GUCEF_NULL;
    return m_ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
