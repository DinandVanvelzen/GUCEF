/*
 *  assetpluginASSIMP: CAssimpMaterialReader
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
#include <string.h>

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CTextureOperation.h"
#include "AssetConverterLib_CAssetReference.h"

#include "assetpluginASSIMP_CAssimpConversions.h"
#include "assetpluginASSIMP_CAssimpVfsIOSystem.h"
#include "assetpluginASSIMP_CAssimpMaterialReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ASSIMP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "assimp";

static Float32
Clamp01( Float32 value )
{
    return value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
}

/*-------------------------------------------------------------------------*/

static IMAGE::TWrapMode
ToWrapMode( aiTextureMapMode mode )
{
    switch ( mode )
    {
        case aiTextureMapMode_Mirror : return IMAGE::WRAPMODE_MIRROR;
        case aiTextureMapMode_Clamp :
        case aiTextureMapMode_Decal : return IMAGE::WRAPMODE_CLAMP;
        default : return IMAGE::WRAPMODE_REPEAT;
    }
}

/*-------------------------------------------------------------------------*/

CAssimpMaterialReader::CAssimpMaterialReader( const aiScene& source                    ,
                                              const CORE::CString& modelPath           ,
                                              ASSETCONVERTER::CAssetPackContext& context ,
                                              ASSETCONVERTER::CAssetScene& scene       ,
                                              ASSETCONVERTER::CConversionReport& report )
    : m_source( source )
    , m_modelPath( modelPath )
    , m_context( context )
    , m_scene( scene )
    , m_report( report )
    , m_resolver( modelPath, context )
    , m_textures()
    , m_embedded()
    , m_materialName()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssimpMaterialReader::~CAssimpMaterialReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssimpMaterialReader::ReadMaterials( void )
{GUCEF_TRACE;

    for ( UInt32 m=0; m<m_source.mNumMaterials; ++m )
    {
        const aiMaterial& source = *m_source.mMaterials[ m ];
        ASSETCONVERTER::CAssetMaterial material;
        aiString name;
        if ( AI_SUCCESS == source.Get( AI_MATKEY_NAME, name ) && name.length > 0 )
            material.m_name = CAssimpConversions::ToString( name );
        else
            material.m_name = "material" + CORE::UInt32ToString( m );
        m_materialName = material.m_name;
        ReadMaterial( source, material );
        m_scene.m_materials.push_back( material );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssimpMaterialReader::ReadMaterial( const aiMaterial& source, ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    float value = 0.0f;
    aiColor4D colour;
    const bool hasPbr = AI_SUCCESS == source.Get( AI_MATKEY_BASE_COLOR, colour ) ||
                        AI_SUCCESS == source.Get( AI_MATKEY_METALLIC_FACTOR, value ) ||
                        AI_SUCCESS == source.Get( AI_MATKEY_ROUGHNESS_FACTOR, value ) ||
                        source.GetTextureCount( aiTextureType_BASE_COLOR ) > 0 ||
                        source.GetTextureCount( aiTextureType_METALNESS ) > 0 ||
                        source.GetTextureCount( aiTextureType_DIFFUSE_ROUGHNESS ) > 0;
    if ( hasPbr )
        ReadPbr( source, material );
    else
        ReadLegacy( source, material );
    ReadCommon( source, material );
    ReadSourceMaterial( source, material );
    ReportUnusedTextures( source, material );
}

/*-------------------------------------------------------------------------*/

void
CAssimpMaterialReader::ReadPbr( const aiMaterial& source, ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    aiColor4D colour;
    if ( AI_SUCCESS == source.Get( AI_MATKEY_BASE_COLOR, colour ) || AI_SUCCESS == source.Get( AI_MATKEY_COLOR_DIFFUSE, colour ) )
    {
        material.m_baseColorFactor[ 0 ] = Clamp01( colour.r );
        material.m_baseColorFactor[ 1 ] = Clamp01( colour.g );
        material.m_baseColorFactor[ 2 ] = Clamp01( colour.b );
        material.m_baseColorFactor[ 3 ] = Clamp01( colour.a );
    }
    if ( !SetReference( source, aiTextureType_BASE_COLOR, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, material.m_baseColorTexture, material.m_name ) )
        SetReference( source, aiTextureType_DIFFUSE, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, material.m_baseColorTexture, material.m_name );

    // a factor that the file does not state is 1 when a texture carries the value and 0 (metal) or 1 (roughness) else
    float metallic = 0.0f;
    float roughness = 1.0f;
    material.m_metallicFactor = AI_SUCCESS == source.Get( AI_MATKEY_METALLIC_FACTOR, metallic ) ? Clamp01( metallic ) : ( source.GetTextureCount( aiTextureType_METALNESS ) > 0 ? 1.0f : 0.0f );
    material.m_roughnessFactor = AI_SUCCESS == source.Get( AI_MATKEY_ROUGHNESS_FACTOR, roughness ) ? Clamp01( roughness ) : 1.0f;
    AddPackedMetalRoughness( source, material );

    if ( !SetReference( source, aiTextureType_NORMAL_CAMERA, ASSETCONVERTER::TEXTUREUSAGE_NORMAL, material.m_normalTexture, material.m_name ) )
        SetReference( source, aiTextureType_NORMALS, ASSETCONVERTER::TEXTUREUSAGE_NORMAL, material.m_normalTexture, material.m_name );
    if ( !SetReference( source, aiTextureType_AMBIENT_OCCLUSION, ASSETCONVERTER::TEXTUREUSAGE_MASK, material.m_occlusionTexture, material.m_name ) )
        SetReference( source, aiTextureType_LIGHTMAP, ASSETCONVERTER::TEXTUREUSAGE_MASK, material.m_occlusionTexture, material.m_name );
}

/*-------------------------------------------------------------------------*/

void
CAssimpMaterialReader::ReadLegacy( const aiMaterial& source, ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    aiColor3D diffuse;
    if ( AI_SUCCESS == source.Get( AI_MATKEY_COLOR_DIFFUSE, diffuse ) )
    {
        material.m_baseColorFactor[ 0 ] = Clamp01( diffuse.r );
        material.m_baseColorFactor[ 1 ] = Clamp01( diffuse.g );
        material.m_baseColorFactor[ 2 ] = Clamp01( diffuse.b );
    }
    SetReference( source, aiTextureType_DIFFUSE, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, material.m_baseColorTexture, material.m_name );

    // no metal in the legacy models; the shininess gives an approximate roughness of the Blinn-Phong lobe
    material.m_metallicFactor = 0.0f;
    float shininess = 0.0f;
    float strength = 1.0f;
    aiColor3D specular( 1.0f, 1.0f, 1.0f );
    source.Get( AI_MATKEY_SHININESS_STRENGTH, strength );
    source.Get( AI_MATKEY_COLOR_SPECULAR, specular );
    const bool highlight = strength > 0.0f && ( specular.r > 0.01f || specular.g > 0.01f || specular.b > 0.01f );
    if ( highlight && AI_SUCCESS == source.Get( AI_MATKEY_SHININESS, shininess ) && shininess > 0.0f )
    {
        material.m_roughnessFactor = Clamp01( (Float32) sqrt( 2.0 / ( shininess + 2.0 ) ) );
        m_report.AddApproximation( SourceName, material.m_name, "roughness from the shininess of the material (sqrt( 2 / ( shininess + 2 ) ))" );
    }
    else
    {
        material.m_roughnessFactor = 1.0f;
    }

    if ( !SetReference( source, aiTextureType_NORMAL_CAMERA, ASSETCONVERTER::TEXTUREUSAGE_NORMAL, material.m_normalTexture, material.m_name ) )
        SetReference( source, aiTextureType_NORMALS, ASSETCONVERTER::TEXTUREUSAGE_NORMAL, material.m_normalTexture, material.m_name );
    if ( !SetReference( source, aiTextureType_AMBIENT_OCCLUSION, ASSETCONVERTER::TEXTUREUSAGE_MASK, material.m_occlusionTexture, material.m_name ) )
        SetReference( source, aiTextureType_LIGHTMAP, ASSETCONVERTER::TEXTUREUSAGE_MASK, material.m_occlusionTexture, material.m_name );
}

/*-------------------------------------------------------------------------*/

void
CAssimpMaterialReader::ReadCommon( const aiMaterial& source, ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    // the emission: a colour above 1 is a colour with a strength (KHR_materials_emissive_strength)
    aiColor3D emission;
    if ( AI_SUCCESS == source.Get( AI_MATKEY_COLOR_EMISSIVE, emission ) )
    {
        float intensity = 1.0f;
        source.Get( AI_MATKEY_EMISSIVE_INTENSITY, intensity );
        const Float32 r = emission.r * intensity;
        const Float32 g = emission.g * intensity;
        const Float32 b = emission.b * intensity;
        const Float32 most = r > g ? ( r > b ? r : b ) : ( g > b ? g : b );
        if ( most > 1.0f )
        {
            material.m_emissiveFactor[ 0 ] = Clamp01( r / most );
            material.m_emissiveFactor[ 1 ] = Clamp01( g / most );
            material.m_emissiveFactor[ 2 ] = Clamp01( b / most );
            material.m_emissiveStrength = most;
        }
        else
        {
            material.m_emissiveFactor[ 0 ] = Clamp01( r );
            material.m_emissiveFactor[ 1 ] = Clamp01( g );
            material.m_emissiveFactor[ 2 ] = Clamp01( b );
        }
    }
    if ( !SetReference( source, aiTextureType_EMISSION_COLOR, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, material.m_emissiveTexture, material.m_name ) )
        SetReference( source, aiTextureType_EMISSIVE, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, material.m_emissiveTexture, material.m_name );

    float opacity = 1.0f;
    if ( AI_SUCCESS == source.Get( AI_MATKEY_OPACITY, opacity ) && opacity < 1.0f )
    {
        material.m_baseColorFactor[ 3 ] = Clamp01( opacity );
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
    }
    if ( source.GetTextureCount( aiTextureType_OPACITY ) > 0 )
        m_report.AddApproximation( SourceName, material.m_name, "the opacity texture is not converted: the alpha of the base colour texture decides" );

    int twoSided = 0;
    if ( AI_SUCCESS == source.Get( AI_MATKEY_TWOSIDED, twoSided ) )
        material.m_doubleSided = 0 != twoSided;

    int shadingModel = 0;
    if ( AI_SUCCESS == source.Get( AI_MATKEY_SHADING_MODEL, shadingModel ) )
        material.m_unlit = aiShadingMode_Unlit == shadingModel;
}

/*-------------------------------------------------------------------------*/

void
CAssimpMaterialReader::ReportUnusedTextures( const aiMaterial& source, const ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    // the kinds of texture the model has no slot for
    static const aiTextureType unused[] = { aiTextureType_SPECULAR, aiTextureType_AMBIENT, aiTextureType_SHININESS, aiTextureType_DISPLACEMENT, aiTextureType_REFLECTION, aiTextureType_HEIGHT };
    for ( UInt32 t=0; t<sizeof( unused ) / sizeof( unused[ 0 ] ); ++t )
    {
        if ( source.GetTextureCount( unused[ t ] ) == 0 )
            continue;
        if ( aiTextureType_HEIGHT == unused[ t ] && material.m_normalTexture.IsUsed() )
            continue;
        const CORE::CString kind( aiTextureTypeToString( unused[ t ] ) );
        if ( aiTextureType_HEIGHT == unused[ t ] )
            m_report.AddSkipped( SourceName, material.m_name, "the bump map is a height map, which is not converted to a normal map" );
        else
            m_report.AddSkipped( SourceName, material.m_name, "the " + kind.Lowercase() + " texture has no slot in the model" );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssimpMaterialReader::ReadSourceMaterial( const aiMaterial& source, ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    int shadingModel = 0;
    CORE::CString model = "unknown";
    if ( AI_SUCCESS == source.Get( AI_MATKEY_SHADING_MODEL, shadingModel ) )
    {
        switch ( shadingModel )
        {
            case aiShadingMode_Flat : model = "Flat"; break;
            case aiShadingMode_Gouraud : model = "Gouraud"; break;
            case aiShadingMode_Phong : model = "Phong"; break;
            case aiShadingMode_Blinn : model = "Blinn"; break;
            case aiShadingMode_Toon : model = "Toon"; break;
            case aiShadingMode_OrenNayar : model = "OrenNayar"; break;
            case aiShadingMode_Minnaert : model = "Minnaert"; break;
            case aiShadingMode_CookTorrance : model = "CookTorrance"; break;
            case aiShadingMode_Unlit : model = "Unlit"; break;
            case aiShadingMode_Fresnel : model = "Fresnel"; break;
            case aiShadingMode_PBR_BRDF : model = "PBR"; break;
            default : break;
        }
    }
    material.m_source.shaderName = "assimp/" + model;

    CORE::CDataNode& properties = material.m_source.properties;
    for ( UInt32 p=0; p<source.mNumProperties; ++p )
    {
        const aiMaterialProperty& property = *source.mProperties[ p ];
        const CORE::CString key = CAssimpConversions::ToString( property.mKey );
        if ( key.IsNULLOrEmpty() )
            continue;

        // the properties of textures are kept as the texture slots below
        if ( property.mSemantic != aiTextureType_NONE )
        {
            if ( key == "$tex.file" && property.mType == aiPTI_String && property.mDataLength > 4 )
            {
                aiString path;
                if ( AI_SUCCESS == source.Get( AI_MATKEY_TEXTURE( property.mSemantic, property.mIndex ), path ) )
                {
                    CORE::CDataNode* slot = material.m_source.textures.AddChild( CORE::CString( aiTextureTypeToString( (aiTextureType) property.mSemantic ) ) + ( property.mIndex > 0 ? CORE::UInt32ToString( property.mIndex ) : CORE::CString::Empty ), GUCEF_DATATYPE_OBJECT );
                    slot->SetAttribute( "file", CAssimpConversions::ToString( path ) );
                    slot->SetAttribute( "embedded", '*' == path.C_Str()[ 0 ] );
                }
            }
            continue;
        }

        switch ( property.mType )
        {
            case aiPTI_Float :
            {
                const UInt32 count = property.mDataLength / (UInt32) sizeof( float );
                const float* data = reinterpret_cast< const float* >( property.mData );
                if ( 1 == count )
                {
                    properties.SetAttribute( key, (Float32) data[ 0 ] );
                }
                else
                {
                    CORE::CDataNode::TVariantVector values;
                    for ( UInt32 c=0; c<count; ++c )
                        values.push_back( CORE::CVariant( (Float32) data[ c ] ) );
                    properties.SetValuesOfChildByName( key, values );
                }
                break;
            }
            case aiPTI_Double :
            {
                const UInt32 count = property.mDataLength / (UInt32) sizeof( double );
                const double* data = reinterpret_cast< const double* >( property.mData );
                if ( 1 == count )
                {
                    properties.SetAttribute( key, (Float32) data[ 0 ] );
                }
                else
                {
                    CORE::CDataNode::TVariantVector values;
                    for ( UInt32 c=0; c<count; ++c )
                        values.push_back( CORE::CVariant( (Float32) data[ c ] ) );
                    properties.SetValuesOfChildByName( key, values );
                }
                break;
            }
            case aiPTI_Integer :
            {
                if ( property.mDataLength >= sizeof( int ) )
                    properties.SetAttribute( key, (Int64) *reinterpret_cast< const int* >( property.mData ) );
                break;
            }
            case aiPTI_String :
            {
                aiString text;
                if ( AI_SUCCESS == source.Get( key.C_String(), 0, 0, text ) )
                    properties.SetAttribute( key, CAssimpConversions::ToString( text ) );
                break;
            }
            default : break;
        }
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssimpMaterialReader::ExtractEmbedded( UInt32 index )
{GUCEF_TRACE;

    TEmbeddedMap::const_iterator known = m_embedded.find( index );
    if ( known != m_embedded.end() )
        return (*known).second;

    if ( index >= m_source.mNumTextures || GUCEF_NULL == m_source.mTextures[ index ] )
    {
        m_report.AddWarning( SourceName, m_materialName, "the texture *" + CORE::UInt32ToString( index ) + " is not inside the model" );
        return CORE::CString::Empty;
    }
    const CORE::CString intermediate = m_context.GetManifest().GetIntermediatePath();
    if ( intermediate.IsNULLOrEmpty() )
    {
        m_report.AddWarning( SourceName, m_materialName, "the texture *" + CORE::UInt32ToString( index ) + " is inside the model and the manifest has no intermediate folder to extract it to" );
        return CORE::CString::Empty;
    }

    const aiTexture& texture = *m_source.mTextures[ index ];
    CORE::CDynamicBuffer content( true );
    CORE::CString extension;
    if ( 0 == texture.mHeight )
    {
        // a compressed picture: the bytes of the file, with its kind in the format hint
        content.CopyFrom( texture.mWidth, texture.pcData );
        extension = CORE::CString( texture.achFormatHint ).Lowercase();
        if ( extension.IsNULLOrEmpty() )
        {
            const UInt8* bytes = reinterpret_cast< const UInt8* >( texture.pcData );
            if ( texture.mWidth >= 4 && 0x89 == bytes[ 0 ] && 'P' == bytes[ 1 ] && 'N' == bytes[ 2 ] && 'G' == bytes[ 3 ] )
                extension = "png";
            else
            if ( texture.mWidth >= 3 && 0xFF == bytes[ 0 ] && 0xD8 == bytes[ 1 ] )
                extension = "jpg";
            else
            if ( texture.mWidth >= 2 && 'B' == bytes[ 0 ] && 'M' == bytes[ 1 ] )
                extension = "bmp";
            else
                extension = "bin";
        }
    }
    else
    {
        // the texels (BGRA order in a texel of assimp) as RGBA, written as PNG
        const UInt32 count = texture.mWidth * texture.mHeight;
        GUCEF::vector< UInt8 > rgba( (size_t) count * 4 );
        for ( UInt32 t=0; t<count; ++t )
        {
            rgba[ t * 4 + 0 ] = texture.pcData[ t ].r;
            rgba[ t * 4 + 1 ] = texture.pcData[ t ].g;
            rgba[ t * 4 + 2 ] = texture.pcData[ t ].b;
            rgba[ t * 4 + 3 ] = texture.pcData[ t ].a;
        }
        const IMAGE::CPixelMap pixels( &rgba[ 0 ], texture.mWidth, texture.mHeight, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
        CORE::CString problem;
        if ( !IMAGE::CPngImageCodec::EncodePixelMap( pixels, content, problem ) )
        {
            m_report.AddWarning( SourceName, m_materialName, "the texture *" + CORE::UInt32ToString( index ) + " inside the model cannot be written as PNG: " + problem );
            return CORE::CString::Empty;
        }
        extension = "png";
    }

    CORE::CString assetPath;
    if ( !m_context.ToAssetPath( m_modelPath, assetPath ) )
        assetPath = ASSETCONVERTER::CVfsPaths::NameOf( m_modelPath );
    CORE::CString path = ASSETCONVERTER::CVfsPaths::Join( intermediate, "embedded/" + ASSETCONVERTER::CVfsPaths::WithoutExtension( assetPath ) );
    path = ASSETCONVERTER::CVfsPaths::Join( path, "texture" + CORE::UInt32ToString( index ) + "." + extension );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
    if ( !vfs.StoreAsFile( path, content, 0, true ) )
    {
        m_report.AddWarning( SourceName, m_materialName, "the texture *" + CORE::UInt32ToString( index ) + " inside the model cannot be extracted to " + path );
        return CORE::CString::Empty;
    }
    m_report.AddOutputFile( path, CORE::CString::StringVector() );
    m_embedded[ index ] = path;
    return path;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssimpMaterialReader::ResolveTextureFile( const aiMaterial& source, aiTextureType type, const CORE::CString& owner )
{GUCEF_TRACE;

    if ( source.GetTextureCount( type ) == 0 )
        return CORE::CString::Empty;
    aiString name;
    if ( AI_SUCCESS != source.GetTexture( type, 0, &name ) || 0 == name.length )
        return CORE::CString::Empty;

    CORE::CString path;
    const CORE::CString text = CAssimpConversions::ToString( name );
    if ( '*' == text.C_String()[ 0 ] )
    {
        path = ExtractEmbedded( (UInt32) atoi( text.C_String() + 1 ) );
        if ( path.IsNULLOrEmpty() )
            m_scene.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, text );
        return path;
    }

    path = m_resolver.Resolve( text );
    if ( path.IsNULLOrEmpty() )
    {
        // the name in another case, next to the model: the formats of assimp come from systems that compare names without the case
        const CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( ASSETCONVERTER::CVfsPaths::Normalize( text ) );
        const CORE::CString nextToModel = ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::FolderOf( m_modelPath ), name );
        path = CAssimpVfsIOSystem::ResolveFile( nextToModel.C_String() );
    }
    if ( path.IsNULLOrEmpty() )
    {
        m_report.AddWarning( SourceName, owner, "the texture file " + text + " is not in the pack: the slot stays empty" );
        m_scene.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, text );
        return CORE::CString::Empty;
    }
    return path;
}

/*-------------------------------------------------------------------------*/

Int32
CAssimpMaterialReader::AddFileTexture( const CORE::CString& path, ASSETCONVERTER::TTextureUsage usage, IMAGE::TWrapMode wrapU, IMAGE::TWrapMode wrapV )
{GUCEF_TRACE;

    const CORE::CString key = path + "|" + ASSETCONVERTER::ToString( usage ) + "|" + IMAGE::ToString( wrapU ) + IMAGE::ToString( wrapV );
    TTextureMap::const_iterator known = m_textures.find( key );
    if ( known != m_textures.end() )
        return (*known).second;

    ASSETCONVERTER::CAssetTexture result;
    result.m_name = ASSETCONVERTER::CVfsPaths::NameOf( path );
    result.m_sources.push_back( path );
    result.m_usage = usage;
    result.m_wrapS = wrapU;
    result.m_wrapT = wrapV;
    m_scene.m_textures.push_back( result );
    m_textures[ key ] = (Int32) m_scene.m_textures.size() - 1;

    // a file that was extracted from the model is not a file of the pack
    bool extracted = false;
    TEmbeddedMap::const_iterator e = m_embedded.begin();
    while ( e != m_embedded.end() && !extracted )
    {
        extracted = (*e).second == path;
        ++e;
    }
    if ( !extracted )
    {
        m_scene.AddDependency( path );
        m_scene.AddReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, path, CORE::CString::Empty );
    }
    return (Int32) m_scene.m_textures.size() - 1;
}

/*-------------------------------------------------------------------------*/

Int32
CAssimpMaterialReader::AddDerivedTexture( const CORE::CString::StringVector& sources, const GUCEF::vector< ASSETCONVERTER::CTextureOperation >& operations, const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString key = "derived";
    for ( size_t s=0; s<sources.size(); ++s )
        key += "|" + sources[ s ];
    for ( size_t o=0; o<operations.size(); ++o )
        key += "|" + operations[ o ].ToKeyText();
    TTextureMap::const_iterator known = m_textures.find( key );
    if ( known != m_textures.end() )
        return (*known).second;

    ASSETCONVERTER::CAssetTexture result;
    result.m_name = name;
    result.m_sources = sources;
    result.m_operations = operations;
    result.m_usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
    m_scene.m_textures.push_back( result );
    m_textures[ key ] = (Int32) m_scene.m_textures.size() - 1;
    for ( size_t s=0; s<sources.size(); ++s )
    {
        m_scene.AddDependency( sources[ s ] );
        m_scene.AddReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, sources[ s ], CORE::CString::Empty );
    }
    return (Int32) m_scene.m_textures.size() - 1;
}

/*-------------------------------------------------------------------------*/

bool
CAssimpMaterialReader::SetReference( const aiMaterial& source, aiTextureType type, ASSETCONVERTER::TTextureUsage usage, ASSETCONVERTER::CAssetTextureReference& reference, const CORE::CString& owner )
{GUCEF_TRACE;

    const CORE::CString path = ResolveTextureFile( source, type, owner );
    if ( path.IsNULLOrEmpty() )
        return false;

    aiString name;
    aiTextureMapping mapping = aiTextureMapping_UV;
    unsigned int uvIndex = 0;
    ai_real blend = 1.0f;
    aiTextureOp operation = aiTextureOp_Multiply;
    aiTextureMapMode mode[ 3 ] = { aiTextureMapMode_Wrap, aiTextureMapMode_Wrap, aiTextureMapMode_Wrap };
    source.GetTexture( type, 0, &name, &mapping, &uvIndex, &blend, &operation, mode );

    const Int32 index = AddFileTexture( path, usage, ToWrapMode( mode[ 0 ] ), ToWrapMode( mode[ 1 ] ) );
    reference.textureIndex = index;
    reference.texCoord = uvIndex < ASSETCONVERTER::CAssetSubMesh::MaxUvSets ? uvIndex : 0;
    if ( aiTextureMapping_UV != mapping )
        m_report.AddApproximation( SourceName, owner, "the texture " + CAssimpConversions::ToString( name ) + " is not mapped with a UV set: the first UV set is used" );

    // the transform of the texture coordinates, in the V up space of assimp, as a transform of the V down space of glTF
    aiUVTransform transform;
    if ( AI_SUCCESS == source.Get( AI_MATKEY_UVTRANSFORM( type, 0 ), transform ) )
    {
        if ( fabs( transform.mRotation ) > 1e-5 )
        {
            m_report.AddApproximation( SourceName, owner, "the texture " + CAssimpConversions::ToString( name ) + " has a rotated UV transform: it is not carried" );
        }
        else
        if ( fabs( transform.mScaling.x - 1.0f ) > 1e-6 || fabs( transform.mScaling.y - 1.0f ) > 1e-6 || fabs( transform.mTranslation.x ) > 1e-6 || fabs( transform.mTranslation.y ) > 1e-6 )
        {
            reference.hasTransform = true;
            reference.tiling[ 0 ] = (Float32) transform.mScaling.x;
            reference.tiling[ 1 ] = (Float32) transform.mScaling.y;
            reference.offset[ 0 ] = (Float32) transform.mTranslation.x;
            reference.offset[ 1 ] = 1.0f - (Float32) transform.mScaling.y - (Float32) transform.mTranslation.y;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssimpMaterialReader::AddPackedMetalRoughness( const aiMaterial& source, ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    const CORE::CString roughnessFile = ResolveTextureFile( source, aiTextureType_DIFFUSE_ROUGHNESS, material.m_name );
    const CORE::CString metalnessFile = ResolveTextureFile( source, aiTextureType_METALNESS, material.m_name );
    if ( roughnessFile.IsNULLOrEmpty() && metalnessFile.IsNULLOrEmpty() )
        return;

    // glTF: G roughness, B metallic. A missing channel is 1, so the factor of the material decides.
    CORE::CString::StringVector sources;
    GUCEF::vector< ASSETCONVERTER::CTextureOperation > operations;
    if ( !roughnessFile.IsNULLOrEmpty() && !metalnessFile.IsNULLOrEmpty() )
    {
        sources.push_back( roughnessFile );
        sources.push_back( metalnessFile );
        const Int32 packSources[ 4 ] = { -1, 0, 1, -1 };
        const UInt32 packChannels[ 4 ] = { 0, 0, 0, 0 };
        operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( packSources, packChannels ) );
    }
    else
    if ( !roughnessFile.IsNULLOrEmpty() )
    {
        sources.push_back( roughnessFile );
        operations.push_back( ASSETCONVERTER::CTextureOperation::Swizzle( "1R11" ) );
    }
    else
    {
        sources.push_back( metalnessFile );
        operations.push_back( ASSETCONVERTER::CTextureOperation::Swizzle( "11R1" ) );
    }

    const Int32 index = AddDerivedTexture( sources, operations, ASSETCONVERTER::CVfsPaths::StemOf( sources[ 0 ] ) + "_metallicRoughness" );
    if ( index >= 0 )
        material.m_metallicRoughnessTexture = ASSETCONVERTER::CAssetTextureReference( index );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSIMP */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
