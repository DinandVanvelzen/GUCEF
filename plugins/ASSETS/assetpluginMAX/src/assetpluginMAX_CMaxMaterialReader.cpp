/*
 *  assetpluginMAX: the materials and textures of a 3ds Max file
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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "assetpluginMAX_Ids.h"

#include "assetpluginMAX_CMaxMaterialReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "max";

/** The names of the map slots of a Standard material, in order */
static const char* const MapSlotNames[] =
{
    "ambient", "diffuse", "specular colour", "specular level", "glossiness", "self-illumination", "opacity", "filter colour", "bump", "reflection", "refraction", "displacement"
};

Float32
Clamp01( Float32 value )
{GUCEF_TRACE;

    return value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
}

UInt32
CommonPrefix( const CORE::CString& a, const CORE::CString& b )
{GUCEF_TRACE;

    const char* x = a.C_String();
    const char* y = b.C_String();
    UInt32 length = 0;
    while ( '\0' != x[ length ] && x[ length ] == y[ length ] )
        ++length;
    return length;
}

bool
IsDefaultUv( Float32 value, Float32 defaultValue )
{GUCEF_TRACE;

    return value - defaultValue < 1e-6f && defaultValue - value < 1e-6f;
}

}

/*-------------------------------------------------------------------------*/

CMaxMaterialReader::CMaxMaterialReader( const CMaxScene& scene                              ,
                                        const CMaxAssetMetaData& assets                     ,
                                        const CORE::CString& maxPath                        ,
                                        ASSETCONVERTER::CAssetPackContext& context          ,
                                        ASSETCONVERTER::CAssetScene& output                 ,
                                        ASSETCONVERTER::CConversionReport& report           )
    : m_scene( scene )
    , m_assets( assets )
    , m_maxPath( maxPath )
    , m_context( context )
    , m_output( output )
    , m_report( report )
    , m_materials()
    , m_textures()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaxMaterialReader::GetMaterialName( Int32 object ) const
{GUCEF_TRACE;

    const CMaxChunkTree& tree = m_scene.GetTree();
    const Int32 info = m_scene.FindObjectChunk( (UInt32) object, ChunkMaterialInfo );
    const Int32 name = info < 0 ? -1 : tree.FindChild( (UInt32) info, ChunkMaterialName );
    CORE::CString text = name < 0 ? CORE::CString::Empty : tree.ReadUtf16String( (UInt32) name );
    if ( text.IsNULLOrEmpty() )
        text = "material" + CORE::Int32ToString( object );
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CMaxMaterialReader::ReadNodeMaterial( Int32 materialObject, TInt32Vector& materialIds, TInt32Vector& materials )
{GUCEF_TRACE;

    materialIds.clear();
    materials.clear();
    if ( materialObject < 0 )
        return false;
    const CMaxClass* materialClass = m_scene.GetObjectClass( (UInt32) materialObject );
    if ( GUCEF_NULL == materialClass )
        return false;

    if ( materialClass->IsOfFamily( SuperClassMaterial, ClassMultiMaterialA ) )
    {
        CMaxScene::TReferenceVector references;
        m_scene.GetReferences( (UInt32) materialObject, references );
        CMaxParamBlock block;
        CMaxParamBlock::TInt32Vector ids;
        if ( !references.empty() && block.Load( m_scene, references[ 0 ] ) )
            block.GetIntArray( MultiMaterialIds, ids );
        for ( size_t s=1; s<references.size(); ++s )
        {
            materialIds.push_back( s - 1 < ids.size() ? ids[ s - 1 ] : (Int32) ( s - 1 ) );
            materials.push_back( references[ s ] >= 0 ? ReadMaterial( references[ s ] ) : -1 );
        }
        return !materials.empty();
    }
    materials.push_back( ReadMaterial( materialObject ) );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CMaxMaterialReader::ReadMaterial( Int32 object )
{GUCEF_TRACE;

    TMaterialMap::const_iterator known = m_materials.find( object );
    if ( known != m_materials.end() )
        return (*known).second;

    ASSETCONVERTER::CAssetMaterial material;
    material.m_name = GetMaterialName( object );
    const CMaxClass* materialClass = m_scene.GetObjectClass( (UInt32) object );
    if ( GUCEF_NULL != materialClass )
        material.m_source.shaderName = materialClass->name;
    if ( GUCEF_NULL != materialClass && materialClass->IsOfFamily( SuperClassMaterial, ClassStandardMaterialA ) )
    {
        ReadStandardMaterial( object, material );
    }
    else
    {
        m_report.AddApproximation( SourceName, material.m_name, "the material class \"" + ( GUCEF_NULL != materialClass ? materialClass->name : CORE::CString( "unknown" ) ) +
                                   "\" is not converted: the material has the default appearance" );
    }
    m_output.m_materials.push_back( material );
    const Int32 index = (Int32) m_output.m_materials.size() - 1;
    m_materials[ object ] = index;
    return index;
}

/*-------------------------------------------------------------------------*/

void
CMaxMaterialReader::ReadStandardMaterial( Int32 object, ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    CMaxScene::TReferenceVector references;
    m_scene.GetReferences( (UInt32) object, references );
    Int32 texmaps = -1;
    CMaxParamBlock shader;
    CMaxParamBlock basic;
    CMaxParamBlock extended;
    for ( size_t r=0; r<references.size(); ++r )
    {
        const CMaxClass* referenced = references[ r ] >= 0 ? m_scene.GetObjectClass( (UInt32) references[ r ] ) : GUCEF_NULL;
        if ( GUCEF_NULL == referenced )
            continue;
        if ( referenced->IsOfFamily( SuperClassTexmapSet, ClassTexmapSetA ) )
        {
            texmaps = references[ r ];
        }
        else if ( SuperClassShader == referenced->superClassId )
        {
            shader.Load( m_scene, m_scene.GetReference( (UInt32) references[ r ], 0 ) );
        }
        else
        {
            CMaxParamBlock block;
            if ( block.Load( m_scene, references[ r ] ) && StdMaterialDescriptor == block.GetDescriptorId() )
            {
                if ( StdMaterialBlockBasic == block.GetBlockIndex() )
                    basic = block;
                else if ( StdMaterialBlockExtended == block.GetBlockIndex() )
                    extended = block;
            }
        }
    }

    Float32 diffuse[ 3 ] = { 0.8f, 0.8f, 0.8f };
    shader.GetFloats( ShaderDiffuse, 3, diffuse );
    Float32 opacity = 1.0f;
    extended.GetFloat( StdMaterialOpacity, opacity );
    opacity = Clamp01( opacity );
    for ( UInt32 c=0; c<3; ++c )
        material.m_baseColorFactor[ c ] = Clamp01( diffuse[ c ] );
    material.m_baseColorFactor[ 3 ] = opacity;
    if ( opacity < 1.0f )
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
    Int32 twoSided = 0;
    basic.GetInt( StdMaterialTwoSided, twoSided );
    material.m_doubleSided = 0 != twoSided;

    // the self illumination: a colour, or the diffuse colour by an amount
    Int32 useColour = 0;
    Float32 amount = 0.0f;
    Float32 illumination[ 3 ] = { 0.0f, 0.0f, 0.0f };
    shader.GetInt( ShaderUseSelfIllumColour, useColour );
    shader.GetFloat( ShaderSelfIllumAmount, amount );
    shader.GetFloats( ShaderSelfIllumColour, 3, illumination );
    for ( UInt32 c=0; c<3; ++c )
        material.m_emissiveFactor[ c ] = Clamp01( 0 != useColour ? illumination[ c ] : diffuse[ c ] * amount );

    // Blinn and Phong shading has no metal: the roughness follows from the specular level and the glossiness
    Float32 level = 0.0f;
    Float32 glossiness = 0.0f;
    shader.GetFloat( ShaderSpecularLevel, level );
    shader.GetFloat( ShaderGlossiness, glossiness );
    material.m_metallicFactor = 0.0f;
    material.m_roughnessFactor = level <= 0.0f ? 1.0f : 1.0f - Clamp01( glossiness );
    if ( level > 0.0f )
        m_report.AddApproximation( SourceName, material.m_name, "roughness is 1 - glossiness of the Standard material; the specular level only decides whether there is a highlight" );

    if ( texmaps >= 0 )
        ReadMaps( texmaps, material );
}

/*-------------------------------------------------------------------------*/

void
CMaxMaterialReader::ReadMaps( Int32 texmaps, ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    CMaxScene::TReferenceVector slots;
    m_scene.GetReferences( (UInt32) texmaps, slots );
    for ( size_t s=1; s<slots.size(); s+=2 )
    {
        if ( slots[ s ] < 0 )
            continue;
        const UInt32 map = (UInt32) s / 2;
        const CORE::CString slotName = map < sizeof( MapSlotNames ) / sizeof( MapSlotNames[ 0 ] ) ? CORE::CString( MapSlotNames[ map ] ) : "map slot " + CORE::UInt32ToString( map );
        ASSETCONVERTER::CAssetTextureReference reference;
        if ( TexmapDiffuse == map )
        {
            if ( ReadBitmap( slots[ s ], material.m_name, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, reference ) )
                material.m_baseColorTexture = reference;
        }
        else if ( TexmapSelfIllumination == map )
        {
            if ( ReadBitmap( slots[ s ], material.m_name, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, reference ) )
            {
                material.m_emissiveTexture = reference;
                material.m_emissiveFactor[ 0 ] = material.m_emissiveFactor[ 1 ] = material.m_emissiveFactor[ 2 ] = 1.0f;
            }
        }
        else
        {
            m_report.AddSkipped( SourceName, material.m_name, "the " + slotName + " map is not converted: the Standard (Legacy) shading of the " + slotName + " map has no equivalent in the material model" );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CMaxMaterialReader::ReadBitmap( Int32 bitmap, const CORE::CString& owner, ASSETCONVERTER::TTextureUsage usage, ASSETCONVERTER::CAssetTextureReference& reference )
{GUCEF_TRACE;

    const CMaxClass* bitmapClass = m_scene.GetObjectClass( (UInt32) bitmap );
    if ( GUCEF_NULL == bitmapClass || !bitmapClass->IsOfFamily( SuperClassTexmap, ClassBitmapA ) )
    {
        m_report.AddSkipped( SourceName, owner, "the map of the class \"" + ( GUCEF_NULL != bitmapClass ? bitmapClass->name : CORE::CString( "unknown" ) ) + "\" is not converted: only Bitmap maps are" );
        return false;
    }

    // the asset identifier of the file is in one of the parameter blocks of the Bitmap
    const CMaxChunkTree& tree = m_scene.GetTree();
    CMaxScene::TReferenceVector references;
    m_scene.GetReferences( (UInt32) bitmap, references );
    const UInt8* identifier = GUCEF_NULL;
    for ( size_t r=0; r<references.size() && GUCEF_NULL == identifier; ++r )
    {
        const CMaxClass* referenced = references[ r ] >= 0 ? m_scene.GetObjectClass( (UInt32) references[ r ] ) : GUCEF_NULL;
        const Int32 chunk = references[ r ] >= 0 ? m_scene.GetObjectChunk( (UInt32) references[ r ] ) : -1;
        if ( GUCEF_NULL == referenced || chunk < 0 || !referenced->IsOfFamily( SuperClassParamBlock2, 0x82 ) )
            continue;
        const Int32 container = tree.FindDescendant( (UInt32) chunk, ChunkBitmapAssetContainer );
        const Int32 id = container < 0 ? -1 : tree.FindChild( (UInt32) container, ChunkBitmapAssetId );
        if ( id >= 0 && CMaxAssetMetaData::IdentifierSize == tree.GetDataSize( (UInt32) id ) )
            identifier = tree.GetData( (UInt32) id );
    }
    CORE::CString type;
    CORE::CString path;
    CORE::CString savedPath;
    if ( GUCEF_NULL == identifier || !m_assets.FindPaths( identifier, type, path, savedPath ) )
    {
        m_report.AddWarning( SourceName, owner, "a Bitmap has no file in the asset records of the file: the slot stays empty" );
        return false;
    }

    const CORE::CString resolved = ResolveFile( path, savedPath );
    if ( resolved.IsNULLOrEmpty() )
    {
        m_report.AddWarning( SourceName, owner, "the texture file " + path + " is not in the pack: the slot stays empty" );
        m_output.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, path );
        return false;
    }

    const CORE::CString key = resolved + "|" + ASSETCONVERTER::ToString( usage );
    Int32 texture = -1;
    TTextureMap::const_iterator known = m_textures.find( key );
    if ( known != m_textures.end() )
    {
        texture = (*known).second;
    }
    else
    {
        ASSETCONVERTER::CAssetTexture result;
        result.m_name = ASSETCONVERTER::CVfsPaths::NameOf( resolved );
        result.m_sources.push_back( resolved );
        result.m_usage = usage;
        m_output.m_textures.push_back( result );
        texture = (Int32) m_output.m_textures.size() - 1;
        m_textures[ key ] = texture;
        m_output.AddDependency( resolved );
        m_output.AddReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, resolved, path );
    }
    reference = ASSETCONVERTER::CAssetTextureReference( texture );
    ReadPlacement( bitmap, reference );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMaxMaterialReader::ReadPlacement( Int32 bitmap, ASSETCONVERTER::CAssetTextureReference& reference )
{GUCEF_TRACE;

    CMaxScene::TReferenceVector references;
    m_scene.GetReferences( (UInt32) bitmap, references );
    for ( size_t r=0; r<references.size(); ++r )
    {
        const CMaxClass* referenced = references[ r ] >= 0 ? m_scene.GetObjectClass( (UInt32) references[ r ] ) : GUCEF_NULL;
        if ( GUCEF_NULL == referenced || !referenced->IsOfFamily( SuperClassUvGen, ClassPlacementA ) )
            continue;

        // the map channel: 1 is the first texture coordinate set
        UInt32 channel = 1;
        const Int32 channelChunk = m_scene.FindObjectChunk( (UInt32) references[ r ], ChunkUvGenMapChannel );
        if ( channelChunk >= 0 )
            m_scene.GetTree().ReadUInt32( (UInt32) channelChunk, 0, channel );
        reference.texCoord = channel >= 1 ? channel - 1 : 0;

        CMaxParamBlock block;
        if ( !block.Load( m_scene, m_scene.GetReference( (UInt32) references[ r ], 0 ) ) )
            return;
        Float32 offsetU = 0.0f, offsetV = 0.0f, tilingU = 1.0f, tilingV = 1.0f, angle = 0.0f;
        block.GetFloat( PlacementOffsetU, offsetU );
        block.GetFloat( PlacementOffsetV, offsetV );
        block.GetFloat( PlacementTilingU, tilingU );
        block.GetFloat( PlacementTilingV, tilingV );
        block.GetFloat( PlacementAngleW, angle );
        if ( IsDefaultUv( offsetU, 0.0f ) && IsDefaultUv( offsetV, 0.0f ) && IsDefaultUv( tilingU, 1.0f ) && IsDefaultUv( tilingV, 1.0f ) && IsDefaultUv( angle, 0.0f ) )
            return;
        reference.hasTransform = true;
        reference.offset[ 0 ] = offsetU;
        reference.offset[ 1 ] = -offsetV;
        reference.tiling[ 0 ] = tilingU;
        reference.tiling[ 1 ] = tilingV;
        reference.rotation = -angle;
        m_report.AddApproximation( SourceName, ASSETCONVERTER::CVfsPaths::NameOf( m_maxPath ), "the offset, tiling and angle of a Placement are taken as they are stored: the pivot of the tiling is not verified against a file" );
        return;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaxMaterialReader::ResolveFile( const CORE::CString& name, const CORE::CString& savedName ) const
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = ASSETCONVERTER::CVfsPaths::FolderOf( m_maxPath );
    const CORE::CString names[ 2 ] = { name.ReplaceChar( '\\', '/' ), savedName.ReplaceChar( '\\', '/' ) };

    // the file next to the .max file, by its name; the paths in the file are those of the computer of the artist
    for ( UInt32 n=0; n<2; ++n )
    {
        if ( names[ n ].IsNULLOrEmpty() )
            continue;
        const CORE::CString sibling = ASSETCONVERTER::CVfsPaths::Join( folder, ASSETCONVERTER::CVfsPaths::NameOf( names[ n ] ) );
        if ( vfs.FileExists( sibling ) )
            return sibling;
    }

    // the same file name somewhere in the pack: the nearest to the .max file
    for ( UInt32 n=0; n<2; ++n )
    {
        CORE::CString::StringVector candidates;
        if ( names[ n ].IsNULLOrEmpty() || !m_context.FindFilesByName( ASSETCONVERTER::CVfsPaths::NameOf( names[ n ] ), candidates ) )
            continue;
        CORE::CString best;
        UInt32 bestLength = 0;
        for ( size_t c=0; c<candidates.size(); ++c )
        {
            const UInt32 length = CommonPrefix( candidates[ c ], folder );
            if ( best.IsNULLOrEmpty() || length > bestLength )
            {
                best = candidates[ c ];
                bestLength = length;
            }
        }
        return best;
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
