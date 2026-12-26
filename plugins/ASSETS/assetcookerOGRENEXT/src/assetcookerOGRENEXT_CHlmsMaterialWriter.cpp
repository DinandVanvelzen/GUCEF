/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#include <algorithm>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#include "pluginglueOGRENEXT_COgreNextGraphMaterials.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H
#include "assetcookerOGRECOMMON_CParticleScriptWriter.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H ? */

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#include "assetcookerOGRENEXT_CHlmsMaterialWriter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CHlmsMaterialWriter::MinimumRoughness = 0.02f;

static const Float32 MaxAnisotropy = 8.0f;
static const Float32 DielectricReflectance = 0.04f;     // of the metallic workflow of the PBS, and of glTF without extensions
static const char* const ExtensionsOfAll[] = { "KHR_materials_emissive_strength", "KHR_texture_transform", "KHR_materials_unlit", "GUCEF_materials_blend", GUCEF_NULL };
static const char* const ExtensionsOfLit[] = { "KHR_materials_clearcoat", "KHR_materials_ior", "KHR_materials_specular", "KHR_materials_transmission", "GUCEF_materials_detail", GUCEF_NULL };

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
HasName( const char* const* names, const CORE::CString& name )
{GUCEF_TRACE;

    for ( UInt32 i=0; GUCEF_NULL != names[ i ]; ++i )
        if ( name == names[ i ] )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

static bool
IsNear( Float32 a, Float32 b )
{GUCEF_TRACE;

    return a - b < 1.0e-5f && b - a < 1.0e-5f;
}

/*-------------------------------------------------------------------------*/

/** What a track of a factor is multiplied by for the value of the slot, which leaves out what is in the texels and has the value of a flat texture */
static Float32
GetFactorScale( const CORE::CDataNode& datablock, const char* slotName, Float32 factor )
{GUCEF_TRACE;

    const CORE::CDataNode* slot = datablock.FindChild( slotName );
    if ( GUCEF_NULL == slot || factor <= CHlmsMaterialWriter::MinimumRoughness )
        return 1.0f;
    return slot->GetAttributeValueOrChildValueByName( "value" ).AsFloat32( factor ) / factor;
}

/*-------------------------------------------------------------------------*/

static bool
IsBlack( const Float32* colour )
{GUCEF_TRACE;

    return 0.0f == colour[ 0 ] && 0.0f == colour[ 1 ] && 0.0f == colour[ 2 ];
}

/*-------------------------------------------------------------------------*/

static bool
IsCube( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetTextureReference& reference )
{GUCEF_TRACE;

    return reference.IsUsed() && reference.textureIndex >= 0 && (size_t) reference.textureIndex < scene.m_textures.size() && scene.m_textures[ reference.textureIndex ].IsCube();
}

/*-------------------------------------------------------------------------*/

static void
AddFloats( CORE::CDataNode& node, const CORE::CString& name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CDataNode* list = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; i<count; ++i )
        list->AddValueAsChild( CORE::CVariant( values[ i ] ) );
}

/*-------------------------------------------------------------------------*/

static Float32
GetExtensionFloat( const ASSETCONVERTER::CAssetMaterial& material, const char* extensionName, const char* valueName, Float32 defaultValue )
{GUCEF_TRACE;

    const CORE::CDataNode* extension = material.m_extensions.FindChild( extensionName );
    return GUCEF_NULL != extension ? extension->GetAttributeValueOrChildValueByName( valueName ).AsFloat32( defaultValue ) : defaultValue;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
ToAddressing( IMAGE::TWrapMode mode )
{GUCEF_TRACE;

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

CHlmsMaterialWriter::CHlmsMaterialWriter( const ASSETCONVERTER::CAssetScene& scene         ,
                                          const CMaterialPlanTable& materialPlans          ,
                                          ASSETCONVERTER::CTextureCooker& textures         ,
                                          const ASSETCONVERTER::CCookProfile& profile      ,
                                          const CORE::CString& blockPrefix                 ,
                                          ASSETCONVERTER::CConversionReport& report        )
    : m_scene( scene )
    , m_materialPlans( materialPlans )
    , m_graphs( GUCEF_NULL )
    , m_profile( profile )
    , m_report( report )
    , m_textures( scene, textures, report )
    , m_samplers( "samplers", blockPrefix + "/sampler" )
    , m_macroblocks( "macroblocks", blockPrefix + "/macro" )
    , m_blendblocks( "blendblocks", blockPrefix + "/blend" )
    , m_pbs( "pbs", GUCEF_DATATYPE_OBJECT )
    , m_unlit( "unlit", GUCEF_DATATYPE_OBJECT )
    , m_materialCount( 0 )
    , m_factors()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CHlmsMaterialWriter::GetMaterialCount( void ) const
{GUCEF_TRACE;

    return m_materialCount;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CHlmsMaterialWriter::GetReferences( void ) const
{GUCEF_TRACE;

    return m_textures.GetReferences();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHlmsMaterialWriter::GetText( void ) const
{GUCEF_TRACE;

    CORE::CDataNode document( "document", GUCEF_DATATYPE_OBJECT );
    m_samplers.AddTo( document );
    m_macroblocks.AddTo( document );
    m_blendblocks.AddTo( document );
    if ( m_pbs.HasChildren() )
        document.AddChild( m_pbs );
    if ( m_unlit.HasChildren() )
        document.AddChild( m_unlit );
    return ASSETCONVERTER::CCanonicalJson::ToJson( document );
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::Approximate( const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& message )
{GUCEF_TRACE;

    m_report.AddApproximation( COgreNextCooker::TargetName, material.m_name, message );
}

/*-------------------------------------------------------------------------*/

CHlmsMaterialWriter::TBlend
CHlmsMaterialWriter::GetBlend( const ASSETCONVERTER::CAssetMaterial& material ) const
{GUCEF_TRACE;

    if ( ASSETCONVERTER::CAssetMaterial::DOMAIN_DECAL == material.m_domain )
    {
        switch ( material.m_decalBlend )
        {
            case ASSETCONVERTER::CAssetMaterial::DECALBLEND_STAIN : return BLEND_STAIN;
            case ASSETCONVERTER::CAssetMaterial::DECALBLEND_EMISSIVE : return BLEND_ADDITIVE;
            case ASSETCONVERTER::CAssetMaterial::DECALBLEND_ALPHACOMPOSITE : return BLEND_PREMULTIPLIED;
            default : return BLEND_ALPHA;
        }
    }
    const CORE::CDataNode* extension = material.m_extensions.FindChild( "GUCEF_materials_blend" );
    if ( GUCEF_NULL != extension )
    {
        const CORE::CString mode = extension->GetAttributeValueOrChildValueByName( "mode" ).AsString();
        if ( "additive" == mode )
            return BLEND_ADDITIVE;
        if ( "modulate" == mode )
            return BLEND_MODULATE;
        if ( "alphaComposite" == mode )
            return BLEND_PREMULTIPLIED;
        if ( "alphaHoldout" == mode )
            return BLEND_HOLDOUT;
    }
    if ( !material.m_unlit && GetExtensionFloat( material, "KHR_materials_transmission", "transmissionFactor", 0.0f ) > 0.0f )
        return BLEND_TRANSMISSION;
    return ASSETCONVERTER::ALPHAMODE_BLEND == material.m_alphaMode ? BLEND_ALPHA : BLEND_NONE;
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::ReportExtensions( const ASSETCONVERTER::CAssetMaterial& material, bool isLit )
{GUCEF_TRACE;

    CORE::CDataNode::const_iterator e = material.m_extensions.ConstBegin();
    while ( e != material.m_extensions.ConstEnd() )
    {
        const CORE::CString extension = (*e)->GetName();
        ++e;
        if ( extension.IsNULLOrEmpty() || HasName( ExtensionsOfAll, extension ) || ( isLit && HasName( ExtensionsOfLit, extension ) ) )
            continue;
        if ( "GUCEF_material_graph" == extension )
        {
            if ( GUCEF_NULL == m_graphs )
                m_report.AddWarning( COgreNextCooker::TargetName, material.m_name, "the material graph is not cooked: the datablock has the plain values of the material" );
        }
        else
            Approximate( material, "the extension " + extension + " has no counterpart in the datablock and is left out" );
    }
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::SetGraphs( const CMaterialGraphSet* graphs )
{GUCEF_TRACE;

    m_graphs = graphs;
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::WriteGraph( CORE::CDataNode& datablock, const OGRECOMMON::CMaterialGraphCook::SCookedGraph& graph )
{GUCEF_TRACE;

    // the graph file names its cooked textures itself
    typedef OGRECOMMON::CMaterialGraphCook::TParameterMap TParameterMap;
    CORE::CDataNode* own = datablock.AddChild( PLUGINGLUE::OGRENEXT::COgreNextGraphMaterials::JsonMember, GUCEF_DATATYPE_OBJECT );
    own->SetAttribute( "graph", graph.resource );
    if ( graph.parameters.empty() )
        return;
    CORE::CDataNode* parameters = own->AddChild( "parameters", GUCEF_DATATYPE_OBJECT );
    for ( TParameterMap::const_iterator p = graph.parameters.begin(); p != graph.parameters.end(); ++p )
        if ( !(*p).second.empty() )
            AddFloats( *parameters, (*p).first, &(*p).second[ 0 ], (UInt32) (*p).second.size() );
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::AddMaterial( const CORE::CString& materialName, Int32 materialIndex )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetMaterial material;
    if ( materialIndex >= 0 && (size_t) materialIndex < m_scene.m_materials.size() )
        material = m_scene.m_materials[ (size_t) materialIndex ];
    const CMaterialPlan& plan = m_materialPlans.GetPlan( materialIndex );
    CORE::CDataNode datablock( materialName, GUCEF_DATATYPE_OBJECT );
    const OGRECOMMON::CMaterialGraphCook::SCookedGraph* graph = GUCEF_NULL != m_graphs ? m_graphs->GetGraph( materialIndex ) : GUCEF_NULL;
    if ( GUCEF_NULL != graph )
    {
        // the graph is the surface: the extensions of the plain values say nothing about it
        material.m_extensions.Clear();
        WriteLit( datablock, material, plan );
        WriteGraph( datablock, *graph );
        OGRECOMMON::CMaterialGraphCook::AddTemplateFactors( materialName, materialIndex, *graph, m_factors );
        m_pbs.AddChild( datablock );
        ++m_materialCount;
        return;
    }
    ReportExtensions( material, plan.IsLit() );
    switch ( plan.GetDatablock() )
    {
        case CMaterialPlan::DATABLOCK_UNLIT :
            WriteUnlit( datablock, material, plan );
            m_unlit.AddChild( datablock );
            break;
        case CMaterialPlan::DATABLOCK_PBS_EMISSIVE :
            WriteEmissiveOnly( datablock, material, plan );
            m_pbs.AddChild( datablock );
            break;
        default :
            WriteLit( datablock, material, plan );
            m_pbs.AddChild( datablock );
            break;
    }
    AddFactors( datablock, materialIndex, material, plan );
    ++m_materialCount;
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::AddFactors( const CORE::CDataNode& datablock, Int32 materialIndex, const ASSETCONVERTER::CAssetMaterial& material, const CMaterialPlan& plan )
{GUCEF_TRACE;

    typedef SFX::CLevelSequenceDefinition TDefinition;
    // a decal is drawn from the arrays of its scene
    if ( materialIndex < 0 || ASSETCONVERTER::CAssetMaterial::DOMAIN_DECAL == material.m_domain )
        return;
    const CORE::CString& materialName = datablock.GetName();
    const CMaterialPlan::TDatablock kind = plan.GetDatablock();
    if ( CMaterialPlan::DATABLOCK_PBS_EMISSIVE == kind )
    {
        // the colour is the emission of the datablock; without one its texture is not written
        if ( !plan.GetTexture( CMaterialPlan::TEXTURESLOT_COLOUR ).IsUsed() || !IsBlack( material.m_baseColorFactor ) )
            m_factors.Add( materialIndex, TDefinition::BaseColourFactor, 0, 3, materialName, TDefinition::EmissiveFactor, 1.0f );
        if ( BLEND_NONE != GetBlend( material ) )
            m_factors.Add( materialIndex, TDefinition::BaseColourFactor, 3, 1, materialName, TDefinition::BaseColourFactor, 1.0f );
        return;
    }
    m_factors.Add( materialIndex, TDefinition::BaseColourFactor, 0, 3, materialName, TDefinition::BaseColourFactor, 1.0f );
    const TBlend blend = GetBlend( material );
    if ( CMaterialPlan::DATABLOCK_UNLIT == kind || BLEND_NONE != blend )
        m_factors.Add( materialIndex, TDefinition::BaseColourFactor, 3, 1, materialName, TDefinition::BaseColourFactor,
                       BLEND_TRANSMISSION == blend ? std::max( 1.0f - GetExtensionFloat( material, "KHR_materials_transmission", "transmissionFactor", 0.0f ), 0.0f ) : 1.0f );
    if ( CMaterialPlan::DATABLOCK_UNLIT == kind )
        return;
    // a texture that its factor makes useless is not written: with another factor the surface would lack it
    const bool hasMetalRoughness = plan.GetTexture( CMaterialPlan::TEXTURESLOT_METALROUGHNESS ).IsUsed();
    if ( !hasMetalRoughness || material.m_roughnessFactor > MinimumRoughness )
        m_factors.Add( materialIndex, TDefinition::RoughnessFactor, 0, 1, materialName, TDefinition::RoughnessFactor, GetFactorScale( datablock, "roughness", material.m_roughnessFactor ) );
    if ( datablock.GetAttributeValue( "workflow" ).AsString().Equals( "metallic" ) && ( !hasMetalRoughness || material.m_metallicFactor > 0.0f ) )
        m_factors.Add( materialIndex, TDefinition::MetallicFactor, 0, 1, materialName, TDefinition::MetallicFactor, GetFactorScale( datablock, "metalness", material.m_metallicFactor ) );
    if ( !plan.GetTexture( CMaterialPlan::TEXTURESLOT_EMISSIVE ).IsUsed() || ( !IsBlack( material.m_emissiveFactor ) && material.m_emissiveStrength > 0.0f ) )
        m_factors.Add( materialIndex, TDefinition::EmissiveFactor, 0, 3, materialName, TDefinition::EmissiveFactor, material.m_emissiveStrength );
}

/*-------------------------------------------------------------------------*/

const OGRECOMMON::CMaterialFactors&
CHlmsMaterialWriter::GetFactors( void ) const
{GUCEF_TRACE;

    return m_factors;
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::AddHiddenMaterial( const CORE::CString& materialName )
{GUCEF_TRACE;

    // the PBS, as it skins the triangles like the ones around them
    CORE::CDataNode macroblock( "macroblock", GUCEF_DATATYPE_OBJECT );
    macroblock.SetAttribute( "depth_write", false );
    CORE::CDataNode blendblock( "blendblock", GUCEF_DATATYPE_OBJECT );
    blendblock.SetAttribute( "blendmask", CORE::CString( "force_disabled" ) );
    CORE::CDataNode datablock( materialName, GUCEF_DATATYPE_OBJECT );
    datablock.SetAttribute( "macroblock", m_macroblocks.GetName( macroblock ) );
    datablock.SetAttribute( "blendblock", m_blendblocks.GetName( blendblock ) );
    m_pbs.AddChild( datablock );
    ++m_materialCount;
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::AddHiddenParticleMaterial( const CORE::CString& materialName )
{GUCEF_TRACE;

    CORE::CDataNode macroblock( "macroblock", GUCEF_DATATYPE_OBJECT );
    macroblock.SetAttribute( "depth_write", false );
    CORE::CDataNode blendblock( "blendblock", GUCEF_DATATYPE_OBJECT );
    blendblock.SetAttribute( "blendmask", CORE::CString( "force_disabled" ) );
    CORE::CDataNode datablock( materialName, GUCEF_DATATYPE_OBJECT );
    datablock.SetAttribute( "macroblock", m_macroblocks.GetName( macroblock ) );
    datablock.SetAttribute( "blendblock", m_blendblocks.GetName( blendblock ) );
    m_unlit.AddChild( datablock );
    ++m_materialCount;
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::AddParticleMaterial( const CORE::CString& materialName, const ASSETCONVERTER::CAssetParticleSystem& system )
{GUCEF_TRACE;

    CORE::CDataNode datablock( materialName, GUCEF_DATATYPE_OBJECT );

    CORE::CDataNode macroblock( "macroblock", GUCEF_DATATYPE_OBJECT );
    macroblock.SetAttribute( "cull_mode", CORE::CString( "none" ) );
    if ( ASSETCONVERTER::PARTICLEBLEND_OPAQUE != system.renderer.blendMode )
        macroblock.SetAttribute( "depth_write", false );
    datablock.SetAttribute( "macroblock", m_macroblocks.GetName( macroblock ) );

    const char* sourceFactor = "src_alpha";
    const char* destinationFactor = "one_minus_src_alpha";
    const char* operation = GUCEF_NULL;
    switch ( system.renderer.blendMode )
    {
        case ASSETCONVERTER::PARTICLEBLEND_ADDITIVE: destinationFactor = "one"; break;
        case ASSETCONVERTER::PARTICLEBLEND_PREMULTIPLIED: sourceFactor = "one"; break;
        case ASSETCONVERTER::PARTICLEBLEND_MULTIPLY: sourceFactor = "dst_colour"; destinationFactor = "zero"; break;
        case ASSETCONVERTER::PARTICLEBLEND_SUBTRACT: destinationFactor = "one"; operation = "reverse_subtract"; break;
        case ASSETCONVERTER::PARTICLEBLEND_SOFTADDITIVE:
            destinationFactor = "one_minus_src_colour";
            m_report.AddApproximation( COgreNextCooker::TargetName, materialName, "soft additive blending (one, one minus the source colour, the colour premultiplied by its alpha) is drawn with the source alpha as source factor" );
            break;
        case ASSETCONVERTER::PARTICLEBLEND_OPAQUE: sourceFactor = GUCEF_NULL; break;
        default: break;
    }
    if ( GUCEF_NULL != sourceFactor )
    {
        CORE::CDataNode blendblock( "blendblock", GUCEF_DATATYPE_OBJECT );
        blendblock.SetAttribute( "src_blend_factor", CORE::CString( sourceFactor ) );
        blendblock.SetAttribute( "dst_blend_factor", CORE::CString( destinationFactor ) );
        if ( GUCEF_NULL != operation )
            blendblock.SetAttribute( "blend_operation", CORE::CString( operation ) );
        datablock.SetAttribute( "blendblock", m_blendblocks.GetName( blendblock ) );
    }
    if ( system.renderer.alphaCutoff > 0.0f )
    {
        CORE::CDataNode* alphaTest = datablock.AddChild( "alpha_test", GUCEF_DATATYPE_ARRAY );
        alphaTest->AddValueAsChild( CORE::CString( "greater_equal" ) );
        alphaTest->AddValueAsChild( CORE::CVariant( std::min( system.renderer.alphaCutoff, 1.0f ) ) );
        alphaTest->AddValueAsChild( CORE::CVariant( false ) );
    }

    const Float32 hdrScale = OGRECOMMON::CParticleScriptWriter::GetHdrScale( system, OGRECOMMON::PARTICLESCRIPTDIALECT_OGRENEXT );
    const Float32 brightness = hdrScale > 0.0f ? hdrScale : 1.0f;
    const Float32 colour[ 4 ] = { brightness, brightness, brightness, 1.0f };
    AddFloats( datablock, "diffuse", colour, 4 );

    const bool sheet = system.textureSheet.enabled && system.textureSheet.tilesX * system.textureSheet.tilesY > 1;
    const Int32 index = system.renderer.material;
    CORE::CString name;
    bool cooked = false;
    if ( index >= 0 && (size_t) index < m_scene.m_materials.size() )
    {
        const ASSETCONVERTER::CAssetTextureReference& reference = m_scene.m_materials[ (size_t) index ].m_baseColorTexture;
        const bool blended = ASSETCONVERTER::PARTICLEBLEND_ALPHA == system.renderer.blendMode || ASSETCONVERTER::PARTICLEBLEND_PREMULTIPLIED == system.renderer.blendMode;
        if ( CMaterialPlan::IsPicture( m_scene, reference ) )
        {
            if ( blended && m_textures.HasOpaqueAlpha( reference ) && m_textures.CookMask( reference, name ) )
            {
                cooked = true;
                m_report.AddApproximation( COgreNextCooker::TargetName, m_scene.m_materials[ (size_t) index ].m_name,
                                           "the texture of the particles has no transparency: its red channel is their opacity" );
            }
            else
            {
                cooked = m_textures.Cook( reference, ASSETCONVERTER::CTextureCooker::READER_OPACITY, name );
            }
        }
        if ( cooked )
            WriteTexture( *datablock.AddChild( "diffuse_map0", GUCEF_DATATYPE_OBJECT ), name, reference, 0, sheet );
    }
    if ( !cooked && m_textures.CookSoftDot( name ) )
    {
        CORE::CDataNode* slot = datablock.AddChild( "diffuse_map0", GUCEF_DATATYPE_OBJECT );
        slot->SetAttribute( "sampler", GetSamplerName( "clamp", "clamp" ) );
        slot->SetAttribute( "texture", name );
        slot->SetAttribute( "uv", (UInt32) 0 );
        m_report.AddApproximation( COgreNextCooker::TargetName, materialName, "the material of the particles has no texture: they are drawn as soft round dots" );
    }
    m_unlit.AddChild( datablock );
    ++m_materialCount;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHlmsMaterialWriter::GetSamplerName( const CORE::CString& addressU, const CORE::CString& addressV )
{GUCEF_TRACE;

    CORE::CDataNode sampler( "sampler", GUCEF_DATATYPE_OBJECT );
    const CORE::CString filter = m_profile.m_generateMips ? "anisotropic" : "linear";
    sampler.SetAttribute( "min", filter );
    sampler.SetAttribute( "mag", filter );
    sampler.SetAttribute( "mip", CORE::CString( m_profile.m_generateMips ? "linear" : "none" ) );
    if ( m_profile.m_generateMips )
        sampler.SetAttribute( "max_anisotropic", MaxAnisotropy );
    else
        sampler.SetAttribute( "max_lod", 0.0f );
    sampler.SetAttribute( "u", addressU );
    sampler.SetAttribute( "v", addressV );
    return m_samplers.GetName( sampler );
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::WriteTexture( CORE::CDataNode& slot, const CORE::CString& textureName, const ASSETCONVERTER::CAssetTextureReference& reference, UInt32 uvSet, bool clamp )
{GUCEF_TRACE;

    // without a sampler OgreNext clamps the texture coordinates, so every texture names one
    const ASSETCONVERTER::CAssetTexture& texture = m_scene.m_textures[ reference.textureIndex ];
    const bool clamped = clamp || texture.IsCube();
    slot.SetAttribute( "sampler", GetSamplerName( clamped ? CORE::CString( "clamp" ) : ToAddressing( texture.m_wrapS ),
                                                  clamped ? CORE::CString( "clamp" ) : ToAddressing( texture.m_wrapT ) ) );
    slot.SetAttribute( "texture", textureName );
    if ( !texture.IsCube() )
        slot.SetAttribute( "uv", uvSet );
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::WriteStates( CORE::CDataNode& datablock, const ASSETCONVERTER::CAssetMaterial& material, TBlend blend, bool isPbs )
{GUCEF_TRACE;

    const bool isDecal = ASSETCONVERTER::CAssetMaterial::DOMAIN_DECAL == material.m_domain;
    CORE::CDataNode macroblock( "macroblock", GUCEF_DATATYPE_OBJECT );
    if ( BLEND_NONE != blend )
        macroblock.SetAttribute( "depth_write", false );
    if ( isDecal )
    {
        // drawn over the surface it is on
        macroblock.SetAttribute( "depth_bias_constant", 1.0f );
        macroblock.SetAttribute( "depth_bias_slope_scale", 1.0f );
    }
    if ( material.m_doubleSided )
    {
        // the PBS lights both sides and sets the cull mode for it, the shadows keep one side
        if ( isPbs )
            datablock.SetAttribute( "two_sided", true );
        else
            macroblock.SetAttribute( "cull_mode", CORE::CString( "none" ) );
    }
    if ( macroblock.GetAttCount() > 0 )
        datablock.SetAttribute( "macroblock", m_macroblocks.GetName( macroblock ) );

    const char* sourceFactor = GUCEF_NULL;
    const char* destinationFactor = GUCEF_NULL;
    switch ( blend )
    {
        case BLEND_ALPHA :         sourceFactor = "src_alpha";  destinationFactor = "one_minus_src_alpha"; break;
        case BLEND_PREMULTIPLIED : sourceFactor = "one";        destinationFactor = "one_minus_src_alpha"; break;
        case BLEND_ADDITIVE :      sourceFactor = "src_alpha";  destinationFactor = "one"; break;
        case BLEND_MODULATE :      sourceFactor = "dst_colour"; destinationFactor = "zero"; break;
        case BLEND_HOLDOUT :       sourceFactor = "zero";       destinationFactor = "one_minus_src_alpha"; break;
        case BLEND_STAIN :         sourceFactor = "dst_colour"; destinationFactor = "one_minus_src_alpha"; break;
        default : break;    // the transparency mode of the PBS sets the blendblock of a transmission
    }
    // so it does for alpha blending
    if ( GUCEF_NULL != sourceFactor && !( isPbs && BLEND_ALPHA == blend ) )
    {
        CORE::CDataNode blendblock( "blendblock", GUCEF_DATATYPE_OBJECT );
        blendblock.SetAttribute( "src_blend_factor", CORE::CString( sourceFactor ) );
        blendblock.SetAttribute( "dst_blend_factor", CORE::CString( destinationFactor ) );
        datablock.SetAttribute( "blendblock", m_blendblocks.GetName( blendblock ) );
    }

    if ( BLEND_NONE == blend && ASSETCONVERTER::ALPHAMODE_MASK == material.m_alphaMode )
    {
        // the edges of the mask take the samples of a pass with MSAA; without samples it changes nothing
        if ( m_profile.m_alphaToCoverage )
        {
            CORE::CDataNode blendblock( "blendblock", GUCEF_DATATYPE_OBJECT );
            blendblock.SetAttribute( "alpha_to_coverage", true );
            datablock.SetAttribute( "blendblock", m_blendblocks.GetName( blendblock ) );
        }
        // the texel is discarded where the cutoff is greater than its alpha. The PBS compares the alpha of the texture without the
        // alpha of the base colour: the cutoff has it
        Float32 cutoff = material.m_alphaCutoff;
        if ( isPbs )
            cutoff = material.m_baseColorFactor[ 3 ] > 0.0f ? cutoff / material.m_baseColorFactor[ 3 ] : cutoff + 2.0f;
        CORE::CDataNode* alphaTest = datablock.AddChild( "alpha_test", GUCEF_DATATYPE_ARRAY );
        alphaTest->AddValueAsChild( CORE::CString( "greater" ) );
        alphaTest->AddValueAsChild( CORE::CVariant( cutoff ) );
        alphaTest->AddValueAsChild( CORE::CVariant( false ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::WriteTransparency( CORE::CDataNode& datablock, TBlend blend, Float32 opacity )
{GUCEF_TRACE;

    if ( BLEND_NONE == blend )
        return;
    CORE::CDataNode* transparency = datablock.AddChild( "transparency", GUCEF_DATATYPE_OBJECT );
    transparency->SetAttribute( "mode", CORE::CString( BLEND_TRANSMISSION == blend ? "Transparent" : "Fade" ) );
    transparency->SetAttribute( "value", opacity );
    transparency->SetAttribute( "use_alpha_from_textures", true );
}

/*-------------------------------------------------------------------------*/

bool
CHlmsMaterialWriter::CookColourTexture( const ASSETCONVERTER::CAssetMaterial& material, const ASSETCONVERTER::CAssetTextureReference& reference, TBlend blend, CORE::CString& name )
{GUCEF_TRACE;

    if ( BLEND_STAIN == blend )
        return m_textures.CookPremultiplied( reference, name );
    const bool isAlphaOpacity = BLEND_NONE != blend || ASSETCONVERTER::ALPHAMODE_MASK == material.m_alphaMode;
    // the texel is compared with the alpha of the base colour in it
    const bool isMask = BLEND_NONE == blend && ASSETCONVERTER::ALPHAMODE_MASK == material.m_alphaMode && material.m_baseColorFactor[ 3 ] > 0.0f;
    return m_textures.Cook( reference, isAlphaOpacity ? ASSETCONVERTER::CTextureCooker::READER_OPACITY : ASSETCONVERTER::CTextureCooker::READER_ALL_CHANNELS, name,
                            isMask ? material.m_alphaCutoff / material.m_baseColorFactor[ 3 ] : -1.0f );
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::GetUnlitColour( const ASSETCONVERTER::CAssetMaterial& material, TBlend blend, Float32 colour[ 4 ] ) const
{GUCEF_TRACE;

    const bool isEmissiveDecal = ASSETCONVERTER::CAssetMaterial::DOMAIN_DECAL == material.m_domain && ASSETCONVERTER::CAssetMaterial::DECALBLEND_EMISSIVE == material.m_decalBlend;
    colour[ 3 ] = material.m_baseColorFactor[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
    {
        colour[ c ] = isEmissiveDecal ? material.m_emissiveFactor[ c ] * material.m_emissiveStrength : material.m_baseColorFactor[ c ];
        if ( BLEND_STAIN == blend )
            colour[ c ] *= colour[ 3 ];
    }
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::WriteUnlit( CORE::CDataNode& datablock, const ASSETCONVERTER::CAssetMaterial& material, const CMaterialPlan& plan )
{GUCEF_TRACE;

    const TBlend blend = GetBlend( material );
    WriteStates( datablock, material, blend, false );
    Float32 colour[ 4 ];
    GetUnlitColour( material, blend, colour );
    AddFloats( datablock, "diffuse", colour, 4 );

    const ASSETCONVERTER::CAssetTextureReference& reference = plan.GetTexture( CMaterialPlan::TEXTURESLOT_COLOUR );
    CORE::CString name;
    if ( !reference.IsUsed() )
    {
        if ( IsCube( m_scene, material.m_baseColorTexture ) )
            Approximate( material, "the base colour texture is a cube map, which the Unlit cannot read: it is left out" );
        return;
    }
    if ( !CookColourTexture( material, reference, blend, name ) )
        return;
    CORE::CDataNode* slot = datablock.AddChild( "diffuse_map0", GUCEF_DATATYPE_OBJECT );
    WriteTexture( *slot, name, reference, plan.GetUvSet( CMaterialPlan::TEXTURESLOT_COLOUR ) );
    const MATH::TFloat32Matrix3D transform = CMaterialPlan::GetUvTransform( reference );
    if ( CMaterialPlan::IsIdentity( transform ) )
        return;
    // the matrix multiplies (u, v, 0, 1)
    const Float32 rows[ 4 ][ 4 ] = { { transform( 0, 0 ), transform( 0, 1 ), 0.0f, transform( 0, 2 ) },
                                     { transform( 1, 0 ), transform( 1, 1 ), 0.0f, transform( 1, 2 ) },
                                     { 0.0f, 0.0f, 1.0f, 0.0f },
                                     { 0.0f, 0.0f, 0.0f, 1.0f } };
    CORE::CDataNode* matrix = slot->AddChild( "animate", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 r=0; r<4; ++r )
        AddFloats( *matrix, CORE::CString::Empty, rows[ r ], 4 );
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::WriteEmissiveOnly( CORE::CDataNode& datablock, const ASSETCONVERTER::CAssetMaterial& material, const CMaterialPlan& plan )
{GUCEF_TRACE;

    static const Float32 black[ 3 ] = { 0.0f, 0.0f, 0.0f };
    const TBlend blend = GetBlend( material );
    WriteStates( datablock, material, blend, true );
    Float32 colour[ 4 ];
    GetUnlitColour( material, blend, colour );
    WriteTransparency( datablock, blend, colour[ 3 ] );
    datablock.SetAttribute( "workflow", CORE::CString( "specular_ogre" ) );
    datablock.SetAttribute( "receive_shadows", false );
    AddFloats( *datablock.AddChild( "specular", GUCEF_DATATYPE_OBJECT ), "value", black, 3 );
    CORE::CDataNode* fresnel = datablock.AddChild( "fresnel", GUCEF_DATATYPE_OBJECT );
    fresnel->SetAttribute( "mode", CORE::CString( "coeff" ) );
    fresnel->SetAttribute( "value", 0.0f );
    CORE::CDataNode* diffuse = datablock.AddChild( "diffuse", GUCEF_DATATYPE_OBJECT );
    AddFloats( *diffuse, "value", black, 3 );
    CORE::CDataNode* emissive = datablock.AddChild( "emissive", GUCEF_DATATYPE_OBJECT );
    AddFloats( *emissive, "value", colour, 3 );

    const ASSETCONVERTER::CAssetTextureReference& reference = plan.GetTexture( CMaterialPlan::TEXTURESLOT_COLOUR );
    CORE::CString name;
    if ( !reference.IsUsed() )
    {
        if ( IsCube( m_scene, material.m_baseColorTexture ) )
            Approximate( material, "the base colour texture is a cube map, which an unlit surface cannot read: it is left out" );
        return;
    }
    if ( !CookColourTexture( material, reference, blend, name ) )
        return;
    const UInt32 uvSet = plan.GetUvSet( CMaterialPlan::TEXTURESLOT_COLOUR );
    if ( !IsBlack( colour ) )
        WriteTexture( *emissive, name, reference, uvSet );
    // the alpha is that of the diffuse texture
    if ( BLEND_NONE != blend || ASSETCONVERTER::ALPHAMODE_MASK == material.m_alphaMode )
        WriteTexture( *diffuse, name, reference, uvSet );
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::WriteReflectance( CORE::CDataNode& datablock, const ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    const CORE::CDataNode* specular = material.m_extensions.FindChild( "KHR_materials_specular" );
    const Float32 ior = GetExtensionFloat( material, "KHR_materials_ior", "ior", 1.5f );
    const Float32 factor = GetExtensionFloat( material, "KHR_materials_specular", "specularFactor", 1.0f );
    Float32 colour[ 3 ] = { 1.0f, 1.0f, 1.0f };
    if ( GUCEF_NULL != specular )
    {
        CORE::CDataNode::TVariantVector values;
        if ( specular->GetValuesOfChildByName( "specularColorFactor", values ) && values.size() >= 3 )
            for ( UInt32 c=0; c<3; ++c )
                colour[ c ] = values[ c ].AsFloat32( 1.0f );
        if ( GUCEF_NULL != specular->FindChild( "specularTexture" ) || GUCEF_NULL != specular->FindChild( "specularColorTexture" ) )
            Approximate( material, "the textures of KHR_materials_specular are left out: its factors are used" );
    }
    const Float32 root = ( ior - 1.0f ) / ( ior + 1.0f );
    const bool isColoured = colour[ 0 ] != colour[ 1 ] || colour[ 0 ] != colour[ 2 ];
    Float32 reflectance[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
        reflectance[ c ] = std::min( root * root * factor * colour[ c ], 1.0f );
    if ( !isColoured && IsNear( reflectance[ 0 ], DielectricReflectance ) )
    {
        datablock.SetAttribute( "workflow", CORE::CString( "metallic" ) );
        return;
    }
    if ( material.m_metallicFactor > 0.0f )
    {
        Approximate( material, "the reflectance of KHR_materials_ior and KHR_materials_specular is left out: the metallic workflow of the PBS has a fixed one" );
        datablock.SetAttribute( "workflow", CORE::CString( "metallic" ) );
        return;
    }
    datablock.SetAttribute( "workflow", CORE::CString( "specular_ogre" ) );
    if ( factor <= 0.0f )
    {
        // the factor counts at grazing angles too, where the reflectance is 1
        static const Float32 none[ 3 ] = { 0.0f, 0.0f, 0.0f };
        AddFloats( *datablock.AddChild( "specular", GUCEF_DATATYPE_OBJECT ), "value", none, 3 );
    }
    CORE::CDataNode* fresnel = datablock.AddChild( "fresnel", GUCEF_DATATYPE_OBJECT );
    fresnel->SetAttribute( "mode", CORE::CString( isColoured ? "coloured" : "coeff" ) );
    if ( isColoured )
        AddFloats( *fresnel, "value", reflectance, 3 );
    else
        fresnel->SetAttribute( "value", reflectance[ 0 ] );
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::WriteClearCoat( CORE::CDataNode& datablock, const ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    const CORE::CDataNode* extension = material.m_extensions.FindChild( "KHR_materials_clearcoat" );
    const Float32 factor = GetExtensionFloat( material, "KHR_materials_clearcoat", "clearcoatFactor", 0.0f );
    if ( GUCEF_NULL == extension || factor <= 0.0f )
        return;
    CORE::CDataNode* coat = datablock.AddChild( "clear_coat", GUCEF_DATATYPE_OBJECT );
    coat->SetAttribute( "value", factor );
    coat->SetAttribute( "roughness", std::max( GetExtensionFloat( material, "KHR_materials_clearcoat", "clearcoatRoughnessFactor", 0.0f ), MinimumRoughness ) );
    if ( GUCEF_NULL != extension->FindChild( "clearcoatTexture" ) || GUCEF_NULL != extension->FindChild( "clearcoatRoughnessTexture" ) || GUCEF_NULL != extension->FindChild( "clearcoatNormalTexture" ) )
        Approximate( material, "the textures of the clear coat are left out: the PBS has its factors only" );
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::WriteDetailMaps( CORE::CDataNode& datablock, const CMaterialPlan& plan )
{GUCEF_TRACE;

    const CMaterialDetailMaps& maps = plan.GetDetailMaps();
    const ASSETCONVERTER::CAssetTextureReference& albedo = plan.GetTexture( CMaterialPlan::TEXTURESLOT_DETAIL_ALBEDO );
    const ASSETCONVERTER::CAssetTextureReference& normal = plan.GetTexture( CMaterialPlan::TEXTURESLOT_DETAIL_NORMAL );
    const ASSETCONVERTER::CAssetTextureReference& mask = plan.GetTexture( CMaterialPlan::TEXTURESLOT_DETAIL_MASK );
    CORE::CString name;
    bool written = false;
    if ( albedo.IsUsed() && m_textures.Cook( albedo, ASSETCONVERTER::CTextureCooker::READER_ALL_CHANNELS, name ) )
    {
        CORE::CDataNode* slot = datablock.AddChild( "detail_diffuse0", GUCEF_DATATYPE_OBJECT );
        slot->SetAttribute( "mode", CORE::CString( "Multiply2x" ) );
        slot->SetAttribute( "value", maps.GetAlbedoScale() );
        AddFloats( *slot, "scale", maps.GetTiling(), 2 );
        AddFloats( *slot, "offset", maps.GetOffset(), 2 );
        WriteTexture( *slot, name, albedo, plan.GetUvSet( CMaterialPlan::TEXTURESLOT_DETAIL_ALBEDO ) );
        written = true;
    }
    if ( normal.IsUsed() && m_textures.Cook( normal, ASSETCONVERTER::CTextureCooker::READER_NORMAL_XY, name ) )
    {
        CORE::CDataNode* slot = datablock.AddChild( "detail_normal0", GUCEF_DATATYPE_OBJECT );
        slot->SetAttribute( "value", maps.GetNormalScale() );
        AddFloats( *slot, "scale", maps.GetTiling(), 2 );
        AddFloats( *slot, "offset", maps.GetOffset(), 2 );
        WriteTexture( *slot, name, normal, plan.GetUvSet( CMaterialPlan::TEXTURESLOT_DETAIL_NORMAL ) );
        written = true;
    }
    // the weight of the first detail layer is the red channel
    if ( written && !m_textures.HasOpaqueAlpha( mask ) && m_textures.CookChannel( mask, CMaterialTextureDeriver::CHANNEL_ALPHA, "detailweight", name ) )
        WriteTexture( *datablock.AddChild( "detail_weight", GUCEF_DATATYPE_OBJECT ), name, mask, plan.GetUvSet( CMaterialPlan::TEXTURESLOT_DETAIL_MASK ) );
}

/*-------------------------------------------------------------------------*/

void
CHlmsMaterialWriter::WriteLit( CORE::CDataNode& datablock, const ASSETCONVERTER::CAssetMaterial& material, const CMaterialPlan& plan )
{GUCEF_TRACE;

    const TBlend blend = GetBlend( material );
    WriteStates( datablock, material, blend, true );
    Float32 opacity = material.m_baseColorFactor[ 3 ];
    if ( BLEND_TRANSMISSION == blend )
    {
        opacity *= std::max( 1.0f - GetExtensionFloat( material, "KHR_materials_transmission", "transmissionFactor", 0.0f ), 0.0f );
        Approximate( material, "the transmission is a transparency: what is behind is not refracted, blurred or tinted" );
    }
    WriteTransparency( datablock, blend, opacity );
    datablock.SetAttribute( "brdf", CORE::CString( "default" ) );
    WriteReflectance( datablock, material );
    WriteClearCoat( datablock, material );

    CORE::CString name;
    CORE::CDataNode* diffuse = datablock.AddChild( "diffuse", GUCEF_DATATYPE_OBJECT );
    AddFloats( *diffuse, "value", material.m_baseColorFactor, 3 );
    const ASSETCONVERTER::CAssetTextureReference& colour = plan.GetTexture( CMaterialPlan::TEXTURESLOT_COLOUR );
    if ( colour.IsUsed() && CookColourTexture( material, colour, blend, name ) )
        WriteTexture( *diffuse, name, colour, plan.GetUvSet( CMaterialPlan::TEXTURESLOT_COLOUR ) );
    if ( IsCube( m_scene, material.m_baseColorTexture ) && m_textures.Cook( material.m_baseColorTexture, ASSETCONVERTER::CTextureCooker::READER_ALL_CHANNELS, name ) )
    {
        WriteTexture( *datablock.AddChild( "reflection", GUCEF_DATATYPE_OBJECT ), name, material.m_baseColorTexture, 0 );
        Approximate( material, "the base colour texture is a cube map: it is the reflection map of the datablock" );
    }

    const ASSETCONVERTER::CAssetTextureReference& metalRoughness = plan.GetTexture( CMaterialPlan::TEXTURESLOT_METALROUGHNESS );
    const UInt32 metalRoughnessUvSet = plan.GetUvSet( CMaterialPlan::TEXTURESLOT_METALROUGHNESS );
    CORE::CDataNode* roughness = datablock.AddChild( "roughness", GUCEF_DATATYPE_OBJECT );
    // a map with one value is a factor and no texture
    Float32 flat = 1.0f;
    const bool isFlatRoughness = metalRoughness.IsUsed() && m_textures.IsFlatChannel( metalRoughness, CMaterialTextureDeriver::CHANNEL_GREEN, flat );
    const bool hasRoughnessMap = metalRoughness.IsUsed() && !isFlatRoughness;
    const Float32 roughnessValue = isFlatRoughness ? material.m_roughnessFactor * flat : material.m_roughnessFactor;
    // the relief that the normal map loses with the distance makes the surface rougher; the two have to cover the same part of the surface
    const ASSETCONVERTER::CAssetTextureReference& relief = plan.GetTexture( CMaterialPlan::TEXTURESLOT_NORMAL );
    const UInt32 reliefUvSet = plan.GetUvSet( CMaterialPlan::TEXTURESLOT_NORMAL );
    const bool isPair = relief.IsUsed() && ( !hasRoughnessMap || ( reliefUvSet == metalRoughnessUvSet &&
                        m_scene.m_textures[ relief.textureIndex ].m_wrapS == m_scene.m_textures[ metalRoughness.textureIndex ].m_wrapS &&
                        m_scene.m_textures[ relief.textureIndex ].m_wrapT == m_scene.m_textures[ metalRoughness.textureIndex ].m_wrapT ) );
    if ( isPair && material.m_roughnessFactor > MinimumRoughness &&
         m_textures.CookRoughness( hasRoughnessMap ? metalRoughness : ASSETCONVERTER::CAssetTextureReference(), roughnessValue, relief, name ) )
    {
        roughness->SetAttribute( "value", 1.0f );
        WriteTexture( *roughness, name, hasRoughnessMap ? metalRoughness : relief, hasRoughnessMap ? metalRoughnessUvSet : reliefUvSet );
    }
    else
    {
        roughness->SetAttribute( "value", std::max( roughnessValue, MinimumRoughness ) );
        if ( hasRoughnessMap && material.m_roughnessFactor > MinimumRoughness &&
             m_textures.CookChannel( metalRoughness, CMaterialTextureDeriver::CHANNEL_GREEN, "roughness", name, ASSETCONVERTER::CTextureCooker::READER_ROUGHNESS ) )
            WriteTexture( *roughness, name, metalRoughness, metalRoughnessUvSet );
    }
    // without metal the slot, which is that of the specular colour as well, stays free
    if ( material.m_metallicFactor > 0.0f || !datablock.GetAttributeValue( "workflow" ).AsString().Equals( "specular_ogre" ) )
    {
        CORE::CDataNode* metalness = datablock.AddChild( "metalness", GUCEF_DATATYPE_OBJECT );
        const bool isFlatMetal = metalRoughness.IsUsed() && m_textures.IsFlatChannel( metalRoughness, CMaterialTextureDeriver::CHANNEL_BLUE, flat );
        metalness->SetAttribute( "value", isFlatMetal ? material.m_metallicFactor * flat : material.m_metallicFactor );
        if ( !isFlatMetal && metalRoughness.IsUsed() && material.m_metallicFactor > 0.0f && m_textures.CookChannel( metalRoughness, CMaterialTextureDeriver::CHANNEL_BLUE, "metalness", name ) )
            WriteTexture( *metalness, name, metalRoughness, metalRoughnessUvSet );
    }

    const ASSETCONVERTER::CAssetTextureReference& normal = plan.GetTexture( CMaterialPlan::TEXTURESLOT_NORMAL );
    if ( normal.IsUsed() && m_textures.Cook( normal, ASSETCONVERTER::CTextureCooker::READER_NORMAL_XY, name ) )
    {
        CORE::CDataNode* slot = datablock.AddChild( "normal", GUCEF_DATATYPE_OBJECT );
        slot->SetAttribute( "value", normal.scale );
        WriteTexture( *slot, name, normal, plan.GetUvSet( CMaterialPlan::TEXTURESLOT_NORMAL ) );
        if ( !IsNear( normal.scale, 1.0f ) )
            Approximate( material, "the normal scale is the weight of the normal map: the PBS blends the map with the plain normal" );
    }

    const Float32 emission[ 3 ] = { material.m_emissiveFactor[ 0 ] * material.m_emissiveStrength, material.m_emissiveFactor[ 1 ] * material.m_emissiveStrength, material.m_emissiveFactor[ 2 ] * material.m_emissiveStrength };
    if ( !IsBlack( emission ) )
    {
        // the shader would show the texture as it is with an emission of 0
        CORE::CDataNode* emissive = datablock.AddChild( "emissive", GUCEF_DATATYPE_OBJECT );
        AddFloats( *emissive, "value", emission, 3 );
        const ASSETCONVERTER::CAssetTextureReference& texture = plan.GetTexture( CMaterialPlan::TEXTURESLOT_EMISSIVE );
        if ( texture.IsUsed() && m_textures.Cook( texture, ASSETCONVERTER::CTextureCooker::READER_ALL_CHANNELS, name ) )
            WriteTexture( *emissive, name, texture, plan.GetUvSet( CMaterialPlan::TEXTURESLOT_EMISSIVE ) );
        if ( !IsNear( material.m_emissiveExposureWeight, 1.0f ) )
            Approximate( material, "the emission follows the exposure like all light: its exposure weight is left out" );
    }
    WriteDetailMaps( datablock, plan );

    // the slot and the values by which the PBS of pluginglueOGRENEXT (COgreNextHlmsPbs) knows an occlusion map; the stock PBS adds nothing for a weight of 0
    const ASSETCONVERTER::CAssetTextureReference& occlusion = plan.GetTexture( CMaterialPlan::TEXTURESLOT_OCCLUSION );
    const bool isOpen = occlusion.IsUsed() && m_textures.IsFlatChannel( occlusion, CMaterialTextureDeriver::CHANNEL_RED, flat ) && flat > 0.98f;
    if ( occlusion.IsUsed() && !isOpen && m_textures.CookChannel( occlusion, CMaterialTextureDeriver::CHANNEL_RED, "occlusion", name ) )
    {
        CORE::CDataNode* slot = datablock.AddChild( "detail_diffuse3", GUCEF_DATATYPE_OBJECT );
        const Float32 strength[ 2 ] = { std::min( occlusion.scale, 1.0f ), 0.0f };
        const Float32 scale[ 2 ] = { 0.0f, 0.0f };
        slot->SetAttribute( "value", 0.0f );
        AddFloats( *slot, "offset", strength, 2 );
        AddFloats( *slot, "scale", scale, 2 );
        WriteTexture( *slot, name, occlusion, plan.GetUvSet( CMaterialPlan::TEXTURESLOT_OCCLUSION ) );
    }
    if ( IsCube( m_scene, material.m_normalTexture ) || IsCube( m_scene, material.m_metallicRoughnessTexture ) || IsCube( m_scene, material.m_emissiveTexture ) )
        Approximate( material, "a normal, metal-roughness or emissive texture is a cube map, which its slot cannot read: it is left out" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
