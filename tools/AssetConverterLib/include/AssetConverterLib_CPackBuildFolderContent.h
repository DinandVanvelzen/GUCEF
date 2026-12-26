/*
 *  AssetConverterLib: the files of a folder that is the source of an item of a pack project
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H
#define ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The files of a folder that an item takes as a whole (CPackProjectLink::IsFolder()): a set of files that belong together, such as the shaders of a module
 *  or a model with all that was made with it. The digest is that of the paths and the digests of the files, so it changes with every file
 *  that is added, removed, renamed or written.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildFolderContent
{
    public:

    static const CORE::CString ItemType;        /**< "folder" */

    CPackBuildFolderContent( void );

    ~CPackBuildFolderContent();

    /**
     *  Lists and reads the files below the folder, also those of its folders.
     *  @param without names of files or paths below the folder, "*" and "?" free, that are left out
     *  @return false, with the reason, when the folder is not there, a file cannot be read or nothing is left
     */
    bool Read( const CORE::CString& vfsFolder, const CORE::CString::StringVector& without, CORE::CString& reason );

    /** The paths below the folder, sorted */
    const CORE::CString::StringVector& GetFiles( void ) const { return m_files; }

    /** The SHA-256 of each file, by its path, as attributes */
    const CORE::CDataNode& GetDigests( void ) const { return m_digests; }

    /** 64 lower case hex digits */
    const CORE::CString& GetDigest( void ) const { return m_digest; }

    UInt64 GetSizeInBytes( void ) const { return m_size; }

    private:

    CORE::CString::StringVector m_files;
    CORE::CDataNode m_digests;
    CORE::CString m_digest;
    UInt64 m_size;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H ? */
