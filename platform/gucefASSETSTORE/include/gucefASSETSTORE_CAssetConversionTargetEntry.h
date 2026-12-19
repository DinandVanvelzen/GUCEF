/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_ASSETSTORE_CASSETCONVERSIONTARGETENTRY_H
#define GUCEF_ASSETSTORE_CASSETCONVERSIONTARGETENTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The cooked area of one target in a request to a converter hook (CAssetConversionRequest::targetEntries,
 *  CAssetPackIndexRequest::targetEntries): where the cooked files of the target go, the logical path of that folder and
 *  the path by which the cooked files of the pack in that area name each other.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetConversionTargetEntry
{
    public:

    CORE::CString targetId;                         /**< the target of the table of targets ("ogre", "ogrenext") */
    CORE::CString cookedVfsFolder;                  /**< VFS folder for the cooked files of the target; it can be a staging folder that is put in the area later */
    CORE::CString cookedPathPrefix;                 /**< the logical path of cookedVfsFolder: the area of the target ("gucef-ogre3d") */
    CORE::CString cookedResourcePath;               /**< the path of the cooked files of the pack below the area of the target in the location ("<pack folder>"); empty: they name each other relative to cookedVfsFolder */

    CAssetConversionTargetEntry( void );
    CAssetConversionTargetEntry( const CORE::CString& entryTargetId, const CORE::CString& vfsFolder, const CORE::CString& pathPrefix, const CORE::CString& resourcePath );
    ~CAssetConversionTargetEntry();
};

typedef GUCEF::vector< CAssetConversionTargetEntry > TAssetConversionTargetEntryVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETCONVERSIONTARGETENTRY_H ? */
