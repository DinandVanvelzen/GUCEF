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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKSETTINGS_H
#include "AssetConverterLib_CCookSettings.h"
#define ASSETCONVERTERLIB_CCOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CCOOKSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURESIZERULE_H
#include "AssetConverterLib_CTextureSizeRule.h"
#define ASSETCONVERTERLIB_CTEXTURESIZERULE_H
#endif /* ASSETCONVERTERLIB_CTEXTURESIZERULE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CAUTHOREDCLIPS_H
#include "AssetConverterLib_CAuthoredClips.h"
#define ASSETCONVERTERLIB_CAUTHOREDCLIPS_H
#endif /* ASSETCONVERTERLIB_CAUTHOREDCLIPS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

#include <OgreMeshManager.h>
#include <OgreSkeletonManager.h>
#include <OgreMaterialManager.h>

#include "assetcookerOGRE_CAssetCook.h"

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CASSETLODPLAN_H
#include "assetcookerOGRECOMMON_CAssetLodPlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CASSETLODPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CASSETLODPLAN_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CINTERMEDIATEREADER_H
#include "assetcookerOGRECOMMON_CIntermediateReader.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CINTERMEDIATEREADER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CINTERMEDIATEREADER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPASSTHROUGHCOOK_H
#include "assetcookerOGRECOMMON_CPassThroughCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPASSTHROUGHCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPASSTHROUGHCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H
#include "assetcookerOGRECOMMON_CMaterialNameRegistry.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H
#include "assetcookerOGRECOMMON_CSkeletonPlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H ? */

#include "assetcookerOGRE_CMeshCooker.h"
#include "assetcookerOGRE_CSkeletonCooker.h"
#include "assetcookerOGRE_COgreCookEnvironment.h"
#include "assetcookerOGRE_COgreCooker.h"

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

const CORE::CString COgreCooker::TargetName = "ogre";
const CORE::CString COgreCooker::CookedAreaName = "gucef-ogre3d";
const UInt32 COgreCooker::Version = 25;    /**< 3: the masks of the vertices as the second colour (VES_SPECULAR); 4: hidden face sets (named submeshes, material variants); 5: the handedness (w) of generated tangents for +Y normal maps, keys on the arc of wide joint turns and along cubic splines; 6: files named by their path below the root of the resource group (no pack id), script names made from the path of their definition; 7: the linear factors of lit materials as the pass colours of the metal_roughness stage read them; 8: the rotation of a sheared matrix, and of one that scales an axis to nothing; 9: material variants that ask for the skinning by the GPU, the bone limit and influences of the profile, full normals in the poses; 10: block compressed textures with their mipmaps; 11: welded, ordered and packed vertices, texture names by content, the whole animation of sprite sheets; 12: texture transforms, factors and strengths of all materials, alpha to coverage, tangents by the rules of MikkTSpace, keys within the tolerance of the profile, instance batches of static objects, generated levels that save enough, compressed impostor atlases with mipmaps, compressed slices of terrain layers, light in R11G11B10F, unlit colours encoded for the target, the material tier basic, generated levels without those in front of the minimum level; 13: vertex colours that belong to the base colour in material variants, masked materials with shadow casters of their own, particle materials that work with linear colours; 14: the look names the ground sphere of the atmosphere; 15: light in BC6H, cubes of floating point faces in one file; 16: the factor of an unlit surface as a value of its pass, tracks of material factors, the body of an impostor; 17: the texture coordinates of the generated levels; 18: generated levels of the simplifier; 19: heights for authored levels that state none; 20: the relief of a normal map in the roughness of its material, masks without ringing, pixel error and weights of the generated levels, impostors read textures with operations, of 16 bits and normal maps of two channels; 21: the generated levels of assets whose root has the name of the node of the mesh; 22: generated levels that keep their shape, cards of foliage with fewer triangles; 23: generated levels chosen by the area that is missing; 24: impostors for trees without being asked, lit by the metal_roughness stage, back faces of two sided materials lit from their own side, plain materials for matte leaves, trees in instance batches, heights of levels that are meshes of their own by the size of the mesh; 25: the state gucef_two_sided for the back faces of two sided materials */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreCooker::COgreCooker( void )
    : ASSETCONVERTER::CIAssetCooker()
    , m_environment()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreCooker::~COgreCooker()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

CORE::CString COgreCooker::GetTargetName( void ) const { return TargetName; }
UInt32 COgreCooker::GetVersion( void ) const { return Version; }
UInt32 COgreCooker::GetMaxBonesPerSubMesh( void ) const { return 0; }

/*-------------------------------------------------------------------------*/

void
COgreCooker::Release( void )
{GUCEF_TRACE;

    m_environment.Release();
}

/*-------------------------------------------------------------------------*/

bool
COgreCooker::BuildInMemory( const ASSETCONVERTER::CAssetScene& scene    ,
                            const CORE::CDataNode& options              ,
                            CORE::CDataNode& built                      ,
                            ASSETCONVERTER::CConversionReport& report   )
{GUCEF_TRACE;

    built.Clear();
    built.SetName( "built" );
    const CORE::CString prefix = options.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
    if ( prefix.IsNULLOrEmpty() )
    {
        report.AddError( TargetName, scene.m_name, "an in-memory build needs a name" );
        return false;
    }
    CORE::CString problem;
    if ( !m_environment.Prepare( problem ) )
    {
        report.AddError( TargetName, prefix, problem );
        return false;
    }
    built.SetAttribute( "resourceGroup", COgreCookEnvironment::ResourceGroupName );

    // the materials as the options name them: what a mesh of the cook would use, by index of the material of the scene
    CORE::CString::StringVector materialNames;
    const CORE::CDataNode* materials = options.FindChild( "materials" );
    const CORE::CDataNode* named = GUCEF_NULL != materials ? materials->GetFirstChild() : GUCEF_NULL;
    for ( size_t m=0; m<scene.m_materials.size(); ++m )
    {
        CORE::CString name;
        if ( GUCEF_NULL != named )
        {
            name = named->GetValue().AsString( CORE::CString::Empty, true );
            named = named->GetNext();
        }
        if ( name.IsNULLOrEmpty() )
            name = prefix + "/material" + CORE::UInt32ToString( (UInt32) m );
        materialNames.push_back( name );
    }
    CORE::CString defaultMaterial = options.GetAttributeValueOrChildValueByName( "defaultMaterial" ).AsString( CORE::CString::Empty, true );
    if ( defaultMaterial.IsNULLOrEmpty() )
        defaultMaterial = prefix + "/default";

    bool ok = true;
    GUCEF::vector< Ogre::SkeletonPtr > skeletons( scene.m_skins.size() );
    for ( size_t s=0; s<scene.m_skins.size(); ++s )
    {
        CSkeletonCooker cooker( scene, report );
        const CORE::CString name = prefix + "/skeleton" + CORE::UInt32ToString( (UInt32) s );
        if ( !cooker.Build( (UInt32) s, name ) )
        {
            ok = false;
            continue;
        }
        skeletons[ s ] = cooker.GetSkeleton();
        cooker.Keep();
        CORE::CDataNode* entry = built.AddChild( "skeleton" );
        entry->SetAttribute( "name", name );
        entry->SetAttribute( "skin", CORE::UInt32ToString( (UInt32) s ) );
    }

    // a mesh per mesh and skin that a node shows, as the cook makes them
    GUCEF::set< std::pair< Int32, Int32 > > done;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        const ASSETCONVERTER::CAssetNode& node = scene.m_nodes[ n ];
        if ( node.mesh < 0 || (size_t) node.mesh >= scene.m_meshes.size() )
            continue;
        bool skinnedMesh = false;
        for ( size_t s=0; s<scene.m_meshes[ node.mesh ].subMeshes.size(); ++s )
            skinnedMesh = skinnedMesh || scene.m_meshes[ node.mesh ].subMeshes[ s ].IsSkinned();
        const Int32 skin = ( skinnedMesh && node.skin >= 0 && (size_t) node.skin < scene.m_skins.size() && skeletons[ node.skin ] ) ? node.skin : -1;
        if ( !done.insert( std::pair< Int32, Int32 >( node.mesh, skin ) ).second )
            continue;
        CORE::CString::StringVector users;
        CMeshCooker::TUInt32Vector animatedNodes;
        for ( size_t u=0; u<scene.m_nodes.size(); ++u )
            if ( scene.m_nodes[ u ].mesh == node.mesh )
                animatedNodes.push_back( (UInt32) u );
        const CORE::CString name = prefix + "/mesh" + CORE::Int32ToString( node.mesh ) + ( skin >= 0 ? "_skin" + CORE::Int32ToString( skin ) : CORE::CString::Empty );
        CMeshCooker cooker( scene, report );
        const Ogre::SkeletonPtr skeleton = skin >= 0 ? skeletons[ skin ] : Ogre::SkeletonPtr();
        if ( !cooker.Build( (UInt32) node.mesh, name, materialNames, defaultMaterial, skin, skeleton, animatedNodes ) )
        {
            ok = false;
            continue;
        }
        CORE::CString::StringVector made;
        cooker.GetMadeMaterials( made );
        cooker.Keep();
        CORE::CDataNode* entry = built.AddChild( "mesh" );
        entry->SetAttribute( "name", name );
        entry->SetAttribute( "mesh", CORE::Int32ToString( node.mesh ) );
        entry->SetAttribute( "skin", CORE::Int32ToString( skin ) );
        entry->SetAttribute( "skeleton", skin >= 0 ? prefix + "/skeleton" + CORE::Int32ToString( skin ) : CORE::CString::Empty );
        entry->SetAttribute( "meshApi", "v1" );
        for ( size_t m=0; m<made.size(); ++m )
            built.AddChild( "material" )->SetValue( made[ m ] );
    }
    return ok && GUCEF_NULL != built.FindChild( "mesh" );
}

/*-------------------------------------------------------------------------*/

void
COgreCooker::ReleaseInMemory( const CORE::CDataNode& built )
{GUCEF_TRACE;

    const Ogre::String group = built.GetAttributeValueOrChildValueByName( "resourceGroup" ).AsString( COgreCookEnvironment::ResourceGroupName, true ).STL_String();
    // the meshes first: they hold on to their skeletons
    for ( UInt32 pass=0; pass<3; ++pass )
    {
        for ( const CORE::CDataNode* child = built.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        {
            const CORE::CDataNode& entry = *child;
            if ( 0 == pass && "mesh" == entry.GetName() && GUCEF_NULL != Ogre::MeshManager::getSingletonPtr() )
            {
                const Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( entry.GetAttributeValue( "name" ).AsString().STL_String(), group );
                if ( mesh )
                    Ogre::MeshManager::getSingleton().remove( mesh );
            }
            else
            if ( 1 == pass && "skeleton" == entry.GetName() && GUCEF_NULL != Ogre::SkeletonManager::getSingletonPtr() )
            {
                const Ogre::SkeletonPtr skeleton = Ogre::SkeletonManager::getSingleton().getByName( entry.GetAttributeValue( "name" ).AsString().STL_String(), group );
                if ( skeleton )
                    Ogre::SkeletonManager::getSingleton().remove( skeleton );
            }
            else
            if ( 2 == pass && "material" == entry.GetName() && GUCEF_NULL != Ogre::MaterialManager::getSingletonPtr() )
            {
                const Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( entry.GetValue().AsString().STL_String(), group );
                if ( material )
                    Ogre::MaterialManager::getSingleton().remove( material );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
COgreCooker::Cook( const CORE::CString& intermediateDir                 ,
                   const CORE::CString& outDir                          ,
                   const ASSETCONVERTER::CCookSettings& settings        ,
                   ASSETCONVERTER::CConversionReport& report            )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !m_environment.Prepare( problem ) )
    {
        report.SelectAsset( CORE::CString::Empty );
        report.AddError( TargetName, settings.m_profile.m_name, problem );
        return false;
    }

    OGRECOMMON::CIntermediateReader reader( TargetName );
    if ( !reader.Open( intermediateDir, settings.m_packId, settings.m_profile.m_name, report ) )
        return false;

    // the files name each other by their paths below the root of the resource group that loads them, which start with the
    // resource path; the output folder is where that path ends (or a staging folder that is put there later)
    const CORE::CString outFolder = ASSETCONVERTER::CVfsPaths::Normalize( outDir );
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( outDir );
    ASSETCONVERTER::CTextureCooker textures( outFolder, settings.m_resourcePath, intermediateDir, settings.m_sourceRoot, settings.m_profile, TargetName );

    // the script names of the pack: those of earlier cooks stay taken
    const CORE::CString registryPath = ASSETCONVERTER::CVfsPaths::Join( outFolder, OGRECOMMON::CMaterialNameRegistry::FileName );
    OGRECOMMON::CMaterialNameRegistry materialNames;
    if ( !materialNames.Load( registryPath ) )
        report.AddWarning( TargetName, registryPath, "the script names of earlier cooks cannot be read: names of this cook are only unique among its own assets" );
    UInt32 cooked = 0;
    for ( size_t a=0; a<settings.m_assets.size(); ++a )
    {
        const ASSETCONVERTER::CCookSettings::SAsset& asset = settings.m_assets[ a ];
        report.SelectAsset( asset.assetPath );

        const CORE::CString gltfPath = OGRECOMMON::CIntermediateReader::FindModelFile( asset );
        if ( gltfPath.IsNULLOrEmpty() )
        {
            // an effect definition or a socket set has no model to cook: its file is copied as it is
            CORE::CString passThrough;
            ASSETCONVERTER::EAssetKind passKind = ASSETCONVERTER::ASSETKIND_OTHER;
            if ( OGRECOMMON::CIntermediateReader::FindPassThroughFile( asset, passThrough, passKind ) )
            {
                if ( OGRECOMMON::CPassThroughCook::Cook( settings, asset, passKind, passThrough, outFolder, materialNames, report, "assetcookerOGRE" ) )
                    ++cooked;
                continue;
            }
            report.AddError( TargetName, asset.assetPath, "the asset has no glTF in its intermediate" );
            continue;
        }

        ASSETCONVERTER::CAssetScene scene;
        if ( !reader.ReadScene( asset.assetPath, gltfPath, scene, report ) )
            continue;

        // a mesh without normals would be drawn without light. Only the cooked files get them, the intermediate and the meshes
        // built in memory keep the vertices of the source
        reader.AddMissingNormals( scene, report );

        // the authored clips of the asset become animations of its skeletons, by the names the runtime files give the bones
        reader.AddAuthoredClips( asset.assetPath, scene, report );
        OGRECOMMON::CAssetLodPlan::BakeLevelTransforms( scene );
        for ( size_t m=0; m<scene.m_materials.size(); ++m )
            scene.m_materials[ m ].SelectTangentFrame( UsesNormalisedTangentFrame() );
        ASSETCONVERTER::CTextureSizeRule::Apply( scene, settings.m_profile, TargetName, asset.assetPath, report );

        CORE::CDataNode sidecar;
        OGRECOMMON::CIntermediateReader::ReadSidecar( asset, sidecar );

        CAssetCook cook( settings, asset, outFolder, textures, &materialNames, report );
        if ( cook.Cook( scene, sidecar ) )
            ++cooked;
    }
    if ( !materialNames.Save( registryPath ) )
    {
        report.SelectAsset( CORE::CString::Empty );
        report.AddError( TargetName, registryPath, "the script names of the pack cannot be written" );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "assetcookerOGRE: Profile " << settings.m_profile.m_name << " of pack " << settings.m_packId << ": " << cooked << " of " <<
               (UInt32) settings.m_assets.size() << " assets cooked, " << textures.GetWrittenCount() << " textures written" );
    return true;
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
