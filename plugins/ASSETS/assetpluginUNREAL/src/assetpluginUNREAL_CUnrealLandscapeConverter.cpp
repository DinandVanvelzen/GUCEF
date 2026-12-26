/*
 *  assetpluginUNREAL: Adds the landscapes of a level to the scene as terrains with their layer materials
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
#include <math.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H
#include "assetpluginUNREAL_CUnrealLandscapeConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H
#include "assetpluginUNREAL_CUnrealLandscapeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H
#include "assetpluginUNREAL_CUnrealLandscapeAssembler.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H
#include "assetpluginUNREAL_CUnrealLandscapeMaterialReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H
#include "assetpluginUNREAL_CUnrealPhysicalMaterialReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#include "assetpluginUNREAL_CUnrealMaterialInstanceReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H
#include "assetpluginUNREAL_CUnrealMaterialLowering.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#include "assetpluginUNREAL_CUnrealMaterialImporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKTEXTURESAMPLER_H
#include "assetpluginUNREAL_CUnrealPackTextureSampler.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKTEXTURESAMPLER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKTEXTURESAMPLER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H
#include "assetpluginUNREAL_CUnrealLandscapeLayerBaker.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#include "assetpluginUNREAL_CUnrealTextureConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H
#include "assetpluginUNREAL_CUnrealPngWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const SourceName = "unreal";

/** The scene index of the texture an object path names, converted once per path; -1 when it cannot be read */
Int32
TextureIndex( const CORE::CString& objectPath                          ,
              const CUnrealObjectPathResolver& resolver                ,
              CIUnrealOodleProvider* provider                          ,
              const CORE::CString& folder                              ,
              ASSETCONVERTER::CAssetScene& scene                       ,
              ASSETCONVERTER::CConversionReport& report                ,
              GUCEF::map< CORE::CString, Int32 >& done                 )
{GUCEF_TRACE;

    if ( objectPath.IsNULLOrEmpty() )
        return -1;
    GUCEF::map< CORE::CString, Int32 >::const_iterator i = done.find( objectPath );
    if ( i != done.end() )
        return (*i).second;
    Int32 index = -1;
    CORE::CString vfsPath;
    if ( resolver.Resolve( objectPath, vfsPath ) )
    {
        CUnrealPackage package;
        if ( package.Open( vfsPath ) )
            CUnrealTextureConverter::AddToScene( package, -1, provider, folder, scene, report, index );
        else
            report.AddWarning( SourceName, objectPath, "The texture package cannot be read: " + package.GetError() );
    }
    else
        report.AddWarning( SourceName, objectPath, "The texture of a landscape layer is not in the pack" );
    done[ objectPath ] = index;
    return index;
}

ASSETCONVERTER::TTerrainBlendMode
BlendModeOf( const CORE::CString& blendType )
{GUCEF_TRACE;

    if ( "HeightBlend" == blendType )
        return ASSETCONVERTER::TERRAINBLEND_HEIGHT;
    if ( "AlphaBlend" == blendType )
        return ASSETCONVERTER::TERRAINBLEND_ALPHA;
    return ASSETCONVERTER::TERRAINBLEND_WEIGHT;
}

/** Names the physical material of every layer (the PhysMaterial of its layer info, kept as the path in the extras) by the index in the scene */
void
AddLayerPhysicalMaterials( ASSETCONVERTER::CAssetTerrain& terrain, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    for ( size_t l=0; l<terrain.layers.size(); ++l )
    {
        const CORE::CString path = terrain.layers[ l ].extras.GetAttributeValueOrChildValueByName( "physicalMaterial" ).AsString();
        if ( !path.IsNULLOrEmpty() )
            terrain.layers[ l ].physicalMaterial = CUnrealPhysicalMaterialReader::AddReferenced( path, resolver, scene, report );
    }
}

/*-------------------------------------------------------------------------*/

/** The height of a layer of the height blend (HeightInput evaluated over one repeat, else ConstHeightInput) as the material extension GUCEF_terrain_layer */
void
AddLayerHeight( const CUnrealResolvedMaterial& resolved                                          ,
                const CUnrealLandscapeMaterialReader::SLayerSurface& surface                     ,
                const CORE::CString& layerName                                                   ,
                UInt32 size                                                                      ,
                CUnrealMaterialGraphEvaluator::CITextureSampler& sampler                         ,
                const CORE::CString& folder                                                      ,
                const CORE::CString& terrainName                                                 ,
                ASSETCONVERTER::CAssetMaterial& material                                         ,
                ASSETCONVERTER::CAssetScene& scene                                               ,
                ASSETCONVERTER::CConversionReport& report                                        )
{GUCEF_TRACE;

    Int32 texture = -1;
    Float32 constant = surface.heightConstant;
    if ( surface.heightConnected )
    {
        if ( surface.blendNode < 0 )
        {
            report.AddApproximation( SourceName, material.m_name, "the height input of layer " + layerName + " belongs to a layer blend inside a material function: not evaluated, the layer has no height" );
            return;
        }
        CUnrealLandscapeLayerBaker::SHeightBaked baked;
        CORE::CString error;
        if ( !CUnrealLandscapeLayerBaker::BakeHeight( resolved, surface.blendNode, surface.layerIndex, layerName, surface.uvPerQuad, sampler, size, folder, terrainName + "_" + layerName, scene, report, baked, error ) )
        {
            report.AddApproximation( SourceName, material.m_name, "the height input of layer " + layerName + " is not evaluated (" + error + "): the layer has no height" );
            return;
        }
        for ( CORE::CString::StringSet::const_iterator a = baked.approximations.begin(); a != baked.approximations.end(); ++a )
            report.AddApproximation( SourceName, material.m_name, *a );
        texture = baked.texture;
        constant = baked.constant;
    }
    CORE::CDataNode* extension = material.m_extensions.AddChild( "GUCEF_terrain_layer" );
    if ( texture >= 0 )
    {
        extension->SetAttribute( "heightTexture", texture );
        extension->SetAttribute( "heightChannel", 0 );
    }
    else
        extension->SetAttribute( "heightConstant", constant );
}

/*-------------------------------------------------------------------------*/

/**
 *  The hole threshold of the terrain from the material: the opacity mask of a masked landscape material is 1 - the weight of the
 *  visibility layer and a point is cut where it is below OpacityMaskClipValue, so a point is a hole from a weight of 1 - OpacityMaskClipValue
 */
void
SetHoleThreshold( const CUnrealResolvedMaterial& resolved, ASSETCONVERTER::CAssetTerrain& terrain, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( terrain.holes.m_sources.empty() )
        return;
    if ( "BLEND_Masked" != resolved.blendMode )
    {
        report.AddInfo( SourceName, terrain.name, "the landscape material is not masked: the holes use the threshold " + CORE::FloatToString( terrain.holeThreshold ) );
        return;
    }
    const Float32 threshold = 1.0f - (Float32) resolved.opacityMaskClipValue;
    if ( !( threshold > 0.0f ) || threshold > 1.0f )
    {
        report.AddApproximation( SourceName, terrain.name, "the opacity mask clip value " + CORE::FloatToString( (Float32) resolved.opacityMaskClipValue ) + " of the landscape material gives no threshold for the holes: " +
                                 CORE::FloatToString( terrain.holeThreshold ) + " is used" );
        return;
    }
    terrain.holeThreshold = threshold;
    CUnrealMaterialGraph::TLinkMap::const_iterator mask = resolved.graph.outputs.find( "OpacityMask" );
    const CUnrealMaterialGraph::SNode* linked = mask != resolved.graph.outputs.end() && (*mask).second.IsConnected() ? resolved.graph.FindNode( (*mask).second.node ) : GUCEF_NULL;
    if ( GUCEF_NULL == linked || "LandscapeVisibilityMask" != linked->className )
        report.AddApproximation( SourceName, terrain.name, "the opacity mask of the landscape material is not the visibility mask alone: the holes are cut at the weight " + CORE::FloatToString( threshold ) + " of the visibility layer" );
}

/*-------------------------------------------------------------------------*/

/** Gives the layer material the material graph of the layer (the landscape layer mode of the lowering) with its textures; the baked pictures stay as the fallback of what the graph cannot give */
void
AddLayerGraph( const CUnrealResolvedMaterial& resolved                                          ,
               const CUnrealLandscapeMaterialReader::SLayerSurface& surface                     ,
               const ASSETCONVERTER::CAssetTerrain& terrain                                     ,
               UInt32 materialIndex                                                             ,
               const CUnrealObjectPathResolver& resolver                                        ,
               ASSETCONVERTER::CAssetScene& scene                                               ,
               ASSETCONVERTER::CConversionReport& report                                        )
{GUCEF_TRACE;

    const CORE::CString name = scene.m_materials[ materialIndex ].m_name;
    CUnrealMaterialLowering lowering( resolved );
    ASSETCONVERTER::CAssetMaterialGraph graph;
    if ( !lowering.LowerLandscapeLayer( graph, surface, terrain.spacing ) )
    {
        CORE::CString what;
        const CORE::CString::StringSet& unsupported = lowering.GetUnsupported();
        for ( CORE::CString::StringSet::const_iterator u = unsupported.begin(); u != unsupported.end(); ++u )
            what += ( what.IsNULLOrEmpty() ? "" : ", " ) + (*u);
        report.AddInfo( SourceName, name, "material graph of the layer: " + what + " is not supported: the layer keeps its baked pictures" );
        return;
    }
    const CORE::CString::StringSet& dropped = lowering.GetLandscapeDropped();
    for ( CORE::CString::StringSet::const_iterator d = dropped.begin(); d != dropped.end(); ++d )
        report.AddApproximation( SourceName, name, "material graph of the layer: " + (*d) );
    // the terrain layer stage takes the defaults of the parameters: the values of the instance chain are the defaults of this graph
    const CUnrealMaterialLowering::TValueMap& values = lowering.GetParameterValues();
    for ( CORE::CDataNode* parameter = graph.parameters.GetFirstChild(); GUCEF_NULL != parameter; parameter = parameter->GetNext() )
    {
        const CUnrealMaterialLowering::TValueMap::const_iterator v = values.find( parameter->GetAttributeValue( "name" ).AsString() );
        if ( v == values.end() || (*v).second.size() != graph.GetParameterWidth( (*v).first ) )
            continue;
        CORE::CDataNode::TVariantVector list;
        for ( size_t i=0; i<(*v).second.size(); ++i )
            list.push_back( CORE::CVariant( (*v).second[ i ] ) );
        parameter->SetValuesOfChildByName( "default", list );
    }
    CUnrealMaterialImporter::AttachGraph( materialIndex, graph, CUnrealMaterialLowering::TValueMap(), lowering.GetTextures(), resolver, scene, report );
    CORE::CDataNode* extension = scene.m_materials[ materialIndex ].m_extensions.FindChild( "GUCEF_material_graph" );
    if ( GUCEF_NULL != extension )
        extension->SetAttribute( "terrainLayer", true );
}

/*-------------------------------------------------------------------------*/

/** Gives the layers of the terrain a material from the surfaces the landscape material describes */
void
AddLayerMaterials( ASSETCONVERTER::CAssetTerrain& terrain                  ,
                   const CUnrealLandscapeAssembler::TLayerWeightVector& layerWeights ,
                   const CORE::CString& materialPath                       ,
                   const CUnrealObjectPathResolver& resolver               ,
                   CIUnrealOodleProvider* provider                         ,
                   const CORE::CString& folder                             ,
                   ASSETCONVERTER::CAssetScene& scene                      ,
                   ASSETCONVERTER::CConversionReport& report               )
{GUCEF_TRACE;

    if ( materialPath.IsNULLOrEmpty() || "None" == materialPath )
        return;
    CUnrealLandscapeMaterialReader::TLayerSurfaceVector surfaces;
    CUnrealLandscapeMaterialReader::TGrassOutputVector grassOutputs;
    CORE::CString::StringVector notes;
    CORE::CString error;
    CUnrealResolvedMaterial resolved;
    bool ok = CUnrealMaterialInstanceReader::Resolve( materialPath, resolver, resolved );
    if ( !ok )
        error = "the landscape material " + materialPath + " cannot be resolved";
    else
    {
        for ( size_t n=0; n<resolved.problems.size(); ++n )
            notes.push_back( resolved.problems[ n ] );
        SetHoleThreshold( resolved, terrain, report );
        ok = CUnrealLandscapeMaterialReader::ReadGraph( resolved, surfaces, notes, error, &grassOutputs );
    }
    for ( size_t n=0; n<notes.size(); ++n )
        report.AddApproximation( SourceName, terrain.name, notes[ n ] );
    if ( !ok )
    {
        report.AddWarning( SourceName, terrain.name, "The layer surfaces are not read: " + error );
        return;
    }
    CUnrealPackTextureSampler sampler( resolver, provider, folder, report );
    GUCEF::map< CORE::CString, Int32 > done;
    for ( size_t l=0; l<terrain.layers.size(); ++l )
    {
        ASSETCONVERTER::CAssetTerrainLayer& layer = terrain.layers[ l ];
        size_t s = 0;
        while ( s < surfaces.size() && surfaces[ s ].layerName != layer.name )
            ++s;
        if ( s == surfaces.size() )
        {
            report.AddInfo( SourceName, terrain.name, "The layer " + layer.name + " is not a layer of the landscape material: it has no surface" );
            continue;
        }
        const CUnrealLandscapeMaterialReader::SLayerSurface& surface = surfaces[ s ];
        ASSETCONVERTER::CAssetMaterial material;
        material.m_name = terrain.name + "_" + layer.name;
        material.m_baseColorFactor[ 0 ] = surface.tint[ 0 ];
        material.m_baseColorFactor[ 1 ] = surface.tint[ 1 ];
        material.m_baseColorFactor[ 2 ] = surface.tint[ 2 ];
        material.m_baseColorFactor[ 3 ] = 1.0f;
        // the evaluated surface of the layer when the graph can be evaluated, else the textures the walk found
        bool baked = false;
        UInt32 bakeSize = 128;
        {
            CORE::CString::StringSet paths;
            paths.insert( surface.baseColorTexture ); paths.insert( surface.normalTexture ); paths.insert( surface.roughnessTexture ); paths.insert( surface.occlusionTexture );
            for ( CORE::CString::StringSet::const_iterator p = paths.begin(); p != paths.end(); ++p )
            {
                Float32 texel[ 4 ];
                if ( !(*p).IsNULLOrEmpty() )
                    sampler.Sample( *p, 0.0f, 0.0f, texel );
            }
            UInt32 size = sampler.GetLargest( paths );
            size = size < 64 ? ( 0 == size ? 128 : 64 ) : ( size > 1024 ? 1024 : size );
            bakeSize = size;
            CUnrealLandscapeLayerBaker::SBaked result;
            CORE::CString bakeError;
            if ( CUnrealLandscapeLayerBaker::Bake( resolved, layer.name, surface.uvPerQuad, sampler, size, folder, terrain.name + "_" + layer.name, scene, report, result, bakeError ) )
            {
                baked = true;
                material.m_baseColorFactor[ 0 ] = material.m_baseColorFactor[ 1 ] = material.m_baseColorFactor[ 2 ] = 1.0f;
                material.m_baseColorTexture = ASSETCONVERTER::CAssetTextureReference( result.baseColorTexture );
                if ( result.normalTexture >= 0 )
                    material.m_normalTexture = ASSETCONVERTER::CAssetTextureReference( result.normalTexture );
                if ( result.packedTexture >= 0 )
                {
                    material.m_metallicRoughnessTexture = ASSETCONVERTER::CAssetTextureReference( result.packedTexture );
                    if ( result.hasOcclusion )
                        material.m_occlusionTexture = ASSETCONVERTER::CAssetTextureReference( result.packedTexture );
                }
                material.m_roughnessFactor = result.hasRoughness ? 1.0f : 0.5f;
                material.m_metallicFactor = result.hasMetallic ? 1.0f : 0.0f;
                for ( CORE::CString::StringSet::const_iterator a = result.approximations.begin(); a != result.approximations.end(); ++a )
                    report.AddApproximation( SourceName, material.m_name, *a );
            }
            else
                report.AddInfo( SourceName, material.m_name, "The material graph is not evaluated for this layer (" + bakeError + "): the textures found in the graph are used" );
        }
        if ( !baked )
        {
            const Int32 colour = TextureIndex( surface.baseColorTexture, resolver, provider, folder, scene, report, done );
            if ( colour >= 0 )
                material.m_baseColorTexture = ASSETCONVERTER::CAssetTextureReference( colour );
            const Int32 normal = TextureIndex( surface.normalTexture, resolver, provider, folder, scene, report, done );
            if ( normal >= 0 )
                material.m_normalTexture = ASSETCONVERTER::CAssetTextureReference( normal );
            const Int32 roughness = TextureIndex( surface.roughnessTexture, resolver, provider, folder, scene, report, done );
            if ( roughness >= 0 )
            {
                // a packed occlusion, roughness, metallic texture: G is the roughness the way the metallic-roughness slot has it
                if ( 1 == surface.roughnessChannel )
                    material.m_metallicRoughnessTexture = ASSETCONVERTER::CAssetTextureReference( roughness );
                else
                    report.AddApproximation( SourceName, material.m_name, "the roughness is in channel " + CORE::UInt32ToString( surface.roughnessChannel ) + " of its texture: left out" );
            }
            else if ( surface.roughnessValue >= 0.0f )
                material.m_roughnessFactor = surface.roughnessValue;
            const Int32 occlusion = TextureIndex( surface.occlusionTexture, resolver, provider, folder, scene, report, done );
            if ( occlusion >= 0 && 0 == surface.occlusionChannel )
                material.m_occlusionTexture = ASSETCONVERTER::CAssetTextureReference( occlusion );
        }
        // the pan the layer offset holds: the MappingPan of the coordinates always (the bake does not apply it); the constants added to the coordinates when the
        // pictures are the textures as they are (a bake has them in its picture)
        CUnrealLandscapeMaterialReader::SLayerSurface placed = surface;
        const bool hasAddedPan = 0.0f != surface.addPan[ 0 ] || 0.0f != surface.addPan[ 1 ];
        if ( !baked )
        {
            placed.pan[ 0 ] += surface.addPan[ 0 ];
            placed.pan[ 1 ] += surface.addPan[ 1 ];
            if ( hasAddedPan && "HeightBlend" == surface.blendType && surface.heightConnected )
                report.AddApproximation( SourceName, material.m_name, "the height of the layer " + layer.name + " is evaluated with the constant that the material adds to its coordinates, the pictures of the layer are offset by it: the height is shifted against them" );
        }
        if ( "HeightBlend" == surface.blendType )
            AddLayerHeight( resolved, surface, layer.name, bakeSize, sampler, folder, terrain.name, material, scene, report );
        layer.material = (Int32) scene.m_materials.size();
        scene.m_materials.push_back( material );
        AddLayerGraph( resolved, placed, terrain, (UInt32) layer.material, resolver, scene, report );
        layer.blendMode = BlendModeOf( surface.blendType );
        UInt32 grassCount = 0;
        for ( size_t g=0; g<grassOutputs.size(); ++g )
        {
            if ( grassOutputs[ g ].input != layer.name )
                continue;
            CORE::CDataNode* list = GUCEF_NULL != layer.extras.FindChild( "grassTypes" ) ? layer.extras.FindChild( "grassTypes" ) : layer.extras.AddChild( "grassTypes" );
            CORE::CDataNode* entry = list->AddChild( CORE::UInt32ToString( grassCount++ ) );
            entry->SetAttribute( "grassType", grassOutputs[ g ].grassType );
            entry->SetAttribute( "input", grassOutputs[ g ].input );
            CORE::CString grassVfsPath;
            if ( resolver.ResolveReference( grassOutputs[ g ].grassType, ASSETCONVERTER::CAssetReference::KindDependsOn, grassVfsPath, true ) )
                entry->SetAttribute( "vfsPath", grassVfsPath );
        }
        const Float32 repeatU = surface.uvPerQuad[ 0 ] > 0.0f ? surface.uvPerQuad[ 0 ] : 1.0f;
        const Float32 repeatV = surface.uvPerQuad[ 1 ] > 0.0f ? surface.uvPerQuad[ 1 ] : 1.0f;
        layer.repeatLength[ 0 ] = terrain.spacing[ 0 ] / repeatU;
        layer.repeatLength[ 1 ] = terrain.spacing[ 1 ] / repeatV;
        layer.rotation = surface.rotation * 3.14159265f / 180.0f;
        CUnrealLandscapeConverter::GetLayerOffset( placed.pan, layer.repeatLength, layer.rotation, layer.offset );
    }
    CUnrealLandscapeConverter::AddGrassMaps( resolved, grassOutputs, layerWeights, sampler, resolver, folder, terrain, report );
}

/** The text with every character that is not a letter, digit, '-' or '_' replaced by '_' (for file names) */
CORE::CString
SafeFileName( const CORE::CString& text )
{GUCEF_TRACE;

    const char* source = text.C_String();
    const UInt32 byteCount = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    CORE::CString out;
    for ( UInt32 i=0; i<byteCount; ++i )
    {
        const char c = source[ i ];
        const bool ok = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '-' == c || '_' == c;
        out += ok ? c : '_';
    }
    return out.IsNULLOrEmpty() ? CORE::CString( "grass" ) : out;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CUnrealLandscapeConverter::GetLayerOffset( const Float32 pan[ 2 ], const Float32 repeatLength[ 2 ], Float32 rotation, Float32 offset[ 2 ] )
{GUCEF_TRACE;

    const Float32 panMetres[ 2 ] = { pan[ 0 ] * repeatLength[ 0 ], pan[ 1 ] * repeatLength[ 1 ] };
    const Float32 cosine = cosf( rotation );
    const Float32 sine = sinf( rotation );
    offset[ 0 ] = cosine * panMetres[ 0 ] + sine * panMetres[ 1 ];
    offset[ 1 ] = -sine * panMetres[ 0 ] + cosine * panMetres[ 1 ];
}

/*-------------------------------------------------------------------------*/

bool
CUnrealLandscapeConverter::HoldsLandscapeActor( const CUnrealPackage& package )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    for ( size_t e=0; e<exports.size(); ++e )
        if ( CUnrealLandscapeReader::IsLandscapeActorClass( package.GetClassName( exports[ e ] ) ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealLandscapeConverter::AddGrassMaps( const CUnrealResolvedMaterial& material                                   ,
                                         const CUnrealLandscapeMaterialReader::TGrassOutputVector& grassOutputs    ,
                                         const CUnrealLandscapeAssembler::TLayerWeightVector& layerWeights         ,
                                         CUnrealMaterialGraphEvaluator::CITextureSampler& sampler                  ,
                                         const CUnrealObjectPathResolver& resolver                                 ,
                                         const CORE::CString& folder                                               ,
                                         ASSETCONVERTER::CAssetTerrain& terrain                                    ,
                                         ASSETCONVERTER::CConversionReport& report                                 )
{GUCEF_TRACE;

    const size_t vertexCount = (size_t) terrain.columns * terrain.rows;
    CORE::CString::StringVector names;
    for ( size_t l=0; l<terrain.layers.size(); ++l )
        names.push_back( terrain.layers[ l ].name );
    UInt32 added = 0;
    for ( size_t g=0; g<grassOutputs.size(); ++g )
    {
        const CUnrealLandscapeMaterialReader::SGrassOutput& output = grassOutputs[ g ];
        const CORE::CString subject = terrain.name + " grass " + output.input;
        if ( !output.isConnected )
        {
            report.AddInfo( SourceName, subject, "The grass output entry of " + output.grassType + " has no input: no grass grows from it" );
            continue;
        }
        ASSETCONVERTER::CAssetTerrainGrassMap map;
        map.grassType = output.grassType;
        map.input = output.input;
        CORE::CString vfsPath;
        if ( resolver.ResolveReference( output.grassType, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
            map.grassTypeVfsPath = vfsPath;
        else
            report.AddInfo( SourceName, subject, "The grass type " + output.grassType + " is not in the pack" );

        if ( !output.layer.IsNULLOrEmpty() )
        {
            // the weights of a layer: the layer, or no grass when the layer has no weight on this terrain
            for ( size_t l=0; l<terrain.layers.size() && map.layer < 0; ++l )
                if ( terrain.layers[ l ].name == output.layer )
                    map.layer = (Int32) l;
            if ( map.layer < 0 )
            {
                report.AddInfo( SourceName, subject, "The grass grows on the layer " + output.layer + ", which has no weight on the landscape: no grass" );
                continue;
            }
            terrain.grassMaps.push_back( map );
            ++added;
            continue;
        }

        if ( layerWeights.size() != terrain.layers.size() )
        {
            report.AddWarning( SourceName, subject, "The weights of the layers are not available: the grass input cannot be evaluated, the grass is left out" );
            continue;
        }
        CUnrealMaterialGraphEvaluator evaluator( material, sampler );
        GUCEF::vector< Float32 > weights( names.size(), 0.0f );
        GUCEF::vector< UInt8 > density( vertexCount, 0 );
        bool ok = true;
        bool any = false;
        const CORE::CString input = "GrassTypes[" + CORE::UInt32ToString( output.entry ) + "].Input";
        for ( UInt32 r=0; r<terrain.rows && ok; ++r )
        {
            for ( UInt32 c=0; c<terrain.columns && ok; ++c )
            {
                const size_t vertex = (size_t) r * terrain.columns + c;
                for ( size_t l=0; l<names.size(); ++l )
                    weights[ l ] = layerWeights[ l ].size() == vertexCount ? (Float32) layerWeights[ l ][ vertex ] / 255.0f : 0.0f;
                evaluator.SetLandscapeWeights( names, weights );
                CUnrealMaterialGraphEvaluator::SValue value;
                ok = evaluator.EvaluateInput( output.node, input, (Float32) c, (Float32) r, value );
                if ( !ok )
                    break;
                const Float32 clamped = MATH::Clamp01< Float32 >( value.Get( 0 ) );
                density[ vertex ] = (UInt8) ( clamped * 255.0f + 0.5f );
                any = any || 0 != density[ vertex ];
            }
        }
        if ( !ok )
        {
            CORE::CString what;
            const CORE::CString::StringSet& unsupported = evaluator.GetUnsupported();
            for ( CORE::CString::StringSet::const_iterator u = unsupported.begin(); u != unsupported.end(); ++u )
                what += ( what.IsNULLOrEmpty() ? "" : ", " ) + (*u);
            report.AddWarning( SourceName, subject, "The grass input of " + output.grassType + " cannot be evaluated (" + what + "): the grass is left out" );
            continue;
        }
        if ( !any )
        {
            report.AddInfo( SourceName, subject, "The grass input of " + output.grassType + " is 0 at every vertex: no grass" );
            continue;
        }
        const CORE::CString path = ASSETCONVERTER::CVfsPaths::Join( folder, SafeFileName( terrain.name ) + "_" + SafeFileName( output.input ) + "_" + CORE::UInt64ToString( g ) + "_grass.png" );
        CORE::CDynamicBuffer png;
        if ( !CUnrealPngWriter::Write( &density[ 0 ], terrain.columns, terrain.rows, 1, 8, png ) || !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( path, png, 0, true ) )
        {
            report.AddError( SourceName, subject, "The grass map " + path + " cannot be written" );
            continue;
        }
        report.AddOutputFile( path, CORE::CString::StringVector() );
        map.density.m_name = terrain.name + "_" + output.input + "_grass";
        map.density.m_sources.push_back( path );
        map.density.m_usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
        terrain.grassMaps.push_back( map );
        ++added;
    }
    return added;
}

/*-------------------------------------------------------------------------*/

CUnrealLandscapeConverter::STerrainLink::STerrainLink( void )
    : node( 0 )
    , name()
    , virtualTextures()
    , firstVolume( 0 )
    , endVolume( 0xFFFFFFFF )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealLandscapeConverter::AddToScene( const GUCEF::vector< CUnrealPackage* >& packages ,
                                       const CUnrealObjectPathResolver& resolver        ,
                                       CIUnrealOodleProvider* provider                  ,
                                       const CORE::CString& folder                      ,
                                       Int32 parentNode                                 ,
                                       ASSETCONVERTER::CAssetScene& scene               ,
                                       ASSETCONVERTER::CConversionReport& report        ,
                                       TTerrainLinkVector* links                        )
{GUCEF_TRACE;

    // the sections by landscape guid, in the order the landscapes are met
    GUCEF::vector< CORE::CString > guids;
    GUCEF::vector< GUCEF::vector< CUnrealLandscapeSection > > groups;
    for ( size_t p=0; p<packages.size(); ++p )
    {
        const CUnrealPackage::TExportVector& exports = packages[ p ]->GetExports();
        for ( size_t e=0; e<exports.size(); ++e )
        {
            if ( !CUnrealLandscapeReader::IsLandscapeActorClass( packages[ p ]->GetClassName( exports[ e ] ) ) )
                continue;
            CUnrealLandscapeReader reader;
            CUnrealLandscapeSection section;
            if ( !reader.Read( *packages[ p ], (UInt32) e, provider, &report, section ) )
            {
                report.AddError( SourceName, exports[ e ].objectName, reader.GetError() );
                continue;
            }
            size_t g = 0;
            while ( g < guids.size() && guids[ g ] != section.landscapeGuid )
                ++g;
            if ( g == guids.size() )
            {
                guids.push_back( section.landscapeGuid );
                groups.push_back( GUCEF::vector< CUnrealLandscapeSection >() );
            }
            groups[ g ].push_back( section );
        }
    }

    UInt32 added = 0;
    for ( size_t g=0; g<groups.size(); ++g )
    {
        ASSETCONVERTER::CAssetTerrain terrain;
        Float64 translation[ 3 ]; Float64 quat[ 4 ];
        CUnrealLandscapeAssembler::TLayerWeightVector layerWeights;
        if ( !CUnrealLandscapeAssembler::Assemble( groups[ g ], resolver, folder, terrain, translation, quat, report, &layerWeights ) )
            continue;
        UInt32 componentCount = 0;
        for ( size_t s=0; s<groups[ g ].size(); ++s )
            componentCount += (UInt32) groups[ g ][ s ].components.size();
        const CUnrealLandscapeSection* root = &groups[ g ][ 0 ];
        for ( size_t s=0; s<groups[ g ].size(); ++s )
            if ( !groups[ g ][ s ].isProxy )
                root = &groups[ g ][ s ];
        terrain.castShadows = root->castShadows;
        terrain.lod0ScreenSize = root->lod0ScreenSize;
        terrain.lod0Distribution = root->lod0Distribution;
        terrain.lodDistribution = root->lodDistribution;
        AddLayerPhysicalMaterials( terrain, resolver, scene, report );
        AddLayerMaterials( terrain, layerWeights, root->materialPath, resolver, provider, folder, scene, report );

        const UInt32 node = scene.AddNode( terrain.name, parentNode );
        scene.m_nodes[ node ].transform.position = MATH::TFloat32Transform3D::TPositionVector( (Float32) translation[ 0 ], (Float32) translation[ 1 ], (Float32) translation[ 2 ] );
        scene.m_nodes[ node ].transform.rotation.x = (Float32) quat[ 0 ];
        scene.m_nodes[ node ].transform.rotation.y = (Float32) quat[ 1 ];
        scene.m_nodes[ node ].transform.rotation.z = (Float32) quat[ 2 ];
        scene.m_nodes[ node ].transform.rotation.w = (Float32) quat[ 3 ];
        scene.m_nodes[ node ].terrain = (Int32) scene.m_terrains.size();
        report.AddInfo( SourceName, terrain.name, "Landscape " + terrain.name + ": " + CORE::UInt32ToString( terrain.columns ) + "x" + CORE::UInt32ToString( terrain.rows ) + " vertices, " +
                        CORE::UInt32ToString( componentCount ) + " components, " + CORE::UInt32ToString( (UInt32) terrain.layers.size() ) + " layers" );
        scene.m_terrains.push_back( terrain );
        if ( GUCEF_NULL != links )
        {
            STerrainLink link;
            link.node = node;
            link.name = terrain.name;
            for ( size_t s=0; s<groups[ g ].size(); ++s )
                for ( size_t v=0; v<groups[ g ][ s ].runtimeVirtualTextures.size(); ++v )
                {
                    const CORE::CString& path = groups[ g ][ s ].runtimeVirtualTextures[ v ];
                    if ( std::find( link.virtualTextures.begin(), link.virtualTextures.end(), path ) == link.virtualTextures.end() )
                        link.virtualTextures.push_back( path );
                }
            links->push_back( link );
        }
        ++added;
    }
    return added;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
