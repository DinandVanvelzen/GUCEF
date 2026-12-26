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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#include "assetcookerOGRECOMMON_CPassThroughCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

bool
CPassThroughCook::Cook( const ASSETCONVERTER::CCookSettings& settings         ,
                        const ASSETCONVERTER::CCookSettings::SAsset& asset    ,
                        ASSETCONVERTER::EAssetKind kind                       ,
                        const CORE::CString& file                             ,
                        const CORE::CString& outFolder                        ,
                        CMaterialNameRegistry& materialNames                  ,
                        ASSETCONVERTER::CConversionReport& report             ,
                        const CORE::CString& reportSource                     )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CDynamicBuffer bytes;
    if ( !vfs.LoadFile( bytes, file ) )
    {
        report.AddError( reportSource, file, "the file cannot be read" );
        return false;
    }

    // the stem of a socket set is the name before its compound extension: fx/hero.sockets.json goes to fx/hero/hero.sockets.json
    const bool isEffect = ASSETCONVERTER::ASSETKIND_EFFECT == kind;
    CORE::CString namePath = asset.GetOutputPath();
    if ( !isEffect && namePath.Lowercase().EndsWith( ".sockets.json" ) )
        namePath = namePath.SubstrFromRange( 0, namePath.Length() - 13 ) + ".json";
    COutputNames names( settings.m_resourcePath, settings.m_variantFolder, namePath, &materialNames );
    const CORE::CString name = names.MakeFileName( names.GetAssetStem(), isEffect ? "gupvfx" : "sockets.json", "asset" );
    const CORE::CString outPath = ASSETCONVERTER::CVfsPaths::Join( outFolder, COutputNames::ToOutputPath( name, settings.m_resourcePath ) );
    vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( outPath ) );
    if ( !vfs.StoreAsFile( outPath, bytes, 0, true ) )
    {
        report.AddError( reportSource, outPath, "the file cannot be written" );
        return false;
    }
    report.AddOutputFile( outPath, CORE::CString::StringVector(), settings.m_profile.m_name );

    if ( isEffect )
    {
        CORE::CDataNode document;
        const CORE::CString id = ASSETCONVERTER::CCanonicalJson::Load( file, document ) ? document.GetAttributeValueOrChildValueByName( "id" ).AsString( CORE::CString::Empty, true ) : CORE::CString::Empty;
        if ( id.IsNULLOrEmpty() )
            report.AddWarning( reportSource, file, "the effect has no id: it is not in the script names of the pack" );
        else if ( id != materialNames.Claim( id, asset.assetPath + "#effect" ) )
            report.AddWarning( reportSource, file, "the effect id " + id + " is defined by another asset of the pack as well" );
    }
    return true;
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
