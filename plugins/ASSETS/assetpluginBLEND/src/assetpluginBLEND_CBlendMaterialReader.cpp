/*
 *  assetpluginBLEND: The materials of a Blender file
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

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREOPERATION_H
#include "AssetConverterLib_CTextureOperation.h"
#define ASSETCONVERTERLIB_CTEXTUREOPERATION_H
#endif /* ASSETCONVERTERLIB_CTEXTUREOPERATION_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEEVALUATOR_H
#include "assetpluginBLEND_CBlendNodeEvaluator.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEEVALUATOR_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEEVALUATOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRULES_H
#include "assetpluginBLEND_CBlendShaderRules.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRULES_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRULES_H ? */

#include "assetpluginBLEND_CBlendMaterialReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "blend";

/** Material.blend_method of the files before 4.2 */
static const Int64 BlendMethodOpaque = 0;
static const Int64 BlendMethodClip = 1;
static const Int64 BlendMethodHashed = 2;

/** The first version that has Material.surface_render_method in place of the blend method */
static const UInt32 VersionWithRenderMethod = 402;

/** Blender 2.80 is the first version without Blender Internal materials */
static const UInt32 VersionWithCollections = 280;

/** The number of texture slots of a Blender Internal material (MAX_MTEX) */
static const UInt32 MaxTextureSlots = 18;

/** Material.blend_flag: backfaces are culled */
static const Int64 BlendFlagCullBackface = 1 << 2;

/** Image.alpha_mode: the pixels of the file are premultiplied */
static const Int64 ImageAlphaPremultiplied = 1;

/** NodeTexImage.extension */
static const Int64 ExtensionRepeat = 0;
static const Int64 ExtensionExtend = 1;
static const Int64 ExtensionClip = 2;
static const Int64 ExtensionMirror = 3;

/** The Mapping node: the vector types */
static const Int64 MappingPoint = 0;
static const Int64 MappingVector = 2;

/** The values that make a texture only of the first channel a scalar: a colour image that feeds a scalar socket is read as its red channel */
CBlendNodeValue
ScalarOf( const CBlendNodeValue& value )
{
    CBlendNodeValue scalar = value;
    if ( scalar.IsImage() && -1 == scalar.GetImageChannel() )
        scalar.SetImageChannel( 0 );
    return scalar;
}

/** The number of a constant slot, or the fallback for a slot that has none or that a texture drives */
Float32
NumberOf( const CBlendShaderResult& shader, CBlendShaderResult::ESlot slot, Float32 fallback )
{
    const CBlendNodeValue& value = shader.GetSlot( slot );
    return value.IsConstant() ? value.GetConstant( 0 ) : fallback;
}

}

/*-------------------------------------------------------------------------*/

CBlendMaterialReader::CBlendMaterialReader( CBlendImageReader& images, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    : m_images( images )
    , m_scene( scene )
    , m_report( report )
    , m_materials()
    , m_textures()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBlendMaterialReader::ReadMapping( const CBlendNodeValue& value, const CORE::CString& materialName, ASSETCONVERTER::CAssetTextureReference& reference )
{GUCEF_TRACE;

    const CBlendStructView& mapping = value.GetMappingNode();
    if ( !mapping.IsValid() )
        return;
    const CBlendStructView storage = mapping.Deref( "storage" );
    Int64 type = mapping.GetInt( "custom1", MappingPoint );
    Float32 location[ 3 ] = { 0, 0, 0 }, rotation[ 3 ] = { 0, 0, 0 }, scale[ 3 ] = { 1, 1, 1 };
    if ( storage.IsValid() )
    {
        // the mapping node of the versions before 2.81 keeps its values in a struct
        type = storage.GetInt( "type", MappingPoint );
        storage.GetFloats( "loc", location, 3 );
        storage.GetFloats( "rot", rotation, 3 );
        storage.GetFloats( "size", scale, 3 );
    }
    else
    {
        const char* const names[ 3 ] = { "Location", "Rotation", "Scale" };
        Float32* const targets[ 3 ] = { location, rotation, scale };
        for ( UInt32 n=0; n<3; ++n )
        {
            CBlendStructView socket;
            if ( !CBlendNodeGraph::FindSocket( mapping, true, names[ n ], socket ) )
                continue;
            Float32 numbers[ 4 ] = { 0, 0, 0, 0 };
            if ( CBlendNodeGraph::ReadSocketValue( socket, numbers ) >= 3 )
                for ( UInt32 i=0; i<3; ++i )
                    targets[ n ][ i ] = numbers[ i ];
        }
    }
    if ( MappingPoint != type && MappingVector != type )
    {
        m_report.AddApproximation( SourceName, materialName, "a Mapping node of the type texture or normal is not carried over: the image is read with the UV map as it is" );
        return;
    }
    if ( MappingVector == type )
        location[ 0 ] = location[ 1 ] = 0.0f;

    // the mapping works on the coordinates with V up, the model has V down: the transform is turned over to the V down coordinates
    const Float32 sine = (Float32) sin( (Float64) rotation[ 2 ] );
    const Float32 cosine = (Float32) cos( (Float64) rotation[ 2 ] );
    const Float32 offsetX = location[ 0 ] - sine * scale[ 1 ];
    const Float32 offsetY = 1.0f - location[ 1 ] - cosine * scale[ 1 ];
    if ( 0.0f == offsetX && 0.0f == offsetY && 1.0f == scale[ 0 ] && 1.0f == scale[ 1 ] && 0.0f == rotation[ 2 ] )
        return;
    reference.hasTransform = true;
    reference.offset[ 0 ] = offsetX;
    reference.offset[ 1 ] = offsetY;
    reference.tiling[ 0 ] = scale[ 0 ];
    reference.tiling[ 1 ] = scale[ 1 ];
    reference.rotation = rotation[ 2 ];
    if ( 0.0f != rotation[ 0 ] || 0.0f != rotation[ 1 ] || 1.0f != scale[ 2 ] )
        m_report.AddApproximation( SourceName, materialName, "a Mapping node rotates around the X or Y axis: only the rotation around Z is carried over" );
}

/*-------------------------------------------------------------------------*/

Int32
CBlendMaterialReader::MakeTexture( const CBlendNodeValue* channels[ 4 ], ASSETCONVERTER::TTextureUsage usage, const CORE::CString& suffix, ASSETCONVERTER::CAssetTextureReference& reference, const CORE::CString& materialName )
{GUCEF_TRACE;

    CORE::CString::StringVector sources;
    Int32 sourceOf[ 4 ] = { -1, -1, -1, -1 };
    UInt32 sourceChannel[ 4 ] = { 0, 1, 2, 3 };
    const CBlendNodeValue* first = GUCEF_NULL;
    bool isPremultiplied = false;
    for ( UInt32 c=0; c<4; ++c )
    {
        const CBlendNodeValue* value = channels[ c ];
        if ( GUCEF_NULL == value || !value->IsImage() )
            continue;
        const CBlendStructView image = value->GetImageNode().Deref( "id" );
        const CORE::CString path = m_images.Resolve( image );
        if ( path.IsNULLOrEmpty() )
        {
            m_report.AddWarning( SourceName, materialName, "the image " + image.GetIdName() + " has no file: the slot has no texture" );
            continue;
        }
        Int32 index = -1;
        for ( size_t s=0; s<sources.size(); ++s )
            if ( sources[ s ] == path )
                index = (Int32) s;
        if ( index < 0 )
        {
            sources.push_back( path );
            index = (Int32) sources.size() - 1;
        }
        sourceOf[ c ] = index;
        sourceChannel[ c ] = value->GetImageChannel() < 0 ? c : (UInt32) value->GetImageChannel();
        if ( GUCEF_NULL == first )
            first = value;
        isPremultiplied = isPremultiplied || ImageAlphaPremultiplied == image.GetInt( "alpha_mode" );
    }
    if ( sources.empty() || GUCEF_NULL == first )
        return -1;

    // one picture with every channel where it is needs no packing
    bool isPlain = 1 == sources.size();
    for ( UInt32 c=0; c<4; ++c )
        if ( sourceOf[ c ] >= 0 && sourceChannel[ c ] != c )
            isPlain = false;

    ASSETCONVERTER::CAssetTexture::TOperationVector operations;
    if ( isPlain )
    {
        if ( isPremultiplied )
            operations.push_back( ASSETCONVERTER::CTextureOperation::UnpremultiplyAlpha( ASSETCONVERTER::TEXTUREUSAGE_COLOUR == usage ? IMAGE::COLOURSPACE_SRGB : IMAGE::COLOURSPACE_LINEAR ) );
    }
    else
    {
        Int32 packSources[ 4 ] = { -1, -1, -1, -1 };
        UInt32 packChannels[ 4 ] = { 0, 0, 0, 0 };
        for ( UInt32 c=0; c<4; ++c )
        {
            packSources[ c ] = sourceOf[ c ];
            packChannels[ c ] = sourceChannel[ c ];
        }
        operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( packSources, packChannels ) );
    }
    for ( UInt32 c=0; c<4; ++c )
    {
        const CBlendNodeValue* value = channels[ c ];
        if ( GUCEF_NULL == value )
            continue;
        if ( value->IsImage() && sourceOf[ c ] >= 0 && !value->IsIdentityScaleBias() )
        {
            operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 1u << c, value->GetScale(), value->GetBias() ) );
            if ( ASSETCONVERTER::TEXTUREUSAGE_COLOUR == usage && c < 3 )
                m_report.AddApproximation( SourceName, materialName, "a colour image is scaled or inverted by nodes: the operation is applied to the encoded colour values" );
        }
        else
        if ( value->IsConstant() )
        {
            // a channel that no image fills: the constant, which the packing leaves as 0 (1 for alpha)
            const Float32 constant = value->GetConstant( 0 );
            if ( isPlain || constant != ( 3 == c ? 1.0f : 0.0f ) )
                operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 1u << c, 0.0f, constant ) );
        }
    }

    // the wrap mode of the first image
    const CBlendStructView storage = first->GetImageNode().Deref( "storage" );
    const Int64 extension = storage.GetInt( "extension", ExtensionRepeat );
    IMAGE::TWrapMode wrap = IMAGE::WRAPMODE_REPEAT;
    if ( ExtensionExtend == extension || ExtensionClip == extension )
        wrap = IMAGE::WRAPMODE_CLAMP;
    else
    if ( ExtensionMirror == extension )
        wrap = IMAGE::WRAPMODE_MIRROR;
    if ( ExtensionClip == extension )
        m_report.AddApproximation( SourceName, materialName, "an image extension of the type clip is carried over as clamp" );
    if ( 0 != storage.GetInt( "projection", 0 ) )
        m_report.AddApproximation( SourceName, materialName, "an image that is projected as a box, sphere or tube is read with the UV map" );
    if ( 0 != storage.GetInt( "interpolation", 0 ) )
        m_report.AddApproximation( SourceName, materialName, "an image that is not interpolated linearly (closest, cubic, smart) is read with the sampling of the target" );

    CORE::CString key = CORE::Int32ToString( (Int32) usage ) + "|" + CORE::Int32ToString( (Int32) wrap ) + "|" + suffix;
    for ( size_t s=0; s<sources.size(); ++s )
        key += "|" + sources[ s ];
    for ( size_t o=0; o<operations.size(); ++o )
        key += "|" + operations[ o ].ToKeyText();
    TTextureMap::const_iterator known = m_textures.find( key );
    Int32 textureIndex = -1;
    if ( known != m_textures.end() )
        textureIndex = (*known).second;
    else
    {
        ASSETCONVERTER::CAssetTexture texture;
        texture.m_name = suffix.IsNULLOrEmpty() ? ASSETCONVERTER::CVfsPaths::NameOf( sources[ 0 ] ) : ASSETCONVERTER::CVfsPaths::StemOf( sources[ 0 ] ) + "_" + suffix;
        texture.m_sources = sources;
        texture.m_operations = operations;
        texture.m_usage = usage;
        texture.m_wrapS = wrap;
        texture.m_wrapT = wrap;
        m_scene.m_textures.push_back( texture );
        textureIndex = (Int32) m_scene.m_textures.size() - 1;
        m_textures[ key ] = textureIndex;
    }
    reference = ASSETCONVERTER::CAssetTextureReference( textureIndex, 0 );
    ReadMapping( *first, materialName, reference );
    return textureIndex;
}

/*-------------------------------------------------------------------------*/

CBlendNodeValue
CBlendMaterialReader::ReadOcclusion( const CBlendNodeGraph& graph, const CBlendNodeEvaluator& evaluator ) const
{GUCEF_TRACE;

    // the group that the glTF exporter of Blender reads the occlusion from
    CBlendNodeGraph::TViewVector nodes;
    CBlendNodeGraph::GetNodes( graph.GetTree(), nodes );
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        if ( "ShaderNodeGroup" != nodes[ n ].GetString( "idname" ) )
            continue;
        const CORE::CString groupName = nodes[ n ].Deref( "id" ).GetIdName();
        if ( "glTF Material Output" == groupName || "glTF Settings" == groupName )
            return evaluator.Evaluate( nodes[ n ], "Occlusion", CBlendNodeGraph::TViewVector() );
    }
    return CBlendNodeValue();
}

/*-------------------------------------------------------------------------*/

void
CBlendMaterialReader::ReadDisplacement( const CBlendNodeGraph& graph, const CBlendNodeEvaluator& evaluator, const CBlendStructView& output, ASSETCONVERTER::CAssetMaterial& result )
{GUCEF_TRACE;

    const CBlendNodeGraph::CSource source = graph.Trace( output, "Displacement", CBlendNodeGraph::TViewVector() );
    if ( !source.IsLinked() )
        return;
    const CORE::CString type = source.GetNode().GetString( "idname" );
    if ( "ShaderNodeDisplacement" != type )
    {
        m_report.AddSkipped( SourceName, result.m_name, "the displacement of the material comes from " + type + ": only the Displacement node is carried over" );
        return;
    }
    const CBlendNodeValue height = ScalarOf( evaluator.Evaluate( source.GetNode(), "Height", source.GetGroups() ) );
    const CBlendNodeValue midlevel = evaluator.Evaluate( source.GetNode(), "Midlevel", source.GetGroups() );
    const CBlendNodeValue scale = evaluator.Evaluate( source.GetNode(), "Scale", source.GetGroups() );
    if ( !height.IsImage() )
    {
        if ( height.IsUnsupported() )
            m_report.AddSkipped( SourceName, result.m_name, "the displacement height comes from " + height.GetUnsupportedNode() + ": it is not carried over" );
        return;
    }
    const CBlendNodeValue* channels[ 4 ] = { &height, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL };
    ASSETCONVERTER::CAssetTextureReference reference;
    const Int32 texture = MakeTexture( channels, ASSETCONVERTER::TEXTUREUSAGE_MASK, "", reference, result.m_name );
    if ( texture < 0 )
        return;
    CORE::CDataNode* extension = result.m_extensions.AddChild( "GUCEF_displacement", GUCEF_DATATYPE_OBJECT );
    extension->SetAttribute( "texture", texture );
    extension->SetAttribute( "texCoord", (Int32) reference.texCoord );
    extension->SetAttribute( "channel", (Int32) ( height.GetImageChannel() < 0 ? 0 : height.GetImageChannel() ) );
    extension->SetAttribute( "scale", scale.IsConstant() ? scale.GetConstant( 0 ) : 1.0f );
    extension->SetAttribute( "midlevel", midlevel.IsConstant() ? midlevel.GetConstant( 0 ) : 0.5f );
}

/*-------------------------------------------------------------------------*/

void
CBlendMaterialReader::ApplyAlphaMode( const CBlendStructView& material, bool isAlphaUsed, ASSETCONVERTER::CAssetMaterial& result )
{GUCEF_TRACE;

    result.m_alphaMode = ASSETCONVERTER::ALPHAMODE_OPAQUE;
    result.m_alphaCutoff = 0.5f;
    if ( !isAlphaUsed )
        return;
    const CBlendFile* file = material.GetFile();
    const bool hasRenderMethod = file->GetVersion() >= VersionWithRenderMethod && material.Has( "surface_render_method" );
    if ( hasRenderMethod )
    {
        result.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
        if ( 0 == material.GetInt( "surface_render_method" ) )
            m_report.AddApproximation( SourceName, result.m_name, "the material uses dithered transparency: it is carried over as alpha blending" );
        return;
    }
    const Int64 method = material.GetInt( "blend_method", BlendMethodOpaque );
    if ( BlendMethodOpaque == method )
        return;
    if ( BlendMethodClip == method )
    {
        result.m_alphaMode = ASSETCONVERTER::ALPHAMODE_MASK;
        result.m_alphaCutoff = (Float32) material.GetFloat( "alpha_threshold", 0.5 );
        return;
    }
    result.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
    if ( BlendMethodHashed == method )
        m_report.AddApproximation( SourceName, result.m_name, "the material uses alpha hashed transparency: it is carried over as alpha blending" );
}

/*-------------------------------------------------------------------------*/

void
CBlendMaterialReader::ApplyEmission( const CBlendShaderResult& shader, ASSETCONVERTER::CAssetMaterial& result )
{GUCEF_TRACE;

    const CBlendNodeValue& colour = shader.GetSlot( CBlendShaderResult::SLOT_EMISSIONCOLOR );
    if ( colour.IsNone() )
        return;
    const CBlendNodeValue& strengthValue = shader.GetSlot( CBlendShaderResult::SLOT_EMISSIONSTRENGTH );
    Float32 strength = 1.0f;
    if ( strengthValue.IsConstant() )
        strength = strengthValue.GetConstant( 0 );
    else
    if ( strengthValue.IsImage() )
        m_report.AddApproximation( SourceName, result.m_name, "the emission strength is driven by an image: a strength of 1 is used" );

    if ( colour.IsConstant() )
    {
        for ( UInt32 c=0; c<3; ++c )
            result.m_emissiveFactor[ c ] = colour.GetConstant( c );
    }
    else
    if ( colour.IsImage() )
    {
        const CBlendNodeValue* channels[ 4 ] = { &colour, &colour, &colour, GUCEF_NULL };
        ASSETCONVERTER::CAssetTextureReference reference;
        if ( MakeTexture( channels, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, "emissive", reference, result.m_name ) >= 0 )
            result.m_emissiveTexture = reference;
        for ( UInt32 c=0; c<3; ++c )
            result.m_emissiveFactor[ c ] = colour.GetTint( c );
    }
    // a strength below 1 darkens the colour, one above it is the strength of the extension
    if ( strength <= 0.0f )
    {
        result.m_emissiveFactor[ 0 ] = result.m_emissiveFactor[ 1 ] = result.m_emissiveFactor[ 2 ] = 0.0f;
        result.m_emissiveTexture = ASSETCONVERTER::CAssetTextureReference();
        result.m_emissiveStrength = 1.0f;
    }
    else
    if ( strength < 1.0f )
    {
        for ( UInt32 c=0; c<3; ++c )
            result.m_emissiveFactor[ c ] *= strength;
        result.m_emissiveStrength = 1.0f;
    }
    else
        result.m_emissiveStrength = strength;
}

/*-------------------------------------------------------------------------*/

void
CBlendMaterialReader::ApplyLayers( const CBlendShaderResult& shader, ASSETCONVERTER::CAssetMaterial& result )
{GUCEF_TRACE;

    static const CBlendShaderResult::ESlot driven[] =
    {
        CBlendShaderResult::SLOT_IOR, CBlendShaderResult::SLOT_SPECULAR, CBlendShaderResult::SLOT_TRANSMISSION, CBlendShaderResult::SLOT_COAT,
        CBlendShaderResult::SLOT_COATROUGHNESS, CBlendShaderResult::SLOT_SHEEN, CBlendShaderResult::SLOT_SHEENROUGHNESS, CBlendShaderResult::SLOT_ANISOTROPIC,
        CBlendShaderResult::SLOT_ANISOTROPICROTATION, CBlendShaderResult::SLOT_SUBSURFACE
    };
    for ( size_t d=0; d<sizeof( driven ) / sizeof( driven[ 0 ] ); ++d )
        if ( shader.GetSlot( driven[ d ] ).IsImage() )
            m_report.AddApproximation( SourceName, result.m_name, "a texture drives a layer of the shader (" + CORE::CString( CBlendShaderRules::GetSocketName( driven[ d ], true ) ) + "): the texture is not carried over" );

    const Float32 ior = NumberOf( shader, CBlendShaderResult::SLOT_IOR, 1.5f );
    if ( shader.HasSlot( CBlendShaderResult::SLOT_IOR ) && fabsf( ior - 1.5f ) > 1.0e-3f )
        result.m_extensions.AddChild( "KHR_materials_ior", GUCEF_DATATYPE_OBJECT )->SetAttribute( "ior", ior );

    // the specular level of Blender has its neutral value at 0.5, glTF at 1
    const Float32 specular = NumberOf( shader, CBlendShaderResult::SLOT_SPECULAR, 0.5f ) * 2.0f;
    const CBlendNodeValue& tint = shader.GetSlot( CBlendShaderResult::SLOT_SPECULARTINT );
    const bool hasTint = tint.IsConstant() && 3 <= tint.GetConstantCount() && ( 1.0f != tint.GetConstant( 0 ) || 1.0f != tint.GetConstant( 1 ) || 1.0f != tint.GetConstant( 2 ) );
    if ( shader.HasSlot( CBlendShaderResult::SLOT_SPECULAR ) && ( fabsf( specular - 1.0f ) > 1.0e-3f || hasTint ) )
    {
        CORE::CDataNode* node = result.m_extensions.AddChild( "KHR_materials_specular", GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "specularFactor", specular );
        if ( hasTint )
        {
            CORE::CDataNode* colour = node->AddChild( "specularColorFactor", GUCEF_DATATYPE_ARRAY );
            for ( UInt32 c=0; c<3; ++c )
                colour->AddValueAsChild( CORE::CVariant( tint.GetConstant( c ) ) );
        }
    }

    const Float32 transmission = NumberOf( shader, CBlendShaderResult::SLOT_TRANSMISSION, 0.0f );
    if ( transmission > 0.0f )
        result.m_extensions.AddChild( "KHR_materials_transmission", GUCEF_DATATYPE_OBJECT )->SetAttribute( "transmissionFactor", transmission );

    const Float32 coat = NumberOf( shader, CBlendShaderResult::SLOT_COAT, 0.0f );
    if ( coat > 0.0f )
    {
        CORE::CDataNode* node = result.m_extensions.AddChild( "KHR_materials_clearcoat", GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "clearcoatFactor", coat );
        node->SetAttribute( "clearcoatRoughnessFactor", NumberOf( shader, CBlendShaderResult::SLOT_COATROUGHNESS, 0.03f ) );
    }

    const Float32 sheen = NumberOf( shader, CBlendShaderResult::SLOT_SHEEN, 0.0f );
    if ( sheen > 0.0f )
    {
        CORE::CDataNode* node = result.m_extensions.AddChild( "KHR_materials_sheen", GUCEF_DATATYPE_OBJECT );
        const CBlendNodeValue& sheenTint = shader.GetSlot( CBlendShaderResult::SLOT_SHEENTINT );
        CORE::CDataNode* colour = node->AddChild( "sheenColorFactor", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 c=0; c<3; ++c )
        {
            // the layered model has a sheen colour, the model before it a tint between white and the base colour
            Float32 component = 1.0f;
            if ( sheenTint.IsConstant() && 3 <= sheenTint.GetConstantCount() )
                component = sheenTint.GetConstant( c );
            else
            if ( sheenTint.IsConstant() )
                component = MATH::Lerp< Float32 >( 1.0f, result.m_baseColorFactor[ c ], sheenTint.GetConstant( 0 ) );
            colour->AddValueAsChild( CORE::CVariant( component * sheen ) );
        }
        node->SetAttribute( "sheenRoughnessFactor", NumberOf( shader, CBlendShaderResult::SLOT_SHEENROUGHNESS, 0.5f ) );
    }

    const Float32 anisotropy = NumberOf( shader, CBlendShaderResult::SLOT_ANISOTROPIC, 0.0f );
    if ( anisotropy > 0.0f )
    {
        CORE::CDataNode* node = result.m_extensions.AddChild( "KHR_materials_anisotropy", GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "anisotropyStrength", anisotropy );
        node->SetAttribute( "anisotropyRotation", NumberOf( shader, CBlendShaderResult::SLOT_ANISOTROPICROTATION, 0.0f ) * MATH::CTMathConstants< Float32 >::TwoPi() );
    }

    if ( NumberOf( shader, CBlendShaderResult::SLOT_SUBSURFACE, 0.0f ) > 0.0f )
        m_report.AddSkipped( SourceName, result.m_name, "subsurface scattering of the shader is not carried over" );
}

/*-------------------------------------------------------------------------*/

void
CBlendMaterialReader::ApplyShader( const CBlendStructView& material, const CBlendShaderResult& shader, ASSETCONVERTER::CAssetMaterial& result )
{GUCEF_TRACE;

    // alpha: used when it is not a constant 1 and the material is not opaque
    CBlendNodeValue alpha = ScalarOf( shader.GetSlot( CBlendShaderResult::SLOT_ALPHA ) );
    if ( alpha.IsImage() && alpha.HasOtherCoordinates() )
        alpha.SetHasOtherCoordinates( false );
    const bool isAlphaUsed = !alpha.IsNone() && !alpha.IsUnsupported() && !( alpha.IsConstant() && alpha.GetConstant( 0 ) >= 1.0f );
    ApplyAlphaMode( material, isAlphaUsed, result );
    const bool hasAlpha = isAlphaUsed && ASSETCONVERTER::ALPHAMODE_OPAQUE != result.m_alphaMode;
    if ( hasAlpha && alpha.IsConstant() )
        result.m_baseColorFactor[ 3 ] = alpha.GetConstant( 0 );

    // base colour, with the alpha of an image in its alpha channel
    const CBlendNodeValue& base = shader.GetSlot( CBlendShaderResult::SLOT_BASECOLOR );
    CBlendNodeValue white;
    white.SetConstant( 1.0f );
    if ( base.IsConstant() )
        for ( UInt32 c=0; c<3; ++c )
            result.m_baseColorFactor[ c ] = base.GetConstant( c );
    const bool isAlphaImage = hasAlpha && alpha.IsImage();
    if ( base.IsImage() || isAlphaImage )
    {
        const CBlendNodeValue* channels[ 4 ];
        channels[ 0 ] = channels[ 1 ] = channels[ 2 ] = base.IsImage() ? &base : &white;
        channels[ 3 ] = isAlphaImage ? &alpha : GUCEF_NULL;
        ASSETCONVERTER::CAssetTextureReference reference;
        if ( MakeTexture( channels, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, "", reference, result.m_name ) >= 0 )
        {
            result.m_baseColorTexture = reference;
            if ( base.IsImage() )
                for ( UInt32 c=0; c<3; ++c )
                    result.m_baseColorFactor[ c ] = base.GetTint( c );
        }
    }

    // metallic and roughness: factors, or one texture with roughness in G and metallic in B
    const CBlendNodeValue metallic = ScalarOf( shader.GetSlot( CBlendShaderResult::SLOT_METALLIC ) );
    const CBlendNodeValue roughness = ScalarOf( shader.GetSlot( CBlendShaderResult::SLOT_ROUGHNESS ) );
    result.m_metallicFactor = metallic.IsConstant() ? metallic.GetConstant( 0 ) : ( metallic.IsImage() ? 1.0f : 0.0f );
    result.m_roughnessFactor = roughness.IsConstant() ? roughness.GetConstant( 0 ) : ( roughness.IsImage() ? 1.0f : 0.5f );
    if ( metallic.IsImage() || roughness.IsImage() )
    {
        CBlendNodeValue one;
        one.SetConstant( 1.0f );
        const CBlendNodeValue* channels[ 4 ] = { GUCEF_NULL, roughness.IsImage() ? &roughness : &one, metallic.IsImage() ? &metallic : &one, GUCEF_NULL };
        ASSETCONVERTER::CAssetTextureReference reference;
        if ( MakeTexture( channels, ASSETCONVERTER::TEXTUREUSAGE_MASK, "metallicRoughness", reference, result.m_name ) >= 0 )
            result.m_metallicRoughnessTexture = reference;
        else
        {
            result.m_metallicFactor = metallic.IsConstant() ? metallic.GetConstant( 0 ) : 0.0f;
            result.m_roughnessFactor = roughness.IsConstant() ? roughness.GetConstant( 0 ) : 0.5f;
        }
    }

    // the normal map
    const CBlendNodeValue& normal = shader.GetSlot( CBlendShaderResult::SLOT_NORMALMAP );
    if ( normal.IsImage() )
    {
        if ( 0 != shader.GetNormalSpace() )
            m_report.AddSkipped( SourceName, result.m_name, "the normal map is not in tangent space (object or world space): it is not carried over" );
        else
        {
            const CBlendNodeValue* channels[ 4 ] = { &normal, &normal, &normal, GUCEF_NULL };
            ASSETCONVERTER::CAssetTextureReference reference;
            if ( MakeTexture( channels, ASSETCONVERTER::TEXTUREUSAGE_NORMAL, "", reference, result.m_name ) >= 0 )
            {
                reference.scale = NumberOf( shader, CBlendShaderResult::SLOT_NORMALSTRENGTH, 1.0f );
                result.m_normalTexture = reference;
            }
        }
    }

    // the occlusion texture
    const CBlendNodeValue occlusion = ScalarOf( shader.GetSlot( CBlendShaderResult::SLOT_OCCLUSION ) );
    if ( occlusion.IsImage() )
    {
        const CBlendNodeValue* channels[ 4 ] = { &occlusion, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL };
        ASSETCONVERTER::CAssetTextureReference reference;
        if ( MakeTexture( channels, ASSETCONVERTER::TEXTUREUSAGE_MASK, "occlusion", reference, result.m_name ) >= 0 )
            result.m_occlusionTexture = reference;
    }

    ApplyEmission( shader, result );
    ApplyLayers( shader, result );
}

/*-------------------------------------------------------------------------*/

void
CBlendMaterialReader::ReadNodeTree( const CBlendStructView& material, const CBlendStructView& tree, ASSETCONVERTER::CAssetMaterial& result )
{GUCEF_TRACE;

    const CBlendNodeGraph graph( tree );
    const CBlendNodeEvaluator evaluator( graph );
    const CBlendShaderRules rules( graph, evaluator );

    // the surface of the active output, or a Principled BSDF when the tree has no output
    CBlendNodeGraph::CSource surface;
    CBlendStructView output;
    if ( graph.FindOutputNode( "ShaderNodeOutputMaterial", output ) )
        surface = graph.Trace( output, "Surface", CBlendNodeGraph::TViewVector() );
    else
    {
        CBlendStructView principled;
        if ( graph.FindNode( "ShaderNodeBsdfPrincipled", principled ) )
            surface.SetNode( principled, CBlendStructView() );
    }
    CBlendShaderResult shader;
    rules.Read( surface, shader );
    if ( !surface.IsLinked() )
        return;

    const CBlendNodeValue occlusion = ReadOcclusion( graph, evaluator );
    if ( !occlusion.IsNone() && !occlusion.IsUnsupported() )
    {
        shader.SetSlot( CBlendShaderResult::SLOT_OCCLUSION, occlusion );
    }
    ApplyShader( material, shader, result );
    if ( output.IsValid() )
    {
        ReadDisplacement( graph, evaluator, output, result );
        if ( graph.Trace( output, "Volume", CBlendNodeGraph::TViewVector() ).IsLinked() )
            m_report.AddSkipped( SourceName, result.m_name, "the volume shader of the material is not carried over" );
    }

    result.m_source.shaderName = "Blender/" + shader.GetShaderName();
    result.m_source.properties.SetAttribute( "shader", shader.GetShaderName() );
    const CORE::CString::StringVector& unsupported = shader.GetUnsupported();
    if ( !unsupported.empty() )
    {
        CORE::CDataNode* list = result.m_source.properties.AddChild( "unsupportedNodes", GUCEF_DATATYPE_ARRAY );
        for ( size_t u=0; u<unsupported.size(); ++u )
        {
            list->AddValueAsChild( CORE::CVariant( unsupported[ u ] ) );
            m_report.AddSkipped( SourceName, result.m_name, "the node " + unsupported[ u ] + " is not carried over: the value of the socket it feeds is used" );
        }
    }
    for ( size_t a=0; a<shader.GetApproximations().size(); ++a )
        m_report.AddApproximation( SourceName, result.m_name, shader.GetApproximations()[ a ] );
}

/*-------------------------------------------------------------------------*/

void
CBlendMaterialReader::ReportInternalSettings( const CBlendStructView& material, const CORE::CString& materialName )
{GUCEF_TRACE;

    // a Blender Internal material (before 2.80, no node tree): its diffuse colour is read; the texture slots and the alpha are named
    CBlendStructView::TViewVector slots;
    UInt32 textureSlots = 0;
    if ( material.GetPointerArray( "mtex", MaxTextureSlots, slots ) )
        for ( size_t s=0; s<slots.size(); ++s )
            if ( slots[ s ].IsValid() )
                ++textureSlots;
    if ( textureSlots > 0 )
        m_report.AddSkipped( SourceName, materialName, CORE::UInt32ToString( textureSlots ) + " texture slot(s) of the Blender Internal material are not read: the material is its diffuse colour only" );
    if ( material.Has( "alpha" ) && material.GetFloat( "alpha", 1.0 ) < 0.999 )
        m_report.AddSkipped( SourceName, materialName, "the alpha of the Blender Internal material is not read: the material is opaque" );
}

/*-------------------------------------------------------------------------*/

Int32
CBlendMaterialReader::Read( const CBlendStructView& material )
{GUCEF_TRACE;

    if ( !material.IsValid() )
        return -1;
    const UInt64 key = ( (UInt64) reinterpret_cast< size_t >( material.GetFile() ) << 1 ) ^ material.GetOffset();
    TMaterialMap::const_iterator known = m_materials.find( key );
    if ( known != m_materials.end() )
        return (*known).second;

    ASSETCONVERTER::CAssetMaterial result;
    result.m_name = material.GetIdName();
    result.m_metallicFactor = 0.0f;
    result.m_roughnessFactor = 0.5f;
    result.m_baseColorFactor[ 0 ] = (Float32) material.GetFloat( "r", 0.8 );
    result.m_baseColorFactor[ 1 ] = (Float32) material.GetFloat( "g", 0.8 );
    result.m_baseColorFactor[ 2 ] = (Float32) material.GetFloat( "b", 0.8 );
    result.m_baseColorFactor[ 3 ] = 1.0f;
    result.m_doubleSided = 0 == ( material.GetInt( "blend_flag", 0 ) & BlendFlagCullBackface );
    result.m_source.shaderName = "Blender/viewport";

    const CBlendStructView tree = material.Deref( "nodetree" );
    if ( tree.IsValid() && material.GetInt( "use_nodes", 1 ) )
        ReadNodeTree( material, tree, result );
    else
    if ( material.GetFile()->GetVersion() < VersionWithCollections )
        ReportInternalSettings( material, result.m_name );

    m_scene.m_materials.push_back( result );
    m_materials[ key ] = (Int32) m_scene.m_materials.size() - 1;
    return (Int32) m_scene.m_materials.size() - 1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
