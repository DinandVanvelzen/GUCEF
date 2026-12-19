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

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "assetcookerOGRE_CMaterialScriptWriter.h"
#include "assetcookerOGRE_CParticleScriptWriter.h"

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

/** The extensions the mapping carries itself (as values of the material or the texture references) */
static const char* const HandledExtensions[] = { "KHR_materials_emissive_strength", "KHR_texture_transform", "KHR_materials_unlit", "GUCEF_material_graph", GUCEF_NULL };

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
IsOne( Float32 value )
{
    return fabs( value - 1.0f ) < 1e-6f;
}

/*-------------------------------------------------------------------------*/

/**
 *  A linear value as a colour channel of a pass with the metal_roughness lighting stage: the programs of that stage
 *  take every pass colour for gamma encoded and raise it to 2.2 (Ogre::ColourValue::gammaToLinear()), the specular
 *  colour with the roughness and the metalness included
 */
static Float32
ForPassColour( Float32 linear )
{
    if ( linear <= 0.0f )
        return 0.0f;
    if ( IsOne( linear ) )
        return 1.0f;
    return (Float32) pow( (Float64) linear, 1.0 / 2.2 );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
AddressMode( IMAGE::TWrapMode mode )
{
    switch ( mode )
    {
        case IMAGE::WRAPMODE_CLAMP : return "clamp";
        case IMAGE::WRAPMODE_MIRROR : return "mirror";
        default : return "wrap";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CMaterialScriptWriter::SubsurfaceSplitSetting = "subsurfaceSplit";

/*-------------------------------------------------------------------------*/

CMaterialScriptWriter::CMaterialScriptWriter( const ASSETCONVERTER::CAssetScene& scene      ,
                                              CTextureCooker& textures                       ,
                                              const ASSETCONVERTER::CCookProfile& profile    ,
                                              ASSETCONVERTER::CConversionReport& report      )
    : m_scene( scene )
    , m_textures( textures )
    , m_profile( profile )
    , m_report( report )
    , m_text()
    , m_references()
    , m_graphFiles()
    , m_graphCook( GUCEF_NULL )
    , m_subsurfaceSplitAvailable( false )
    , m_materialCount( 0 )
    , m_skinning()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32 CMaterialScriptWriter::GetMaterialCount( void ) const { return m_materialCount; }
const CORE::CString& CMaterialScriptWriter::GetText( void ) const { return m_text; }
const CORE::CString::StringVector& CMaterialScriptWriter::GetReferences( void ) const { return m_references; }

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialScriptWriter::Quote( const CORE::CString& text )
{GUCEF_TRACE;

    return "\"" + text.ReplaceChar( '"', '_' ) + "\"";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialScriptWriter::FormatNumber( Float32 value )
{GUCEF_TRACE;

    return ASSETCONVERTER::CCanonicalJson::FormatFloat32( value );
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::Line( UInt32 depth, const CORE::CString& text )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<depth; ++i )
        m_text += "    ";
    m_text += text;
    m_text += "\n";
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::AddReference( const CORE::CString& textureName )
{GUCEF_TRACE;

    const CORE::CString path = m_textures.ToVfsPath( textureName );
    for ( size_t i=0; i<m_references.size(); ++i )
        if ( m_references[ i ] == path )
            return;
    m_references.push_back( path );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialScriptWriter::IsCubeReference( const ASSETCONVERTER::CAssetTextureReference& reference ) const
{GUCEF_TRACE;

    return reference.IsUsed() && reference.textureIndex >= 0 && (size_t) reference.textureIndex < m_scene.textures.size() &&
           m_scene.textures[ reference.textureIndex ].IsCube();
}

/*-------------------------------------------------------------------------*/

bool
CMaterialScriptWriter::CookTexture( const ASSETCONVERTER::CAssetTextureReference& reference, CORE::CString& name )
{GUCEF_TRACE;

    if ( !reference.IsUsed() || reference.textureIndex < 0 || (size_t) reference.textureIndex >= m_scene.textures.size() )
        return false;
    const ASSETCONVERTER::CAssetTexture& texture = m_scene.textures[ reference.textureIndex ];
    if ( !m_textures.Cook( texture, name, m_report ) )
        return false;
    if ( texture.IsCube() )
    {
        // the name is the base name of the cube: the files are its six faces
        CORE::CString::StringVector faces;
        CTextureCooker::GetCubeFaceNames( name, faces );
        for ( size_t f=0; f<faces.size(); ++f )
            AddReference( faces[ f ] );
        return true;
    }
    AddReference( name );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialScriptWriter::CookDerived( const ASSETCONVERTER::CAssetTexture& derived, CORE::CString& name )
{GUCEF_TRACE;

    if ( !m_textures.CookDerived( derived, name, m_report ) )
        return false;
    AddReference( name );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::WriteTextureUnit( const CORE::CString& unitName                              ,
                                         const CORE::CString& textureName                           ,
                                         const ASSETCONVERTER::CAssetTextureReference& reference    ,
                                         bool sRgb                                                  ,
                                         const CORE::CString& extraLines                            ,
                                         const CORE::CString& materialName                          )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetTexture& texture = m_scene.textures[ reference.textureIndex ];
    Line( 3, "texture_unit " + unitName );
    Line( 3, "{" );
    if ( texture.IsCube() )
    {
        // the six face files <base>_rt, _lf, _up, _dn, _fr, _bk of the name make a cube texture; it is looked up with the
        // reflection vector, so the unit has no UV set, wrap modes or transform
        CORE::CString cubeLine = "texture " + Quote( textureName ) + " cubic";
        if ( !m_profile.generateMips )
            cubeLine += " 0";
        if ( sRgb )
            cubeLine += " gamma";
        Line( 4, cubeLine );
        Line( 4, "env_map cubic_reflection" );
        if ( reference.hasTransform || 0 != reference.texCoord )
            m_report.AddApproximation( SourceName, materialName, "the cube texture of " + unitName + " is read with the reflection vector: its UV set and texture transform are left out" );
        Line( 3, "}" );
        return;
    }
    CORE::CString textureLine = "texture " + Quote( textureName );
    if ( !m_profile.generateMips )
        textureLine += " 0";
    if ( sRgb )
        textureLine += " gamma";
    Line( 4, textureLine );
    if ( 0 != reference.texCoord )
        Line( 4, "tex_coord_set " + CORE::UInt32ToString( reference.texCoord ) );
    if ( IMAGE::WRAPMODE_REPEAT != texture.wrapS || IMAGE::WRAPMODE_REPEAT != texture.wrapT )
        Line( 4, "tex_address_mode " + AddressMode( texture.wrapS ) + " " + AddressMode( texture.wrapT ) );
    if ( reference.hasTransform )
    {
        // glTF: uv * tiling + offset. Ogre: uv / scale + ( 0.5 - 0.5 / scale ) + scroll, so scale = 1 / tiling and
        // scroll = offset - 0.5 + 0.5 * tiling
        const Float32 tilingU = 0.0f != reference.tiling[ 0 ] ? reference.tiling[ 0 ] : 1.0f;
        const Float32 tilingV = 0.0f != reference.tiling[ 1 ] ? reference.tiling[ 1 ] : 1.0f;
        if ( !IsOne( tilingU ) || !IsOne( tilingV ) )
            Line( 4, "scale " + FormatNumber( 1.0f / tilingU ) + " " + FormatNumber( 1.0f / tilingV ) );
        const Float32 scrollU = reference.offset[ 0 ] - 0.5f + 0.5f * tilingU;
        const Float32 scrollV = reference.offset[ 1 ] - 0.5f + 0.5f * tilingV;
        if ( 0.0f != scrollU || 0.0f != scrollV )
            Line( 4, "scroll " + FormatNumber( scrollU ) + " " + FormatNumber( scrollV ) );
        if ( 0.0f != reference.rotation )
            m_report.AddApproximation( SourceName, materialName, "the rotation of the texture transform of " + unitName + " is left out" );
    }
    if ( !extraLines.IsNULLOrEmpty() )
    {
        const CORE::CString::StringVector lines = extraLines.ParseElements( '\n', false );
        for ( size_t i=0; i<lines.size(); ++i )
            Line( 4, lines[ i ] );
    }
    Line( 3, "}" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialScriptWriter::GetMetalRoughness( const ASSETCONVERTER::CAssetMaterial& material, bool& occlusion )
{GUCEF_TRACE;

    occlusion = false;
    const ASSETCONVERTER::CAssetTextureReference& mr = material.metallicRoughnessTexture;
    const ASSETCONVERTER::CAssetTextureReference& ao = material.occlusionTexture;
    if ( IsCubeReference( mr ) || IsCubeReference( ao ) )
        m_report.AddApproximation( SourceName, material.name, "the metal-roughness or occlusion texture is a cube texture, which the metal_roughness stage cannot read: it is left out" );
    const bool hasMr = mr.IsUsed() && mr.textureIndex >= 0 && (size_t) mr.textureIndex < m_scene.textures.size() && !m_scene.textures[ mr.textureIndex ].missing && !IsCubeReference( mr );
    const bool hasAo = ao.IsUsed() && ao.textureIndex >= 0 && (size_t) ao.textureIndex < m_scene.textures.size() && !m_scene.textures[ ao.textureIndex ].missing && !IsCubeReference( ao );
    const bool aoInMr = hasMr && hasAo && ao.textureIndex == mr.textureIndex;
    const bool factors = !IsOne( material.metallicFactor ) || !IsOne( material.roughnessFactor );

    if ( hasAo && !IsOne( ao.scale ) )
        m_report.AddApproximation( SourceName, material.name, "the occlusion strength " + FormatNumber( ao.scale ) + " is not applied: the occlusion is used at full strength" );
    if ( ( hasMr && 0 != mr.texCoord ) || ( hasAo && 0 != ao.texCoord ) )
        m_report.AddApproximation( SourceName, material.name, "the metal-roughness stage reads its texture with the first UV set, not set " + CORE::UInt32ToString( hasMr ? mr.texCoord : ao.texCoord ) );
    if ( ( hasMr && mr.hasTransform ) || ( hasAo && ao.hasTransform ) )
        m_report.AddApproximation( SourceName, material.name, "the metal-roughness stage does not apply the texture transform" );

    if ( !hasMr && !hasAo )
        return CORE::CString::Empty;

    CORE::CString name;
    if ( hasMr && !factors && ( !hasAo || aoInMr ) )
    {
        // the texture of the intermediate as it is: G roughness, B metallic and, packed in already, R occlusion
        if ( !CookTexture( mr, name ) )
            return CORE::CString::Empty;
        occlusion = aoInMr;
        return name;
    }

    // a derived texture: R occlusion, G roughness, B metallic, with the factors folded in
    const ASSETCONVERTER::CAssetTexture& first = m_scene.textures[ hasMr ? mr.textureIndex : ao.textureIndex ];
    ASSETCONVERTER::CAssetTexture derived;
    derived.name = material.name + " ORM";
    derived.usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
    derived.wrapS = first.wrapS;
    derived.wrapT = first.wrapT;
    Int32 sources[ 4 ] = { -1, -1, -1, -1 };
    UInt32 channels[ 4 ] = { 0, 1, 2, 3 };
    if ( hasMr )
    {
        derived.sources.push_back( m_scene.textures[ mr.textureIndex ].sources.empty() ? CORE::CString::Empty : m_scene.textures[ mr.textureIndex ].sources[ 0 ] );
        sources[ 1 ] = 0;
        sources[ 2 ] = 0;
    }
    if ( hasAo )
    {
        if ( aoInMr )
        {
            sources[ 0 ] = 0;
        }
        else
        {
            derived.sources.push_back( m_scene.textures[ ao.textureIndex ].sources.empty() ? CORE::CString::Empty : m_scene.textures[ ao.textureIndex ].sources[ 0 ] );
            sources[ 0 ] = (Int32) derived.sources.size() - 1;
        }
        channels[ 0 ] = 0;
    }
    derived.operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( sources, channels ) );
    if ( hasMr )
    {
        if ( !IsOne( material.roughnessFactor ) )
            derived.operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x2, material.roughnessFactor, 0.0f ) );
        if ( !IsOne( material.metallicFactor ) )
            derived.operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x4, material.metallicFactor, 0.0f ) );
    }
    else
    {
        // without a metal-roughness texture the channels hold the factors; the packed constants are 0 and the bias is in the
        // 0..1 range of the channel, whatever its data type
        derived.operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x2, 1.0f, material.roughnessFactor ) );
        derived.operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x4, 1.0f, material.metallicFactor ) );
    }
    derived.operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_LINEAR ) );
    if ( !CookDerived( derived, name ) )
        return CORE::CString::Empty;
    occlusion = hasAo;
    m_report.AddInfo( SourceName, material.name, "the metal-roughness texture of the RTSS is derived: occlusion in R, roughness in G, metalness in B, factors folded in" );
    return name;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialScriptWriter::GetEmissive( const ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetTextureReference& reference = material.emissiveTexture;
    if ( !reference.IsUsed() || reference.textureIndex < 0 || (size_t) reference.textureIndex >= m_scene.textures.size() || m_scene.textures[ reference.textureIndex ].missing )
        return CORE::CString::Empty;
    Float32 factor[ 3 ];
    bool neutral = true;
    bool black = true;
    bool clamped = false;
    for ( UInt32 c=0; c<3; ++c )
    {
        factor[ c ] = material.emissiveFactor[ c ] * material.emissiveStrength;
        neutral = neutral && IsOne( factor[ c ] );
        black = black && 0.0f == factor[ c ];
        clamped = clamped || factor[ c ] > 1.0f;
    }
    if ( black )
        return CORE::CString::Empty;
    if ( IsCubeReference( reference ) )
    {
        m_report.AddApproximation( SourceName, material.name, "the emissive texture is a cube texture, which cannot be added as a colour: it is left out" );
        return CORE::CString::Empty;
    }
    CORE::CString name;
    if ( neutral )
        return CookTexture( reference, name ) ? name : CORE::CString::Empty;

    const ASSETCONVERTER::CAssetTexture& source = m_scene.textures[ reference.textureIndex ];
    ASSETCONVERTER::CAssetTexture derived;
    derived.name = material.name + " emissive";
    derived.usage = ASSETCONVERTER::TEXTUREUSAGE_COLOUR;
    derived.wrapS = source.wrapS;
    derived.wrapT = source.wrapT;
    if ( !source.sources.empty() )
        derived.sources.push_back( source.sources[ 0 ] );
    for ( UInt32 c=0; c<3; ++c )
        if ( !IsOne( factor[ c ] ) )
            derived.operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 1u << c, (Float32) pow( (Float64) factor[ c ], 1.0 / 2.2 ), 0.0f ) );
    derived.operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_SRGB ) );
    if ( !CookDerived( derived, name ) )
        return CORE::CString::Empty;
    if ( clamped )
        m_report.AddApproximation( SourceName, material.name, "the emission above 1 (factor times strength) is clamped in the derived emissive texture" );
    else
        m_report.AddInfo( SourceName, material.name, "the emissive factor is folded into a derived emissive texture" );
    return name;
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::SetSubsurfaceSplitAvailable( bool available )
{GUCEF_TRACE;

    m_subsurfaceSplitAvailable = available;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialScriptWriter::IsSubsurfaceSplitAvailable( void ) const
{GUCEF_TRACE;

    return m_subsurfaceSplitAvailable;
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::SetGraphCook( CMaterialGraphCook* graphCook )
{GUCEF_TRACE;

    m_graphCook = graphCook;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CMaterialScriptWriter::GetGraphFiles( void ) const
{GUCEF_TRACE;

    return m_graphFiles;
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::WriteGraphTextures( const CMaterialGraphCook::SCookedGraph& graph, const CORE::CString::StringVector& only )
{GUCEF_TRACE;

    for ( size_t t=0; t<graph.textures.size(); ++t )
    {
        const CMaterialGraphCook::STexture& texture = graph.textures[ t ];
        if ( !only.empty() )
        {
            bool wanted = false;
            for ( size_t o=0; o<only.size() && !wanted; ++o )
                wanted = only[ o ] == texture.unitName;
            if ( !wanted )
                continue;
        }
        for ( size_t f=0; f<texture.files.size(); ++f )
            AddReference( texture.files[ f ] );
        // the graph takes the texels as they are (it converts an sRGB texture itself): no gamma flag
        Line( 3, "texture_unit " + Quote( texture.unitName ) );
        Line( 3, "{" );
        CORE::CString textureLine = "texture " + Quote( texture.cookedName ) + ( texture.isCube ? " cubic" : "" );
        if ( !m_profile.generateMips )
            textureLine += " 0";
        Line( 4, textureLine );
        if ( !texture.isCube && ( IMAGE::WRAPMODE_REPEAT != texture.wrapS || IMAGE::WRAPMODE_REPEAT != texture.wrapT ) )
            Line( 4, "tex_address_mode " + AddressMode( texture.wrapS ) + " " + AddressMode( texture.wrapT ) );
        if ( "point" == texture.filter )
            Line( 4, "filtering point point point" );
        else
        if ( "linear" == texture.filter )
            Line( 4, "filtering linear linear point" );
        else
        if ( "trilinear" == texture.filter )
            Line( 4, "filtering linear linear linear" );
        else
        if ( "anisotropic" == texture.filter )
        {
            Line( 4, "filtering anisotropic" );
            Line( 4, "max_anisotropy " + CORE::UInt32ToString( texture.anisotropy ) );
        }
        Line( 3, "}" );
    }
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::WriteGraphBlend( const CMaterialGraphCook::SCookedGraph& graph )
{GUCEF_TRACE;

    if ( "translucent" == graph.blend )
        Line( 3, "scene_blend alpha_blend" );
    else
    if ( "additive" == graph.blend )
        Line( 3, "scene_blend add" );
    else
    if ( "modulate" == graph.blend )
        Line( 3, "scene_blend modulate" );
    else
    if ( "alphaComposite" == graph.blend )
        Line( 3, "scene_blend one one_minus_src_alpha" );
    else
    if ( "alphaHoldout" == graph.blend )
        Line( 3, "scene_blend zero one_minus_src_alpha" );
    if ( "opaque" != graph.blend && "masked" != graph.blend )
        Line( 3, "depth_write off" );
    if ( graph.isTwoSided )
        Line( 3, "cull_hardware none" );
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::GetGraphStates( const CMaterialGraphCook::SCookedGraph& graph, bool isSurface, CORE::CString::StringVector& lines ) const
{GUCEF_TRACE;

    // the transform state holds the vertex stage and the parameters it reads, and the instancing, skinning, wind and dither settings
    CORE::CString transform = "gucef_transform graph " + Quote( graph.resource );
    for ( CMaterialGraphCook::TParameterMap::const_iterator p = graph.parameters.begin(); p != graph.parameters.end(); ++p )
    {
        // the value of the script is "<name>=v0 v1" in one word
        CORE::CString value = (*p).first + "=";
        for ( size_t v=0; v<(*p).second.size(); ++v )
            value += ( v > 0 ? " " : "" ) + FormatNumber( (*p).second[ v ] );
        transform += " graph_param " + Quote( value );
    }
    if ( graph.windDisableDistance > 0.0f )
        transform += " wind_disable " + FormatNumber( graph.windDisableDistance );
    if ( graph.isLodDithered )
        transform += " lod_dither true";
    lines.push_back( transform );
    if ( !isSurface )
        return;
    lines.push_back( "gucef_material_graph " + Quote( graph.resource ) );
    for ( CMaterialGraphCook::TParameterMap::const_iterator p = graph.parameters.begin(); p != graph.parameters.end(); ++p )
    {
        CORE::CString line = "gucef_material_param " + Quote( (*p).first );
        for ( size_t v=0; v<(*p).second.size(); ++v )
            line += " " + FormatNumber( (*p).second[ v ] );
        lines.push_back( line );
    }
    // the profile of the shading model subsurfaceProfile is the option "profile" of the lighting state
    // the option "split" (the diffuse and the specular light leave the pass separately) needs the subsurface compositor of the runtime, which
    // refuses the blended passes (the blur is opaque only)
    CORE::CString lighting = "gucef_lighting " + graph.shadingModel;
    if ( !graph.subsurfaceProfile.IsNULLOrEmpty() )
    {
        lighting += " profile " + Quote( graph.subsurfaceProfile );
        if ( m_subsurfaceSplitAvailable && ( "opaque" == graph.blend || "masked" == graph.blend ) )
            lighting += " split on";
    }
    lines.push_back( lighting );
    // the strands of a groom are drawn as ribbons by the vertex layout of this state, which the shading model hair lights
    if ( "hair" == graph.shadingModel )
        lines.push_back( "gucef_hair_ribbon on" );
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::WriteDecalPass( const ASSETCONVERTER::CAssetMaterial& material, bool& isUnlit )
{GUCEF_TRACE;

    // what CDecalBuilder needs of the pass of a decal: drawn over the receiver without writing depth, where the receiver is
    switch ( material.decalBlend )
    {
        case ASSETCONVERTER::CAssetMaterial::DECALBLEND_STAIN :
            Line( 3, "scene_blend dest_colour zero" );
            isUnlit = true;
            break;
        case ASSETCONVERTER::CAssetMaterial::DECALBLEND_EMISSIVE :
            Line( 3, "scene_blend src_alpha one" );
            isUnlit = true;
            break;
        case ASSETCONVERTER::CAssetMaterial::DECALBLEND_ALPHACOMPOSITE :
            Line( 3, "scene_blend one one_minus_src_alpha" );
            break;
        default :
            Line( 3, "scene_blend alpha_blend" );
            break;
    }
    Line( 3, "depth_write off" );
    Line( 3, "depth_func less_equal" );
    Line( 3, "depth_bias 1 1" );
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::AddGraphCaster( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, const CMaterialGraphCook::SCookedGraph& graph )
{GUCEF_TRACE;

    Line( 0, "" );
    Line( 0, "material " + Quote( materialName + "/caster" ) );
    Line( 0, "{" );
    Line( 1, "technique" );
    Line( 1, "{" );
    Line( 2, "pass" );
    Line( 2, "{" );
    Line( 3, "lighting off" );
    if ( graph.isTwoSided || material.doubleSided )
        Line( 3, "cull_hardware none" );
    CORE::CString maskTexture;
    if ( ASSETCONVERTER::ALPHAMODE_MASK == material.alphaMode )
    {
        Float32 cutoff = material.alphaCutoff * 255.0f + 0.5f;
        if ( cutoff < 0.0f ) cutoff = 0.0f;
        if ( cutoff > 255.0f ) cutoff = 255.0f;
        Line( 3, "alpha_rejection greater_equal " + CORE::UInt32ToString( (UInt32) cutoff ) );
        if ( CookTexture( material.baseColorTexture, maskTexture ) )
            WriteTextureUnit( "BaseColour", maskTexture, material.baseColorTexture, true, CORE::CString::Empty, material.name );
    }
    // the textures that the vertex stage samples
    WriteGraphTextures( graph, graph.vertexTextures );
    Line( 3, "rtshader_system" );
    Line( 3, "{" );
    CORE::CString::StringVector states;
    GetGraphStates( graph, false, states );
    for ( size_t i=0; i<states.size(); ++i )
        Line( 4, states[ i ] );
    Line( 3, "}" );
    Line( 2, "}" );
    Line( 1, "}" );
    Line( 0, "}" );
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::AddSkinnedMaterial( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& skinningScript )
{GUCEF_TRACE;

    m_skinning = skinningScript;
    AddMaterial( materialName, material );
    m_skinning.Clear();
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::AddMaterial( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    CMaterialGraphCook::SCookedGraph graph;
    const bool hasGraph = GUCEF_NULL != m_graphCook && m_graphCook->Cook( materialName, material, graph );
    const bool isSurfaceGraph = hasGraph && graph.hasPixelStage;
    if ( hasGraph )
        for ( size_t f=0; f<graph.files.size(); ++f )
            m_graphFiles.push_back( graph.files[ f ] );

    // the extensions the RTSS has nothing for; the graph of a surface carries what its extensions describe
    CORE::CDataNode::const_iterator e = material.extensions.ConstBegin();
    while ( e != material.extensions.ConstEnd() && !isSurfaceGraph )
    {
        const CORE::CString extension = (*e)->GetName();
        bool handled = false;
        for ( UInt32 i=0; GUCEF_NULL != HandledExtensions[ i ] && !handled; ++i )
            handled = extension == HandledExtensions[ i ];
        if ( !handled && !extension.IsNULLOrEmpty() )
            m_report.AddApproximation( SourceName, material.name, "the extension " + extension + " has no counterpart in the RTSS material script and is left out" );
        ++e;
    }

    if ( m_materialCount > 0 )
        m_text += "\n";
    ++m_materialCount;

    Line( 0, "material " + Quote( materialName ) );
    Line( 0, "{" );
    Line( 1, "technique" );
    Line( 1, "{" );
    if ( hasGraph && graph.hasVertexStage )
        Line( 2, "shadow_caster_material " + Quote( materialName + "/caster" ) );
    Line( 2, "pass" );
    Line( 2, "{" );

    if ( isSurfaceGraph )
    {
        // the surface comes from the graph: blend, textures and the states of pluginglueOGRE
        WriteGraphBlend( graph );
        WriteGraphTextures( graph, CORE::CString::StringVector() );
        CORE::CString::StringVector states;
        GetGraphStates( graph, true, states );
        Line( 3, "rtshader_system" );
        Line( 3, "{" );
        if ( !m_skinning.IsNULLOrEmpty() )
            Line( 4, m_skinning );
        for ( size_t i=0; i<states.size(); ++i )
            Line( 4, states[ i ] );
        Line( 3, "}" );
        Line( 2, "}" );
        Line( 1, "}" );
        Line( 0, "}" );
        if ( graph.hasVertexStage )
            AddGraphCaster( materialName, material, graph );
        return;
    }

    const bool isDecal = ASSETCONVERTER::CAssetMaterial::DOMAIN_DECAL == material.domain;
    bool isUnlit = material.unlit;
    if ( isDecal )
        WriteDecalPass( material, isUnlit );

    // the factors are linear (glTF); a lit pass holds them as the lighting stage reads them, alpha as it is
    const Float32* base = material.baseColorFactor;
    Float32 diffuse[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
        diffuse[ c ] = isUnlit ? base[ c ] : ForPassColour( base[ c ] );
    const bool isEmissiveDecal = isDecal && ASSETCONVERTER::CAssetMaterial::DECALBLEND_EMISSIVE == material.decalBlend;
    if ( isEmissiveDecal )
    {
        // the decal adds its emission: the pass colour is the emissive factor
        for ( UInt32 c=0; c<3; ++c )
            diffuse[ c ] = material.emissiveFactor[ c ] * material.emissiveStrength;
    }
    Line( 3, "diffuse " + FormatNumber( diffuse[ 0 ] ) + " " + FormatNumber( diffuse[ 1 ] ) + " " + FormatNumber( diffuse[ 2 ] ) + " " + FormatNumber( base[ 3 ] ) );
    if ( !isUnlit )
        Line( 3, "specular " + FormatNumber( ForPassColour( material.roughnessFactor ) ) + " " + FormatNumber( ForPassColour( material.metallicFactor ) ) + " 0 1 0" );

    const CORE::CString emissiveTexture = isUnlit ? CORE::CString::Empty : GetEmissive( material );
    if ( emissiveTexture.IsNULLOrEmpty() && !isUnlit )
    {
        const Float32 r = material.emissiveFactor[ 0 ] * material.emissiveStrength;
        const Float32 g = material.emissiveFactor[ 1 ] * material.emissiveStrength;
        const Float32 b = material.emissiveFactor[ 2 ] * material.emissiveStrength;
        if ( 0.0f != r || 0.0f != g || 0.0f != b )
            Line( 3, "emissive " + FormatNumber( ForPassColour( r ) ) + " " + FormatNumber( ForPassColour( g ) ) + " " + FormatNumber( ForPassColour( b ) ) );
    }

    if ( !isDecal )
    {
        switch ( material.alphaMode )
        {
            case ASSETCONVERTER::ALPHAMODE_BLEND :
            {
                Line( 3, "scene_blend alpha_blend" );
                Line( 3, "depth_write off" );
                break;
            }
            case ASSETCONVERTER::ALPHAMODE_MASK :
            {
                Float32 cutoff = material.alphaCutoff * 255.0f + 0.5f;
                if ( cutoff < 0.0f ) cutoff = 0.0f;
                if ( cutoff > 255.0f ) cutoff = 255.0f;
                Line( 3, "alpha_rejection greater_equal " + CORE::UInt32ToString( (UInt32) cutoff ) );
                break;
            }
            default :
                break;
        }
    }
    if ( material.doubleSided )
        Line( 3, "cull_hardware none" );
    if ( isUnlit )
    {
        Line( 3, "lighting off" );
        if ( material.unlit && ( !IsOne( base[ 0 ] ) || !IsOne( base[ 1 ] ) || !IsOne( base[ 2 ] ) ) )
            m_report.AddApproximation( SourceName, material.name, "unlit: the base colour factor is not applied without lighting" );
    }

    CORE::CString name;
    const bool isStain = isDecal && ASSETCONVERTER::CAssetMaterial::DECALBLEND_STAIN == material.decalBlend;
    const ASSETCONVERTER::CAssetTextureReference& colourReference = isEmissiveDecal && material.emissiveTexture.IsUsed() ? material.emissiveTexture : material.baseColorTexture;
    if ( CookTexture( colourReference, name ) )
    {
        // a stain multiplies the surface: its colour goes to white by the alpha of the texture, then by the alpha of the vertices (fade, opacity)
        WriteTextureUnit( "BaseColour", name, colourReference, true,
                          isStain ? CORE::CString( "colour_op_ex blend_texture_alpha src_texture src_manual 1 1 1" ) : CORE::CString::Empty, material.name );
        if ( isStain )
            WriteTextureUnit( "StainFade", name, colourReference, true, "colour_op_ex blend_diffuse_alpha src_current src_manual 1 1 1", material.name );
    }
    if ( !isUnlit && IsCubeReference( material.normalTexture ) )
        m_report.AddApproximation( SourceName, material.name, "the normal map is a cube texture, which a normal map stage cannot read: it is left out" );
    else
    if ( !isUnlit && CookTexture( material.normalTexture, name ) )
    {
        WriteTextureUnit( "NormalMap", name, material.normalTexture, false, "rtshader_system\n{\n    normal_map tangent_space\n}", material.name );
        if ( !IsOne( material.normalTexture.scale ) )
            m_report.AddApproximation( SourceName, material.name, "the normal scale " + FormatNumber( material.normalTexture.scale ) + " is not applied by the RTSS normal map" );
    }
    if ( !emissiveTexture.IsNULLOrEmpty() )
        WriteTextureUnit( "Emissive", emissiveTexture, material.emissiveTexture, true, "colour_op add", material.name );
    if ( hasGraph )
        WriteGraphTextures( graph, graph.vertexTextures );

    if ( !isUnlit || hasGraph || !m_skinning.IsNULLOrEmpty() )
    {
        bool occlusion = false;
        const CORE::CString metalRoughness = isUnlit ? CORE::CString::Empty : GetMetalRoughness( material, occlusion );
        Line( 3, "rtshader_system" );
        Line( 3, "{" );
        if ( !m_skinning.IsNULLOrEmpty() )
            Line( 4, m_skinning );
        if ( !isUnlit )
        {
            if ( metalRoughness.IsNULLOrEmpty() )
                Line( 4, "lighting_stage metal_roughness" );
            else
                Line( 4, "lighting_stage metal_roughness texture " + Quote( metalRoughness ) + ( occlusion ? " occlusion" : "" ) );
            if ( !emissiveTexture.IsNULLOrEmpty() )
                Line( 4, "texturing_stage late_add_blend" );
        }
        if ( hasGraph )
        {
            CORE::CString::StringVector states;
            GetGraphStates( graph, false, states );
            for ( size_t i=0; i<states.size(); ++i )
                Line( 4, states[ i ] );
        }
        Line( 3, "}" );
    }

    Line( 2, "}" );
    Line( 1, "}" );
    Line( 0, "}" );
    if ( hasGraph && graph.hasVertexStage )
        AddGraphCaster( materialName, material, graph );
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::AddHiddenMaterial( const CORE::CString& materialName, const CORE::CString& reason )
{GUCEF_TRACE;

    if ( m_materialCount > 0 )
        m_text += "\n";
    ++m_materialCount;
    if ( !reason.IsNULLOrEmpty() )
        Line( 0, "// " + reason );
    Line( 0, "material " + Quote( materialName ) );
    Line( 0, "{" );
    Line( 1, "technique" );
    Line( 1, "{" );
    Line( 1, "}" );
    Line( 0, "}" );
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::WriteParticleBlend( const CORE::CString& materialName, const ASSETCONVERTER::CAssetParticleSystem& system )
{GUCEF_TRACE;

    switch ( system.renderer.blendMode )
    {
        case ASSETCONVERTER::PARTICLEBLEND_ADDITIVE: Line( 3, "scene_blend src_alpha one" ); break;
        case ASSETCONVERTER::PARTICLEBLEND_PREMULTIPLIED: Line( 3, "scene_blend one one_minus_src_alpha" ); break;
        case ASSETCONVERTER::PARTICLEBLEND_MULTIPLY: Line( 3, "scene_blend modulate" ); break;
        case ASSETCONVERTER::PARTICLEBLEND_SUBTRACT:
            Line( 3, "scene_blend src_alpha one" );
            Line( 3, "scene_blend_op reverse_subtract" );
            break;
        case ASSETCONVERTER::PARTICLEBLEND_SOFTADDITIVE:
            Line( 3, "scene_blend src_alpha one_minus_src_colour" );
            m_report.AddApproximation( SourceName, materialName, "soft additive blending (one, one minus the source colour, the colour premultiplied by its alpha) is drawn with the source alpha as source factor" );
            break;
        case ASSETCONVERTER::PARTICLEBLEND_OPAQUE: break;
        default: Line( 3, "scene_blend alpha_blend" ); break;
    }
    if ( ASSETCONVERTER::PARTICLEBLEND_OPAQUE != system.renderer.blendMode )
        Line( 3, "depth_write off" );
    if ( system.renderer.alphaCutoff > 0.0f )
    {
        Float32 cutoff = system.renderer.alphaCutoff * 255.0f + 0.5f;
        cutoff = cutoff > 255.0f ? 255.0f : cutoff;
        Line( 3, "alpha_rejection greater_equal " + CORE::UInt32ToString( (UInt32) cutoff ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::AddMeshParticleMaterial( const CORE::CString& materialName, Int32 sourceMaterial, const ASSETCONVERTER::CAssetParticleSystem& system,
                                               UInt32 texCoord, bool meshHasVertexColours, bool mirrored )
{GUCEF_TRACE;

    ++m_materialCount;
    if ( !m_text.IsNULLOrEmpty() )
        Line( 0, "" );
    Line( 0, "material " + Quote( materialName ) );
    Line( 0, "{" );
    Line( 1, "technique" );
    Line( 1, "{" );
    Line( 2, "pass" );
    Line( 2, "{" );
    Line( 3, "lighting off" );
    // the colour of a particle comes with the instance, the vertex colours of the mesh are its own
    Line( 3, meshHasVertexColours ? "diffuse vertexcolour" : "diffuse 1 1 1 1" );
    WriteParticleBlend( materialName, system );

    const bool hasSource = sourceMaterial >= 0 && (size_t) sourceMaterial < m_scene.materials.size();
    // a mirrored entry turns its triangles inside out: the culling turns with it
    if ( hasSource && !m_scene.materials[ (size_t) sourceMaterial ].doubleSided )
        Line( 3, mirrored ? "cull_hardware anticlockwise" : "cull_hardware clockwise" );
    else
        Line( 3, "cull_hardware none" );

    CORE::CString name;
    if ( hasSource )
    {
        const ASSETCONVERTER::CAssetTextureReference& reference = m_scene.materials[ (size_t) sourceMaterial ].baseColorTexture;
        if ( CookTexture( reference, name ) )
        {
            const bool sheet = system.textureSheet.enabled && system.textureSheet.tilesX * system.textureSheet.tilesY > 1;
            WriteTextureUnit( "BaseColour", name, reference, false, sheet ? "tex_address_mode clamp" : CORE::CString::Empty, m_scene.materials[ (size_t) sourceMaterial ].name );
        }
    }

    // the matrix, the sub image rectangle and the colour of every particle are read from the instance data of the mesh
    const CORE::CString slot = CORE::UInt32ToString( texCoord );
    Line( 3, "rtshader_system" );
    Line( 3, "{" );
    Line( 4, "transform_stage instanced " + slot );
    CORE::CString instance = "gucef_particle_instance " + slot;
    if ( system.meshParticles.subUvBlend )
        instance += " blend";
    const Float32 hdrScale = CParticleScriptWriter::GetHdrScale( system );
    if ( hdrScale > 0.0f )
        instance += " hdr " + CParticleScriptWriter::FormatNumber( hdrScale );
    Line( 4, instance );
    Line( 3, "}" );
    Line( 2, "}" );
    Line( 1, "}" );
    Line( 0, "}" );
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::AddParticleMaterial( const CORE::CString& materialName, const ASSETCONVERTER::CAssetParticleSystem& system )
{GUCEF_TRACE;

    ++m_materialCount;
    if ( !m_text.IsNULLOrEmpty() )
        Line( 0, "" );
    Line( 0, "material " + Quote( materialName ) );
    Line( 0, "{" );
    Line( 1, "technique" );
    Line( 1, "{" );
    Line( 2, "pass" );
    Line( 2, "{" );
    Line( 3, "lighting off" );
    if ( system.renderer.useParticleColour )
        Line( 3, "diffuse vertexcolour" );
    WriteParticleBlend( materialName, system );
    Line( 3, "cull_hardware none" );
    const Float32 hdrScale = CParticleScriptWriter::GetHdrScale( system );
    if ( hdrScale > 0.0f )
    {
        // the colour of the particles holds colours above 1 gamma encoded with this scale (hdr_scale of the colour curve): the vertex program decodes it
        Line( 3, "rtshader_system" );
        Line( 3, "{" );
        Line( 4, "gucef_hdr_colour " + CParticleScriptWriter::FormatNumber( hdrScale ) );
        Line( 3, "}" );
    }

    const Int32 index = system.renderer.material;
    CORE::CString name;
    bool cooked = false;
    if ( index >= 0 && (size_t) index < m_scene.materials.size() )
    {
        const ASSETCONVERTER::CAssetTextureReference& reference = m_scene.materials[ index ].baseColorTexture;
        const bool blended = ASSETCONVERTER::PARTICLEBLEND_ALPHA == system.renderer.blendMode || ASSETCONVERTER::PARTICLEBLEND_PREMULTIPLIED == system.renderer.blendMode;
        if ( blended && reference.IsUsed() && reference.textureIndex >= 0 && (size_t) reference.textureIndex < m_scene.textures.size() &&
             !m_scene.textures[ reference.textureIndex ].missing && m_textures.HasOpaqueAlpha( m_scene.textures[ reference.textureIndex ] ) )
        {
            // a blended particle whose texture has no transparency: the texture is a mask, its red channel is the opacity
            // (as effect materials use it); a quad of the full texture would hide what is behind it
            const ASSETCONVERTER::CAssetTexture& source = m_scene.textures[ reference.textureIndex ];
            ASSETCONVERTER::CAssetTexture derived;
            derived.name = source.name + " mask";
            derived.usage = source.usage;
            derived.wrapS = source.wrapS;
            derived.wrapT = source.wrapT;
            derived.sources.push_back( source.sources.empty() ? CORE::CString::Empty : source.sources[ 0 ] );
            const Int32 sources[ 4 ] = { 0, 0, 0, 0 };
            const UInt32 channels[ 4 ] = { 0, 0, 0, 0 };     // grey masks: also those with a single channel
            derived.operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( sources, channels ) );
            derived.operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_SRGB ) );
            cooked = CookDerived( derived, name );
            if ( cooked )
                m_report.AddApproximation( SourceName, m_scene.materials[ index ].name, "the texture " + source.name + " has no transparency: its red channel is the opacity of the particles" );
        }
        if ( !cooked )
            cooked = CookTexture( reference, name );
    }
    if ( cooked )
    {
        const ASSETCONVERTER::CAssetTextureReference& reference = m_scene.materials[ index ].baseColorTexture;
        const bool sheet = system.textureSheet.enabled && system.textureSheet.tilesX * system.textureSheet.tilesY > 1;
        WriteTextureUnit( "BaseColour", name, reference, false, sheet ? "tex_address_mode clamp" : CORE::CString::Empty, m_scene.materials[ index ].name );
    }
    else
    if ( m_textures.CookSoftDot( name, m_report ) )
    {
        // no material, or one that draws its shape without a texture (in its shader): a soft round dot, not a full quad
        AddReference( name );
        Line( 3, "texture_unit BaseColour" );
        Line( 3, "{" );
        Line( 4, "texture " + Quote( name ) + ( m_profile.generateMips ? CORE::CString::Empty : CORE::CString( " 0" ) ) );
        Line( 4, "tex_address_mode clamp" );
        Line( 3, "}" );
        m_report.AddApproximation( SourceName, materialName, "the material of the particles has no texture: they are drawn as soft round dots" );
    }
    Line( 2, "}" );
    Line( 1, "}" );
    Line( 0, "}" );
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
