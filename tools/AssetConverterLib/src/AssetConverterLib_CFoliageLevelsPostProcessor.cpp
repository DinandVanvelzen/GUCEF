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
    made.m_name = name;
    made.m_sources.push_back( path );
    made.m_usage = usage;
    made.m_wrapS = IMAGE::WRAPMODE_CLAMP;
    made.m_wrapT = IMAGE::WRAPMODE_CLAMP;
    made.m_maxSize = std::max( picture->GetWidthInPixels(), picture->GetHeightInPixels() );
    scene.m_textures.push_back( made );
    return (Int32) scene.m_textures.size() - 1;
}

/*-------------------------------------------------------------------------*/

/** The LOD group whose first level is the node, or a new one; the index of the group */
size_t
GetGroup( CAssetScene& scene, UInt32 node )
{GUCEF_TRACE;

    for ( size_t g=0; g<scene.m_lodGroups.size(); ++g )
        if ( !scene.m_lodGroups[ g ].m_levels.empty() && scene.m_lodGroups[ g ].m_levels[ 0 ].node == node )
            return g;
    scene.m_nodes[ node ].lodGroup = (Int32) scene.m_lodGroups.size();
    scene.m_lodGroups.push_back( CAssetLodGroup() );
    scene.m_lodGroups.back().m_name = scene.m_nodes[ node ].name;
    scene.m_lodGroups.back().AddLevel( node, -1.0f );
    return scene.m_lodGroups.size() - 1;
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
    CORE::CDataNode* extension = material.m_extensions.FindChild( name );
    if ( GUCEF_NULL == extension )
        extension = material.m_extensions.AddChild( name, GUCEF_DATATYPE_OBJECT );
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
    if ( !levels.m_enabled )
        return false;
    TBoolVector isFoliage;
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
        if ( CFoliageClusterBuilder::FindFoliage( scene, scene.m_meshes[ m ], levels.m_minRadius, isFoliage ) )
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
    if ( !levels.m_enabled )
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

    GUCEF::vector< bool > isFurtherLevel( scene.m_nodes.size(), false );
    for ( size_t g=0; g<scene.m_lodGroups.size(); ++g )
        for ( size_t l=1; l<scene.m_lodGroups[ g ].m_levels.size(); ++l )
            if ( scene.m_lodGroups[ g ].m_levels[ l ].node < isFurtherLevel.size() && scene.m_lodGroups[ g ].m_levels[ l ].node != scene.m_lodGroups[ g ].m_levels[ 0 ].node )
                isFurtherLevel[ scene.m_lodGroups[ g ].m_levels[ l ].node ] = true;

    UInt32 made = 0;
    const size_t nodeCount = scene.m_nodes.size(), meshCount = scene.m_meshes.size();
    for ( size_t m=0; m<meshCount; ++m )
    {
        CAssetNode::TUInt32Vector nodes;
        for ( size_t n=0; n<nodeCount; ++n )
            if ( scene.m_nodes[ n ].mesh == (Int32) m && !isFurtherLevel[ n ] )
                nodes.push_back( (UInt32) n );
        TBoolVector isFoliage;
        if ( nodes.empty() || !CFoliageClusterBuilder::FindFoliage( scene, scene.m_meshes[ m ], settings.m_minRadius, isFoliage ) )
            continue;

        // the level shows the tree as the source has it
        const CORE::CString name = scene.m_meshes[ m ].name.IsNULLOrEmpty() ? CORE::CString( "mesh" + CORE::UInt32ToString( (UInt32) m ) ) : scene.m_meshes[ m ].name;
        const CORE::CString fileName = "foliage" + CORE::UInt32ToString( (UInt32) m );
        CFoliageClusterBuilder::CResult result;
        CORE::CString problem;
        if ( !CFoliageClusterBuilder::Build( scene, scene.m_meshes[ m ], isFoliage, settings, result, report, problem ) )
        {
            report.AddSkipped( TypeName, name, "the tree gets no level of cluster cards: " + problem );
            continue;
        }
        const Int32 colour = SavePicture( scene, result.colour, folder, fileName + "_colour", assetName + "_" + fileName + "_colour", TEXTUREUSAGE_COLOUR, report );
        const Int32 normal = SavePicture( scene, result.normal, folder, fileName + "_normal", assetName + "_" + fileName + "_normal", TEXTUREUSAGE_NORMAL, report );
        // leaves without a reflection need one roughness
        const Int32 surface = settings.m_isMatte ? -1 : SavePicture( scene, result.surface, folder, fileName + "_surface", assetName + "_" + fileName + "_surface", TEXTUREUSAGE_MASK, report );
        if ( colour < 0 || normal < 0 || ( surface < 0 && !settings.m_isMatte ) )
            continue;

        UInt32 unseenCards = 0;
        const UInt32 fullTriangles = scene.m_meshes[ m ].GetTriangleCount();
        if ( settings.m_removesUnseen )
        {
            GUCEF::vector< TBoolVector > unseen;
            unseenCards = CFoliageClusterBuilder::FindUnseen( scene, scene.m_meshes[ m ], isFoliage, LowestLight, unseen, report );
            if ( unseenCards > 0 )
                RemoveUnseen( scene.m_meshes[ m ], unseen );
        }

        CAssetMaterial material;
        material.m_name = assetName + "_" + fileName;
        material.m_baseColorTexture = CAssetTextureReference( colour, 0 );
        material.m_normalTexture = CAssetTextureReference( normal, 0 );
        if ( surface >= 0 )
            material.m_metallicRoughnessTexture = CAssetTextureReference( surface, 0 );
        material.m_metallicFactor = 1.0f;
        material.m_roughnessFactor = 1.0f;
        material.m_alphaMode = ALPHAMODE_MASK;
        material.m_alphaCutoff = CFoliageClusterBuilder::AlphaCutoff;
        if ( settings.m_isMatte )
        {
            material.m_metallicFactor = 0.0f;
            material.m_roughnessFactor = GetMeanRoughness( *result.surface, *result.colour );
            TakeShineOff( material );
            for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
            {
                const Int32 leaf = scene.m_meshes[ m ].subMeshes[ s ].m_materialIndex;
                if ( isFoliage[ s ] && leaf >= 0 && (size_t) leaf < scene.m_materials.size() )
                    TakeShineOff( scene.m_materials[ (size_t) leaf ] );
            }
        }
        result.mesh.name = name + "_clusters";
        result.mesh.subMeshes[ 0 ].m_materialIndex = (Int32) scene.m_materials.size();
        scene.m_materials.push_back( material );
        const Int32 levelMesh = (Int32) scene.m_meshes.size();
        scene.m_meshes.push_back( result.mesh );

        for ( size_t i=0; i<nodes.size(); ++i )
        {
            const size_t g = GetGroup( scene, nodes[ i ] );
            const UInt32 left = scene.m_lodGroups[ g ].GetSourceLevelCount() - 1;
            for ( size_t l=1; l<scene.m_lodGroups[ g ].m_levels.size(); ++l )
                if ( scene.m_lodGroups[ g ].m_levels[ l ].node < scene.m_nodes.size() && scene.m_lodGroups[ g ].m_levels[ l ].node != nodes[ i ] )
                {
                    scene.m_nodes[ scene.m_lodGroups[ g ].m_levels[ l ].node ].mesh = -1;
                    scene.m_nodes[ scene.m_lodGroups[ g ].m_levels[ l ].node ].lodGroup = -1;
                }
            if ( left > 0 )
                report.AddInfo( TypeName, name, "the cluster cards replace " + CORE::UInt32ToString( left ) + " further level(s) of detail" );
            CAssetNode node;
            node.name = scene.m_nodes[ nodes[ i ] ].name + "_clusters";
            node.transform = scene.m_nodes[ nodes[ i ] ].transform;
            node.parent = scene.m_nodes[ nodes[ i ] ].parent;
            node.mesh = levelMesh;
            const UInt32 index = (UInt32) scene.m_nodes.size();
            scene.m_nodes.push_back( node );
            if ( node.parent >= 0 && (size_t) node.parent < scene.m_nodes.size() )
                scene.m_nodes[ (size_t) node.parent ].children.push_back( index );
            else
                scene.m_rootNodes.push_back( index );
            CAssetLodGroup& group = scene.m_lodGroups[ g ];
            group.m_levels.resize( 1 );
            group.m_generated.clear();
            group.m_autoScreenSize = false;
            group.m_nanite = false;
            group.AddLevel( index, settings.m_screenRelativeHeight );
        }
        ++made;

        const UInt32 levelTriangles = result.mesh.GetTriangleCount();
        CORE::CString text = CORE::UInt32ToString( result.sourceTriangles ) + " triangles are " + CORE::UInt32ToString( levelTriangles ) + " in a level of " + CORE::UInt32ToString( result.planes ) + " cluster cards, with textures of " +
                             CORE::UInt32ToString( result.colour->GetWidthInPixels() ) + " pixels and " + CORE::FloatToString( result.texelsPerUnit ) + " texels per unit of length";
        if ( unseenCards > 0 )
            text += "; the first level loses " + CORE::UInt32ToString( unseenCards ) + " cards that are never seen, " + CORE::UInt32ToString( fullTriangles - scene.m_meshes[ m ].GetTriangleCount() ) + " triangles";
        report.AddInfo( TypeName, name, text );

        // the sidecar tells it too: a conversion that is taken from the cache has no report of its steps
        CORE::CDataNode* list = scene.m_extras.FindChild( ExtrasName );
        if ( GUCEF_NULL == list )
            list = scene.m_extras.AddChild( ExtrasName, GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode entry( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry.SetAttribute( "mesh", name );
        entry.SetAttribute( "sourceTriangles", result.sourceTriangles );
        entry.SetAttribute( "firstLevelTriangles", scene.m_meshes[ m ].GetTriangleCount() );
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
