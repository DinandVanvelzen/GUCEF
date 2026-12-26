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

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#ifndef GUCEF_MATH_CTDEGREE_H
#include "gucefMATH_CTDegree.h"
#define GUCEF_MATH_CTDEGREE_H
#endif /* GUCEF_MATH_CTDEGREE_H ? */

#include "assetcookerOGRE_CMaterialScriptWriter.h"
#ifndef ASSETCONVERTERLIB_CTEXTUREENCODER_H
#include "AssetConverterLib_CTextureEncoder.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H
#include "assetcookerOGRECOMMON_CParticleScriptWriter.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H ? */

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
static const Float32 Pi = 3.14159265f;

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

/*-------------------------------------------------------------------------*/

/** Whether two uses of textures transform their coordinates in the same way */
static bool
HasSameTransform( const ASSETCONVERTER::CAssetTextureReference& a, const ASSETCONVERTER::CAssetTextureReference& b )
{
    if ( !a.hasTransform && !b.hasTransform )
        return true;
    const ASSETCONVERTER::CAssetTextureReference none;
    const ASSETCONVERTER::CAssetTextureReference& first = a.hasTransform ? a : none;
    const ASSETCONVERTER::CAssetTextureReference& second = b.hasTransform ? b : none;
    return first.offset[ 0 ] == second.offset[ 0 ] && first.offset[ 1 ] == second.offset[ 1 ] && first.rotation == second.rotation &&
           first.tiling[ 0 ] == second.tiling[ 0 ] && first.tiling[ 1 ] == second.tiling[ 1 ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CMaterialScriptWriter::SubsurfaceSplitSetting = "subsurfaceSplit";

/*-------------------------------------------------------------------------*/

CMaterialScriptWriter::CMaterialScriptWriter( const ASSETCONVERTER::CAssetScene& scene      ,
                                              ASSETCONVERTER::CTextureCooker& textures                       ,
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
    , m_hasVertexTint( false )
    , m_factors()
    , m_movedMaterials()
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

    return reference.IsUsed() && reference.textureIndex >= 0 && (size_t) reference.textureIndex < m_scene.m_textures.size() &&
           m_scene.m_textures[ reference.textureIndex ].IsCube();
}

/*-------------------------------------------------------------------------*/

bool
CMaterialScriptWriter::CookTexture( const ASSETCONVERTER::CAssetTextureReference& reference, CORE::CString& name, ASSETCONVERTER::CTextureCooker::TReader reader, Float32 alphaCutoff )
{GUCEF_TRACE;

    if ( !reference.IsUsed() || reference.textureIndex < 0 || (size_t) reference.textureIndex >= m_scene.m_textures.size() )
        return false;
    const ASSETCONVERTER::CAssetTexture& texture = m_scene.m_textures[ reference.textureIndex ];
    if ( !m_textures.Cook( texture, name, m_report, reader, alphaCutoff ) )
        return false;
    if ( texture.IsCube() )
    {
        // the name is the base name of the cube: the files are its six faces
        CORE::CString::StringVector faces;
        ASSETCONVERTER::CTextureCooker::GetCubeFaceNames( name, faces );
        for ( size_t f=0; f<faces.size(); ++f )
            AddReference( faces[ f ] );
        return true;
    }
    AddReference( name );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialScriptWriter::CookColour( const ASSETCONVERTER::CAssetMaterial& material, const ASSETCONVERTER::CAssetTextureReference& reference, CORE::CString& name )
{GUCEF_TRACE;

    return CookTexture( reference, name, ASSETCONVERTER::ALPHAMODE_OPAQUE == material.m_alphaMode ? ASSETCONVERTER::CTextureCooker::READER_ALL_CHANNELS : ASSETCONVERTER::CTextureCooker::READER_OPACITY,
                        GetTextureCutoff( material ) );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialScriptWriter::CookDerived( const ASSETCONVERTER::CAssetTexture& derived, CORE::CString& name, ASSETCONVERTER::CTextureCooker::TReader reader )
{GUCEF_TRACE;

    if ( !m_textures.CookDerived( derived, name, m_report, reader ) )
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

    const ASSETCONVERTER::CAssetTexture& texture = m_scene.m_textures[ reference.textureIndex ];
    Line( 3, "texture_unit " + unitName );
    Line( 3, "{" );
    if ( texture.IsCube() )
    {
        // the six face files <base>_rt, _lf, _up, _dn, _fr, _bk of the name make a cube texture; it is looked up with the
        // reflection vector, so the unit has no UV set, wrap modes or transform
        CORE::CString cubeLine = "texture " + Quote( textureName ) + " cubic";
        if ( !m_profile.m_generateMips )
            cubeLine += " 0";
        if ( sRgb )
            cubeLine += " gamma";
        Line( 4, cubeLine );
        Line( 4, "env_map cubic_reflection" );
        if ( reference.hasTransform || 0 != reference.texCoord )
            m_report.AddApproximation( SourceName, materialName, "the cube texture of " + unitName + " is read with the reflection vector: its UV set and texture transform are left out" );
        WriteLines( 4, extraLines );
        Line( 3, "}" );
        return;
    }
    CORE::CString textureLine = "texture " + Quote( textureName );
    if ( !m_profile.m_generateMips )
        textureLine += " 0";
    if ( sRgb )
        textureLine += " gamma";
    Line( 4, textureLine );
    if ( 0 != reference.texCoord )
        Line( 4, "tex_coord_set " + CORE::UInt32ToString( reference.texCoord ) );
    if ( IMAGE::WRAPMODE_REPEAT != texture.m_wrapS || IMAGE::WRAPMODE_REPEAT != texture.m_wrapT )
        Line( 4, "tex_address_mode " + AddressMode( texture.m_wrapS ) + " " + AddressMode( texture.m_wrapT ) );
    if ( reference.hasTransform )
    {
        // glTF: R * ( uv * tiling ) + offset. Ogre: R * ( uv / scale + ( 0.5 - 0.5 / scale ) + scroll - 0.5 ) + 0.5, so
        // scale = 1 / tiling and scroll = R^-1 * ( offset - 0.5 ) + 0.5 * tiling
        const Float32 tilingU = 0.0f != reference.tiling[ 0 ] ? reference.tiling[ 0 ] : 1.0f;
        const Float32 tilingV = 0.0f != reference.tiling[ 1 ] ? reference.tiling[ 1 ] : 1.0f;
        if ( !IsOne( tilingU ) || !IsOne( tilingV ) )
            Line( 4, "scale " + FormatNumber( 1.0f / tilingU ) + " " + FormatNumber( 1.0f / tilingV ) );
        const Float32 cosine = 0.0f != reference.rotation ? cosf( reference.rotation ) : 1.0f;
        const Float32 sine = 0.0f != reference.rotation ? sinf( reference.rotation ) : 0.0f;
        const Float32 centreU = reference.offset[ 0 ] - 0.5f;
        const Float32 centreV = reference.offset[ 1 ] - 0.5f;
        const Float32 scrollU = cosine * centreU + sine * centreV + 0.5f * tilingU;
        const Float32 scrollV = cosine * centreV - sine * centreU + 0.5f * tilingV;
        if ( 0.0f != scrollU || 0.0f != scrollV )
            Line( 4, "scroll " + FormatNumber( scrollU ) + " " + FormatNumber( scrollV ) );
        if ( 0.0f != reference.rotation )
            Line( 4, "rotate " + FormatNumber( MATH::TFloat32Degree( MATH::TFloat32Radian( reference.rotation ) ).GetValue() ) );
    }
    WriteLines( 4, extraLines );
    Line( 3, "}" );
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::WriteLines( UInt32 depth, const CORE::CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() )
        return;
    const CORE::CString::StringVector lines = text.ParseElements( '\n', false );
    for ( size_t i=0; i<lines.size(); ++i )
        Line( depth, lines[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialScriptWriter::IsPicture( const ASSETCONVERTER::CAssetTextureReference& reference ) const
{GUCEF_TRACE;

    return reference.IsUsed() && reference.textureIndex >= 0 && (size_t) reference.textureIndex < m_scene.m_textures.size() &&
           !m_scene.m_textures[ reference.textureIndex ].m_missing && !IsCubeReference( reference );
}

/*-------------------------------------------------------------------------*/

Float32
CMaterialScriptWriter::GetTextureCutoff( const ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    // what is compared with the cutoff is the alpha of the texture times that of the base colour
    if ( ASSETCONVERTER::ALPHAMODE_MASK != material.m_alphaMode || material.m_baseColorFactor[ 3 ] <= 0.0f )
        return -1.0f;
    return material.m_alphaCutoff / material.m_baseColorFactor[ 3 ];
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialScriptWriter::GetFactorLines( const Float32 rgba[ 4 ], const char* colourSource )
{GUCEF_TRACE;

    CORE::CString lines;
    if ( !IsOne( rgba[ 0 ] ) || !IsOne( rgba[ 1 ] ) || !IsOne( rgba[ 2 ] ) )
        lines = "colour_op_ex modulate " + CORE::CString( colourSource ) + " src_manual " + FormatNumber( rgba[ 0 ] ) + " " + FormatNumber( rgba[ 1 ] ) + " " + FormatNumber( rgba[ 2 ] );
    if ( !IsOne( rgba[ 3 ] ) )
        lines += CORE::CString( lines.IsNULLOrEmpty() ? "" : "\n" ) + "alpha_op_ex modulate " + colourSource + " src_manual " + FormatNumber( rgba[ 3 ] );
    return lines;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialScriptWriter::CookNormal( const ASSETCONVERTER::CAssetMaterial& material, CORE::CString& name )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetTextureReference& reference = material.m_normalTexture;
    if ( IsOne( reference.scale ) || !IsPicture( reference ) )
        return CookTexture( reference, name, ASSETCONVERTER::CTextureCooker::READER_NORMAL_XA_Y );

    const ASSETCONVERTER::CAssetTexture& source = m_scene.m_textures[ reference.textureIndex ];
    ASSETCONVERTER::CAssetTexture derived;
    derived.m_name = material.m_name + " normal";
    derived.m_usage = ASSETCONVERTER::TEXTUREUSAGE_NORMAL;
    derived.m_wrapS = source.m_wrapS;
    derived.m_wrapT = source.m_wrapT;
    derived.m_maxSize = source.m_maxSize;
    if ( !source.m_sources.empty() )
        derived.m_sources.push_back( source.m_sources[ 0 ] );
    derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::NormalScale( reference.scale ) );
    derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_LINEAR ) );
    if ( !CookDerived( derived, name, ASSETCONVERTER::CTextureCooker::READER_NORMAL_XA_Y ) )
        return false;
    m_report.AddInfo( SourceName, material.m_name, "the normal scale " + FormatNumber( reference.scale ) + " is folded into a derived normal map" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialScriptWriter::IsPairOfNormalMap( const ASSETCONVERTER::CAssetMaterial& material, const ASSETCONVERTER::CAssetTextureReference& reference ) const
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetTextureReference& normal = material.m_normalTexture;
    if ( !IsPicture( normal ) || !IsPicture( reference ) || normal.texCoord != reference.texCoord || !HasSameTransform( normal, reference ) )
        return false;
    const ASSETCONVERTER::CAssetTexture& normals = m_scene.m_textures[ normal.textureIndex ];
    const ASSETCONVERTER::CAssetTexture& other = m_scene.m_textures[ reference.textureIndex ];
    return normals.m_wrapS == other.m_wrapS && normals.m_wrapT == other.m_wrapT;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialScriptWriter::CookRelief( const ASSETCONVERTER::CAssetMaterial& material, const ASSETCONVERTER::CAssetTexture& surface, const Float32* flatValues, CORE::CString& name )
{GUCEF_TRACE;

    if ( !m_textures.CookRoughness( surface, flatValues, 1, m_scene.m_textures[ material.m_normalTexture.textureIndex ], material.m_normalTexture.scale,
                                    ASSETCONVERTER::CTextureCooker::READER_ALL_CHANNELS, name, m_report ) )
        return false;
    AddReference( name );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialScriptWriter::GetMetalRoughness( const ASSETCONVERTER::CAssetMaterial& material, bool& occlusion, ASSETCONVERTER::CAssetTextureReference& reference )
{GUCEF_TRACE;

    occlusion = false;
    const ASSETCONVERTER::CAssetTextureReference& mr = material.m_metallicRoughnessTexture;
    const ASSETCONVERTER::CAssetTextureReference& ao = material.m_occlusionTexture;
    if ( IsCubeReference( mr ) || IsCubeReference( ao ) )
        m_report.AddApproximation( SourceName, material.m_name, "the metal-roughness or occlusion texture is a cube texture, which the metal_roughness stage cannot read: it is left out" );
    const bool hasMr = IsPicture( mr );
    const bool hasAo = IsPicture( ao ) && 0.0f != ao.scale;
    const bool aoInMr = hasMr && hasAo && ao.textureIndex == mr.textureIndex;
    const bool fullStrength = !hasAo || IsOne( ao.scale );
    const bool factors = !IsOne( material.m_metallicFactor ) || !IsOne( material.m_roughnessFactor ) || !fullStrength;

    CORE::CString name;
    if ( !hasMr && !hasAo )
    {
        // the factors are values that a sequence can move: in a texture they are not
        bool isMoved = false;
        for ( size_t m=0; m<m_movedMaterials.size() && !isMoved; ++m )
            isMoved = &m_scene.m_materials[ m_movedMaterials[ m ] ] == &material;
        if ( isMoved || !IsPicture( material.m_normalTexture ) )
            return CORE::CString::Empty;
        const Float32 flatValues[ 4 ] = { 1.0f, material.m_roughnessFactor, material.m_metallicFactor, 1.0f };
        ASSETCONVERTER::CAssetTexture flat;
        flat.m_name = material.m_name + " ORM";
        flat.m_usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
        flat.m_wrapS = m_scene.m_textures[ material.m_normalTexture.textureIndex ].m_wrapS;
        flat.m_wrapT = m_scene.m_textures[ material.m_normalTexture.textureIndex ].m_wrapT;
        reference = material.m_normalTexture;
        return CookRelief( material, flat, flatValues, name ) ? name : CORE::CString::Empty;
    }
    reference = hasMr ? mr : ao;
    const bool isPair = IsPairOfNormalMap( material, reference );
    if ( hasMr && hasAo && ( mr.texCoord != ao.texCoord || !HasSameTransform( mr, ao ) ) )
        m_report.AddApproximation( SourceName, material.m_name, "the occlusion texture is read with the UV set and the transform of the metal-roughness texture: the two share a texture" );

    // a derived texture: R occlusion, G roughness, B metallic, with the factors folded in
    const ASSETCONVERTER::CAssetTexture& first = m_scene.m_textures[ hasMr ? mr.textureIndex : ao.textureIndex ];
    ASSETCONVERTER::CAssetTexture derived;
    derived.m_name = material.m_name + " ORM";
    derived.m_usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
    derived.m_wrapS = first.m_wrapS;
    derived.m_wrapT = first.m_wrapT;
    derived.m_maxSize = first.m_maxSize;
    Int32 sources[ 4 ] = { -1, -1, -1, -1 };
    UInt32 channels[ 4 ] = { 0, 1, 2, 3 };
    if ( hasMr )
    {
        derived.m_sources.push_back( m_scene.m_textures[ mr.textureIndex ].m_sources.empty() ? CORE::CString::Empty : m_scene.m_textures[ mr.textureIndex ].m_sources[ 0 ] );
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
            derived.m_sources.push_back( m_scene.m_textures[ ao.textureIndex ].m_sources.empty() ? CORE::CString::Empty : m_scene.m_textures[ ao.textureIndex ].m_sources[ 0 ] );
            sources[ 0 ] = (Int32) derived.m_sources.size() - 1;
            // the larger of the two; when nothing is known of one nothing is known of both
            const UInt32 maxSize = m_scene.m_textures[ ao.textureIndex ].m_maxSize;
            derived.m_maxSize = 0 == maxSize || 0 == derived.m_maxSize ? 0 : std::max( derived.m_maxSize, maxSize );
        }
        channels[ 0 ] = 0;
    }
    derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( sources, channels ) );
    // glTF: 1 + strength * ( occlusion - 1 )
    if ( hasAo && !fullStrength )
        derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x1, ao.scale, 1.0f - ao.scale ) );
    if ( hasMr )
    {
        if ( !IsOne( material.m_roughnessFactor ) )
            derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x2, material.m_roughnessFactor, 0.0f ) );
        if ( !IsOne( material.m_metallicFactor ) )
            derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x4, material.m_metallicFactor, 0.0f ) );
    }
    else
    {
        // without a metal-roughness texture the channels hold the factors; the packed constants are 0 and the bias is in the
        // 0..1 range of the channel, whatever its data type
        derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x2, 1.0f, material.m_roughnessFactor ) );
        derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x4, 1.0f, material.m_metallicFactor ) );
    }
    derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_LINEAR ) );
    if ( isPair && CookRelief( material, derived, GUCEF_NULL, name ) )
    {
        occlusion = hasAo;
        return name;
    }

    if ( hasMr && !factors && ( !hasAo || aoInMr ) )
    {
        // the texture of the intermediate as it is: G roughness, B metallic and, packed in already, R occlusion
        if ( !CookTexture( mr, name, ASSETCONVERTER::CTextureCooker::READER_ALL_CHANNELS ) )
            return CORE::CString::Empty;
        occlusion = aoInMr;
        return name;
    }
    if ( !CookDerived( derived, name, ASSETCONVERTER::CTextureCooker::READER_ALL_CHANNELS ) )
        return CORE::CString::Empty;
    occlusion = hasAo;
    m_report.AddInfo( SourceName, material.m_name, "the metal-roughness texture of the RTSS is derived: occlusion in R, roughness in G, metalness in B, factors folded in" );
    return name;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialScriptWriter::GetEmissive( const ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetTextureReference& reference = material.m_emissiveTexture;
    if ( !reference.IsUsed() || reference.textureIndex < 0 || (size_t) reference.textureIndex >= m_scene.m_textures.size() || m_scene.m_textures[ reference.textureIndex ].m_missing )
        return CORE::CString::Empty;
    if ( 0.0f == material.m_emissiveStrength || ( 0.0f == material.m_emissiveFactor[ 0 ] && 0.0f == material.m_emissiveFactor[ 1 ] && 0.0f == material.m_emissiveFactor[ 2 ] ) )
        return CORE::CString::Empty;
    if ( IsCubeReference( reference ) )
    {
        m_report.AddApproximation( SourceName, material.m_name, "the emissive texture is a cube texture, which cannot be added as a colour: it is left out" );
        return CORE::CString::Empty;
    }
    CORE::CString name;
    if ( !CookTexture( reference, name, ASSETCONVERTER::CTextureCooker::READER_ALL_CHANNELS ) )
        return CORE::CString::Empty;
    return name;
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::SetSequences( const ASSETCONVERTER::CAssetSequence::TSequenceVector& sequences )
{GUCEF_TRACE;

    m_movedMaterials.clear();
    for ( UInt32 m=0; m<m_scene.m_materials.size(); ++m )
    {
        bool isMoved = false;
        for ( size_t s=0; s<sequences.size() && !isMoved; ++s )
            isMoved = sequences[ s ].HasTrackOfMaterial( m );
        if ( isMoved )
            m_movedMaterials.push_back( m );
    }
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
CMaterialScriptWriter::SetGraphCook( OGRECOMMON::CMaterialGraphCook* graphCook )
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
CMaterialScriptWriter::WriteGraphTextures( const OGRECOMMON::CMaterialGraphCook::SCookedGraph& graph, const CORE::CString::StringVector& only )
{GUCEF_TRACE;

    for ( size_t t=0; t<graph.textures.size(); ++t )
    {
        const OGRECOMMON::CMaterialGraphCook::STexture& texture = graph.textures[ t ];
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
        CORE::CString textureLine = "texture " + Quote( texture.cookedName ) + ( texture.isCube ? " cubic" : ( texture.isArray ? " 2darray" : "" ) );
        if ( !m_profile.m_generateMips )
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
CMaterialScriptWriter::WriteGraphBlend( const OGRECOMMON::CMaterialGraphCook::SCookedGraph& graph )
{GUCEF_TRACE;

    if ( "translucent" == graph.blend )
        Line( 3, "scene_blend alpha_blend" );
    else
    if ( "additive" == graph.blend )
        Line( 3, "scene_blend src_alpha one" );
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
    if ( "decal" == graph.graph.domain )
    {
        // the pass of a decal is drawn where its receiver is
        Line( 3, "depth_func less_equal" );
        Line( 3, "depth_bias 1 1" );
    }
    if ( graph.isTwoSided )
        Line( 3, "cull_hardware none" );
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::GetGraphStates( const OGRECOMMON::CMaterialGraphCook::SCookedGraph& graph, bool isSurface, CORE::CString::StringVector& lines ) const
{GUCEF_TRACE;

    // the transform state holds the vertex stage and the parameters it reads, and the instancing, skinning, wind and dither settings
    CORE::CString transform = "gucef_transform graph " + Quote( graph.resource );
    for ( OGRECOMMON::CMaterialGraphCook::TParameterMap::const_iterator p = graph.parameters.begin(); p != graph.parameters.end(); ++p )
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
    for ( OGRECOMMON::CMaterialGraphCook::TParameterMap::const_iterator p = graph.parameters.begin(); p != graph.parameters.end(); ++p )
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
    switch ( material.m_decalBlend )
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

bool
CMaterialScriptWriter::NeedsCaster( const ASSETCONVERTER::CAssetMaterial& material, const OGRECOMMON::CMaterialGraphCook::SCookedGraph& graph ) const
{GUCEF_TRACE;

    if ( graph.hasVertexStage )
        return true;
    const bool isMasked = ASSETCONVERTER::ALPHAMODE_MASK == material.m_alphaMode;
    // the default caster of Ogre keeps the programs it was made with first, so it casts a mask without its holes
    if ( m_skinning.IsNULLOrEmpty() )
        return isMasked;
    if ( 0 == m_skinning.HasSubstr( "hardware_skinning" ) )
        return isMasked || material.m_doubleSided || graph.isTwoSided;
    // the caster of the GUCEF skinning is made by pluginglueOGRE from the pass, with its mask and its culling, without the vertex colours
    return isMasked && m_hasVertexTint;
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::AddCaster( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, const OGRECOMMON::CMaterialGraphCook::SCookedGraph& graph )
{GUCEF_TRACE;

    Line( 0, "" );
    Line( 0, "material " + Quote( materialName + "/caster" ) );
    Line( 0, "{" );
    Line( 1, "technique" );
    Line( 1, "{" );
    Line( 2, "pass" );
    Line( 2, "{" );
    // the colours of the caster of Ogre: only the ambient light counts, which is the colour of the shadow
    Line( 3, "ambient 1 1 1" );
    Line( 3, "diffuse 0 0 0 1" );
    Line( 3, "specular 0 0 0 0" );
    Line( 3, "fog_override true" );
    if ( graph.isTwoSided || material.m_doubleSided )
        Line( 3, "cull_hardware none" );
    CORE::CString maskTexture;
    if ( ASSETCONVERTER::ALPHAMODE_MASK == material.m_alphaMode )
    {
        Float32 cutoff = material.m_alphaCutoff * 255.0f + 0.5f;
        if ( cutoff < 0.0f ) cutoff = 0.0f;
        if ( cutoff > 255.0f ) cutoff = 255.0f;
        Line( 3, "alpha_rejection greater_equal " + CORE::UInt32ToString( (UInt32) cutoff ) );
        if ( CookColour( material, material.m_baseColorTexture, maskTexture ) )
            WriteTextureUnit( "BaseColour", maskTexture, material.m_baseColorTexture, true, "colour_op_ex source2 src_texture src_current", material.m_name );
    }
    // the textures that the vertex stage samples
    WriteGraphTextures( graph, graph.vertexTextures );
    Line( 3, "rtshader_system" );
    Line( 3, "{" );
    if ( !m_skinning.IsNULLOrEmpty() )
        Line( 4, m_skinning );
    // the opacity of the mask takes part in the vertex colours that the material is drawn with
    if ( m_hasVertexTint && ASSETCONVERTER::ALPHAMODE_MASK == material.m_alphaMode )
        Line( 4, "gucef_vertex_colour alpha" );
    if ( graph.hasVertexStage )
    {
        CORE::CString::StringVector states;
        GetGraphStates( graph, false, states );
        for ( size_t i=0; i<states.size(); ++i )
            Line( 4, states[ i ] );
    }
    Line( 3, "}" );
    Line( 2, "}" );
    Line( 1, "}" );
    Line( 0, "}" );
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::AddSkinnedMaterial( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& skinningScript, bool hasVertexTint )
{GUCEF_TRACE;

    m_skinning = skinningScript;
    m_hasVertexTint = hasVertexTint;
    AddMaterial( materialName, material );
    m_skinning.Clear();
    m_hasVertexTint = false;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialScriptWriter::IsMatteCutOut( const ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    if ( ASSETCONVERTER::ALPHAMODE_MASK != material.m_alphaMode || material.m_unlit )
        return false;
    const CORE::CDataNode* specular = material.m_extensions.FindChild( "KHR_materials_specular" );
    return GUCEF_NULL != specular && 0.0f == specular->GetAttributeValueOrChildValueByName( "specularFactor" ).AsFloat32( 1.0f );
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::AddMaterial( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    // the tier basic has the base colour, lit per vertex: hardware of the OpenGL ES 2.0 class
    const bool isBasic = ASSETCONVERTER::MATERIALTIER_BASIC == m_profile.m_materialTier;
    OGRECOMMON::CMaterialGraphCook::SCookedGraph graph;
    const bool hasGraph = !isBasic && GUCEF_NULL != m_graphCook && m_graphCook->Cook( materialName, material, graph, !m_hasVertexTint );
    const bool isSurfaceGraph = hasGraph && graph.hasPixelStage;
    if ( hasGraph )
        for ( size_t f=0; f<graph.files.size(); ++f )
            m_graphFiles.push_back( graph.files[ f ] );

    // the extensions the RTSS has nothing for; the graph of a surface carries what its extensions describe
    CORE::CDataNode::const_iterator e = material.m_extensions.ConstBegin();
    while ( e != material.m_extensions.ConstEnd() && !isSurfaceGraph )
    {
        const CORE::CString extension = (*e)->GetName();
        bool handled = extension == "KHR_materials_specular" && IsMatteCutOut( material );
        for ( UInt32 i=0; GUCEF_NULL != HandledExtensions[ i ] && !handled; ++i )
            handled = extension == HandledExtensions[ i ];
        if ( !handled && !extension.IsNULLOrEmpty() )
            m_report.AddApproximation( SourceName, material.m_name, "the extension " + extension + " has no counterpart in the RTSS material script and is left out" );
        ++e;
    }

    if ( m_materialCount > 0 )
        m_text += "\n";
    ++m_materialCount;

    Line( 0, "material " + Quote( materialName ) );
    Line( 0, "{" );
    Line( 1, "technique" );
    Line( 1, "{" );
    if ( NeedsCaster( material, graph ) )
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
        if ( NeedsCaster( material, graph ) )
            AddCaster( materialName, material, graph );
        for ( size_t m=0; m<m_scene.m_materials.size(); ++m )
            if ( &m_scene.m_materials[ m ] == &material )
                OGRECOMMON::CMaterialGraphCook::AddTemplateFactors( materialName, (Int32) m, graph, m_factors );
        return;
    }

    const bool isDecal = ASSETCONVERTER::CAssetMaterial::DOMAIN_DECAL == material.m_domain;
    const bool isMatte = IsMatteCutOut( material );
    bool isUnlit = material.m_unlit;
    if ( isDecal )
        WriteDecalPass( material, isUnlit );

    // the factors are linear (glTF); a pass holds them as its fragment program reads them, alpha as it is; without its texture units a decal draws the colour of its vertices
    const Float32* base = material.m_baseColorFactor;
    Float32 diffuse[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
        diffuse[ c ] = isUnlit && isDecal ? base[ c ] : ( isBasic && !isUnlit ? base[ c ] / Pi : ForPassColour( base[ c ] ) );
    const bool isEmissiveDecal = isDecal && ASSETCONVERTER::CAssetMaterial::DECALBLEND_EMISSIVE == material.m_decalBlend;
    if ( isEmissiveDecal )
    {
        // the decal adds its emission: the pass colour is the emissive factor
        for ( UInt32 c=0; c<3; ++c )
            diffuse[ c ] = material.m_emissiveFactor[ c ] * material.m_emissiveStrength;
    }
    Line( 3, "diffuse " + FormatNumber( diffuse[ 0 ] ) + " " + FormatNumber( diffuse[ 1 ] ) + " " + FormatNumber( diffuse[ 2 ] ) + " " + FormatNumber( base[ 3 ] ) );
    if ( isBasic && !isUnlit )
    {
        // the lighting per vertex takes the colours as they are and leaves out the 1 / pi of the metal roughness stage, for which the lights are set
        Line( 3, "ambient " + FormatNumber( base[ 0 ] ) + " " + FormatNumber( base[ 1 ] ) + " " + FormatNumber( base[ 2 ] ) );
        Line( 3, "specular 0 0 0 0 0" );
    }
    else
    if ( !isUnlit )
        Line( 3, "specular " + FormatNumber( ForPassColour( isMatte ? 1.0f : material.m_roughnessFactor ) ) + " " + FormatNumber( ForPassColour( isMatte ? 0.0f : material.m_metallicFactor ) ) + " 0 1 0" );

    const bool isPlain = isUnlit || isBasic;
    if ( isBasic && !isUnlit && ( IsPicture( material.m_normalTexture ) || IsPicture( material.m_metallicRoughnessTexture ) || IsPicture( material.m_occlusionTexture ) || IsPicture( material.m_emissiveTexture ) ) )
        m_report.AddApproximation( SourceName, material.m_name, "the material tier basic has the base colour only: the normal map, the metal-roughness, the occlusion and the emissive texture are left out" );
    const CORE::CString emissiveTexture = isPlain ? CORE::CString::Empty : GetEmissive( material );
    // without its texture the emission would light the whole surface
    const bool hasLostEmission = isBasic && IsPicture( material.m_emissiveTexture );
    if ( !hasLostEmission && !isUnlit )
    {
        const Float32 r = material.m_emissiveFactor[ 0 ] * material.m_emissiveStrength;
        const Float32 g = material.m_emissiveFactor[ 1 ] * material.m_emissiveStrength;
        const Float32 b = material.m_emissiveFactor[ 2 ] * material.m_emissiveStrength;
        if ( 0.0f != r || 0.0f != g || 0.0f != b )
            Line( 3, "emissive " + FormatNumber( isBasic ? r : ForPassColour( r ) ) + " " + FormatNumber( isBasic ? g : ForPassColour( g ) ) + " " + FormatNumber( isBasic ? b : ForPassColour( b ) ) );
    }

    if ( !isDecal )
    {
        switch ( material.m_alphaMode )
        {
            case ASSETCONVERTER::ALPHAMODE_BLEND :
            {
                Line( 3, "scene_blend alpha_blend" );
                Line( 3, "depth_write off" );
                break;
            }
            case ASSETCONVERTER::ALPHAMODE_MASK :
            {
                Float32 cutoff = material.m_alphaCutoff * 255.0f + 0.5f;
                if ( cutoff < 0.0f ) cutoff = 0.0f;
                if ( cutoff > 255.0f ) cutoff = 255.0f;
                Line( 3, "alpha_rejection greater_equal " + CORE::UInt32ToString( (UInt32) cutoff ) );
                if ( m_profile.m_alphaToCoverage )
                    Line( 3, "alpha_to_coverage on" );
                break;
            }
            default :
                break;
        }
    }
    if ( material.m_doubleSided )
        Line( 3, "cull_hardware none" );
    if ( isUnlit )
        Line( 3, "lighting off" );

    CORE::CString name;
    const bool isStain = isDecal && ASSETCONVERTER::CAssetMaterial::DECALBLEND_STAIN == material.m_decalBlend;
    const Float32 factor[ 4 ] = { diffuse[ 0 ], diffuse[ 1 ], diffuse[ 2 ], base[ 3 ] };
    const ASSETCONVERTER::CAssetTextureReference& colourReference = isEmissiveDecal && material.m_emissiveTexture.IsUsed() ? material.m_emissiveTexture : material.m_baseColorTexture;
    if ( isDecal ? CookTexture( colourReference, name, ASSETCONVERTER::CTextureCooker::READER_OPACITY ) : CookColour( material, colourReference, name ) )
    {
        // a stain multiplies the surface: its colour goes to white by the alpha of the texture, then by the alpha of the vertices (fade, opacity)
        WriteTextureUnit( "BaseColour", name, colourReference, true,
                          isStain ? CORE::CString( "colour_op_ex blend_texture_alpha src_texture src_manual 1 1 1" ) : CORE::CString::Empty, material.m_name );
        if ( isStain )
            WriteTextureUnit( "StainFade", name, colourReference, true, "colour_op_ex blend_diffuse_alpha src_current src_manual 1 1 1", material.m_name );
        // a decal keeps the colour of its vertices, which fade it: the factor comes after it
        if ( isEmissiveDecal && !GetFactorLines( factor, "src_current" ).IsNULLOrEmpty() )
            WriteTextureUnit( "EmissiveFactor", name, colourReference, true, GetFactorLines( factor, "src_current" ), material.m_name );
    }
    if ( !isPlain && IsCubeReference( material.m_normalTexture ) )
        m_report.AddApproximation( SourceName, material.m_name, "the normal map is a cube texture, which a normal map stage cannot read: it is left out" );
    else
    if ( !isPlain && CookNormal( material, name ) )
    {
        const bool isTwoChannel = 2 == ASSETCONVERTER::CTextureEncoder::GetChannelCount( m_textures.GetBlockFormat( name ) ) || m_textures.IsNormalInAlpha( name );
        WriteTextureUnit( "NormalMap", name, material.m_normalTexture, false,
                          isTwoChannel ? "rtshader_system\n{\n    normal_map tangent_space two_channel true\n}" : "rtshader_system\n{\n    normal_map tangent_space\n}", material.m_name );
    }
    if ( !emissiveTexture.IsNULLOrEmpty() )
        WriteTextureUnit( "Emissive", emissiveTexture, material.m_emissiveTexture, true, "colour_op add", material.m_name );
    bool occlusion = false;
    ASSETCONVERTER::CAssetTextureReference metalRoughnessReference;
    const CORE::CString metalRoughness = isPlain || isMatte ? CORE::CString::Empty : GetMetalRoughness( material, occlusion, metalRoughnessReference );
    // the stage reads a texture that it only has the name of with the first UV set, repeated
    const bool isMetalRoughnessUnit = !metalRoughness.IsNULLOrEmpty() && ( 0 != metalRoughnessReference.texCoord || metalRoughnessReference.hasTransform ||
        IMAGE::WRAPMODE_REPEAT != m_scene.m_textures[ metalRoughnessReference.textureIndex ].m_wrapS || IMAGE::WRAPMODE_REPEAT != m_scene.m_textures[ metalRoughnessReference.textureIndex ].m_wrapT );
    if ( isMetalRoughnessUnit )
        WriteTextureUnit( "MetalRoughness", metalRoughness, metalRoughnessReference, false, CORE::CString::Empty, material.m_name );
    if ( hasGraph )
        WriteGraphTextures( graph, graph.vertexTextures );

    {
        Line( 3, "rtshader_system" );
        Line( 3, "{" );
        if ( !m_skinning.IsNULLOrEmpty() )
            Line( 4, m_skinning );
        // the textures are read linear: without the metal roughness stage this makes the program encode its colour for the target
        if ( isPlain )
            Line( 4, "colour_stage ffp linear" );
        // without lighting the shader generator leaves the colours of the pass out
        if ( isUnlit && !isDecal )
            Line( 4, "gucef_surface_factor on" );
        if ( !isUnlit && isBasic )
            Line( 4, "lighting_stage ffp" );
        if ( !isPlain )
        {
            if ( metalRoughness.IsNULLOrEmpty() )
                Line( 4, "lighting_stage metal_roughness" );
            else
                Line( 4, "lighting_stage metal_roughness " + ( isMetalRoughnessUnit ? CORE::CString( "texture_unit MetalRoughness" ) : "texture " + Quote( metalRoughness ) ) + ( occlusion ? " occlusion" : "" ) );
            if ( material.m_doubleSided )
                Line( 4, "gucef_two_sided on" );
            if ( !emissiveTexture.IsNULLOrEmpty() )
            {
                // the texels times the emissive colour of the pass, which is the factor and the strength of the material
                Line( 4, "texturing_stage late_add_blend" );
                Line( 4, "gucef_surface_factor emissive Emissive" );
            }
        }
        // the vertices of a decal fade it (CDecalBuilder), they do not tint it
        if ( m_hasVertexTint && !isDecal )
            Line( 4, "gucef_vertex_colour on" );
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
    if ( NeedsCaster( material, graph ) )
        AddCaster( materialName, material, graph );
    if ( !isDecal )
        AddFactors( materialName, material, !isPlain && !isMatte && metalRoughness.IsNULLOrEmpty(), !isUnlit && ( !IsPicture( material.m_emissiveTexture ) || !emissiveTexture.IsNULLOrEmpty() ) );
}

/*-------------------------------------------------------------------------*/

void
CMaterialScriptWriter::AddFactors( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, bool hasMetalRoughness, bool hasEmission )
{GUCEF_TRACE;

    typedef SFX::CLevelSequenceDefinition TDefinition;
    for ( size_t m=0; m<m_scene.m_materials.size(); ++m )
    {
        if ( &m_scene.m_materials[ m ] != &material )
            continue;
        m_factors.Add( (Int32) m, TDefinition::BaseColourFactor, 0, 4, materialName, TDefinition::BaseColourFactor, 1.0f );
        // the factors are in the texels of a texture that the cook makes
        if ( hasMetalRoughness )
        {
            m_factors.Add( (Int32) m, TDefinition::MetallicFactor, 0, 1, materialName, TDefinition::MetallicFactor, 1.0f );
            m_factors.Add( (Int32) m, TDefinition::RoughnessFactor, 0, 1, materialName, TDefinition::RoughnessFactor, 1.0f );
        }
        if ( hasEmission )
            m_factors.Add( (Int32) m, TDefinition::EmissiveFactor, 0, 3, materialName, TDefinition::EmissiveFactor, material.m_emissiveStrength );
    }
}

/*-------------------------------------------------------------------------*/

const OGRECOMMON::CMaterialFactors&
CMaterialScriptWriter::GetFactors( void ) const
{GUCEF_TRACE;

    return m_factors;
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
                                               UInt32 texCoord, bool meshHasVertexTint, bool mirrored )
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
    Line( 3, "diffuse 1 1 1 1" );
    WriteParticleBlend( materialName, system );

    const bool hasSource = sourceMaterial >= 0 && (size_t) sourceMaterial < m_scene.m_materials.size();
    // a mirrored entry turns its triangles inside out: the culling turns with it
    if ( hasSource && !m_scene.m_materials[ (size_t) sourceMaterial ].m_doubleSided )
        Line( 3, mirrored ? "cull_hardware anticlockwise" : "cull_hardware clockwise" );
    else
        Line( 3, "cull_hardware none" );

    CORE::CString name;
    if ( hasSource )
    {
        const ASSETCONVERTER::CAssetTextureReference& reference = m_scene.m_materials[ (size_t) sourceMaterial ].m_baseColorTexture;
        if ( CookTexture( reference, name, ASSETCONVERTER::CTextureCooker::READER_OPACITY ) )
        {
            const bool sheet = system.textureSheet.enabled && system.textureSheet.tilesX * system.textureSheet.tilesY > 1;
            WriteTextureUnit( "BaseColour", name, reference, true, sheet ? "tex_address_mode clamp" : CORE::CString::Empty, m_scene.m_materials[ (size_t) sourceMaterial ].m_name );
        }
    }

    // the matrix, the sub image rectangle and the colour of every particle are read from the instance data of the mesh
    const CORE::CString slot = CORE::UInt32ToString( texCoord );
    Line( 3, "rtshader_system" );
    Line( 3, "{" );
    Line( 4, "transform_stage instanced " + slot );
    // the texture is read linear and the colour of the particle is decoded: the program encodes the product for the target
    Line( 4, "colour_stage ffp linear" );
    CORE::CString instance = "gucef_particle_instance " + slot;
    if ( system.meshParticles.subUvBlend )
        instance += " blend";
    const Float32 hdrScale = OGRECOMMON::CParticleScriptWriter::GetHdrScale( system );
    if ( hdrScale > 0.0f )
        instance += " hdr " + OGRECOMMON::CParticleScriptWriter::FormatNumber( hdrScale );
    Line( 4, instance );
    // the colour of a particle comes with the instance, the vertex colours of the mesh are its own
    if ( meshHasVertexTint )
        Line( 4, "gucef_vertex_colour on" );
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
    Line( 3, "rtshader_system" );
    Line( 3, "{" );
    // the texture is read linear and the colour of the particle is decoded: the program encodes the product for the target
    Line( 4, "colour_stage ffp linear" );
    // the colour of the particles holds colours above 1 gamma encoded with this scale (hdr_scale of the colour curve): the vertex program decodes it
    const Float32 hdrScale = OGRECOMMON::CParticleScriptWriter::GetHdrScale( system );
    if ( hdrScale > 0.0f )
        Line( 4, "gucef_hdr_colour " + OGRECOMMON::CParticleScriptWriter::FormatNumber( hdrScale ) );
    Line( 3, "}" );

    const Int32 index = system.renderer.material;
    CORE::CString name;
    bool cooked = false;
    if ( index >= 0 && (size_t) index < m_scene.m_materials.size() )
    {
        const ASSETCONVERTER::CAssetTextureReference& reference = m_scene.m_materials[ index ].m_baseColorTexture;
        const bool blended = ASSETCONVERTER::PARTICLEBLEND_ALPHA == system.renderer.blendMode || ASSETCONVERTER::PARTICLEBLEND_PREMULTIPLIED == system.renderer.blendMode;
        if ( blended && reference.IsUsed() && reference.textureIndex >= 0 && (size_t) reference.textureIndex < m_scene.m_textures.size() &&
             !m_scene.m_textures[ reference.textureIndex ].m_missing && m_textures.HasOpaqueAlpha( m_scene.m_textures[ reference.textureIndex ] ) )
        {
            // a blended particle whose texture has no transparency: the texture is a mask, its red channel is the opacity
            // (as effect materials use it); a quad of the full texture would hide what is behind it
            const ASSETCONVERTER::CAssetTexture& source = m_scene.m_textures[ reference.textureIndex ];
            ASSETCONVERTER::CAssetTexture derived;
            derived.m_name = source.m_name + " mask";
            derived.m_usage = source.m_usage;
            derived.m_wrapS = source.m_wrapS;
            derived.m_wrapT = source.m_wrapT;
            derived.m_maxSize = source.m_maxSize;
            derived.m_sources.push_back( source.m_sources.empty() ? CORE::CString::Empty : source.m_sources[ 0 ] );
            const Int32 sources[ 4 ] = { 0, 0, 0, 0 };
            const UInt32 channels[ 4 ] = { 0, 0, 0, 0 };     // grey masks: also those with a single channel
            derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( sources, channels ) );
            derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_SRGB ) );
            cooked = CookDerived( derived, name, ASSETCONVERTER::CTextureCooker::READER_OPACITY );
            if ( cooked )
                m_report.AddApproximation( SourceName, m_scene.m_materials[ index ].m_name, "the texture " + source.m_name + " has no transparency: its red channel is the opacity of the particles" );
        }
        if ( !cooked )
            cooked = CookTexture( reference, name, ASSETCONVERTER::CTextureCooker::READER_OPACITY );
    }
    if ( cooked )
    {
        const ASSETCONVERTER::CAssetTextureReference& reference = m_scene.m_materials[ index ].m_baseColorTexture;
        const bool sheet = system.textureSheet.enabled && system.textureSheet.tilesX * system.textureSheet.tilesY > 1;
        WriteTextureUnit( "BaseColour", name, reference, true, sheet ? "tex_address_mode clamp" : CORE::CString::Empty, m_scene.m_materials[ index ].m_name );
    }
    else
    if ( m_textures.CookSoftDot( name, m_report ) )
    {
        // no material, or one that draws its shape without a texture (in its shader): a soft round dot, not a full quad
        AddReference( name );
        Line( 3, "texture_unit BaseColour" );
        Line( 3, "{" );
        Line( 4, "texture " + Quote( name ) + ( m_profile.m_generateMips ? CORE::CString::Empty : CORE::CString( " 0" ) ) );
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
