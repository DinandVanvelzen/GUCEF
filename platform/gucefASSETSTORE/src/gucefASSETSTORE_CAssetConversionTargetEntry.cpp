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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefASSETSTORE_CAssetConversionTargetEntry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetConversionTargetEntry::CAssetConversionTargetEntry( void )
    : targetId()
    , cookedVfsFolder()
    , cookedPathPrefix()
    , cookedResourcePath()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetConversionTargetEntry::CAssetConversionTargetEntry( const CORE::CString& entryTargetId, const CORE::CString& vfsFolder, const CORE::CString& pathPrefix, const CORE::CString& resourcePath )
    : targetId( entryTargetId )
    , cookedVfsFolder( vfsFolder )
    , cookedPathPrefix( pathPrefix )
    , cookedResourcePath( resourcePath )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetConversionTargetEntry::~CAssetConversionTargetEntry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
