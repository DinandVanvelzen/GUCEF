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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURESIZERULE_H
#include "AssetConverterLib_CTextureSizeRule.h"
#define ASSETCONVERTERLIB_CTEXTURESIZERULE_H
#endif /* ASSETCONVERTERLIB_CTEXTURESIZERULE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKSETTINGS_H
#include "AssetConverterLib_CCookSettings.h"
#define ASSETCONVERTERLIB_CCOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CCOOKSETTINGS_H ? */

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

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H
#include "assetcookerOGRECOMMON_CMaterialNameRegistry.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CASSETCOOK_H
#include "assetcookerOGRENEXT_CAssetCook.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CASSETCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CASSETCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H
#include "assetcookerOGRENEXT_CLayerArrayCook.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALTEXTUREDERIVER_H
#include "assetcookerOGRENEXT_CMaterialTextureDeriver.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALTEXTUREDERIVER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALTEXTUREDERIVER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CINMEMORYBUILDER_H
#include "assetcookerOGRENEXT_CInMemoryBuilder.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CINMEMORYBUILDER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CINMEMORYBUILDER_H ? */

#include "assetcookerOGRENEXT_COgreNextCooker.h"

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

const CORE::CString COgreNextCooker::TargetName = "ogrenext";
const CORE::CString COgreNextCooker::CookedAreaName = "gucef-ogrenext";
const UInt32 COgreNextCooker::Version = 22;    /**< 3: levels of detail, morph targets; 4: block compressed textures with their mipmaps; 5: welded, ordered and packed vertices, occlusion maps, texture names by content, the whole animation of sprite sheets; 6: tangents by the rules of MikkTSpace, keys within the tolerance of the profile, the particle scale of the profile, generated levels that save enough; 7: material graphs, sequences, looks, baked lighting, foliage, instance batch files, virtual texture volumes, decals; 8: vertex colours of the base colour; 9: impostors; 10: the ambient light times pi; 11: the look names the ground sphere of the atmosphere; 12: light in BC6H, cubes of floating point faces in one file; 13: a slice of a decal graph for each node, tracks of material factors, the body of an impostor; 14: the texture coordinates of the generated levels; 15: generated levels of the simplifier; 16: heights for authored levels that state none, maps of one value as the value of the material; 17: the relief of a normal map in the roughness of its material, masks without ringing, pixel error and weights of the generated levels, impostors read textures with operations, of 16 bits and normal maps of two channels, all of the relief in the roughness of the layer arrays; 18: the normal map that is baked for the normalised tangent frame; 19: the generated levels of assets whose root has the name of the node of the mesh, the newest v1 format for meshes with morph targets; 20: generated levels that keep their shape, cards of foliage with fewer triangles; 21: generated levels chosen by the area that is missing; 22: impostors for trees without being asked, the levels of trees as meshes of their own with the level that casts shadows */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextCooker::COgreNextCooker( void )
    : ASSETCONVERTER::CIAssetCooker()
    , m_environment()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextCooker::~COgreNextCooker()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextCooker::GetTargetName( void ) const
{GUCEF_TRACE;

    return TargetName;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextCooker::GetVersion( void ) const
{GUCEF_TRACE;

    return Version;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextCooker::GetMaxBonesPerSubMesh( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCooker::UsesNormalisedTangentFrame( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCooker::SupportsRule( const CORE::CString& ruleName ) const
{GUCEF_TRACE;

    return CLayerArrayCook::SettingName == ruleName;
}

/*-------------------------------------------------------------------------*/

void
COgreNextCooker::Release( void )
{GUCEF_TRACE;

    m_environment.Release();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCooker::BuildInMemory( const ASSETCONVERTER::CAssetScene& scene    ,
                                const CORE::CDataNode& options              ,
                                CORE::CDataNode& built                      ,
                                ASSETCONVERTER::CConversionReport& report   )
{GUCEF_TRACE;

    built.Clear();
    built.SetName( "built" );
    CORE::CString problem;
    if ( !m_environment.Prepare( problem ) )
    {
        report.AddError( TargetName, scene.m_name, problem );
        return false;
    }
    CInMemoryBuilder builder( m_environment, report );
    bool hasLevels = false;
    for ( size_t g=0; g<scene.m_lodGroups.size(); ++g )
        hasLevels = hasLevels || scene.m_lodGroups[ g ].m_levels.size() > 1;
    if ( !hasLevels || !options.GetAttributeValueOrChildValueByName( "levels" ).AsBool( false, true ) )
        return builder.Build( scene, options, built );
    // the levels are in one mesh with the first: in the space of its node
    ASSETCONVERTER::CAssetScene placed( scene );
    OGRECOMMON::CAssetLodPlan::BakeLevelTransforms( placed );
    return builder.Build( placed, options, built );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCooker::ReleaseInMemory( const CORE::CDataNode& built )
{GUCEF_TRACE;

    CInMemoryBuilder::Release( built );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCooker::Cook( const CORE::CString& intermediateDir                 ,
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
    {
        if ( m_environment.IsRootOwned() )
            m_environment.Release();
        return false;
    }

    // the files name each other by their paths below the root of the resource group that loads them, which start with the
    // resource path; the output folder is where that path ends (or a staging folder that is put there later)
    const CORE::CString outFolder = ASSETCONVERTER::CVfsPaths::Normalize( outDir );
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( outDir );
    ASSETCONVERTER::CCookProfile textureProfile = settings.m_profile;
    CMaterialTextureDeriver::AdaptFormats( textureProfile );
    ASSETCONVERTER::CTextureCooker textures( outFolder, settings.m_resourcePath, intermediateDir, settings.m_sourceRoot, textureProfile, TargetName );
    // OgreNext takes the faces of a cube from six files only when they are pictures
    textures.SetCompressedFaceFiles( false );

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
                if ( OGRECOMMON::CPassThroughCook::Cook( settings, asset, passKind, passThrough, outFolder, materialNames, report, "assetcookerOGRENEXT" ) )
                    ++cooked;
                continue;
            }
            report.AddError( TargetName, asset.assetPath, "the asset has no glTF in its intermediate" );
            continue;
        }

        ASSETCONVERTER::CAssetScene scene;
        if ( !reader.ReadScene( asset.assetPath, gltfPath, scene, report ) )
            continue;
        reader.AddMissingNormals( scene, report );
        reader.AddAuthoredClips( asset.assetPath, scene, report );
        OGRECOMMON::CAssetLodPlan::BakeLevelTransforms( scene );
        for ( size_t m=0; m<scene.m_materials.size(); ++m )
            scene.m_materials[ m ].SelectTangentFrame( UsesNormalisedTangentFrame() );
        ASSETCONVERTER::CTextureSizeRule::Apply( scene, settings.m_profile, TargetName, asset.assetPath, report );

        CORE::CDataNode sidecar;
        OGRECOMMON::CIntermediateReader::ReadSidecar( asset, sidecar );

        CAssetCook cook( m_environment, settings, asset, outFolder, textures, &materialNames, report );
        if ( cook.Cook( scene, sidecar ) )
            ++cooked;
    }
    if ( !materialNames.Save( registryPath ) )
    {
        report.SelectAsset( CORE::CString::Empty );
        report.AddError( TargetName, registryPath, "the script names of the pack cannot be written" );
    }

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "assetcookerOGRENEXT: Profile " << settings.m_profile.m_name << " of pack " << settings.m_packId << ": " << cooked << " of "
        << (UInt32) settings.m_assets.size() << " assets cooked, " << textures.GetWrittenCount() << " textures written" );
    if ( m_environment.IsRootOwned() )
        m_environment.Release();
    return true;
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
