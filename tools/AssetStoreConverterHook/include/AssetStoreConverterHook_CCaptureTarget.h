/*
 *  AssetStoreConverterHook: what one target of a capture is made of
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

#ifndef ASSETSTORECONVERTERHOOK_CCAPTURETARGET_H
#define ASSETSTORECONVERTERHOOK_CCAPTURETARGET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H
#include "gucefASSETSTORE_CAssetSubArchiveLease.h"
#define GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H
#endif /* GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H ? */

#ifndef ASSETSTORECONVERTERHOOK_MACROS_H
#include "AssetStoreConverterHook_macros.h"
#define ASSETSTORECONVERTERHOOK_MACROS_H
#endif /* ASSETSTORECONVERTERHOOK_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A target of a capture after CCaptureTargetResolver: the packs it belongs to, the stage that is shown, the files the
 *  picture is made of with the names they get in the folder the capture sees, and the one of them that is opened. While
 *  the object lives the archive files the files are in stay open as folders of the VFS.
 */
class ASSETSTORECONVERTERHOOK_PUBLIC_CPP CCaptureTarget
{
    public:

    struct SFile
    {
        CORE::CString vfsPath;
        CORE::CString relative;     /**< '/' separated, below the folder the capture sees */
        UInt64 bytes;

        SFile( void ) : vfsPath(), relative(), bytes( 0 ) {}
    };
    typedef GUCEF::vector< SFile > TFileVector;

    CORE::CString converterPackId;      /**< empty for a target of the primary store */
    CORE::CString storePackId;          /**< the pack of the primary store the files belong to, empty for none */
    CORE::CString storeAssetId;
    CORE::CString stage;                /**< "source", "intermediate" or "cooked" */
    CORE::CString profile;              /**< the cook profile of a cooked target */
    CORE::CString mainRelative;         /**< the file the capture opens */
    TFileVector files;
    CORE::CString::StringSet owners;    /**< "pack:<id>" and "store:<id>": whose content the picture shows */

    CCaptureTarget( void );
    ~CCaptureTarget();

    ASSETSTORE::CAssetSubArchiveLease& GetLease( void );

    UInt64 GetByteCount( void ) const;

    bool HasFile( const CORE::CString& relative ) const;

    private:

    CCaptureTarget( const CCaptureTarget& src );              /**< not implemented */
    CCaptureTarget& operator=( const CCaptureTarget& src );   /**< not implemented */

    ASSETSTORE::CAssetSubArchiveLease* m_lease;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETSTORECONVERTERHOOK_CCAPTURETARGET_H ? */
