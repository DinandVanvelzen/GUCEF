/*
 *  assetcookerOGRECOMMON: Cooks the look of a scene of an asset of the intermediate into a .guplook file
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

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#include "assetcookerOGRECOMMON_CDataObjectCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSCENELOOKCOOK_H
#include "assetcookerOGRECOMMON_CSceneLookCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSCENELOOKCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSCENELOOKCOOK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATERIAL::CLookSettings TRuntimeLook;
typedef MATERIAL::CSceneLookDefinition TDefinition;
typedef ASSETCONVERTER::CAssetLookSettings TAssetLook;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
CopyFloats( Float32* target, const Float32* source, UInt32 count )
{
    for ( UInt32 i=0; i<count; ++i )
        target[ i ] = source[ i ];
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSceneLookCook::CSceneLookCook( const ASSETCONVERTER::CAssetScene& scene     ,
                                COutputNames& names                          ,
                                ASSETCONVERTER::CTextureCooker& textures                     ,
                                ASSETCONVERTER::CConversionReport& report ,
                                const CORE::CString& sourceName        )
    : m_scene( scene )
    , m_names( names )
    , m_textures( textures )
    , m_report( report )
    , m_sourceName( sourceName )
    , m_codec( CDataObjectCook::DefaultCodec )
    , m_sidecar( GUCEF_NULL )
    , m_hasEnvironment( false )
    , m_environment()
    , m_nodeNames()
    , m_skyTextureRegistered( false )
    , m_file()
    , m_textureFiles()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSceneLookCook::SetSidecar( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    m_sidecar = &sidecar;
}

/*-------------------------------------------------------------------------*/

void
CSceneLookCook::SetCodec( const CORE::CString& codec )
{GUCEF_TRACE;

    m_codec = codec.Lowercase();
}

/*-------------------------------------------------------------------------*/

void
CSceneLookCook::SetEnvironment( const ASSETCONVERTER::CAssetEnvironment& environment )
{GUCEF_TRACE;

    m_environment = environment;
    m_hasEnvironment = !environment.IsEmpty();
}

/*-------------------------------------------------------------------------*/

void
CSceneLookCook::SetNodeNames( const CIScenePropertySink::TNameMap& nodeNames )
{GUCEF_TRACE;

    m_nodeNames = nodeNames;
}

/*-------------------------------------------------------------------------*/

void
CSceneLookCook::SetSkyTextureRegistered( bool isRegistered )
{GUCEF_TRACE;

    m_skyTextureRegistered = isRegistered;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSceneLookCook::GetFile( void ) const
{GUCEF_TRACE;

    return m_file;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CSceneLookCook::GetTextureFiles( void ) const
{GUCEF_TRACE;

    return m_textureFiles;
}

/*-------------------------------------------------------------------------*/

void
CSceneLookCook::MapLook( const ASSETCONVERTER::CAssetLookSettings& source, const CORE::CString& gradingLutTexture, MATERIAL::CLookSettings& out )
{GUCEF_TRACE;

    out = TRuntimeLook();
    out.m_overrides = source.overrides;

    out.m_exposureMode = (TRuntimeLook::EExposureMode) source.exposureMode;
    out.m_exposureEv100 = source.exposureEv100;
    out.m_exposureMinEv100 = source.exposureMinEv100;
    out.m_exposureMaxEv100 = source.exposureMaxEv100;
    out.m_exposureCompensation = source.exposureCompensation;
    out.m_adaptationSpeedUp = source.adaptationSpeedUp;
    out.m_adaptationSpeedDown = source.adaptationSpeedDown;
    out.m_histogramLowPercent = source.histogramLowPercent;
    out.m_histogramHighPercent = source.histogramHighPercent;
    out.m_centreWeighted = source.centreWeighted;

    out.m_tonemapper = (TRuntimeLook::ETonemapper) source.tonemapper;
    out.m_filmSlope = source.filmSlope;
    out.m_filmToe = source.filmToe;
    out.m_filmShoulder = source.filmShoulder;
    out.m_filmBlackClip = source.filmBlackClip;
    out.m_filmWhiteClip = source.filmWhiteClip;
    out.m_customCurveGamma = source.customCurveGamma;
    out.m_blueCorrection = source.blueCorrection;
    out.m_expandGamut = source.expandGamut;

    out.m_whiteBalanceModel = (TRuntimeLook::EWhiteBalanceModel) source.whiteBalanceModel;
    out.m_whiteTemperature = source.whiteTemperature;
    out.m_whiteTint = source.whiteTint;
    CopyFloats( out.m_saturation, source.saturation, 4 );
    CopyFloats( out.m_contrast, source.contrast, 4 );
    CopyFloats( out.m_gamma, source.gamma, 4 );
    CopyFloats( out.m_gain, source.gain, 4 );
    CopyFloats( out.m_offset, source.offset, 4 );
    for ( UInt32 v=0; v<TRuntimeLook::RANGEVALUE_COUNT; ++v )
    {
        CopyFloats( out.m_shadows[ v ], source.shadows[ v ], 4 );
        CopyFloats( out.m_midtones[ v ], source.midtones[ v ], 4 );
        CopyFloats( out.m_highlights[ v ], source.highlights[ v ], 4 );
    }
    out.m_shadowsMax = source.shadowsMax;
    out.m_highlightsMin = source.highlightsMin;
    out.m_highlightsMax = source.highlightsMax;
    CopyFloats( out.m_colourFilter, source.colourFilter, 3 );
    out.m_hueShift = source.hueShift;
    out.m_gradingLutTexture = gradingLutTexture;
    out.m_gradingLutIntensity = source.gradingLutIntensity;

    out.m_bloomIntensity = source.bloomIntensity;
    out.m_bloomThreshold = source.bloomThreshold;
    out.m_bloomScatter = source.bloomScatter;
    CopyFloats( out.m_bloomTint, source.bloomTint, 3 );
    out.m_bloomKernel = source.bloomKernel;

    out.m_vignetteIntensity = source.vignetteIntensity;
    out.m_vignetteSmoothness = source.vignetteSmoothness;
    CopyFloats( out.m_vignetteColour, source.vignetteColour, 3 );

    CopyFloats( out.m_indirectDiffuseColour, source.indirectDiffuseColour, 3 );
    out.m_indirectDiffuseIntensity = source.indirectDiffuseIntensity;
    out.m_reflectionIntensity = source.reflectionIntensity;

    out.m_notConverted = source.notConverted;
}

/*-------------------------------------------------------------------------*/

void
CSceneLookCook::MapFog( const ASSETCONVERTER::CAssetEnvironment& environment, MATERIAL::CSceneLookDefinition::SFog& out )
{GUCEF_TRACE;

    out = TDefinition::SFog();
    out.mode = (TDefinition::EFogMode) environment.fogMode;
    CopyFloats( out.colour, environment.fogColour, 3 );
    out.density = environment.fogDensity;
    out.start = environment.fogStart;
    out.end = environment.fogEnd;
    out.height = environment.fogHeight;
    out.heightFalloff = environment.fogHeightFalloff;
    out.maxOpacity = environment.fogMaxOpacity;
    CopyFloats( out.directionalInscattering, environment.fogDirectionalInscattering, 3 );
    out.directionalExponent = environment.fogDirectionalExponent;
    out.directionalStart = environment.fogDirectionalStart;
    out.secondDensity = environment.fogSecondDensity;
    out.secondHeightFalloff = environment.fogSecondHeightFalloff;
    out.secondHeightOffset = environment.fogSecondHeightOffset;
}

/*-------------------------------------------------------------------------*/

void
CSceneLookCook::MapClouds( const ASSETCONVERTER::CAssetCloudLayer& source, MATERIAL::CSceneLookDefinition::SCloudLayer& out )
{GUCEF_TRACE;

    out = TDefinition::SCloudLayer();
    out.kind = (TDefinition::ECloudKind) source.m_kind;
    out.bottomAltitude = source.m_bottomAltitude;
    out.thickness = source.m_thickness;
    out.coverage = source.m_coverage;
    out.density = source.m_density;
    out.shapeScale = source.m_shapeScale;
    out.erosion = source.m_erosion;
    CopyFloats( out.windDirection, source.m_windDirection, 2 );
    out.windSpeed = source.m_windSpeed;
    CopyFloats( out.albedo, source.m_albedo, 3 );
    out.opacity = source.m_opacity;
    out.castsShadows = source.m_castsShadows;
}

/*-------------------------------------------------------------------------*/

void
CSceneLookCook::MapSky( const ASSETCONVERTER::CAssetEnvironment& environment, const CORE::CString& texture, const CORE::CString& skyLightCubemap,
                        MATERIAL::CSceneLookDefinition::SSky& out )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetSky& source = environment.sky;
    out = TDefinition::SSky();
    out.kind = environment.skyKind;
    out.texture = texture;
    out.intensity = environment.skyIntensity;
    out.groundSphereRadius = source.m_groundSphereRadius;
    out.atmosphereHeight = source.m_atmosphereHeight;
    CopyFloats( out.rayleighScattering, source.m_rayleighScattering, 3 );
    out.rayleighScaleHeight = source.m_rayleighScaleHeight;
    CopyFloats( out.mieScattering, source.m_mieScattering, 3 );
    CopyFloats( out.mieAbsorption, source.m_mieAbsorption, 3 );
    out.mieScaleHeight = source.m_mieScaleHeight;
    out.mieAnisotropy = source.m_mieAnisotropy;
    CopyFloats( out.ozoneAbsorption, source.m_ozoneAbsorption, 3 );
    out.ozoneTipAltitude = source.m_ozoneTipAltitude;
    out.ozoneWidth = source.m_ozoneWidth;
    CopyFloats( out.groundAlbedo, source.m_groundAlbedo, 3 );
    out.multiScattering = source.m_multiScattering;
    CopyFloats( out.skyLuminanceFactor, source.m_skyLuminanceFactor, 3 );
    out.aerialPerspectiveScale = source.m_aerialPerspectiveScale;
    out.aerialPerspectiveStart = source.m_aerialPerspectiveStart;
    out.heightFogContribution = source.m_heightFogContribution;
    out.groundSphereTopAtOrigin = source.m_groundSphereTopAtOrigin;
    out.sunDiscAngle = source.m_sunDiscAngle;
    out.sunDiscLuminanceScale = source.m_sunDiscLuminanceScale;
    CopyFloats( out.zenithColour, source.m_zenithColour, 3 );
    CopyFloats( out.horizonColour, source.m_horizonColour, 3 );
    CopyFloats( out.groundColour, source.m_groundColour, 3 );
    out.horizonFalloff = source.m_horizonFalloff;
    out.coloursFromSun = source.m_coloursFromSun;
    out.starsBrightness = source.m_starsBrightness;
    out.textureRotation = source.m_textureRotation;
    out.textureIntensity = source.m_textureIntensity;
    CopyFloats( out.unityProcedural, source.m_unityProcedural, 6 );
    CopyFloats( out.unitySkyTint, source.m_unitySkyTint, 3 );
    CopyFloats( out.unityGroundColour, source.m_unityGroundColour, 3 );
    out.sunElevation = source.m_sunElevation;
    out.sunAzimuth = source.m_sunAzimuth;
    MapClouds( source.m_clouds, out.clouds );
    out.ambientFromSky = source.m_ambientFromSky;
    CopyFloats( out.lowerHemisphereColour, source.m_lowerHemisphereColour, 3 );
    out.lowerHemisphereBlack = source.m_lowerHemisphereBlack;
    out.skyLightCubemap = skyLightCubemap;
    out.skyLightCubemapAngle = source.m_skyLightCubemapAngle;
    out.skyLightIntensity = source.m_skyLightIntensity;
    out.skyLightRecaptureAngle = source.m_skyLightRecaptureAngle;
    out.skyLightRecaptureInterval = source.m_skyLightRecaptureInterval;
}

/*-------------------------------------------------------------------------*/

void
CSceneLookCook::MapVolume( const ASSETCONVERTER::CAssetLookVolume& source, MATERIAL::CSceneLookDefinition::SVolume& out )
{GUCEF_TRACE;

    out.shape = ASSETCONVERTER::CAssetLookVolume::SHAPE_SPHERE == source.shape ? TDefinition::SVolume::SHAPE_SPHERE : TDefinition::SVolume::SHAPE_BOX;
    CopyFloats( out.extents, source.extents, 3 );
    out.blendDistance = source.blendDistance;
    out.falloff = (TDefinition::SVolume::EFalloff) source.falloff;
    out.priority = source.priority;
    out.weight = MATH::Clamp01( source.weight );
}

/*-------------------------------------------------------------------------*/

void
CSceneLookCook::CookTexture( Int32 index, bool alreadyRegistered, CORE::CString& name, TReferenceCallback addReference, void* context )
{GUCEF_TRACE;

    name.Clear();
    if ( index < 0 )
        return;
    if ( (size_t) index >= m_scene.m_textures.size() )
    {
        m_report.AddWarning( m_sourceName, m_names.GetAssetStem(), "the look names the texture " + CORE::Int32ToString( index ) + ", which the scene does not have" );
        return;
    }
    const ASSETCONVERTER::CAssetTexture& texture = m_scene.m_textures[ (size_t) index ];
    if ( !m_textures.Cook( texture, name, m_report ) )
    {
        name.Clear();
        return;
    }
    CORE::CString::StringVector files;
    if ( texture.IsCube() )
        ASSETCONVERTER::CTextureCooker::GetCubeFaceNames( name, files );
    else
        files.push_back( name );
    for ( size_t f=0; f<files.size(); ++f )
    {
        bool known = false;
        for ( size_t k=0; k<m_textureFiles.size() && !known; ++k )
            known = m_textureFiles[ k ] == files[ f ];
        if ( known )
            continue;
        m_textureFiles.push_back( files[ f ] );
        if ( !alreadyRegistered && GUCEF_NULL != addReference )
            addReference( context, files[ f ], CORE::CString::StringVector() );
    }
}

/*-------------------------------------------------------------------------*/

void
CSceneLookCook::ReadSidecarVolumes( ASSETCONVERTER::CAssetLookVolume::TLookVolumeVector& volumes, CORE::CString::StringVector& nodeNames ) const
{GUCEF_TRACE;

    volumes.clear();
    nodeNames.clear();
    if ( GUCEF_NULL == m_sidecar )
        return;
    if ( !ASSETCONVERTER::CConversionSidecar::ReadLookVolumes( *m_sidecar, volumes ) )
        m_report.AddWarning( m_sourceName, m_names.GetAssetStem(), "a look volume of the sidecar cannot be read" );
    const CORE::CDataNode* list = m_sidecar->FindChild( "lookVolumes" );
    const CORE::CDataNode* entry = GUCEF_NULL == list ? GUCEF_NULL : list->GetFirstChild();
    for ( size_t v=0; v<volumes.size(); ++v )
    {
        // the node indices of the model that wrote the sidecar are not those of the intermediate read back: the node is found by name
        CORE::CString name;
        if ( GUCEF_NULL != entry )
        {
            name = entry->GetAttributeValueOrChildValueByName( "nodeName" ).AsString();
            entry = entry->GetNext();
        }
        if ( !name.IsNULLOrEmpty() )
            volumes[ v ].node = m_scene.FindNode( name );
        nodeNames.push_back( name );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSceneLookCook::Cook( const CORE::CString& sceneStem, CIScenePropertySink& sceneSink, TFileCallback addFile, TReferenceCallback addReference, void* context )
{GUCEF_TRACE;

    m_file.Clear();
    m_textureFiles.clear();

    // the volumes: those of the scene, else those of the sidecar
    ASSETCONVERTER::CAssetLookVolume::TLookVolumeVector volumes( m_scene.m_lookVolumes );
    CORE::CString::StringVector volumeNodeNames( volumes.size() );
    if ( volumes.empty() )
        ReadSidecarVolumes( volumes, volumeNodeNames );
    if ( !m_hasEnvironment && volumes.empty() )
        return true;

    TDefinition definition;
    if ( m_hasEnvironment )
    {
        const ASSETCONVERTER::CAssetEnvironment& environment = m_environment;
        definition.lightingUnits = environment.lightingUnits;
        if ( environment.sunNode >= 0 )
        {
            CIScenePropertySink::TNameMap::const_iterator sun = m_nodeNames.find( (UInt32) environment.sunNode );
            if ( sun != m_nodeNames.end() )
                definition.sunNode = (*sun).second;
            else
                m_report.AddWarning( m_sourceName, sceneStem, "the sun node of the environment is not in the scene file: the look has no sun node" );
        }

        CORE::CString lutName;
        CookTexture( environment.look.gradingLut, false, lutName, addReference, context );
        MapLook( environment.look, lutName, definition.look );
        MapFog( environment, definition.fog );

        CORE::CString skyTexture;
        CORE::CString skyLightCube;
        CookTexture( environment.skyTexture, m_skyTextureRegistered, skyTexture, addReference, context );
        CookTexture( environment.sky.m_skyLightCubemap, false, skyLightCube, addReference, context );
        MapSky( environment, skyTexture, skyLightCube, definition.sky );

        definition.ambient.hasAmbient = environment.hasAmbient;
        CopyFloats( definition.ambient.colour, environment.ambientColour, 3 );
        definition.ambient.fromSky = environment.sky.m_ambientFromSky;
    }

    // the volumes by the written name of their node; one that the definition refuses is left out
    for ( size_t v=0; v<volumes.size(); ++v )
    {
        const ASSETCONVERTER::CAssetLookVolume& source = volumes[ v ];
        CORE::CString nodeName;
        if ( source.node >= 0 )
        {
            CIScenePropertySink::TNameMap::const_iterator found = m_nodeNames.find( (UInt32) source.node );
            if ( found != m_nodeNames.end() )
                nodeName = (*found).second;
        }
        const CORE::CString label = "look volume " + CORE::UInt32ToString( (UInt32) v );
        if ( nodeName.IsNULLOrEmpty() )
        {
            m_report.AddWarning( m_sourceName, sceneStem, label + ": the node of the volume is not in the scene file: the volume is left out" );
            continue;
        }
        TDefinition::SVolume volume;
        MapVolume( source, volume );
        volume.node = nodeName;
        CORE::CString lutName;
        CookTexture( source.settings.gradingLut, false, lutName, addReference, context );
        MapLook( source.settings, lutName, volume.look );

        TDefinition probe;
        probe.volumes.push_back( volume );
        CORE::CString problem;
        if ( !probe.Validate( problem ) )
        {
            m_report.AddWarning( m_sourceName, sceneStem, label + " (" + nodeName + "): " + problem + ": the volume is left out" );
            continue;
        }
        definition.volumes.push_back( volume );
    }

    if ( definition.IsEmpty() )
        return true;

    CORE::CString problem;
    if ( !definition.Validate( problem ) )
    {
        m_report.AddError( m_sourceName, sceneStem, "the look of the scene is not valid: " + problem + ": no look file is written" );
        return false;
    }
    if ( !ASSETCONVERTER::CDataFileCodec::IsCodecAvailable( CORE::CString( "x." ) + m_codec ) )
    {
        m_report.AddError( m_sourceName, sceneStem, "the data node codec \"" + m_codec + "\" of the setting " + CDataObjectCook::CodecSetting + " is not registered: the look is not written" );
        return false;
    }

    const CORE::CString fileName = m_names.MakeFileName( sceneStem, CORE::CString( TDefinition::FileExtension ) + "." + m_codec, "look" );
    CORE::CDataNode tree( TDefinition::FormatName, GUCEF_DATATYPE_OBJECT );
    CORE::CDynamicBuffer bytes( 4096, true );
    if ( !definition.Serialize( tree, CORE::CDataNodeSerializableSettings() ) || !ASSETCONVERTER::CDataFileCodec::ToBuffer( tree, fileName, bytes ) )
    {
        m_report.AddError( m_sourceName, fileName, "the look cannot be written with the codec \"" + m_codec + "\"" );
        return false;
    }
    if ( GUCEF_NULL == addFile || !addFile( context, fileName, bytes, m_textureFiles ) )
        return false;
    m_file = fileName;
    sceneSink.SetSceneProperty( "str", "sceneLook", fileName );
    m_report.AddInfo( m_sourceName, sceneStem, "look written: " + CORE::UInt32ToString( (UInt32) definition.volumes.size() ) + " volume(s), " +
                      CORE::UInt32ToString( (UInt32) m_textureFiles.size() ) + " texture file(s)" );
    return true;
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
