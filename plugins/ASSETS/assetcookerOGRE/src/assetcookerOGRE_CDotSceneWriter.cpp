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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#include "assetcookerOGRECOMMON_CCookedAssetNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H ? */

#ifndef ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H
#include "AssetConverterLib_CNodeAnimationSampler.h"
#define ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H
#endif /* ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#include "assetcookerOGRE_CDotSceneWriter.h"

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
static const Float32 UnlimitedRange = 100000.0f;
static const Float32 DefaultCameraAspect = 1.777778f;
static const Float32 DefaultNearClip = 0.1f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
Number( Float32 value )
{GUCEF_TRACE;

    return ASSETCONVERTER::CCanonicalJson::FormatFloat32( value );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Attribute( const char* name, const CORE::CString& value )
{
    return CORE::CString( " " ) + name + "=\"" + CDotSceneWriter::Escape( value ) + "\"";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDotSceneWriter::CDotSceneWriter( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    : m_scene( scene )
    , m_report( report )
    , m_entities()
    , m_particles()
    , m_nodeProperties()
    , m_nodeChildXml()
    , m_sceneProperties()
    , m_animationPrefixes()
    , m_cameras()
    , m_isPreview( false )
    , m_excluded()
    , m_sceneExcluded()
    , m_drawnInBatch()
    , m_batchNodes()
    , m_hasEnvironment( false )
    , m_environment()
    , m_skyTextureName()
    , m_lights()
    , m_lightProfiles()
    , m_decals()
    , m_referencedMeshes( false )
    , m_resourcePath()
    , m_notMeshAssets()
    , m_writingScene( false )
    , m_materialNames()
    , m_prefab( GUCEF_NULL )
    , m_text()
    , m_references()
    , m_names()
    , m_usedNames()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::SetEntity( UInt32 node, const CORE::CString& meshName, bool skinned )
{GUCEF_TRACE;

    SEntity entity;
    entity.mesh = meshName;
    entity.skinned = skinned;
    m_entities[ node ] = entity;
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::SetEntityProperty( UInt32 node, const CORE::CString& name, const CORE::CString& value )
{GUCEF_TRACE;

    TEntityMap::iterator entity = m_entities.find( node );
    if ( entity != m_entities.end() )
        (*entity).second.properties.push_back( "<property type=\"str\"" + Attribute( "name", name ) + Attribute( "data", value ) + " />" );
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::SetNodeProperty( UInt32 node, const CORE::CString& type, const CORE::CString& name, const CORE::CString& value )
{GUCEF_TRACE;

    m_nodeProperties[ node ].push_back( "<property" + Attribute( "type", type ) + Attribute( "name", name ) + Attribute( "data", value ) + " />" );
}

/*-------------------------------------------------------------------------*/

void CDotSceneWriter::Exclude( UInt32 node ) { m_excluded.insert( node ); }
void CDotSceneWriter::ExcludeFromScene( UInt32 node ) { m_sceneExcluded.insert( node ); }
void CDotSceneWriter::SetMaterialNames( const CORE::CString::StringVector& materialNames ) { m_materialNames = materialNames; }
const CORE::CString::StringVector& CDotSceneWriter::GetReferences( void ) const { return m_references; }
const CDotSceneWriter::TNameMap& CDotSceneWriter::GetNodeNames( void ) const { return m_names; }

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::SetEnvironment( const ASSETCONVERTER::CAssetEnvironment& environment, const CORE::CString& skyTextureName )
{GUCEF_TRACE;

    m_hasEnvironment = !environment.IsEmpty();
    m_environment = environment;
    m_skyTextureName = skyTextureName;
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::SetLights( const GUCEF::vector< ASSETCONVERTER::CAssetLight >& lights )
{GUCEF_TRACE;

    m_lights = lights;
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::SetLightProfile( UInt32 light, const CORE::CString& resourceName )
{GUCEF_TRACE;

    m_lightProfiles[ light ] = resourceName;
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::SetDecals( const ASSETCONVERTER::CAssetDecal::TDecalVector& decals )
{GUCEF_TRACE;

    m_decals = decals;
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::SetCameras( const GUCEF::vector< ASSETCONVERTER::CAssetCamera >& cameras )
{GUCEF_TRACE;

    m_cameras = cameras;
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::SetSceneProperty( const CORE::CString& type, const CORE::CString& name, const CORE::CString& value )
{GUCEF_TRACE;

    m_sceneProperties.push_back( "<property" + Attribute( "type", type ) + Attribute( "name", name ) + Attribute( "data", value ) + " />" );
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::SetNodeChildXml( UInt32 node, const CORE::CString& xml )
{GUCEF_TRACE;

    m_nodeChildXml[ node ] += xml;
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::SetAnimationPrefix( UInt32 clip, const CORE::CString& prefix )
{GUCEF_TRACE;

    m_animationPrefixes[ clip ] = prefix;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDotSceneWriter::GetAnimationName( UInt32 clip, const CORE::CString& nodeName ) const
{GUCEF_TRACE;

    GUCEF::map< UInt32, CORE::CString >::const_iterator prefix = m_animationPrefixes.find( clip );
    return MakeAnimationName( prefix == m_animationPrefixes.end() ? CORE::CString::Empty : (*prefix).second, m_scene.m_animations[ clip ], clip, nodeName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDotSceneWriter::MakeAnimationName( const CORE::CString& prefix, const ASSETCONVERTER::CAssetAnimation& clip, UInt32 clipIndex, const CORE::CString& nodeName )
{GUCEF_TRACE;

    const CORE::CString clipName = clip.name.IsNULLOrEmpty() ? "clip" + CORE::UInt32ToString( clipIndex ) : clip.name;
    return ( prefix.IsNULLOrEmpty() ? CORE::CString::Empty : prefix + "/" ) + clipName + "/" + nodeName;
}

/*-------------------------------------------------------------------------*/

const CDotSceneWriter::TNameMap&
CDotSceneWriter::PreviewNodeNames( const TUInt32Vector& roots, const ASSETCONVERTER::CAssetPrefab* prefab, Int32 spaceRoot )
{GUCEF_TRACE;

    m_isPreview = true;
    Write( roots, prefab, spaceRoot );
    m_isPreview = false;
    return m_names;
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::SetReferencedMeshes( const CORE::CString& resourcePath, const CORE::CString::StringVector& notMeshAssets )
{GUCEF_TRACE;

    m_referencedMeshes = true;
    m_resourcePath = resourcePath;
    m_notMeshAssets = notMeshAssets;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDotSceneWriter::GetReferencedMeshAsset( UInt32 node ) const
{GUCEF_TRACE;

    if ( !m_referencedMeshes || node >= m_scene.m_nodes.size() )
        return CORE::CString::Empty;
    const ASSETCONVERTER::CAssetNode& source = m_scene.m_nodes[ node ];
    if ( source.prefabInstance.IsNULLOrEmpty() || source.mesh >= 0 || m_entities.find( node ) != m_entities.end() )
        return CORE::CString::Empty;
    for ( size_t i=0; i<m_notMeshAssets.size(); ++i )
        if ( m_notMeshAssets[ i ] == source.prefabInstance )
            return CORE::CString::Empty;
    return source.prefabInstance;
}

/*-------------------------------------------------------------------------*/

bool
CDotSceneWriter::IsLeftOutOfScene( UInt32 node ) const
{GUCEF_TRACE;

    return m_excluded.find( node ) != m_excluded.end() || m_sceneExcluded.find( node ) != m_sceneExcluded.end();
}

/*-------------------------------------------------------------------------*/

bool
CDotSceneWriter::GetPlainEntity( UInt32 node, CORE::CString& mesh ) const
{GUCEF_TRACE;

    mesh.Clear();
    if ( m_nodeProperties.find( node ) != m_nodeProperties.end() )
        return false;
    TEntityMap::const_iterator entity = m_entities.find( node );
    if ( entity == m_entities.end() )
    {
        const CORE::CString asset = GetReferencedMeshAsset( node );
        if ( !asset.IsNULLOrEmpty() )
            mesh = OGRECOMMON::CCookedAssetNames::MeshOf( m_resourcePath, asset, CORE::CString::Empty );
    }
    else
    if ( !(*entity).second.skinned && (*entity).second.properties.empty() )
        mesh = (*entity).second.mesh;
    return !mesh.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::SetDrawnInBatch( UInt32 node )
{GUCEF_TRACE;

    m_drawnInBatch.insert( node );
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::AddBatchNode( UInt32 parent, const CORE::CString& name, const CORE::CString& file, UInt32 batch )
{GUCEF_TRACE;

    CORE::CString::StringVector& lines = m_batchNodes[ parent ];
    lines.push_back( "<node" + Attribute( "name", name ) + ">" );
    lines.push_back( "    <userData>" );
    lines.push_back( "        <property type=\"str\" name=\"instanceBatchFile\"" + Attribute( "data", file ) + " />" );
    lines.push_back( "        <property type=\"int\" name=\"instanceBatch\"" + Attribute( "data", CORE::UInt32ToString( batch ) ) + " />" );
    lines.push_back( "        <property type=\"bool\" name=\"instanceBatchStatic\" data=\"true\" />" );
    lines.push_back( "    </userData>" );
    lines.push_back( "</node>" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDotSceneWriter::GetEntityFlags( UInt32 node ) const
{GUCEF_TRACE;

    const CORE::CDataNode& extras = m_scene.m_nodes[ node ].extras;
    CORE::CString flags;
    if ( extras.IsAttribute( "castShadows" ) )
        flags += Attribute( "castShadows", extras.GetAttributeValue( "castShadows" ).AsBool( true ) ? "true" : "false" );
    if ( extras.IsAttribute( "visible" ) )
        flags += Attribute( "visible", extras.GetAttributeValue( "visible" ).AsBool( true ) ? "true" : "false" );
    return flags;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDotSceneWriter::Escape( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CString result;
    const char* c = text.C_String();
    for ( ; GUCEF_NULL != c && '\0' != *c; ++c )
    {
        switch ( *c )
        {
            case '&' : result += "&amp;"; break;
            case '<' : result += "&lt;"; break;
            case '>' : result += "&gt;"; break;
            case '"' : result += "&quot;"; break;
            case '\'' : result += "&apos;"; break;
            default :
                if ( (unsigned char) *c >= 32 )
                    result += *c;
                break;
        }
    }
    return result;
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::Line( UInt32 depth, const CORE::CString& text )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<depth; ++i )
        m_text.Append( "    ", 4 );
    if ( !text.IsNULLOrEmpty() )
        m_text.Append( text.C_String(), text.ByteSize() - 1 );
    m_text.Append( "\n", 1 );
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::AddReference( const CORE::CString& meshName )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_references.size(); ++i )
        if ( m_references[ i ] == meshName )
            return;
    m_references.push_back( meshName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDotSceneWriter::GetName( UInt32 node )
{GUCEF_TRACE;

    TNameMap::const_iterator known = m_names.find( node );
    if ( known != m_names.end() )
        return (*known).second;
    const CORE::CString base = m_scene.m_nodes[ node ].name.IsNULLOrEmpty() ? "node" + CORE::UInt32ToString( node ) : m_scene.m_nodes[ node ].name;
    const CORE::CString name = OGRECOMMON::COutputNames::MakeUnique( base, CORE::CString::Empty, m_usedNames );
    m_names[ node ] = name;
    return name;
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::WriteTransform( const MATH::TFloat32Transform3D& transform, UInt32 depth, bool always )
{GUCEF_TRACE;

    if ( always || transform.position != MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f ) )
        Line( depth, "<position x=\"" + Number( transform.position.x ) + "\" y=\"" + Number( transform.position.y ) + "\" z=\"" + Number( transform.position.z ) + "\" />" );
    if ( always || transform.rotation != MATH::TFloat32Quaternion() )
        Line( depth, "<rotation qx=\"" + Number( transform.rotation.x ) + "\" qy=\"" + Number( transform.rotation.y ) + "\" qz=\"" + Number( transform.rotation.z ) + "\" qw=\"" + Number( transform.rotation.w ) + "\" />" );
    if ( always || transform.scale != MATH::TFloat32Vector3D( 1.0f, 1.0f, 1.0f ) )
        Line( depth, "<scale x=\"" + Number( transform.scale.x ) + "\" y=\"" + Number( transform.scale.y ) + "\" z=\"" + Number( transform.scale.z ) + "\" />" );
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::WriteLight( UInt32 node, UInt32 depth )
{GUCEF_TRACE;

    const Int32 index = m_scene.m_nodes[ node ].light;
    if ( index < 0 || (size_t) index >= m_scene.m_lights.size() )
        return;
    const ASSETCONVERTER::CAssetLight& light = m_lights.size() == m_scene.m_lights.size() ? m_lights[ index ] : m_scene.m_lights[ index ];
    const char* type = "point";
    if ( ASSETCONVERTER::LIGHTTYPE_DIRECTIONAL == light.type )
        type = "directional";
    else
    if ( ASSETCONVERTER::LIGHTTYPE_SPOT == light.type )
        type = "spot";
    else
    if ( ASSETCONVERTER::LIGHTTYPE_RECT == light.type )
        type = "rect";

    // the lighting units of the environment: physical lights are candela and lux, relative ones are multiplied by pi (see the class description)
    const bool physical = m_hasEnvironment && m_environment.lightingUnits.Equals( "physical", false );
    const bool relative = m_hasEnvironment && m_environment.lightingUnits.Equals( "relative", false );
    const Float32 power = relative ? light.intensity * MATH::CTMathConstants< Float32 >::Pi() : light.intensity;
    const char* constantAttenuation = physical || relative ? "0.0001" : "1";
    Line( depth, "<light" + Attribute( "name", GetName( node ) ) + Attribute( "type", type ) + Attribute( "powerScale", Number( power ) ) + ">" );
    const CORE::CString colour = "r=\"" + Number( light.colour[ 0 ] ) + "\" g=\"" + Number( light.colour[ 1 ] ) + "\" b=\"" + Number( light.colour[ 2 ] ) + "\"";
    Line( depth+1, "<colourDiffuse " + colour + " />" );
    Line( depth+1, "<colourSpecular " + colour + " />" );
    if ( ASSETCONVERTER::LIGHTTYPE_DIRECTIONAL != light.type )
    {
        const Float32 range = light.range > 0.0f ? light.range : UnlimitedRange;
        Line( depth+1, "<lightAttenuation range=\"" + Number( range ) + "\" constant=\"" + constantAttenuation + "\" linear=\"0\" quadratic=\"1\" />" );
    }
    if ( ASSETCONVERTER::LIGHTTYPE_SPOT == light.type )
        Line( depth+1, "<lightRange inner=\"" + Number( 2.0f * light.innerConeAngle ) + "\" outer=\"" + Number( 2.0f * light.outerConeAngle ) + "\" falloff=\"1\" />" );
    if ( ASSETCONVERTER::LIGHTTYPE_RECT == light.type )
        Line( depth+1, "<lightSourceSize width=\"" + Number( light.sourceWidth ) + "\" height=\"" + Number( light.sourceHeight ) + "\" />" );
    GUCEF::map< UInt32, CORE::CString >::const_iterator profile = m_lightProfiles.find( (UInt32) index );
    if ( profile != m_lightProfiles.end() && !(*profile).second.IsNULLOrEmpty() )
    {
        Line( depth+1, "<userData>" );
        Line( depth+2, "<property type=\"str\" name=\"lightProfile\"" + Attribute( "data", (*profile).second ) + " />" );
        Line( depth+1, "</userData>" );
        AddReference( (*profile).second );
    }
    Line( depth, "</light>" );
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::WriteCamera( UInt32 node, UInt32 depth )
{GUCEF_TRACE;

    const Int32 index = m_scene.m_nodes[ node ].camera;
    if ( index < 0 || (size_t) index >= m_scene.m_cameras.size() )
        return;
    const ASSETCONVERTER::CAssetCamera& camera = m_cameras.size() == m_scene.m_cameras.size() ? m_cameras[ index ] : m_scene.m_cameras[ index ];
    const bool orthographic = ASSETCONVERTER::CAssetCamera::PROJECTION_ORTHOGRAPHIC == camera.projection;
    const Float32 aspect = camera.constrainAspectRatio && camera.aspectRatio > 0.0f ? camera.aspectRatio : DefaultCameraAspect;
    Line( depth, "<camera" + Attribute( "name", GetName( node ) ) + Attribute( "projectionType", orthographic ? "orthographic" : "perspective" ) +
                 Attribute( "aspectRatio", Number( aspect ) ) + Attribute( "fov", Number( camera.GetVerticalFov( aspect ) ) ) + ">" );
    Line( depth+1, "<clipping" + Attribute( "near", Number( camera.nearClip > 0.0f ? camera.nearClip : DefaultNearClip ) ) +
                   Attribute( "far", Number( camera.farClip > 0.0f ? camera.farClip : UnlimitedRange ) ) + " />" );
    Line( depth+1, "<userData>" );
    Line( depth+2, "<property type=\"float\" name=\"horizontalFov\"" + Attribute( "data", Number( camera.horizontalFov ) ) + " />" );
    Line( depth+2, "<property type=\"bool\" name=\"constrainAspectRatio\" data=\"" + CORE::CString( camera.constrainAspectRatio ? "true" : "false" ) + "\" />" );
    if ( orthographic )
        Line( depth+2, "<property type=\"float\" name=\"orthoWidth\"" + Attribute( "data", Number( camera.orthoWidth ) ) + " />" );
    if ( camera.focalLength > 0.0f )
        Line( depth+2, "<property type=\"float\" name=\"focalLength\"" + Attribute( "data", Number( camera.focalLength ) ) + " />" );
    if ( camera.sensorWidth > 0.0f )
        Line( depth+2, "<property type=\"float\" name=\"sensorWidth\"" + Attribute( "data", Number( camera.sensorWidth ) ) + " />" );
    if ( camera.sensorHeight > 0.0f )
        Line( depth+2, "<property type=\"float\" name=\"sensorHeight\"" + Attribute( "data", Number( camera.sensorHeight ) ) + " />" );
    if ( camera.aperture > 0.0f )
        Line( depth+2, "<property type=\"float\" name=\"aperture\"" + Attribute( "data", Number( camera.aperture ) ) + " />" );
    if ( camera.focusDistance > 0.0f )
        Line( depth+2, "<property type=\"float\" name=\"focusDistance\"" + Attribute( "data", Number( camera.focusDistance ) ) + " />" );
    if ( !camera.name.IsNULLOrEmpty() )
        Line( depth+2, "<property type=\"str\" name=\"cameraName\"" + Attribute( "data", camera.name ) + " />" );
    Line( depth+1, "</userData>" );
    Line( depth, "</camera>" );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::WriteEnvironment( UInt32 depth, CORE::CString::StringVector& userData )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetEnvironment& env = m_environment;
    const bool fog = ASSETCONVERTER::CAssetEnvironment::FOGMODE_NONE != env.fogMode;
    Line( depth, "<environment>" );
    if ( fog )
    {
        const char* mode = "linear";
        if ( ASSETCONVERTER::CAssetEnvironment::FOGMODE_EXP == env.fogMode )
            mode = "exp";
        else
        if ( ASSETCONVERTER::CAssetEnvironment::FOGMODE_EXP2 == env.fogMode )
            mode = "exp2";
        Line( depth+1, "<fog" + Attribute( "mode", mode ) + Attribute( "density", Number( env.fogDensity ) ) +
                       Attribute( "start", Number( env.fogStart ) ) + Attribute( "end", Number( env.fogEnd ) ) + ">" );
        Line( depth+2, "<colour r=\"" + Number( MATH::Clamp01( env.fogColour[ 0 ] ) ) + "\" g=\"" + Number( MATH::Clamp01( env.fogColour[ 1 ] ) ) + "\" b=\"" + Number( MATH::Clamp01( env.fogColour[ 2 ] ) ) + "\" />" );
        Line( depth+1, "</fog>" );
    }
    if ( env.hasAmbient )
        Line( depth+1, "<colourAmbient r=\"" + Number( MATH::Clamp01( env.ambientColour[ 0 ] ) ) + "\" g=\"" + Number( MATH::Clamp01( env.ambientColour[ 1 ] ) ) + "\" b=\"" + Number( MATH::Clamp01( env.ambientColour[ 2 ] ) ) + "\" />" );
    if ( env.hasBackground )
        Line( depth+1, "<colourBackground r=\"" + Number( MATH::Clamp01( env.backgroundColour[ 0 ] ) ) + "\" g=\"" + Number( MATH::Clamp01( env.backgroundColour[ 1 ] ) ) + "\" b=\"" + Number( MATH::Clamp01( env.backgroundColour[ 2 ] ) ) + "\" />" );
    Line( depth, "</environment>" );

    // what the element cannot hold: the height fog, the sky and the sun
    CORE::CString::StringVector& lines = userData;
    if ( fog )
    {
        lines.push_back( "<property type=\"float\" name=\"fogHeight\"" + Attribute( "data", Number( env.fogHeight ) ) + " />" );
        lines.push_back( "<property type=\"float\" name=\"fogHeightFalloff\"" + Attribute( "data", Number( env.fogHeightFalloff ) ) + " />" );
        lines.push_back( "<property type=\"float\" name=\"fogMaxOpacity\"" + Attribute( "data", Number( env.fogMaxOpacity ) ) + " />" );
    }
    if ( !env.skyKind.IsNULLOrEmpty() )
        lines.push_back( "<property type=\"str\" name=\"skyKind\"" + Attribute( "data", env.skyKind ) + " />" );
    if ( !m_skyTextureName.IsNULLOrEmpty() )
        lines.push_back( "<property type=\"str\" name=\"skyTexture\"" + Attribute( "data", m_skyTextureName ) + " />" );
    if ( env.sunNode >= 0 )
    {
        TNameMap::const_iterator sun = m_names.find( (UInt32) env.sunNode );
        if ( sun != m_names.end() )
            lines.push_back( "<property type=\"str\" name=\"sunNode\"" + Attribute( "data", (*sun).second ) + " />" );
    }
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::WriteSceneUserData( UInt32 depth, const CORE::CString::StringVector& environmentLines )
{GUCEF_TRACE;

    CORE::CString::StringVector lines( environmentLines );
    lines.insert( lines.end(), m_sceneProperties.begin(), m_sceneProperties.end() );
    if ( lines.empty() )
        return;
    Line( depth, "<userData>" );
    for ( size_t i=0; i<lines.size(); ++i )
        Line( depth+1, lines[ i ] );
    Line( depth, "</userData>" );
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::SetParticleSystem( UInt32 node, const CORE::CString& templateName, Float32 prewarm, Float32 startDelay, bool playOnAwake )
{GUCEF_TRACE;

    SParticles particles;
    particles.templateName = templateName;
    particles.prewarm = prewarm;
    particles.startDelay = startDelay;
    particles.playOnAwake = playOnAwake;
    m_particles[ node ] = particles;
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::WriteParticleSystem( UInt32 node, UInt32 depth )
{GUCEF_TRACE;

    TParticleMap::const_iterator particles = m_particles.find( node );
    if ( particles == m_particles.end() )
        return;
    Line( depth, "<particleSystem" + Attribute( "name", GetName( node ) ) + Attribute( "template", (*particles).second.templateName ) + " />" );
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::GetDecalProperties( UInt32 node, CORE::CString::StringVector& lines ) const
{GUCEF_TRACE;

    const Int32 index = m_scene.m_nodes[ node ].decal;
    if ( index < 0 || (size_t) index >= m_decals.size() )
        return;
    const ASSETCONVERTER::CAssetDecal& decal = m_decals[ (size_t) index ];
    if ( decal.material < 0 || (size_t) decal.material >= m_materialNames.size() )
    {
        m_report.AddWarning( SourceName, m_scene.m_nodes[ node ].name, "the decal has no material: the node is written without decal user data" );
        return;
    }
    lines.push_back( "<property type=\"str\" name=\"decalMaterial\"" + Attribute( "data", m_materialNames[ (size_t) decal.material ] ) + " />" );
    lines.push_back( "<property type=\"str\" name=\"decalSize\"" + Attribute( "data", Number( decal.size[ 0 ] ) + " " + Number( decal.size[ 1 ] ) + " " + Number( decal.size[ 2 ] ) ) + " />" );
    lines.push_back( "<property type=\"str\" name=\"decalOffset\"" + Attribute( "data", Number( decal.offset[ 0 ] ) + " " + Number( decal.offset[ 1 ] ) + " " + Number( decal.offset[ 2 ] ) ) + " />" );
    lines.push_back( "<property type=\"str\" name=\"decalUv\"" + Attribute( "data", Number( decal.uvScale[ 0 ] ) + " " + Number( decal.uvScale[ 1 ] ) + " " +
                                                                    Number( decal.uvOffset[ 0 ] ) + " " + Number( decal.uvOffset[ 1 ] ) ) + " />" );
    lines.push_back( "<property type=\"int\" name=\"decalSortOrder\"" + Attribute( "data", CORE::Int32ToString( decal.sortOrder ) ) + " />" );
    lines.push_back( "<property type=\"float\" name=\"decalOpacity\"" + Attribute( "data", Number( decal.opacity ) ) + " />" );
    lines.push_back( "<property type=\"str\" name=\"decalFade\"" + Attribute( "data", Number( decal.fadeScreenSize ) + " " + Number( decal.fadeStartDelay ) + " " + Number( decal.fadeDuration ) + " " +
                                                                    Number( decal.drawDistance ) + " " + Number( decal.fadeScale ) ) + " />" );
    lines.push_back( "<property type=\"str\" name=\"decalAngleFade\"" + Attribute( "data", Number( decal.startAngleFade ) + " " + Number( decal.endAngleFade ) ) + " />" );
    lines.push_back( "<property type=\"int\" name=\"decalAffects\"" + Attribute( "data", CORE::UInt32ToString( decal.affects ) ) + " />" );
    lines.push_back( "<property type=\"int\" name=\"decalLayerMask\"" + Attribute( "data", CORE::UInt32ToString( decal.layerMask ) ) + " />" );
    lines.push_back( "<property type=\"bool\" name=\"decalAffectsTransparency\" data=\"" + CORE::CString( decal.affectsTransparency ? "true" : "false" ) + "\" />" );
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::WriteUserData( UInt32 node, UInt32 depth )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetNode& source = m_scene.m_nodes[ node ];
    CORE::CString::StringVector lines;
    CORE::CString instance = source.prefabInstance;
    if ( instance.IsNULLOrEmpty() && GUCEF_NULL != m_prefab )
        for ( size_t i=0; i<m_prefab->instances.size() && instance.IsNULLOrEmpty(); ++i )
            if ( m_prefab->instances[ i ].node == node )
                instance = m_prefab->instances[ i ].sourcePrefab;
    if ( !instance.IsNULLOrEmpty() )
        lines.push_back( "<property type=\"str\" name=\"prefabInstance\"" + Attribute( "data", instance ) + " />" );
    const CORE::CString referenced = GetReferencedMeshAsset( node );
    if ( !referenced.IsNULLOrEmpty() )
    {
        const CORE::CString scene = OGRECOMMON::CCookedAssetNames::SceneOf( m_resourcePath, referenced );
        if ( !scene.IsNULLOrEmpty() )
            lines.push_back( "<property type=\"str\" name=\"prefabScene\"" + Attribute( "data", scene ) + " />" );
    }
    TParticleMap::const_iterator particles = m_particles.find( node );
    if ( particles != m_particles.end() )
    {
        if ( (*particles).second.prewarm > 0.0f )
            lines.push_back( "<property type=\"float\" name=\"particlePrewarm\"" + Attribute( "data", Number( (*particles).second.prewarm ) ) + " />" );
        if ( (*particles).second.startDelay > 0.0f )
            lines.push_back( "<property type=\"float\" name=\"particleStartDelay\"" + Attribute( "data", Number( (*particles).second.startDelay ) ) + " />" );
        if ( !(*particles).second.playOnAwake )
            lines.push_back( "<property type=\"bool\" name=\"particlePlayOnAwake\" data=\"false\" />" );
    }
    CORE::CDataNode::TAttributeMap::const_iterator a = source.extras.AttributeBegin();
    while ( a != source.extras.AttributeEnd() )
    {
        const CORE::CVariant& value = (*a).second;
        const char* type = "str";
        if ( value.IsBoolean() )
            type = "bool";
        else
        if ( value.IsInteger() )
            type = "int";
        else
        if ( value.IsNumber() )
            type = "float";
        const CORE::CString data = value.IsBoolean() ? CORE::CString( value.AsBool() ? "true" : "false" ) : ( value.IsFloat() ? Number( value.AsFloat32() ) : value.AsString() );
        lines.push_back( "<property" + Attribute( "type", type ) + Attribute( "name", (*a).first ) + Attribute( "data", data ) + " />" );
        ++a;
    }
    GetDecalProperties( node, lines );
    GUCEF::map< UInt32, CORE::CString::StringVector >::const_iterator properties = m_nodeProperties.find( node );
    if ( properties != m_nodeProperties.end() )
        lines.insert( lines.end(), (*properties).second.begin(), (*properties).second.end() );
    if ( lines.empty() )
        return;
    Line( depth, "<userData>" );
    for ( size_t i=0; i<lines.size(); ++i )
        Line( depth+1, lines[ i ] );
    Line( depth, "</userData>" );
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::WriteAnimations( UInt32 node, UInt32 depth )
{GUCEF_TRACE;

    if ( m_scene.IsJoint( node ) )
        return;
    CORE::CString::StringVector parts;
    const MATH::TFloat32Transform3D& rest = m_scene.m_nodes[ node ].transform;
    bool stepKeys = false;
    UInt32 curveKeys = 0;
    for ( size_t c=0; c<m_scene.m_animations.size(); ++c )
    {
        const ASSETCONVERTER::CAssetAnimation& clip = m_scene.m_animations[ c ];
        ASSETCONVERTER::CNodeAnimationSampler sampler( m_scene, clip, node );
        if ( !sampler.IsAnimated() )
            continue;
        stepKeys = stepKeys || sampler.HasStepKeys();
        if ( parts.empty() )
            Line( depth, "<animations>" );
        const Float32 length = clip.GetDuration() > 0.0f ? clip.GetDuration() : 0.0f;
        parts.push_back( clip.name );
        Line( depth+1, "<animation" + Attribute( "name", GetAnimationName( (UInt32) c, GetName( node ) ) ) + Attribute( "enable", "false" ) + Attribute( "loop", clip.loop ? "true" : "false" ) +
                       Attribute( "interpolationMode", "linear" ) + Attribute( "rotationInterpolationMode", "spherical" ) + Attribute( "length", Number( length ) ) + ">" );
        ASSETCONVERTER::CNodeAnimationSampler::TFloatVector times;
        sampler.GetKeyTimes( times );
        curveKeys += sampler.AddCurveTimes( times );
        for ( size_t k=0; k<times.size(); ++k )
        {
            Line( depth+2, "<keyframe time=\"" + Number( times[ k ] < 0.0f ? 0.0f : times[ k ] ) + "\">" );
            WriteTransform( ASSETCONVERTER::CSceneMath::GetOffset( rest, sampler.Sample( times[ k ] ) ), depth+3, true );
            Line( depth+2, "</keyframe>" );
        }
        Line( depth+1, "</animation>" );
    }
    if ( !parts.empty() )
        Line( depth, "</animations>" );
    if ( m_isPreview )
        return;
    if ( stepKeys )
        m_report.AddApproximation( SourceName, m_scene.m_nodes[ node ].name, "step keys of the node are played back linearly between their values" );
    if ( curveKeys > 0 )
        m_report.AddInfo( SourceName, m_scene.m_nodes[ node ].name, CORE::UInt32ToString( curveKeys ) + " key(s) added along the cubic splines of the node: Ogre plays keys linearly" );
}

/*-------------------------------------------------------------------------*/

void
CDotSceneWriter::WriteNode( UInt32 node, UInt32 depth )
{GUCEF_TRACE;

    if ( node >= m_scene.m_nodes.size() || m_excluded.find( node ) != m_excluded.end() )
        return;
    if ( m_writingScene && m_sceneExcluded.find( node ) != m_sceneExcluded.end() )
        return;
    const ASSETCONVERTER::CAssetNode& source = m_scene.m_nodes[ node ];
    const CORE::CString name = GetName( node );
    Line( depth, "<node" + Attribute( "name", name ) + ">" );
    WriteTransform( source.transform, depth+1, false );

    // an instance of the single mesh of another asset: the entity of that mesh
    SEntity referencedEntity;
    referencedEntity.skinned = false;
    const SEntity* shown = GUCEF_NULL;
    TEntityMap::const_iterator entity = m_entities.find( node );
    if ( entity != m_entities.end() && !(*entity).second.skinned )
    {
        shown = &(*entity).second;
    }
    else
    if ( entity == m_entities.end() )
    {
        const CORE::CString asset = GetReferencedMeshAsset( node );
        if ( !asset.IsNULLOrEmpty() )
        {
            referencedEntity.mesh = OGRECOMMON::CCookedAssetNames::MeshOf( m_resourcePath, asset, CORE::CString::Empty );
            if ( !referencedEntity.mesh.IsNULLOrEmpty() )
                shown = &referencedEntity;
        }
    }
    if ( m_writingScene && m_drawnInBatch.find( node ) != m_drawnInBatch.end() )
        shown = GUCEF_NULL;
    if ( GUCEF_NULL != shown )
    {
        // the material overrides of a prefab instance on this node
        CORE::CString::StringVector overrides;
        if ( GUCEF_NULL != m_prefab )
        {
            for ( size_t i=0; i<m_prefab->instances.size(); ++i )
            {
                if ( m_prefab->instances[ i ].node != node )
                    continue;
                CORE::CString::StringVector names;
                m_prefab->instances[ i ].overrides.GetValuesOfChildByName( "materials", names );
                for ( size_t n=0; n<names.size(); ++n )
                {
                    CORE::CString ogreName = names[ n ];
                    for ( size_t m=0; m<m_scene.m_materials.size() && m<m_materialNames.size(); ++m )
                        if ( m_scene.m_materials[ m ].m_name == names[ n ] )
                            ogreName = m_materialNames[ m ];
                    overrides.push_back( ogreName );
                }
            }
        }
        CORE::CString line = "<entity" + Attribute( "name", name ) + Attribute( "meshFile", shown->mesh ) + GetEntityFlags( node );
        bool single = !overrides.empty();
        for ( size_t i=1; i<overrides.size() && single; ++i )
            single = overrides[ i ] == overrides[ 0 ];
        if ( single )
            line += Attribute( "material", overrides[ 0 ] );
        CORE::CString::StringVector properties( shown->properties );
        if ( !overrides.empty() && !single )
        {
            CORE::CString list;
            for ( size_t i=0; i<overrides.size(); ++i )
                list += ( 0 == i ? "" : ";" ) + overrides[ i ];
            properties.insert( properties.begin(), "<property type=\"str\" name=\"materials\"" + Attribute( "data", list ) + " />" );
        }
        if ( properties.empty() )
        {
            Line( depth+1, line + " />" );
        }
        else
        {
            Line( depth+1, line + ">" );
            Line( depth+2, "<userData>" );
            for ( size_t i=0; i<properties.size(); ++i )
                Line( depth+3, properties[ i ] );
            Line( depth+2, "</userData>" );
            Line( depth+1, "</entity>" );
        }
        AddReference( shown->mesh );
    }
    WriteLight( node, depth+1 );
    WriteCamera( node, depth+1 );
    WriteParticleSystem( node, depth+1 );
    WriteUserData( node, depth+1 );
    WriteAnimations( node, depth+1 );
    for ( size_t c=0; c<source.children.size(); ++c )
        WriteNode( source.children[ c ], depth+1 );
    GUCEF::map< UInt32, CORE::CString >::const_iterator childXml = m_nodeChildXml.find( node );
    if ( childXml != m_nodeChildXml.end() )
    {
        const CORE::CString::StringVector lines = (*childXml).second.ParseElements( '\n', false );
        for ( size_t i=0; i<lines.size(); ++i )
            Line( depth+1, lines[ i ] );
    }
    GUCEF::map< UInt32, CORE::CString::StringVector >::const_iterator batchNodes = m_batchNodes.find( node );
    if ( m_writingScene && batchNodes != m_batchNodes.end() )
        for ( size_t i=0; i<(*batchNodes).second.size(); ++i )
            Line( depth+1, (*batchNodes).second[ i ] );
    Line( depth, "</node>" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDotSceneWriter::Write( const TUInt32Vector& roots, const ASSETCONVERTER::CAssetPrefab* prefab, Int32 spaceRoot )
{GUCEF_TRACE;

    m_prefab = prefab;
    m_text.Clear();
    m_text.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
    m_references.clear();
    m_names.clear();
    m_usedNames.clear();
    m_writingScene = spaceRoot < 0;

    Line( 0, "<scene formatVersion=\"1.1\">" );
    Line( 1, "<nodes>" );
    for ( size_t r=0; r<roots.size(); ++r )
        WriteNode( roots[ r ], 2 );

    // skinned meshes are drawn in the space of the scene: their entities hang below a node that undoes the space of the root
    MATH::TFloat32Matrix4D space;
    if ( spaceRoot >= 0 && (size_t) spaceRoot < m_scene.m_nodes.size() )
        space = ASSETCONVERTER::CSceneMath::Inverse( ASSETCONVERTER::CSceneMath::GetWorld( m_scene, m_scene.m_nodes[ spaceRoot ].parent ) );
    const MATH::TFloat32Transform3D spaceTransform = ASSETCONVERTER::CSceneMath::Decompose( space );
    TEntityMap::const_iterator e = m_entities.begin();
    while ( e != m_entities.end() )
    {
        TNameMap::const_iterator written = m_names.find( (*e).first );
        if ( (*e).second.skinned && written != m_names.end() )
        {
            const CORE::CString holder = OGRECOMMON::COutputNames::MakeUnique( (*written).second + ".skin", CORE::CString::Empty, m_usedNames );
            Line( 2, "<node" + Attribute( "name", holder ) + ">" );
            WriteTransform( spaceTransform, 3, false );
            const CORE::CString line = "<entity" + Attribute( "name", (*written).second ) + Attribute( "meshFile", (*e).second.mesh ) + GetEntityFlags( (*e).first );
            if ( (*e).second.properties.empty() )
            {
                Line( 3, line + " />" );
            }
            else
            {
                Line( 3, line + ">" );
                Line( 4, "<userData>" );
                for ( size_t i=0; i<(*e).second.properties.size(); ++i )
                    Line( 5, (*e).second.properties[ i ] );
                Line( 4, "</userData>" );
                Line( 3, "</entity>" );
            }
            Line( 2, "</node>" );
            AddReference( (*e).second.mesh );
        }
        ++e;
    }
    Line( 1, "</nodes>" );
    CORE::CString::StringVector sceneLines;
    if ( m_writingScene && m_hasEnvironment )
        WriteEnvironment( 1, sceneLines );
    if ( m_writingScene )
        WriteSceneUserData( 1, sceneLines );
    Line( 0, "</scene>" );
    m_prefab = GUCEF_NULL;
    m_writingScene = false;
    return CORE::CString( static_cast< const char* >( m_text.GetConstBufferPtr() ), m_text.GetDataSize() );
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
