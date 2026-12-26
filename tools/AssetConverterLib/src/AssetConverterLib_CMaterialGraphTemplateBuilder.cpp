/*
 *  AssetConverterLib: the graph of a material without a graph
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetConverterLib_CMaterialGraphTemplateBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A use of a texture of the scene by a slot */
struct STextureUse
{
    Int32 index;
    UInt32 texCoord;
    bool hasTransform;
    Float32 offset[ 2 ];
    Float32 tiling[ 2 ];
    Float32 rotation;
    Float32 scale;

    STextureUse( void ) : index( -1 ), texCoord( 0 ), hasTransform( false ), rotation( 0.0f ), scale( 1.0f )
    {
        offset[ 0 ] = offset[ 1 ] = 0.0f;
        tiling[ 0 ] = tiling[ 1 ] = 1.0f;
    }

    bool IsUsed( void ) const { return index >= 0; }
};

STextureUse
UseOf( const CAssetTextureReference& reference )
{
    STextureUse use;
    use.index = reference.IsUsed() ? reference.textureIndex : -1;
    use.texCoord = reference.texCoord;
    use.hasTransform = reference.hasTransform;
    use.offset[ 0 ] = reference.offset[ 0 ]; use.offset[ 1 ] = reference.offset[ 1 ];
    use.tiling[ 0 ] = reference.tiling[ 0 ]; use.tiling[ 1 ] = reference.tiling[ 1 ];
    use.rotation = reference.rotation;
    use.scale = reference.scale;
    return use;
}

/** The texture info a glTF extension holds under 'name': index, texCoord and scale */
STextureUse
UseOfExtension( const CORE::CDataNode* extension, const char* name )
{
    STextureUse use;
    if ( GUCEF_NULL == extension )
        return use;
    const CORE::CDataNode* info = extension->FindChild( name );
    if ( GUCEF_NULL == info )
        return use;
    use.index = info->GetAttributeValueOrChildValueByName( "index" ).AsInt32( -1 );
    use.texCoord = (UInt32) info->GetAttributeValueOrChildValueByName( "texCoord" ).AsInt32( 0 );
    use.scale = info->GetAttributeValueOrChildValueByName( "scale" ).AsFloat32( 1.0f );
    return use;
}

Float32
FloatOf( const CORE::CDataNode* extension, const char* name, Float32 defaultValue )
{
    return GUCEF_NULL == extension ? defaultValue : extension->GetAttributeValueOrChildValueByName( name ).AsFloat32( defaultValue );
}

void
ColourOf( const CORE::CDataNode* extension, const char* name, Float32 colour[ 3 ], Float32 defaultValue )
{
    colour[ 0 ] = colour[ 1 ] = colour[ 2 ] = defaultValue;
    CORE::CDataNode::TVariantVector values;
    if ( GUCEF_NULL != extension && extension->GetValuesOfChildByName( name, values ) )
        for ( size_t i=0; i<3 && i<values.size(); ++i )
            colour[ i ] = values[ i ].AsFloat32( defaultValue );
}

/** Builds the nodes of one graph */
class CGraphMaker
{
    public:

    CGraphMaker( CAssetMaterialGraph& graph, CMaterialGraphTemplateBuilder::TTextureBindingVector& bindings, CORE::CString::StringVector& problems )
        : m_graph( graph ), m_bindings( bindings ), m_problems( problems )
    {
    }

    Int32 Const( Float32 a ) { return m_graph.AddConstant( &a, 1 ); }
    Int32 Const( Float32 a, Float32 b ) { const Float32 v[ 2 ] = { a, b }; return m_graph.AddConstant( v, 2 ); }
    Int32 Const3( const Float32* v ) { return m_graph.AddConstant( v, 3 ); }

    /** A node of the op with up to five operands; the width follows from the operands */
    Int32 N( const char* op, Int32 a, Int32 b = -1, Int32 c = -1, Int32 d = -1, Int32 e = -1, const CORE::CDataNode* attributes = GUCEF_NULL )
    {
        GUCEF::vector< Int32 > in;
        GUCEF::vector< UInt32 > widths;
        const Int32 operands[ 5 ] = { a, b, c, d, e };
        for ( UInt32 i=0; i<5; ++i )
            if ( operands[ i ] >= 0 )
            {
                in.push_back( operands[ i ] );
                widths.push_back( m_graph.nodes[ operands[ i ] ].width );
            }
        const UInt32 width = CAssetMaterialGraph::WidthOf( op, widths, GUCEF_NULL != attributes ? *attributes : CORE::CDataNode() );
        if ( 0 == width )
        {
            m_problems.push_back( CORE::CString( "internal: the op '" ) + op + "' does not fit its operands" );
            return Const( 0.0f );
        }
        return m_graph.AddNode( op, in, width, attributes );
    }

    Int32 Swizzle( Int32 a, const char* mask )
    {
        CORE::CDataNode attributes( "attributes", GUCEF_DATATYPE_OBJECT );
        attributes.SetAttribute( "mask", mask );
        return N( "swizzle", a, -1, -1, -1, -1, &attributes );
    }

    Int32 Param( const char* name, const char* type, const Float32* defaults, UInt32 count )
    {
        m_graph.AddParameter( name, type, defaults, count );
        return m_graph.AddParameterNode( name );
    }

    Int32 ParamFloat( const char* name, Float32 value ) { return Param( name, "float", &value, 1 ); }

    Int32 ParamColour( const char* name, const Float32* values, UInt32 count )
    {
        return Param( name, 1 == count ? "float" : ( 2 == count ? "float2" : ( 3 == count ? "float3" : "float4" ) ), values, count );
    }

    Int32 TexCoord( UInt32 set )
    {
        CORE::CDataNode attributes( "attributes", GUCEF_DATATYPE_OBJECT );
        attributes.SetAttribute( "set", set );
        return m_graph.AddNode( "texCoord", GUCEF::vector< Int32 >(), 2, &attributes );
    }

    /** The uv of a use: the coordinate set with the KHR_texture_transform values */
    Int32 Uv( const STextureUse& use, Int32 uvOverride )
    {
        Int32 uv = uvOverride >= 0 && 0 == use.texCoord ? uvOverride : TexCoord( use.texCoord );
        if ( !use.hasTransform )
            return uv;
        uv = N( "mul", uv, Const( use.tiling[ 0 ], use.tiling[ 1 ] ) );
        if ( 0.0f != use.rotation )
        {
            const Int32 x = Swizzle( uv, "x" ), y = Swizzle( uv, "y" );
            const Int32 c = Const( cosf( use.rotation ) ), s = Const( sinf( use.rotation ) );
            const Int32 rx = N( "sub", N( "mul", x, c ), N( "mul", y, s ) );
            const Int32 ry = N( "add", N( "mul", x, s ), N( "mul", y, c ) );
            uv = N( "append", rx, ry );
        }
        return N( "add", uv, Const( use.offset[ 0 ], use.offset[ 1 ] ) );
    }

    /** Samples a texture of the scene under a name; -1 when the slot is not used */
    Int32 Sample( const char* name, const STextureUse& use, bool srgb, Int32 uvOverride = -1 )
    {
        if ( !use.IsUsed() )
            return -1;
        if ( !m_graph.HasTexture( name ) )
        {
            m_graph.AddTexture( name, "2d", srgb );
            CMaterialGraphTemplateBuilder::STextureBinding binding;
            binding.name = name;
            binding.textureIndex = use.index;
            m_bindings.push_back( binding );
        }
        const Int32 object = m_graph.AddTextureNode( name );
        return N( "sample2d", object, Uv( use, uvOverride ) );
    }

    /** The tangent space normal of a normal texture sample: ( rgb * 2 - 1 ) with the scale on xy, normalized */
    Int32 DecodeNormal( Int32 sample, Int32 scale )
    {
        const Int32 rgb = Swizzle( sample, "rgb" );
        const Int32 v = N( "sub", N( "mul", rgb, Const( 2.0f ) ), Const( 1.0f ) );
        const Int32 xy = N( "mul", Swizzle( v, "xy" ), scale );
        return N( "normalize", N( "append", xy, Swizzle( v, "z" ) ) );
    }

    void Output( const char* name, Int32 node ) { m_graph.outputs[ name ] = node; }

    CAssetMaterialGraph& m_graph;
    CMaterialGraphTemplateBuilder::TTextureBindingVector& m_bindings;
    CORE::CString::StringVector& m_problems;
};

const CORE::CDataNode*
FindExtension( const CAssetMaterial& material, const char* name )
{
    return material.m_extensions.FindChild( name );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialGraphTemplateBuilder::STextureBinding::STextureBinding( void )
    : name()
    , textureIndex( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphTemplateBuilder::NeedsGraph( const CAssetMaterial& material )
{GUCEF_TRACE;

    static const char* const names[] =
    {
        "KHR_materials_clearcoat", "KHR_materials_anisotropy", "KHR_materials_sheen", "KHR_materials_specular", "KHR_materials_transmission",
        "KHR_materials_volume", "KHR_materials_ior", "GUCEF_material_graph", "GUCEF_materials_shading", "GUCEF_materials_blend",
        "GUCEF_materials_parallax", "GUCEF_materials_detail"
    };
    for ( UInt32 i=0; i<sizeof( names ) / sizeof( names[ 0 ] ); ++i )
        if ( GUCEF_NULL != FindExtension( material, names[ i ] ) )
            return true;
    return material.m_normalTexture.IsUsed() && 1.0f != material.m_normalTexture.scale;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphTemplateBuilder::Build( const CAssetMaterial& material, CAssetMaterialGraph& graph, TTextureBindingVector& bindings, CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    if ( GUCEF_NULL != FindExtension( material, "GUCEF_material_graph" ) )
    {
        problems.push_back( "the material has a graph of its own" );
        return false;
    }

    graph = CAssetMaterialGraph();
    bindings.clear();
    graph.name = material.m_name;
    graph.source = "template";
    graph.twoSided = material.m_doubleSided;
    graph.tangentSpaceNormal = true;
    CGraphMaker g( graph, bindings, problems );

    const CORE::CDataNode* clearcoat = FindExtension( material, "KHR_materials_clearcoat" );
    const CORE::CDataNode* anisotropy = FindExtension( material, "KHR_materials_anisotropy" );
    const CORE::CDataNode* sheen = FindExtension( material, "KHR_materials_sheen" );
    const CORE::CDataNode* specular = FindExtension( material, "KHR_materials_specular" );
    const CORE::CDataNode* ior = FindExtension( material, "KHR_materials_ior" );
    const CORE::CDataNode* transmission = FindExtension( material, "KHR_materials_transmission" );
    const CORE::CDataNode* volume = FindExtension( material, "KHR_materials_volume" );
    const CORE::CDataNode* shading = FindExtension( material, "GUCEF_materials_shading" );
    const CORE::CDataNode* blendExtension = FindExtension( material, "GUCEF_materials_blend" );
    const CORE::CDataNode* parallax = FindExtension( material, "GUCEF_materials_parallax" );
    const CORE::CDataNode* detail = FindExtension( material, "GUCEF_materials_detail" );

    // the coordinates the slots share: moved by the parallax when there is one
    Int32 uvShared = -1;
    if ( GUCEF_NULL != parallax )
    {
        STextureUse use;
        use.index = parallax->GetAttributeValueOrChildValueByName( "texture" ).AsInt32( -1 );
        const Int32 channel = parallax->GetAttributeValueOrChildValueByName( "channel" ).AsInt32( 0 );
        const Float32 scale = parallax->GetAttributeValueOrChildValueByName( "scale" ).AsFloat32( 0.02f );
        const Float32 referencePlane = parallax->GetAttributeValueOrChildValueByName( "referencePlane" ).AsFloat32( 0.5f );
        const CORE::CString mode = parallax->GetAttributeValueOrChildValueByName( "mode" ).AsString();
        if ( use.IsUsed() )
        {
            const Int32 uv0 = g.TexCoord( 0 );
            if ( "occlusion" == mode )
            {
                graph.AddTexture( "ParallaxTexture", "2d", false );
                CMaterialGraphTemplateBuilder::STextureBinding binding;
                binding.name = "ParallaxTexture";
                binding.textureIndex = use.index;
                bindings.push_back( binding );
                CORE::CDataNode attributes( "attributes", GUCEF_DATATYPE_OBJECT );
                attributes.SetAttribute( "channel", channel );
                attributes.SetAttribute( "outputs", "uv" );
                GUCEF::vector< Int32 > in;
                in.push_back( graph.AddTextureNode( "ParallaxTexture" ) );
                in.push_back( uv0 );
                in.push_back( g.Const( scale ) );
                in.push_back( g.Const( (Float32) parallax->GetAttributeValueOrChildValueByName( "minSteps" ).AsInt32( 8 ) ) );
                in.push_back( g.Const( (Float32) parallax->GetAttributeValueOrChildValueByName( "maxSteps" ).AsInt32( 32 ) ) );
                in.push_back( g.Const( referencePlane ) );
                uvShared = graph.AddNode( "pom", in, 2, &attributes );
            }
            else
            {
                const Int32 sample = g.Sample( "ParallaxTexture", use, false, uv0 );
                const char* const masks[ 4 ] = { "x", "y", "z", "w" };
                const Int32 h = g.Swizzle( sample, masks[ channel < 0 ? 0 : ( channel > 3 ? 3 : channel ) ] );
                CORE::CDataNode attributes( "attributes", GUCEF_DATATYPE_OBJECT );
                attributes.SetAttribute( "from", "world" );
                attributes.SetAttribute( "to", "tangent" );
                attributes.SetAttribute( "kind", "vector" );
                const Int32 view = g.N( "transform", g.N( "cameraVector", -1 ), -1, -1, -1, -1, &attributes );
                const Int32 shift = g.N( "mul", g.N( "sub", h, g.Const( referencePlane ) ), g.Const( scale ) );
                uvShared = g.N( "add", uv0, g.N( "mul", g.Swizzle( view, "xy" ), shift ) );
            }
        }
    }

    // the base colour and the opacity
    Int32 baseColor = -1, opacity = -1;
    {
        const Float32 factor[ 4 ] = { material.m_baseColorFactor[ 0 ], material.m_baseColorFactor[ 1 ], material.m_baseColorFactor[ 2 ], material.m_baseColorFactor[ 3 ] };
        Int32 colour = g.ParamColour( "BaseColorFactor", factor, 4 );
        const Int32 sample = g.Sample( "BaseColorTexture", UseOf( material.m_baseColorTexture ), true, uvShared );
        if ( sample >= 0 )
            colour = g.N( "mul", colour, sample );
        baseColor = g.Swizzle( colour, "rgb" );
        opacity = g.Swizzle( colour, "a" );
    }

    // detail albedo
    Int32 detailMask = -1, detailNormal = -1;
    if ( GUCEF_NULL != detail )
    {
        STextureUse use = UseOfExtension( detail, "albedoTexture" );
        STextureUse normalUse = UseOfExtension( detail, "normalTexture" );
        STextureUse maskUse = UseOfExtension( detail, "maskTexture" );
        Float32 t[ 2 ] = { 1.0f, 1.0f }, o[ 2 ] = { 0.0f, 0.0f };
        CORE::CDataNode::TVariantVector values;
        if ( detail->GetValuesOfChildByName( "tiling", values ) && values.size() >= 2 ) { t[ 0 ] = values[ 0 ].AsFloat32( 1.0f ); t[ 1 ] = values[ 1 ].AsFloat32( 1.0f ); }
        if ( detail->GetValuesOfChildByName( "offset", values ) && values.size() >= 2 ) { o[ 0 ] = values[ 0 ].AsFloat32( 0.0f ); o[ 1 ] = values[ 1 ].AsFloat32( 0.0f ); }
        for ( UInt32 k=0; k<2; ++k )
        {
            STextureUse* u = 0 == k ? &use : &normalUse;
            u->hasTransform = true; u->tiling[ 0 ] = t[ 0 ]; u->tiling[ 1 ] = t[ 1 ]; u->offset[ 0 ] = o[ 0 ]; u->offset[ 1 ] = o[ 1 ];
        }
        const Int32 maskSample = g.Sample( "DetailMaskTexture", maskUse, false, uvShared );
        detailMask = maskSample >= 0 ? g.Swizzle( maskSample, "a" ) : -1;
        const Int32 albedoSample = g.Sample( "DetailAlbedoTexture", use, true, uvShared );
        if ( albedoSample >= 0 )
        {
            Int32 weight = g.ParamFloat( "DetailAlbedoScale", FloatOf( detail, "albedoScale", 1.0f ) );
            if ( detailMask >= 0 )
                weight = g.N( "mul", weight, detailMask );
            const Int32 twice = g.N( "mul", g.Swizzle( albedoSample, "rgb" ), g.Const( 2.0f ) );
            baseColor = g.N( "mul", baseColor, g.N( "lerp", g.Const( 1.0f ), twice, weight ) );
        }
        if ( normalUse.IsUsed() )
        {
            const Int32 sample = g.Sample( "DetailNormalTexture", normalUse, false, uvShared );
            Int32 weight = g.ParamFloat( "DetailNormalScale", FloatOf( detail, "normalScale", 1.0f ) );
            if ( detailMask >= 0 )
                weight = g.N( "mul", weight, detailMask );
            detailNormal = g.DecodeNormal( sample, weight );
        }
    }

    // the shading model, blend and the alpha
    graph.shadingModel = material.m_unlit ? "unlit" : "defaultLit";
    if ( ALPHAMODE_MASK == material.m_alphaMode )
    {
        graph.blend = "masked";
        graph.opacityMaskClip = material.m_alphaCutoff;
        g.Output( "opacityMask", opacity );
    }
    else
    if ( ALPHAMODE_BLEND == material.m_alphaMode )
    {
        graph.blend = "translucent";
        g.Output( "opacity", opacity );
    }
    if ( GUCEF_NULL != blendExtension )
    {
        const CORE::CString mode = blendExtension->GetAttributeValueOrChildValueByName( "mode" ).AsString();
        if ( "additive" == mode || "modulate" == mode || "alphaComposite" == mode || "alphaHoldout" == mode )
        {
            graph.blend = mode;
            if ( !graph.outputs.count( "opacity" ) )
                g.Output( "opacity", opacity );
        }
        else
            problems.push_back( "GUCEF_materials_blend has the mode '" + mode + "', which is not known" );
    }

    // metallic and roughness
    {
        Int32 metallic = g.ParamFloat( "MetallicFactor", material.m_metallicFactor );
        Int32 roughness = g.ParamFloat( "RoughnessFactor", material.m_roughnessFactor );
        const Int32 sample = g.Sample( "MetallicRoughnessTexture", UseOf( material.m_metallicRoughnessTexture ), false, uvShared );
        if ( sample >= 0 )
        {
            metallic = g.N( "mul", metallic, g.Swizzle( sample, "b" ) );
            roughness = g.N( "mul", roughness, g.Swizzle( sample, "g" ) );
        }
        if ( !material.m_unlit )
        {
            g.Output( "metallic", metallic );
            g.Output( "roughness", roughness );
        }
    }

    // the normal, with its scale
    Int32 normal = -1;
    {
        const STextureUse use = UseOf( material.m_normalTexture );
        const Int32 sample = g.Sample( "NormalTexture", use, false, uvShared );
        if ( sample >= 0 )
        {
            normal = g.DecodeNormal( sample, g.ParamFloat( "NormalScale", use.scale ) );
            if ( detailNormal >= 0 )
            {
                const Int32 sum = g.N( "add", g.Swizzle( normal, "xy" ), g.Swizzle( detailNormal, "xy" ) );
                normal = g.N( "normalize", g.N( "append", sum, g.Swizzle( normal, "z" ) ) );
            }
            g.Output( "normal", normal );
        }
    }

    // occlusion
    {
        const STextureUse use = UseOf( material.m_occlusionTexture );
        const Int32 sample = g.Sample( "OcclusionTexture", use, false, uvShared );
        if ( sample >= 0 )
            g.Output( "ambientOcclusion", g.N( "lerp", g.Const( 1.0f ), g.Swizzle( sample, "r" ), g.ParamFloat( "OcclusionStrength", use.scale ) ) );
    }

    // emissive
    {
        const Float32 factor[ 3 ] = { material.m_emissiveFactor[ 0 ], material.m_emissiveFactor[ 1 ], material.m_emissiveFactor[ 2 ] };
        const STextureUse use = UseOf( material.m_emissiveTexture );
        if ( material.m_unlit )
            g.Output( "emissive", baseColor );
        else
        if ( use.IsUsed() || 0.0f != factor[ 0 ] || 0.0f != factor[ 1 ] || 0.0f != factor[ 2 ] )
        {
            Int32 emissive = g.N( "mul", g.ParamColour( "EmissiveFactor", factor, 3 ), g.ParamFloat( "EmissiveStrength", material.m_emissiveStrength ) );
            const Int32 sample = g.Sample( "EmissiveTexture", use, true, uvShared );
            if ( sample >= 0 )
                emissive = g.N( "mul", emissive, g.Swizzle( sample, "rgb" ) );
            g.Output( "emissive", emissive );
        }
    }
    g.Output( "baseColor", baseColor );

    // clear coat
    if ( GUCEF_NULL != clearcoat )
    {
        graph.shadingModel = "clearCoat";
        Int32 coat = g.ParamFloat( "ClearcoatFactor", FloatOf( clearcoat, "clearcoatFactor", 0.0f ) );
        Int32 coatRoughness = g.ParamFloat( "ClearcoatRoughnessFactor", FloatOf( clearcoat, "clearcoatRoughnessFactor", 0.0f ) );
        const Int32 coatSample = g.Sample( "ClearcoatTexture", UseOfExtension( clearcoat, "clearcoatTexture" ), false, uvShared );
        if ( coatSample >= 0 )
            coat = g.N( "mul", coat, g.Swizzle( coatSample, "r" ) );
        const Int32 roughSample = g.Sample( "ClearcoatRoughnessTexture", UseOfExtension( clearcoat, "clearcoatRoughnessTexture" ), false, uvShared );
        if ( roughSample >= 0 )
            coatRoughness = g.N( "mul", coatRoughness, g.Swizzle( roughSample, "g" ) );
        g.Output( "clearCoat", coat );
        g.Output( "clearCoatRoughness", coatRoughness );
        const STextureUse normalUse = UseOfExtension( clearcoat, "clearcoatNormalTexture" );
        const Int32 normalSample = g.Sample( "ClearcoatNormalTexture", normalUse, false, uvShared );
        if ( normalSample >= 0 )
            g.Output( "clearCoatNormal", g.DecodeNormal( normalSample, g.ParamFloat( "ClearcoatNormalScale", normalUse.scale ) ) );
    }

    // anisotropy
    if ( GUCEF_NULL != anisotropy )
    {
        const Float32 rotation = FloatOf( anisotropy, "anisotropyRotation", 0.0f );
        Int32 strength = g.ParamFloat( "AnisotropyStrength", FloatOf( anisotropy, "anisotropyStrength", 0.0f ) );
        const Int32 sample = g.Sample( "AnisotropyTexture", UseOfExtension( anisotropy, "anisotropyTexture" ), false, uvShared );
        Int32 direction;
        if ( sample >= 0 )
        {
            strength = g.N( "mul", strength, g.Swizzle( sample, "b" ) );
            const Int32 d = g.N( "sub", g.N( "mul", g.Swizzle( sample, "rg" ), g.Const( 2.0f ) ), g.Const( 1.0f ) );
            const Int32 x = g.Swizzle( d, "x" ), y = g.Swizzle( d, "y" );
            const Int32 c = g.Const( cosf( rotation ) ), s = g.Const( sinf( rotation ) );
            const Int32 rx = g.N( "sub", g.N( "mul", x, c ), g.N( "mul", y, s ) );
            const Int32 ry = g.N( "add", g.N( "mul", x, s ), g.N( "mul", y, c ) );
            direction = g.N( "normalize", g.N( "append", g.N( "append", rx, ry ), g.Const( 0.0f ) ) );
        }
        else
        {
            const Float32 v[ 3 ] = { cosf( rotation ), sinf( rotation ), 0.0f };
            direction = g.Const3( v );
        }
        g.Output( "anisotropy", strength );
        g.Output( "tangent", direction );
    }

    // sheen: the cloth model with the sheen colour as the fuzz colour
    if ( GUCEF_NULL != sheen )
    {
        graph.shadingModel = "cloth";
        Float32 colour[ 3 ];
        ColourOf( sheen, "sheenColorFactor", colour, 0.0f );
        Int32 fuzz = g.ParamColour( "SheenColorFactor", colour, 3 );
        const Int32 sample = g.Sample( "SheenColorTexture", UseOfExtension( sheen, "sheenColorTexture" ), true, uvShared );
        if ( sample >= 0 )
            fuzz = g.N( "mul", fuzz, g.Swizzle( sample, "rgb" ) );
        g.Output( "subsurfaceColor", fuzz );
        g.Output( "customData0", g.Const( 1.0f ) );
        if ( sheen->GetAttributeValueOrChildValueByName( "sheenRoughnessFactor" ).AsFloat32( 0.0f ) > 0.0f ||
             UseOfExtension( sheen, "sheenRoughnessTexture" ).IsUsed() )
            problems.push_back( "KHR_materials_sheen: the sheen roughness has no counterpart in the cloth model" );
    }

    // specular with the index of refraction
    if ( GUCEF_NULL != specular || GUCEF_NULL != ior )
    {
        const Float32 indexOfRefraction = FloatOf( ior, "ior", 1.5f );
        const Float32 f0 = ( indexOfRefraction - 1.0f ) / ( indexOfRefraction + 1.0f );
        Int32 spec = g.ParamFloat( "Specular", f0 * f0 / 0.08f * FloatOf( specular, "specularFactor", 1.0f ) );
        const Int32 sample = g.Sample( "SpecularTexture", UseOfExtension( specular, "specularTexture" ), false, uvShared );
        if ( sample >= 0 )
            spec = g.N( "mul", spec, g.Swizzle( sample, "a" ) );
        g.Output( "specular", spec );
        Float32 colour[ 3 ];
        ColourOf( specular, "specularColorFactor", colour, 1.0f );
        if ( colour[ 0 ] != 1.0f || colour[ 1 ] != 1.0f || colour[ 2 ] != 1.0f || UseOfExtension( specular, "specularColorTexture" ).IsUsed() )
            problems.push_back( "KHR_materials_specular: the specular colour has no counterpart" );
    }

    // transmission and volume
    Int32 thickness = -1;
    if ( GUCEF_NULL != volume )
    {
        thickness = g.ParamFloat( "ThicknessFactor", FloatOf( volume, "thicknessFactor", 0.0f ) );
        const Int32 sample = g.Sample( "ThicknessTexture", UseOfExtension( volume, "thicknessTexture" ), false, uvShared );
        if ( sample >= 0 )
            thickness = g.N( "mul", thickness, g.Swizzle( sample, "g" ) );
        g.Output( "thickness", thickness );
        Float32 colour[ 3 ];
        ColourOf( volume, "attenuationColor", colour, 1.0f );
        Int32 tint = g.ParamColour( "AttenuationColor", colour, 3 );
        const Float32 distance = FloatOf( volume, "attenuationDistance", 0.0f );
        if ( distance > 0.0f )
            tint = g.N( "pow", tint, g.N( "div", thickness, g.Const( distance ) ) );
        g.Output( "transmissionTint", tint );
    }
    if ( GUCEF_NULL != transmission )
    {
        graph.blend = "translucent";
        graph.translucencyLighting = "surfacePerPixel";
        graph.refractionMode = "indexOfRefraction";
        Int32 amount = g.ParamFloat( "TransmissionFactor", FloatOf( transmission, "transmissionFactor", 0.0f ) );
        const Int32 sample = g.Sample( "TransmissionTexture", UseOfExtension( transmission, "transmissionTexture" ), false, uvShared );
        if ( sample >= 0 )
            amount = g.N( "mul", amount, g.Swizzle( sample, "r" ) );
        g.Output( "opacity", g.N( "mul", opacity, g.N( "oneMinus", amount ) ) );
        g.Output( "refraction", g.ParamFloat( "Ior", FloatOf( ior, "ior", 1.5f ) ) );
    }

    // the GUCEF shading extension
    if ( GUCEF_NULL != shading )
    {
        const CORE::CString model = shading->GetAttributeValueOrChildValueByName( "model" ).AsString();
        if ( !model.IsNULLOrEmpty() )
            graph.shadingModel = model;
        if ( shading->GetAttributeValueOrChildValueByName( "subsurfaceProfile" ).AsInt32( -1 ) >= 0 )
            g.Output( "diffusionProfile", g.Const( (Float32) shading->GetAttributeValueOrChildValueByName( "subsurfaceProfile" ).AsInt32( -1 ) ) );
        CORE::CDataNode::TVariantVector values;
        if ( shading->GetValuesOfChildByName( "subsurfaceColor", values ) && values.size() >= 3 )
        {
            const Float32 colour[ 3 ] = { values[ 0 ].AsFloat32( 0.0f ), values[ 1 ].AsFloat32( 0.0f ), values[ 2 ].AsFloat32( 0.0f ) };
            g.Output( "subsurfaceColor", g.Const3( colour ) );
        }
        if ( shading->GetAttributeValueOrChildValueByName( "opacityAsThickness" ).AsBool( false ) )
            g.Output( "thickness", opacity );
    }

    CORE::CString problem;
    if ( !graph.Validate( problem ) )
    {
        problems.push_back( "the graph does not validate: " + problem );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
