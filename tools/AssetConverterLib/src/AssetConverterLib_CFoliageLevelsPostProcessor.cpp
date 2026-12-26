/*
 *  AssetConverterLib: gives trees their levels of detail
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

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CFOLIAGECLUSTERBUILDER_H
#include "AssetConverterLib_CFoliageClusterBuilder.h"
#define ASSETCONVERTERLIB_CFOLIAGECLUSTERBUILDER_H
#endif /* ASSETCONVERTERLIB_CFOLIAGECLUSTERBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CFoliageLevelsPostProcessor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CFoliageLevelsPostProcessor::TypeName = "FoliageLevels";
const CORE::CString CFoliageLevelsPostProcessor::ExtrasName = "foliageLevels";

/** The lowest height of the light that shows a card, in degrees above the horizon */
static const Float32 LowestLight = 15.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CFoliageClusterBuilder::TBoolVector TBoolVector;

/** Writes a picture and adds its texture; -1 when it cannot be written */
Int32
SavePicture( CAssetScene& scene, const IMAGE::TPixelMapPtr& picture, const CORE::CString& folder, const CORE::CString& fileName, const CORE::CString& name, TTextureUsage usage, CConversionReport& report )
{GUCEF_TRACE;

    // another conversion of the same asset can be reading the picture: it is there as a whole or not at all
    static MT::CTAtomic< UInt32 > serial( 0 );
    const CORE::CString path = CVfsPaths::Join( folder, fileName + ".png" );
    const CORE::CString partPath = path + "." + CORE::UInt32ToString( ++serial ) + ".part";
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !CTextureBaker::SavePng( partPath, *picture ) || !vfs.MoveFile( partPath, path, true ) )
    {
        vfs.DeleteFile( partPath, true );
        report.AddError( CFoliageLevelsPostProcessor::TypeName, name, "the picture " + path + " cannot be written" );
        return -1;
    }
    report.AddOutputFile( path, CORE::CString::StringVector() );
    CAssetTexture made;
    made.name = name;
    made.sources.push_back( path );
    made.usage = usage;
    made.wrapS = IMAGE::WRAPMODE_CLAMP;
    made.wrapT = IMAGE::WRAPMODE_CLAMP;
    made.maxSize = std::max( picture->GetWidthInPixels(), picture->GetHeightInPixels() );
    scene.textures.push_back( made );
    return (Int32) scene.textures.size() - 1;
}

/*-------------------------------------------------------------------------*/

/** The LOD group whose first level is the node, or a new one; the index of the group */
size_t
GetGroup( CAssetScene& scene, UInt32 node )
{GUCEF_TRACE;

    for ( size_t g=0; g<scene.lodGroups.size(); ++g )
        if ( !scene.lodGroups[ g ].levels.empty() && scene.lodGroups[ g ].levels[ 0 ].node == node )
            return g;
    scene.nodes[ node ].lodGroup = (Int32) scene.lodGroups.size();
    scene.lodGroups.push_back( CAssetLodGroup() );
    scene.lodGroups.back().name = scene.nodes[ node ].name;
    scene.lodGroups.back().AddLevel( node, -1.0f );
    return scene.lodGroups.size() - 1;
}

/*-------------------------------------------------------------------------*/

/** Takes the triangles of cards that are never seen out of a mesh */
void
RemoveUnseen( CAssetMesh& mesh, const GUCEF::vector< TBoolVector >& unseen )
{GUCEF_TRACE;

    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        if ( unseen[ s ].empty() )
            continue;
        CAssetSubMesh::TUInt32Vector kept;
        for ( UInt32 t=0; t<(UInt32) unseen[ s ].size(); ++t )
            if ( !unseen[ s ][ t ] )
                kept.push_back( t );
        CAssetSubMesh part;
        mesh.subMeshes[ s ].ExtractTriangles( kept, part );
        mesh.subMeshes[ s ] = part;
    }
}

/*-------------------------------------------------------------------------*/

/** The mean of the roughness where the picture shows leaves */
Float32
GetMeanRoughness( const IMAGE::CPixelMap& surface, const IMAGE::CPixelMap& colour )
{GUCEF_TRACE;

    Float64 sum = 0.0;
    UInt32 count = 0;
    const UInt32 pixels = surface.GetWidthInPixels() * surface.GetHeightInPixels();
    for ( UInt32 p=0; p<pixels; ++p )
    {
        if ( static_cast< const UInt8* >( colour.GetDataPtr( p ) )[ 3 ] < 128 )
            continue;
        sum += static_cast< const UInt8* >( surface.GetDataPtr( p ) )[ 1 ] / 255.0;
        ++count;
    }
    return count > 0 ? (Float32) ( sum / count ) : 1.0f;
}

/*-------------------------------------------------------------------------*/

/** Takes the reflection of a surface that is not metal away */
void
TakeShineOff( CAssetMaterial& material )
{GUCEF_TRACE;

    static const char* const name = "KHR_materials_specular";
    CORE::CDataNode* extension = material.extensions.FindChild( name );
    if ( GUCEF_NULL == extension )
        extension = material.extensions.AddChild( name, GUCEF_DATATYPE_OBJECT );
    extension->SetAttribute( "specularFactor", 0.0f );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFoliageLevelsPostProcessor::CFoliageLevelsPostProcessor( void )
    : CIAssetPostProcessor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFoliageLevelsPostProcessor::~CFoliageLevelsPostProcessor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CFoliageLevelsPostProcessor::GetName( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

UInt32
CFoliageLevelsPostProcessor::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CFoliageLevelsPostProcessor::IsActiveFor( const CAssetScene& scene, const CORE::CDataNode& settings ) const
{GUCEF_TRACE;

    CFoliageLevelSettings levels;
    CORE::CString problem;
    // settings that are not allowed are for Process() to report
    if ( !levels.Deserialize( settings, problem ) )
        return true;
    if ( !levels.enabled )
        return false;
    TBoolVector isFoliage;
    for ( size_t m=0; m<scene.meshes.size(); ++m )
        if ( CFoliageClusterBuilder::FindFoliage( scene, scene.meshes[ m ], levels.minRadius, isFoliage ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CFoliageLevelsPostProcessor::Process( CAssetScene& scene, const CORE::CDataNode& settings, CConversionReport& report )
{GUCEF_TRACE;

    CFoliageLevelSettings levels;
    CORE::CString problem;
    if ( !levels.Deserialize( settings, problem ) )
    {
        report.AddError( TypeName, "settings", problem );
        return false;
    }
    if ( !levels.enabled )
        return true;
    const CORE::CString intermediate = settings.GetAttributeValueOrChildValueByName( SettingIntermediateDir ).AsString( CORE::CString::Empty, true );
    const CORE::CString assetPath = settings.GetAttributeValueOrChildValueByName( SettingAssetPath ).AsString( CORE::CString::Empty, true );
    if ( intermediate.IsNULLOrEmpty() || assetPath.IsNULLOrEmpty() )
    {
        report.AddError( TypeName, assetPath, "there is no intermediate folder for the textures" );
        return false;
    }
    const CORE::CString stem = CVfsPaths::WithoutExtension( assetPath );
    AddLevels( scene, levels, CVfsPaths::Join( intermediate, "embedded/" + stem ), CVfsPaths::NameOf( stem ), report );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CFoliageLevelsPostProcessor::AddLevels( CAssetScene& scene, const CFoliageLevelSettings& settings, const CORE::CString& folder, const CORE::CString& assetName, CConversionReport& report )
{GUCEF_TRACE;

    GUCEF::vector< bool > isFurtherLevel( scene.nodes.size(), false );
    for ( size_t g=0; g<scene.lodGroups.size(); ++g )
        for ( size_t l=1; l<scene.lodGroups[ g ].levels.size(); ++l )
            if ( scene.lodGroups[ g ].levels[ l ].node < isFurtherLevel.size() && scene.lodGroups[ g ].levels[ l ].node != scene.lodGroups[ g ].levels[ 0 ].node )
                isFurtherLevel[ scene.lodGroups[ g ].levels[ l ].node ] = true;

    UInt32 made = 0;
    const size_t nodeCount = scene.nodes.size(), meshCount = scene.meshes.size();
    for ( size_t m=0; m<meshCount; ++m )
    {
        CAssetNode::TUInt32Vector nodes;
        for ( size_t n=0; n<nodeCount; ++n )
            if ( scene.nodes[ n ].mesh == (Int32) m && !isFurtherLevel[ n ] )
                nodes.push_back( (UInt32) n );
        TBoolVector isFoliage;
        if ( nodes.empty() || !CFoliageClusterBuilder::FindFoliage( scene, scene.meshes[ m ], settings.minRadius, isFoliage ) )
            continue;

        // the level shows the tree as the source has it
        const CORE::CString name = scene.meshes[ m ].name.IsNULLOrEmpty() ? CORE::CString( "mesh" + CORE::UInt32ToString( (UInt32) m ) ) : scene.meshes[ m ].name;
        const CORE::CString fileName = "foliage" + CORE::UInt32ToString( (UInt32) m );
        CFoliageClusterBuilder::CResult result;
        CORE::CString problem;
        if ( !CFoliageClusterBuilder::Build( scene, scene.meshes[ m ], isFoliage, settings, result, report, problem ) )
        {
            report.AddSkipped( TypeName, name, "the tree gets no level of cluster cards: " + problem );
            continue;
        }
        const Int32 colour = SavePicture( scene, result.colour, folder, fileName + "_colour", assetName + "_" + fileName + "_colour", TEXTUREUSAGE_COLOUR, report );
        const Int32 normal = SavePicture( scene, result.normal, folder, fileName + "_normal", assetName + "_" + fileName + "_normal", TEXTUREUSAGE_NORMAL, report );
        // leaves without a reflection need one roughness
        const Int32 surface = settings.isMatte ? -1 : SavePicture( scene, result.surface, folder, fileName + "_surface", assetName + "_" + fileName + "_surface", TEXTUREUSAGE_MASK, report );
        if ( colour < 0 || normal < 0 || ( surface < 0 && !settings.isMatte ) )
            continue;

        UInt32 unseenCards = 0;
        const UInt32 fullTriangles = scene.meshes[ m ].GetTriangleCount();
        if ( settings.removesUnseen )
        {
            GUCEF::vector< TBoolVector > unseen;
            unseenCards = CFoliageClusterBuilder::FindUnseen( scene, scene.meshes[ m ], isFoliage, LowestLight, unseen, report );
            if ( unseenCards > 0 )
                RemoveUnseen( scene.meshes[ m ], unseen );
        }

        CAssetMaterial material;
        material.name = assetName + "_" + fileName;
        material.baseColorTexture = CAssetTextureReference( colour, 0 );
        material.normalTexture = CAssetTextureReference( normal, 0 );
        if ( surface >= 0 )
            material.metallicRoughnessTexture = CAssetTextureReference( surface, 0 );
        material.metallicFactor = 1.0f;
        material.roughnessFactor = 1.0f;
        material.alphaMode = ALPHAMODE_MASK;
        material.alphaCutoff = CFoliageClusterBuilder::AlphaCutoff;
        if ( settings.isMatte )
        {
            material.metallicFactor = 0.0f;
            material.roughnessFactor = GetMeanRoughness( *result.surface, *result.colour );
            TakeShineOff( material );
            for ( size_t s=0; s<scene.meshes[ m ].subMeshes.size(); ++s )
            {
                const Int32 leaf = scene.meshes[ m ].subMeshes[ s ].materialIndex;
                if ( isFoliage[ s ] && leaf >= 0 && (size_t) leaf < scene.materials.size() )
                    TakeShineOff( scene.materials[ (size_t) leaf ] );
            }
        }
        result.mesh.name = name + "_clusters";
        result.mesh.subMeshes[ 0 ].materialIndex = (Int32) scene.materials.size();
        scene.materials.push_back( material );
        const Int32 levelMesh = (Int32) scene.meshes.size();
        scene.meshes.push_back( result.mesh );

        for ( size_t i=0; i<nodes.size(); ++i )
        {
            const size_t g = GetGroup( scene, nodes[ i ] );
            const UInt32 left = scene.lodGroups[ g ].GetSourceLevelCount() - 1;
            for ( size_t l=1; l<scene.lodGroups[ g ].levels.size(); ++l )
                if ( scene.lodGroups[ g ].levels[ l ].node < scene.nodes.size() && scene.lodGroups[ g ].levels[ l ].node != nodes[ i ] )
                {
                    scene.nodes[ scene.lodGroups[ g ].levels[ l ].node ].mesh = -1;
                    scene.nodes[ scene.lodGroups[ g ].levels[ l ].node ].lodGroup = -1;
                }
            if ( left > 0 )
                report.AddInfo( TypeName, name, "the cluster cards replace " + CORE::UInt32ToString( left ) + " further level(s) of detail" );
            CAssetNode node;
            node.name = scene.nodes[ nodes[ i ] ].name + "_clusters";
            node.transform = scene.nodes[ nodes[ i ] ].transform;
            node.parent = scene.nodes[ nodes[ i ] ].parent;
            node.mesh = levelMesh;
            const UInt32 index = (UInt32) scene.nodes.size();
            scene.nodes.push_back( node );
            if ( node.parent >= 0 && (size_t) node.parent < scene.nodes.size() )
                scene.nodes[ (size_t) node.parent ].children.push_back( index );
            else
                scene.rootNodes.push_back( index );
            CAssetLodGroup& group = scene.lodGroups[ g ];
            group.levels.resize( 1 );
            group.generated.clear();
            group.autoScreenSize = false;
            group.nanite = false;
            group.AddLevel( index, settings.screenRelativeHeight );
        }
        ++made;

        const UInt32 levelTriangles = result.mesh.GetTriangleCount();
        CORE::CString text = CORE::UInt32ToString( result.sourceTriangles ) + " triangles are " + CORE::UInt32ToString( levelTriangles ) + " in a level of " + CORE::UInt32ToString( result.planes ) + " cluster cards, with textures of " +
                             CORE::UInt32ToString( result.colour->GetWidthInPixels() ) + " pixels and " + CORE::FloatToString( result.texelsPerUnit ) + " texels per unit of length";
        if ( unseenCards > 0 )
            text += "; the first level loses " + CORE::UInt32ToString( unseenCards ) + " cards that are never seen, " + CORE::UInt32ToString( fullTriangles - scene.meshes[ m ].GetTriangleCount() ) + " triangles";
        report.AddInfo( TypeName, name, text );

        // the sidecar tells it too: a conversion that is taken from the cache has no report of its steps
        CORE::CDataNode* list = scene.extras.FindChild( ExtrasName );
        if ( GUCEF_NULL == list )
            list = scene.extras.AddChild( ExtrasName, GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode entry( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry.SetAttribute( "mesh", name );
        entry.SetAttribute( "sourceTriangles", result.sourceTriangles );
        entry.SetAttribute( "firstLevelTriangles", scene.meshes[ m ].GetTriangleCount() );
        entry.SetAttribute( "unseenCards", unseenCards );
        entry.SetAttribute( "clusterTriangles", levelTriangles );
        entry.SetAttribute( "clusterCards", result.planes );
        entry.SetAttribute( "clusters", result.clusters );
        entry.SetAttribute( "textureSize", result.colour->GetWidthInPixels() );
        entry.SetAttribute( "texelsPerUnit", result.texelsPerUnit );
        list->AddChild( entry );
    }
    if ( made > 0 )
    {
        scene.RemoveUnusedMaterials();
        scene.RemoveUnusedTextures();
    }
    return made;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
