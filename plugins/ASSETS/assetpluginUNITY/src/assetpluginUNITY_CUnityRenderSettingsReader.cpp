/*
 *  reads the RenderSettings of a Unity scene (fog, ambient light, skybox, reflections, sun) into the environment of the scene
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

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H
#include "assetpluginUNITY_CUnityMaterialReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H ? */

#include "assetpluginUNITY_CUnityRenderSettingsReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The shaders of the skybox materials of the built-in extra resources by file ID */
const Int64 ShaderSkyboxCubemap = 103;
const Int64 ShaderSkybox6Sided = 104;
const Int64 ShaderSkyboxProcedural = 106;
const Int64 ShaderSkyboxPanoramic = 108;

/** The built-in default skybox material: Skybox/Procedural with the defaults of the shader */
const Int64 DefaultSkyboxMaterialId = 10304;

/** The linear colour of a colour of the render settings, as the picker shows it */
void
ReadColour( const CORE::CDataNode& mapping, const CORE::CString& key, Float32 defaultValue, Float32* rgb )
{
    Float32 colour[ 4 ] = { defaultValue, defaultValue, defaultValue, 1.0f };
    CUnityYamlReader::GetComponents( mapping, key, "rgba", colour );
    for ( UInt32 c=0; c<3; ++c )
        rgb[ c ] = CUnityMaterialReader::SrgbToLinear( colour[ c ] );
}

Float32
GetMaterialFloat( const GUCEF::map< CORE::CString, Float32 >& floats, const char* name, Float32 defaultValue )
{
    GUCEF::map< CORE::CString, Float32 >::const_iterator f = floats.find( name );
    return f == floats.end() ? defaultValue : (*f).second;
}

/** A colour property as the picker shows it (the values the shader receives before its own conversion), the default when it is not there */
void
GetMaterialColour( const GUCEF::map< CORE::CString, GUCEF::vector< Float32 > >& colours, const char* name, const Float32* defaultValue, Float32* rgb )
{
    GUCEF::map< CORE::CString, GUCEF::vector< Float32 > >::const_iterator c = colours.find( name );
    for ( UInt32 i=0; i<3; ++i )
        rgb[ i ] = c == colours.end() ? defaultValue[ i ] : (*c).second[ i ];
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityRenderSettingsReader::CUnityRenderSettingsReader( CUnityProject& project )
    : m_project( project )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32
CUnityRenderSettingsReader::FindOrAddSkyTexture( CUnityProject& project, const CORE::CString& vfsPath, TTextureUsage usage, const CORE::CString& name )
{GUCEF_TRACE;

    CAssetScene& scene = project.GetScene();
    for ( size_t t=0; t<scene.m_textures.size(); ++t )
        if ( 1 == scene.m_textures[ t ].m_sources.size() && scene.m_textures[ t ].m_sources[ 0 ] == vfsPath && usage == scene.m_textures[ t ].m_usage )
            return (Int32) t;
    CAssetTexture texture;
    texture.m_name = name;
    texture.m_sources.push_back( vfsPath );
    texture.m_usage = usage;
    scene.m_textures.push_back( texture );
    return (Int32) scene.m_textures.size() - 1;
}

/*-------------------------------------------------------------------------*/

bool
CUnityRenderSettingsReader::Convert( const CORE::CDataNode& renderSettings, const TObjectNodeMap& objectNodes, CUnityPostProcessConverter::EPipeline pipeline )
{GUCEF_TRACE;

    CAssetEnvironment& environment = m_project.GetScene().m_environment;

    // what the settings hold, for the sidecar
    CORE::CDataNode* record = environment.source.FindOrAddChild( "renderSettings", GUCEF_DATATYPE_OBJECT );
    record->SetAttribute( "fog", CUnityYamlReader::GetBool( renderSettings, "m_Fog", false ) );
    record->SetAttribute( "fogMode", CUnityYamlReader::GetInt32( renderSettings, "m_FogMode", 3 ) );
    record->SetAttribute( "fogDensity", CUnityYamlReader::GetFloat( renderSettings, "m_FogDensity", 0.01f ) );
    record->SetAttribute( "ambientMode", CUnityYamlReader::GetInt32( renderSettings, "m_AmbientMode", 0 ) );
    record->SetAttribute( "ambientIntensity", CUnityYamlReader::GetFloat( renderSettings, "m_AmbientIntensity", 1.0f ) );
    record->SetAttribute( "reflectionIntensity", CUnityYamlReader::GetFloat( renderSettings, "m_ReflectionIntensity", 1.0f ) );
    record->SetAttribute( "defaultReflectionMode", CUnityYamlReader::GetInt32( renderSettings, "m_DefaultReflectionMode", 0 ) );

    const CAssetEnvironment before = environment;
    if ( CUnityPostProcessConverter::PIPELINE_HDRP == pipeline )
    {
        m_project.Info( "RenderSettings", "HDRP does not use the fog, the skybox and the ambient light of the render settings (its volumes decide): they are kept in the source record of the environment, not applied" );
    }
    else
    {
        ConvertFog( renderSettings );
        ConvertSkybox( renderSettings, "RenderSettings" );
        ConvertAmbient( renderSettings );
    }
    ConvertReflection( renderSettings );
    ConvertSun( renderSettings, objectNodes );

    CORE::CDataNode beforeNode( "environment" );
    CORE::CDataNode afterNode( "environment" );
    before.Serialize( beforeNode );
    environment.Serialize( afterNode );
    return !( beforeNode == afterNode );
}

/*-------------------------------------------------------------------------*/

void
CUnityRenderSettingsReader::ConvertFog( const CORE::CDataNode& renderSettings )
{GUCEF_TRACE;

    CAssetEnvironment& environment = m_project.GetScene().m_environment;
    if ( !CUnityYamlReader::GetBool( renderSettings, "m_Fog", false ) )
        return;
    if ( CAssetEnvironment::FOGMODE_NONE != environment.fogMode )
    {
        m_project.Info( "RenderSettings", "the fog of a volume of the scene wins over the fog of the render settings" );
        return;
    }
    const Int32 mode = CUnityYamlReader::GetInt32( renderSettings, "m_FogMode", 3 );
    switch ( mode )
    {
        case 1: environment.fogMode = CAssetEnvironment::FOGMODE_LINEAR; break;
        case 2: environment.fogMode = CAssetEnvironment::FOGMODE_EXP; break;
        case 3: environment.fogMode = CAssetEnvironment::FOGMODE_EXP2; break;
        default:
            m_project.Warn( "RenderSettings", "the fog mode " + CORE::Int32ToString( mode ) + " is not known: the scene has no fog" );
            return;
    }
    environment.fogDensity = CUnityYamlReader::GetFloat( renderSettings, "m_FogDensity", 0.01f );
    environment.fogStart = CUnityYamlReader::GetFloat( renderSettings, "m_LinearFogStart", 0.0f );
    environment.fogEnd = CUnityYamlReader::GetFloat( renderSettings, "m_LinearFogEnd", 300.0f );
    ReadColour( renderSettings, "m_FogColor", 0.5f, environment.fogColour );
}

/*-------------------------------------------------------------------------*/

bool
CUnityRenderSettingsReader::ReadSkyMaterial( const CUnityReference& material, Int64& shaderId, CORE::CString& materialName, TFloatMap& floats, TColourMap& colours, TTextureMap& textures )
{GUCEF_TRACE;

    CORE::CString path;
    if ( material.IsNull() || material.IsLocal() || !m_project.ResolveGuid( material.guid, path ) )
        return false;
    const CUnityYamlFile* file = m_project.GetYaml( path );
    const CUnityYamlDocument* document = GUCEF_NULL == file ? GUCEF_NULL : file->FindFirstOfClass( 21 );
    if ( GUCEF_NULL == document )
        return false;
    m_project.AddReference( CAssetReference::KindDependsOn, path, material.guid );
    materialName = CUnityYamlReader::GetString( document->body, "m_Name", m_project.Describe( path ) );
    const CUnityReference shader = CUnityReference::Get( document->body, "m_Shader" );
    shaderId = shader.IsBuiltin() || ( 0 == shader.type && shader.guid.IsNULLOrEmpty() ) ? shader.fileId : 0;
    if ( 0 == shaderId )
    {
        // a shader of the package: not one of the built-in skyboxes
        CORE::CString shaderPath;
        materialName += !shader.guid.IsNULLOrEmpty() && m_project.ResolveGuid( shader.guid, shaderPath ) ? " (shader " + m_project.Describe( shaderPath ) + ")" : " (shader " + shader.ToString() + ")";
        return true;
    }

    const CORE::CDataNode* saved = document->body.FindChild( "m_SavedProperties" );
    if ( GUCEF_NULL == saved )
        return true;
    CORE::CString::StringMap scalars;
    GUCEF::vector< std::pair< CORE::CString, const CORE::CDataNode* > > nodes;
    CUnityYamlReader::GetKeyedEntries( saved->FindChild( "m_Floats" ), scalars, nodes );
    for ( CORE::CString::StringMap::const_iterator s = scalars.begin(); s != scalars.end(); ++s )
    {
        Float64 value = 0.0;
        if ( CUnityYamlReader::ParseFloat( (*s).second, value ) )
            floats[ (*s).first ] = (Float32) value;
    }
    CUnityYamlReader::GetKeyedEntries( saved->FindChild( "m_Colors" ), scalars, nodes );
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        GUCEF::vector< Float32 > colour( 4, 0.0f );
        colour[ 3 ] = 1.0f;
        CUnityYamlReader::GetComponents( nodes[ n ].second, "rgba", &colour[ 0 ] );
        colours[ nodes[ n ].first ] = colour;
    }
    CUnityYamlReader::GetKeyedEntries( saved->FindChild( "m_TexEnvs" ), scalars, nodes );
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const CUnityReference texture = CUnityReference::Get( *nodes[ n ].second, "m_Texture" );
        CORE::CString texturePath;
        if ( !texture.IsNull() && !texture.IsBuiltin() && m_project.ResolveGuid( texture.guid, texturePath ) )
        {
            textures[ nodes[ n ].first ] = texturePath;
            m_project.AddReference( CAssetReference::KindUsesTexture, texturePath, texture.guid );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnityRenderSettingsReader::ConvertSkybox( const CORE::CDataNode& renderSettings, const CORE::CString& subject )
{GUCEF_TRACE;

    CAssetEnvironment& environment = m_project.GetScene().m_environment;
    const CUnityReference material = CUnityReference::Get( renderSettings, "m_SkyboxMaterial" );
    if ( material.IsNull() )
        return;
    if ( !environment.skyKind.IsNULLOrEmpty() )
    {
        m_project.Info( subject, "the sky of a volume of the scene wins over the skybox material of the render settings" );
        return;
    }

    Int64 shaderId = 0;
    CORE::CString name;
    TFloatMap floats;
    TColourMap colours;
    TTextureMap textures;
    if ( material.IsBuiltin() )
    {
        if ( DefaultSkyboxMaterialId != material.fileId )
        {
            m_project.Warn( subject, "the built-in skybox material " + material.ToString() + " is not known: the scene has no sky" );
            return;
        }
        // Default-Skybox: Skybox/Procedural with the defaults of its properties, which are the defaults of the intermediate
        shaderId = ShaderSkyboxProcedural;
        name = "Default-Skybox";
    }
    else
    if ( !ReadSkyMaterial( material, shaderId, name, floats, colours, textures ) )
    {
        m_project.Warn( subject, "the skybox material " + material.ToString() + " is not in the package: the scene has no sky" );
        return;
    }

    CORE::CDataNode* record = environment.source.FindOrAddChild( "renderSettings", GUCEF_DATATYPE_OBJECT );
    record->SetAttribute( "skyboxMaterial", name );
    record->SetAttribute( "skyboxShader", (Int64) shaderId );

    CAssetSky& sky = environment.sky;
    const Float32 exposure = GetMaterialFloat( floats, "_Exposure", 1.0f );
    const Float32 degreesToRadians = MATH::CTAngleUnitConversion< Float32 >::DegreesToRadians( 1.0f );
    if ( ShaderSkyboxProcedural == shaderId )
    {
        environment.skyKind = "unityProcedural";
        sky.m_unityProcedural[ 0 ] = GetMaterialFloat( floats, "_SunSize", sky.m_unityProcedural[ 0 ] );
        sky.m_unityProcedural[ 1 ] = GetMaterialFloat( floats, "_SunSizeConvergence", sky.m_unityProcedural[ 1 ] );
        sky.m_unityProcedural[ 2 ] = GetMaterialFloat( floats, "_AtmosphereThickness", sky.m_unityProcedural[ 2 ] );
        sky.m_unityProcedural[ 3 ] = GetMaterialFloat( floats, "_Exposure", sky.m_unityProcedural[ 3 ] );
        sky.m_unityProcedural[ 4 ] = GetMaterialFloat( floats, "_SunDisk", sky.m_unityProcedural[ 4 ] );
        GetMaterialColour( colours, "_SkyTint", sky.m_unitySkyTint, sky.m_unitySkyTint );
        GetMaterialColour( colours, "_GroundColor", sky.m_unityGroundColour, sky.m_unityGroundColour );
        m_project.Approximate( subject, "the procedural skybox " + name + " becomes the kind unityProcedural: the runtime draws it with the scattering model of the shader; the default values of the properties of a material without them (sun size 0.04, convergence 5, thickness 1, exposure 1.3, sun disk 2, sky tint 0.5, ground colour 0.369 0.349 0.341) are not measured" );
    }
    else
    if ( ShaderSkyboxCubemap == shaderId || ShaderSkyboxPanoramic == shaderId )
    {
        const bool panoramic = ShaderSkyboxPanoramic == shaderId;
        TTextureMap::const_iterator texture = textures.find( panoramic ? "_MainTex" : "_Tex" );
        if ( texture == textures.end() )
        {
            m_project.Warn( subject, "the skybox " + name + " has no texture in the package: the scene has no sky" );
            return;
        }
        if ( panoramic && ( 1 != (Int32) GetMaterialFloat( floats, "_Mapping", 1.0f ) || 0 != (Int32) GetMaterialFloat( floats, "_ImageType", 0.0f ) ) )
        {
            m_project.Warn( subject, "the panoramic skybox " + name + " does not use a 360 degree latitude-longitude mapping: the scene has no sky" );
            return;
        }
        environment.skyKind = "equirect";
        environment.skyTexture = FindOrAddSkyTexture( m_project, (*texture).second, TEXTUREUSAGE_HDR, "sky" );
        sky.m_textureRotation = GetMaterialFloat( floats, "_Rotation", 0.0f ) * degreesToRadians;
        // the shader multiplies the texture by the tint, twice the neutral grey 0.5 of the picker, and by the exposure
        const Float32 grey[ 3 ] = { 0.5f, 0.5f, 0.5f };
        Float32 tint[ 3 ];
        GetMaterialColour( colours, "_Tint", grey, tint );
        Float32 tintFactor = 0.0f;
        for ( UInt32 c=0; c<3; ++c )
            tintFactor += CUnityMaterialReader::SrgbToLinear( tint[ c ] ) / 3.0f;
        sky.m_textureIntensity = exposure * tintFactor * powf( 2.0f, 2.2f );
        if ( fabsf( tint[ 0 ] - tint[ 1 ] ) > 0.01f || fabsf( tint[ 0 ] - tint[ 2 ] ) > 0.01f )
            m_project.Approximate( subject, "the colour of the tint of the skybox " + name + " is replaced by its mean: the sky texture has one intensity" );
        m_project.Approximate( subject, "the skybox " + name + " becomes an equirectangular sky: the cubemap asset is read as the latitude-longitude picture it was made from, and the factor of the tint (twice the linear tint of a linear colour space) is not measured" );
    }
    else
    if ( ShaderSkybox6Sided == shaderId )
    {
        m_project.Skip( subject, "the 6 sided skybox " + name + " needs a cube assembled from its six pictures: the scene has no sky" );
    }
    else
    {
        m_project.Skip( subject, "the skybox " + name + " has a shader that is not one of the built-in skyboxes: the scene has no sky" );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityRenderSettingsReader::ConvertAmbient( const CORE::CDataNode& renderSettings )
{GUCEF_TRACE;

    CAssetEnvironment& environment = m_project.GetScene().m_environment;
    const Int32 mode = CUnityYamlReader::GetInt32( renderSettings, "m_AmbientMode", 0 );
    Float32 skyColour[ 3 ];
    Float32 equatorColour[ 3 ];
    Float32 groundColour[ 3 ];
    ReadColour( renderSettings, "m_AmbientSkyColor", 0.2f, skyColour );
    ReadColour( renderSettings, "m_AmbientEquatorColor", 0.2f, equatorColour );
    ReadColour( renderSettings, "m_AmbientGroundColor", 0.2f, groundColour );
    switch ( mode )
    {
        case 0:
        {
            // the sky lights the scene; the intensity multiplier of the settings applies to this mode only
            if ( environment.skyKind.IsNULLOrEmpty() )
                break;
            environment.sky.m_ambientFromSky = true;
            const Float32 intensity = CUnityYamlReader::GetFloat( renderSettings, "m_AmbientIntensity", 1.0f );
            if ( fabsf( intensity - 1.0f ) > 1.0e-6f )
            {
                environment.sky.m_skyLightIntensity = intensity;
                m_project.Approximate( "RenderSettings", "the ambient intensity " + CORE::FloatToString( intensity ) + " scales the sky light, which has one factor for the diffuse and the reflected light: the reflections of the sky are scaled with it" );
            }
            break;
        }
        case 1:
            environment.hasAmbient = true;
            for ( UInt32 c=0; c<3; ++c )
                environment.ambientColour[ c ] = ( skyColour[ c ] + equatorColour[ c ] + groundColour[ c ] ) / 3.0f;
            m_project.Approximate( "RenderSettings", "the gradient ambient light (sky, equator and ground colour) becomes the mean of the three colours: the intermediate has one ambient colour" );
            break;
        case 3:
            environment.hasAmbient = true;
            for ( UInt32 c=0; c<3; ++c )
                environment.ambientColour[ c ] = skyColour[ c ];
            break;
        case 4:
            m_project.Approximate( "RenderSettings", "the custom ambient light is a probe that the render settings do not hold: the baked ambient probe of the lighting data is used when the scene has one" );
            break;
        default:
            m_project.Warn( "RenderSettings", "the ambient mode " + CORE::Int32ToString( mode ) + " is not known: the scene has no ambient light" );
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityRenderSettingsReader::ConvertReflection( const CORE::CDataNode& renderSettings )
{GUCEF_TRACE;

    if ( 1 != CUnityYamlReader::GetInt32( renderSettings, "m_DefaultReflectionMode", 0 ) )
        return;
    const CUnityReference cube = CUnityReference::Get( renderSettings, "m_CustomReflection" );
    CORE::CString path;
    if ( cube.IsNull() || cube.IsBuiltin() || !m_project.ResolveGuid( cube.guid, path ) )
    {
        if ( !cube.IsNull() )
            m_project.Warn( "RenderSettings", "the custom reflection cube is not in the package: the reflections come from the sky" );
        return;
    }
    m_project.AddReference( CAssetReference::KindDependsOn, path, cube.guid );
    CAssetEnvironment& environment = m_project.GetScene().m_environment;
    environment.sky.m_skyLightCubemap = FindOrAddSkyTexture( m_project, path, TEXTUREUSAGE_HDR, "skyLight" );
    m_project.Approximate( "RenderSettings", "the custom reflection cube is read as the latitude-longitude picture it was made from, and is the cube of the sky light" );
}

/*-------------------------------------------------------------------------*/

void
CUnityRenderSettingsReader::ConvertSun( const CORE::CDataNode& renderSettings, const TObjectNodeMap& objectNodes )
{GUCEF_TRACE;

    CAssetScene& scene = m_project.GetScene();
    CAssetEnvironment& environment = scene.m_environment;
    if ( environment.sunNode >= 0 )
        return;
    const CUnityReference sun = CUnityReference::Get( renderSettings, "m_Sun" );
    if ( !sun.IsNull() )
    {
        TObjectNodeMap::const_iterator found = objectNodes.find( sun.fileId );
        if ( found != objectNodes.end() && (*found).second >= 0 && (size_t) (*found).second < scene.m_nodes.size() )
        {
            const CAssetNode& node = scene.m_nodes[ (*found).second ];
            if ( node.light >= 0 && LIGHTTYPE_DIRECTIONAL == scene.m_lights[ node.light ].type )
            {
                environment.sunNode = (*found).second;
                return;
            }
            m_project.Warn( "RenderSettings", "the sun source " + node.name + " is no directional light: it is not the sun" );
        }
        else
        {
            m_project.Warn( "RenderSettings", "the sun source of the render settings is not an object of the scene" );
        }
    }

    // without a source Unity takes the brightest directional light; only a scene with a sky needs a sun
    if ( environment.skyKind.IsNULLOrEmpty() )
        return;
    Int32 best = -1;
    Float32 bestIntensity = 0.0f;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        const Int32 light = scene.m_nodes[ n ].light;
        if ( light >= 0 && LIGHTTYPE_DIRECTIONAL == scene.m_lights[ light ].type && ( best < 0 || scene.m_lights[ light ].intensity > bestIntensity ) )
        {
            best = (Int32) n;
            bestIntensity = scene.m_lights[ light ].intensity;
        }
    }
    if ( best >= 0 )
    {
        environment.sunNode = best;
        m_project.Info( "RenderSettings", "the render settings name no sun source: the brightest directional light, " + scene.m_nodes[ best ].name + ", is the sun of the sky" );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
