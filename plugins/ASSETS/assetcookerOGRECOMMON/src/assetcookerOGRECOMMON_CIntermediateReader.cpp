/*
 *  assetcookerOGRECOMMON: what the cookers of the Ogre lines share: names, script writers and tables without Ogre itself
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

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H
#include "assetcookerOGRECOMMON_CSkeletonPlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H ? */

#include "assetcookerOGRECOMMON_CIntermediateReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

static const char* const IntermediateImporter = "gltf";

/*-------------------------------------------------------------------------*/

CIntermediateReader::CIntermediateReader( const CORE::CString& reportSource )
    : m_reportSource( reportSource )
    , m_intermediateDir()
    , m_importer()
    , m_context()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIntermediateReader::~CIntermediateReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIntermediateReader::Open( const CORE::CString& intermediateDir                 ,
                           const CORE::CString& packId                          ,
                           const CORE::CString& profileName                     ,
                           ASSETCONVERTER::CConversionReport& report            )
{GUCEF_TRACE;

    m_intermediateDir = intermediateDir;
    if ( !ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( IntermediateImporter, m_importer ) )
    {
        report.SelectAsset( CORE::CString::Empty );
        report.AddError( m_reportSource, profileName, "the glTF importer that reads the intermediate is not registered (is assetpluginGLTF loaded?)" );
        return false;
    }

    // the intermediate as a pack of its own, which is what the importer reads from
    ASSETCONVERTER::CAssetPackManifest manifest;
    manifest.m_id = packId;
    manifest.m_source = "/" + ASSETCONVERTER::CVfsPaths::Normalize( intermediateDir );
    manifest.m_intermediate = manifest.m_source;
    if ( !m_context.Open( manifest ) )
    {
        report.SelectAsset( CORE::CString::Empty );
        report.AddError( m_reportSource, intermediateDir, "the intermediate folder cannot be read" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CIntermediateReader::FindModelFile( const ASSETCONVERTER::CCookSettings::SAsset& asset )
{GUCEF_TRACE;

    for ( size_t f=0; f<asset.files.size(); ++f )
    {
        const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( asset.files[ f ] );
        if ( "gltf" == extension || "glb" == extension )
            return asset.files[ f ];
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CIntermediateReader::FindPassThroughFile( const ASSETCONVERTER::CCookSettings::SAsset& asset, CORE::CString& file, ASSETCONVERTER::EAssetKind& kind )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetKindRegistry& kinds = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().GetKinds();
    for ( size_t f=0; f<asset.files.size(); ++f )
    {
        const ASSETCONVERTER::EAssetKind found = kinds.GetKindOfPath( asset.files[ f ] );
        if ( ASSETCONVERTER::ASSETKIND_EFFECT == found || ASSETCONVERTER::ASSETKIND_SOCKETS == found )
        {
            file = asset.files[ f ];
            kind = found;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIntermediateReader::ReadScene( const CORE::CString& asset                      ,
                                const CORE::CString& gltfPath                   ,
                                ASSETCONVERTER::CAssetScene& scene              ,
                                ASSETCONVERTER::CConversionReport& report       )
{GUCEF_TRACE;

    // what the reader finds is only of interest when it is an error
    ASSETCONVERTER::CConversionReport readReport;
    readReport.SelectAsset( asset );
    const bool read = m_importer->Import( gltfPath, m_context, scene, readReport );
    const ASSETCONVERTER::CConversionReportEntry* readEntry = readReport.FindEntry( asset );
    if ( GUCEF_NULL != readEntry )
        for ( size_t i=0; i<readEntry->items.size(); ++i )
            if ( ASSETCONVERTER::REPORTITEM_ERROR == readEntry->items[ i ].kind )
                report.AddError( readEntry->items[ i ].source, readEntry->items[ i ].subject, readEntry->items[ i ].message );
    if ( !read )
        report.AddError( m_reportSource, gltfPath, "the intermediate cannot be read back" );
    return read;
}

/*-------------------------------------------------------------------------*/

void
CIntermediateReader::AddAuthoredClips( const CORE::CString& asset               ,
                                       ASSETCONVERTER::CAssetScene& scene       ,
                                       ASSETCONVERTER::CConversionReport& report ) const
{GUCEF_TRACE;

    ASSETCONVERTER::CAuthoredClips::TBoneNameMap boneNames;
    for ( size_t s=0; s<scene.m_skins.size(); ++s )
    {
        CORE::CString::StringVector names;
        CSkeletonPlan::GetBoneNames( scene, (UInt32) s, names );
        for ( size_t j=0; j<names.size(); ++j )
            boneNames[ names[ j ] ] = scene.m_skins[ s ].joints[ j ];
    }
    ASSETCONVERTER::CAuthoredClips::AddToScene( scene, m_intermediateDir, asset, &boneNames, report );
}

/*-------------------------------------------------------------------------*/

void
CIntermediateReader::AddMissingNormals( ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report ) const
{GUCEF_TRACE;

    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
    {
        bool generated = false;
        for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
        {
            if ( scene.m_meshes[ m ].subMeshes[ s ].HasNormals() )
                continue;
            scene.m_meshes[ m ].subMeshes[ s ].GenerateFlatNormals();
            generated = true;
        }
        if ( generated )
            report.AddInfo( m_reportSource, scene.m_meshes[ m ].name, "no normals in the source: the cooked mesh has those of its faces" );
    }
}

/*-------------------------------------------------------------------------*/

void
CIntermediateReader::ReadSidecar( const ASSETCONVERTER::CCookSettings::SAsset& asset, CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    if ( !asset.sidecarFile.IsNULLOrEmpty() && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( asset.sidecarFile ) )
        ASSETCONVERTER::CCanonicalJson::Load( asset.sidecarFile, sidecar );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
