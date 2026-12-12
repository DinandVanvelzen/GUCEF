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

#include "assetcookerOGRE_CTextureCooker.h"
#include <OgreMeshManager.h>
#include <OgreSkeletonManager.h>
#include <OgreMaterialManager.h>

#include "assetcookerOGRE_CAssetCook.h"
#include "assetcookerOGRE_COutputNames.h"
#include "assetcookerOGRE_CMaterialNameRegistry.h"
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
const UInt32 COgreCooker::Version = 7;     /**< 3: the masks of the vertices as the second colour (VES_SPECULAR); 4: hidden face sets (named submeshes, material variants); 5: the handedness (w) of generated tangents for +Y normal maps, keys on the arc of wide joint turns and along cubic splines; 6: files named by their path below the root of the resource group (no pack id), script names made from the path of their definition; 7: the linear factors of lit materials as the pass colours of the metal_roughness stage read them */

static const char* const IntermediateImporter = "gltf";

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
        report.AddError( TargetName, scene.name, "an in-memory build needs a name" );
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
    for ( size_t m=0; m<scene.materials.size(); ++m )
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
    GUCEF::vector< Ogre::SkeletonPtr > skeletons( scene.skins.size() );
    for ( size_t s=0; s<scene.skins.size(); ++s )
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
    for ( size_t n=0; n<scene.nodes.size(); ++n )
    {
        const ASSETCONVERTER::CAssetNode& node = scene.nodes[ n ];
        if ( node.mesh < 0 || (size_t) node.mesh >= scene.meshes.size() )
            continue;
        bool skinnedMesh = false;
        for ( size_t s=0; s<scene.meshes[ node.mesh ].subMeshes.size(); ++s )
            skinnedMesh = skinnedMesh || scene.meshes[ node.mesh ].subMeshes[ s ].IsSkinned();
        const Int32 skin = ( skinnedMesh && node.skin >= 0 && (size_t) node.skin < scene.skins.size() && skeletons[ node.skin ] ) ? node.skin : -1;
        if ( !done.insert( std::pair< Int32, Int32 >( node.mesh, skin ) ).second )
            continue;
        CORE::CString::StringVector users;
        CMeshCooker::TUInt32Vector animatedNodes;
        for ( size_t u=0; u<scene.nodes.size(); ++u )
            if ( scene.nodes[ u ].mesh == node.mesh )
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

/**
 *  An effect definition (.gupvfx) or a socket set (.sockets.json) is cooked as it is: the file goes to the folder of its asset in
 *  the output. The id of an effect is a script name of the pack ("material-names.json"), so that the store finds an id that
 *  two packs define. 'file' is the file of the intermediate of the asset that has the kind.
 */
static bool
CookPassThroughFile( const ASSETCONVERTER::CCookSettings& settings         ,
                     const ASSETCONVERTER::CCookSettings::SAsset& asset    ,
                     ASSETCONVERTER::EAssetKind kind                       ,
                     const CORE::CString& file                             ,
                     const CORE::CString& outFolder                        ,
                     CMaterialNameRegistry& materialNames                  ,
                     ASSETCONVERTER::CConversionReport& report             )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CDynamicBuffer bytes;
    if ( !vfs.LoadFile( bytes, file ) )
    {
        report.AddError( "assetcookerOGRE", file, "the file cannot be read" );
        return false;
    }

    // the stem of a socket set is the name before its compound extension: fx/hero.sockets.json goes to fx/hero/hero.sockets.json
    const bool isEffect = ASSETCONVERTER::ASSETKIND_EFFECT == kind;
    CORE::CString namePath = asset.assetPath;
    if ( !isEffect && namePath.Lowercase().EndsWith( ".sockets.json" ) )
        namePath = namePath.SubstrFromRange( 0, namePath.Length() - 13 ) + ".json";
    COutputNames names( settings.resourcePath, settings.variantFolder, namePath, &materialNames );
    const CORE::CString name = names.MakeFileName( names.GetAssetStem(), isEffect ? "gupvfx" : "sockets.json", "asset" );
    const CORE::CString outPath = ASSETCONVERTER::CVfsPaths::Join( outFolder, COutputNames::ToOutputPath( name, settings.resourcePath ) );
    vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( outPath ) );
    if ( !vfs.StoreAsFile( outPath, bytes, 0, true ) )
    {
        report.AddError( "assetcookerOGRE", outPath, "the file cannot be written" );
        return false;
    }
    report.AddOutputFile( outPath, CORE::CString::StringVector(), settings.profile.name );

    if ( isEffect )
    {
        CORE::CDataNode document;
        const CORE::CString id = ASSETCONVERTER::CCanonicalJson::Load( file, document ) ? document.GetAttributeValueOrChildValueByName( "id" ).AsString( CORE::CString::Empty, true ) : CORE::CString::Empty;
        if ( id.IsNULLOrEmpty() )
            report.AddWarning( "assetcookerOGRE", file, "the effect has no id: it is not in the script names of the pack" );
        else if ( id != materialNames.Claim( id, asset.assetPath + "#effect" ) )
            report.AddWarning( "assetcookerOGRE", file, "the effect id " + id + " is defined by another asset of the pack as well" );
    }
    return true;
}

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
        report.AddError( TargetName, settings.profile.name, problem );
        return false;
    }

    ASSETCONVERTER::TAssetImporterPtr importer;
    if ( !ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( IntermediateImporter, importer ) )
    {
        report.SelectAsset( CORE::CString::Empty );
        report.AddError( TargetName, settings.profile.name, "the glTF importer that reads the intermediate is not registered (is assetpluginGLTF loaded?)" );
        return false;
    }

    // the intermediate as a pack of its own, which is what the importer reads from
    ASSETCONVERTER::CAssetPackManifest manifest;
    manifest.id = settings.packId;
    manifest.source = "/" + ASSETCONVERTER::CVfsPaths::Normalize( intermediateDir );
    manifest.intermediate = manifest.source;
    ASSETCONVERTER::CAssetPackContext context;
    if ( !context.Open( manifest ) )
    {
        report.SelectAsset( CORE::CString::Empty );
        report.AddError( TargetName, intermediateDir, "the intermediate folder cannot be read" );
        return false;
    }

    // the files name each other by their paths below the root of the resource group that loads them, which start with the
    // resource path; the output folder is where that path ends (or a staging folder that is put there later)
    const CORE::CString outFolder = ASSETCONVERTER::CVfsPaths::Normalize( outDir );
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( outDir );
    CTextureCooker textures( outFolder, settings.resourcePath, intermediateDir, settings.sourceRoot, settings.profile );

    // the script names of the pack: those of earlier cooks stay taken
    const CORE::CString registryPath = ASSETCONVERTER::CVfsPaths::Join( outFolder, CMaterialNameRegistry::FileName );
    CMaterialNameRegistry materialNames;
    if ( !materialNames.Load( registryPath ) )
        report.AddWarning( TargetName, registryPath, "the script names of earlier cooks cannot be read: names of this cook are only unique among its own assets" );
    UInt32 cooked = 0;
    for ( size_t a=0; a<settings.assets.size(); ++a )
    {
        const ASSETCONVERTER::CCookSettings::SAsset& asset = settings.assets[ a ];
        report.SelectAsset( asset.assetPath );

        CORE::CString gltfPath;
        for ( size_t f=0; f<asset.files.size() && gltfPath.IsNULLOrEmpty(); ++f )
        {
            const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( asset.files[ f ] );
            if ( "gltf" == extension || "glb" == extension )
                gltfPath = asset.files[ f ];
        }
        if ( gltfPath.IsNULLOrEmpty() )
        {
            // an effect definition or a socket set has no model to cook: its file is copied as it is
            const ASSETCONVERTER::CAssetKindRegistry& kinds = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().GetKinds();
            CORE::CString passThrough;
            ASSETCONVERTER::EAssetKind passKind = ASSETCONVERTER::ASSETKIND_OTHER;
            for ( size_t f=0; f<asset.files.size() && passThrough.IsNULLOrEmpty(); ++f )
            {
                const ASSETCONVERTER::EAssetKind kind = kinds.GetKindOfPath( asset.files[ f ] );
                if ( ASSETCONVERTER::ASSETKIND_EFFECT == kind || ASSETCONVERTER::ASSETKIND_SOCKETS == kind )
                {
                    passThrough = asset.files[ f ];
                    passKind = kind;
                }
            }
            if ( !passThrough.IsNULLOrEmpty() )
            {
                if ( CookPassThroughFile( settings, asset, passKind, passThrough, outFolder, materialNames, report ) )
                    ++cooked;
                continue;
            }
            report.AddError( TargetName, asset.assetPath, "the asset has no glTF in its intermediate" );
            continue;
        }

        // the intermediate back into the model; what the reader finds is only of interest when it is an error
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport readReport;
        readReport.SelectAsset( asset.assetPath );
        const bool read = importer->Import( gltfPath, context, scene, readReport );
        const ASSETCONVERTER::CConversionReportEntry* readEntry = readReport.FindEntry( asset.assetPath );
        if ( GUCEF_NULL != readEntry )
            for ( size_t i=0; i<readEntry->items.size(); ++i )
                if ( ASSETCONVERTER::REPORTITEM_ERROR == readEntry->items[ i ].kind )
                    report.AddError( readEntry->items[ i ].source, readEntry->items[ i ].subject, readEntry->items[ i ].message );
        if ( !read )
        {
            report.AddError( TargetName, gltfPath, "the intermediate cannot be read back" );
            continue;
        }

        // a mesh without normals would be drawn without light: those of its faces, as glTF has it. Only the cooked files get
        // them, the intermediate and the meshes built in memory keep the vertices of the source
        for ( size_t m=0; m<scene.meshes.size(); ++m )
        {
            bool generated = false;
            for ( size_t s=0; s<scene.meshes[ m ].subMeshes.size(); ++s )
            {
                if ( scene.meshes[ m ].subMeshes[ s ].HasNormals() )
                    continue;
                scene.meshes[ m ].subMeshes[ s ].GenerateFlatNormals();
                generated = true;
            }
            if ( generated )
                report.AddInfo( TargetName, scene.meshes[ m ].name, "no normals in the source: the cooked mesh has those of its faces" );
        }

        // the authored clips of the asset become animations of its skeletons, by the names the runtime files give the bones
        ASSETCONVERTER::CAuthoredClips::TBoneNameMap boneNames;
        for ( size_t s=0; s<scene.skins.size(); ++s )
        {
            CORE::CString::StringVector names;
            CSkeletonCooker::GetBoneNames( scene, (UInt32) s, names );
            for ( size_t j=0; j<names.size(); ++j )
                boneNames[ names[ j ] ] = scene.skins[ s ].joints[ j ];
        }
        ASSETCONVERTER::CAuthoredClips::AddToScene( scene, intermediateDir, asset.assetPath, &boneNames, report );

        CORE::CDataNode sidecar;
        if ( !asset.sidecarFile.IsNULLOrEmpty() && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( asset.sidecarFile ) )
            ASSETCONVERTER::CCanonicalJson::Load( asset.sidecarFile, sidecar );

        CAssetCook cook( settings, asset, outFolder, textures, &materialNames, report );
        if ( cook.Cook( scene, sidecar ) )
            ++cooked;
    }
    if ( !materialNames.Save( registryPath ) )
    {
        report.SelectAsset( CORE::CString::Empty );
        report.AddError( TargetName, registryPath, "the script names of the pack cannot be written" );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "assetcookerOGRE: Profile " << settings.profile.name << " of pack " << settings.packId << ": " << cooked << " of " <<
               (UInt32) settings.assets.size() << " assets cooked, " << textures.GetWrittenCount() << " textures written" );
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
