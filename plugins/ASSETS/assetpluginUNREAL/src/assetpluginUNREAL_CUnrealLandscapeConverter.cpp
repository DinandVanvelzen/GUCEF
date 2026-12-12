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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#include "assetpluginUNREAL_CUnrealMaterialInstanceReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H ? */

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

/** Gives the layers of the terrain a material from the surfaces the landscape material describes */
void
AddLayerMaterials( ASSETCONVERTER::CAssetTerrain& terrain                  ,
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
        material.name = terrain.name + "_" + layer.name;
        material.baseColorFactor[ 0 ] = surface.tint[ 0 ];
        material.baseColorFactor[ 1 ] = surface.tint[ 1 ];
        material.baseColorFactor[ 2 ] = surface.tint[ 2 ];
        material.baseColorFactor[ 3 ] = 1.0f;
        // the evaluated surface of the layer when the graph can be evaluated, else the textures the walk found
        bool baked = false;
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
            CUnrealLandscapeLayerBaker::SBaked result;
            CORE::CString bakeError;
            if ( CUnrealLandscapeLayerBaker::Bake( resolved, layer.name, surface.uvPerQuad, sampler, size, folder, terrain.name + "_" + layer.name, scene, report, result, bakeError ) )
            {
                baked = true;
                material.baseColorFactor[ 0 ] = material.baseColorFactor[ 1 ] = material.baseColorFactor[ 2 ] = 1.0f;
                material.baseColorTexture = ASSETCONVERTER::CAssetTextureReference( result.baseColorTexture );
                if ( result.normalTexture >= 0 )
                    material.normalTexture = ASSETCONVERTER::CAssetTextureReference( result.normalTexture );
                if ( result.packedTexture >= 0 )
                {
                    material.metallicRoughnessTexture = ASSETCONVERTER::CAssetTextureReference( result.packedTexture );
                    if ( result.hasOcclusion )
                        material.occlusionTexture = ASSETCONVERTER::CAssetTextureReference( result.packedTexture );
                }
                material.roughnessFactor = result.hasRoughness ? 1.0f : 0.5f;
                material.metallicFactor = result.hasMetallic ? 1.0f : 0.0f;
                for ( CORE::CString::StringSet::const_iterator a = result.approximations.begin(); a != result.approximations.end(); ++a )
                    report.AddApproximation( SourceName, material.name, *a );
            }
            else
                report.AddInfo( SourceName, material.name, "The material graph is not evaluated for this layer (" + bakeError + "): the textures found in the graph are used" );
        }
        if ( !baked )
        {
            const Int32 colour = TextureIndex( surface.baseColorTexture, resolver, provider, folder, scene, report, done );
            if ( colour >= 0 )
                material.baseColorTexture = ASSETCONVERTER::CAssetTextureReference( colour );
            const Int32 normal = TextureIndex( surface.normalTexture, resolver, provider, folder, scene, report, done );
            if ( normal >= 0 )
                material.normalTexture = ASSETCONVERTER::CAssetTextureReference( normal );
            const Int32 roughness = TextureIndex( surface.roughnessTexture, resolver, provider, folder, scene, report, done );
            if ( roughness >= 0 )
            {
                // a packed occlusion, roughness, metallic texture: G is the roughness the way the metallic-roughness slot has it
                if ( 1 == surface.roughnessChannel )
                    material.metallicRoughnessTexture = ASSETCONVERTER::CAssetTextureReference( roughness );
                else
                    report.AddApproximation( SourceName, material.name, "the roughness is in channel " + CORE::UInt32ToString( surface.roughnessChannel ) + " of its texture: left out" );
            }
            else if ( surface.roughnessValue >= 0.0f )
                material.roughnessFactor = surface.roughnessValue;
            const Int32 occlusion = TextureIndex( surface.occlusionTexture, resolver, provider, folder, scene, report, done );
            if ( occlusion >= 0 && 0 == surface.occlusionChannel )
                material.occlusionTexture = ASSETCONVERTER::CAssetTextureReference( occlusion );
        }
        layer.material = (Int32) scene.materials.size();
        scene.materials.push_back( material );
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
        }
        const Float32 repeatU = surface.uvPerQuad[ 0 ] > 0.0f ? surface.uvPerQuad[ 0 ] : 1.0f;
        const Float32 repeatV = surface.uvPerQuad[ 1 ] > 0.0f ? surface.uvPerQuad[ 1 ] : 1.0f;
        layer.repeatLength[ 0 ] = terrain.spacing[ 0 ] / repeatU;
        layer.repeatLength[ 1 ] = terrain.spacing[ 1 ] / repeatV;
        layer.rotation = surface.rotation * 3.14159265f / 180.0f;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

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
CUnrealLandscapeConverter::AddToScene( const GUCEF::vector< CUnrealPackage* >& packages ,
                                       const CUnrealObjectPathResolver& resolver        ,
                                       CIUnrealOodleProvider* provider                  ,
                                       const CORE::CString& folder                      ,
                                       Int32 parentNode                                 ,
                                       ASSETCONVERTER::CAssetScene& scene               ,
                                       ASSETCONVERTER::CConversionReport& report        )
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
        if ( !CUnrealLandscapeAssembler::Assemble( groups[ g ], resolver, folder, terrain, translation, quat, report ) )
            continue;
        UInt32 componentCount = 0;
        for ( size_t s=0; s<groups[ g ].size(); ++s )
            componentCount += (UInt32) groups[ g ][ s ].components.size();
        const CUnrealLandscapeSection* root = &groups[ g ][ 0 ];
        for ( size_t s=0; s<groups[ g ].size(); ++s )
            if ( !groups[ g ][ s ].isProxy )
                root = &groups[ g ][ s ];
        AddLayerMaterials( terrain, root->materialPath, resolver, provider, folder, scene, report );

        const UInt32 node = scene.AddNode( terrain.name, parentNode );
        scene.nodes[ node ].transform.position = MATH::TFloat32Transform3D::TPositionVector( (Float32) translation[ 0 ], (Float32) translation[ 1 ], (Float32) translation[ 2 ] );
        scene.nodes[ node ].transform.rotation.x = (Float32) quat[ 0 ];
        scene.nodes[ node ].transform.rotation.y = (Float32) quat[ 1 ];
        scene.nodes[ node ].transform.rotation.z = (Float32) quat[ 2 ];
        scene.nodes[ node ].transform.rotation.w = (Float32) quat[ 3 ];
        scene.nodes[ node ].terrain = (Int32) scene.terrains.size();
        report.AddInfo( SourceName, terrain.name, "Landscape " + terrain.name + ": " + CORE::UInt32ToString( terrain.columns ) + "x" + CORE::UInt32ToString( terrain.rows ) + " vertices, " +
                        CORE::UInt32ToString( componentCount ) + " components, " + CORE::UInt32ToString( (UInt32) terrain.layers.size() ) + " layers" );
        scene.terrains.push_back( terrain );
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
