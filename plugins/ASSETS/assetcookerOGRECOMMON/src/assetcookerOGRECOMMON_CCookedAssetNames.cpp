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

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#include "assetcookerOGRECOMMON_CCookedAssetNames.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CCookedAssetNames::MeshFolderOf( const CORE::CString& resourcePath, const CORE::CString& assetVfsPath )
{GUCEF_TRACE;

    const CORE::CString withoutExtension = ASSETCONVERTER::CVfsPaths::WithoutExtension( ASSETCONVERTER::CVfsPaths::Normalize( assetVfsPath ) );
    if ( withoutExtension.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    return ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::Normalize( resourcePath ), COutputNames::SanitizePath( withoutExtension ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedAssetNames::SceneOf( const CORE::CString& resourcePath, const CORE::CString& assetVfsPath, const CORE::CString& extension )
{GUCEF_TRACE;

    const CORE::CString folder = MeshFolderOf( resourcePath, assetVfsPath );
    if ( folder.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    const CORE::CString stem = COutputNames::Sanitize( ASSETCONVERTER::CVfsPaths::StemOf( assetVfsPath ), "asset" );
    return ASSETCONVERTER::CVfsPaths::Join( folder, stem + "." + extension );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedAssetNames::GupSceneOf( const CORE::CString& resourcePath, const CORE::CString& assetVfsPath, const CORE::CString& codec )
{GUCEF_TRACE;

    if ( codec.IsNULLOrEmpty() )
        return SceneOf( resourcePath, assetVfsPath, "gupscene" );
    return SceneOf( resourcePath, assetVfsPath, "gupscene." + codec.Lowercase() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedAssetNames::MeshOf( const CORE::CString& resourcePath, const CORE::CString& assetVfsPath, const CORE::CString& meshName )
{GUCEF_TRACE;

    const CORE::CString folder = MeshFolderOf( resourcePath, assetVfsPath );
    if ( folder.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    const CORE::CString stem = COutputNames::Sanitize( meshName.IsNULLOrEmpty() ? ASSETCONVERTER::CVfsPaths::StemOf( assetVfsPath ) : meshName, "mesh" );
    return ASSETCONVERTER::CVfsPaths::Join( folder, stem + ".mesh" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedAssetNames::DataFileOf( const CORE::CString& resourcePath, const CORE::CString& assetVfsPath, const CORE::CString& fileExtension, const CORE::CString& codec )
{GUCEF_TRACE;

    const CORE::CString folder = MeshFolderOf( resourcePath, assetVfsPath );
    if ( folder.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    const CORE::CString stem = COutputNames::Sanitize( ASSETCONVERTER::CVfsPaths::StemOf( assetVfsPath ), "asset" );
    return ASSETCONVERTER::CVfsPaths::Join( folder, stem + "." + fileExtension + "." + codec.Lowercase() );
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
