/*
 *  AssetWorkbenchLib: the folder of the files an MCP host leaves for its clients, through the VFS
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTATEFOLDER_H
#define ASSETWORKBENCHLIB_CWORKBENCHSTATEFOLDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H
#include "AssetWorkbenchLib_CPhotoOutputWriter.h"
#define ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H
#endif /* ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The folder of the files an MCP host of the workbench leaves for its clients (the endpoint file, the exposure file,
 *  the token file), opened as a folder of the VFS. Files are written and replaced atomically and removed through the
 *  VFS.
 *
 *  What needs more than the VFS offers stays with gucefCORE and takes a path of the disk: restricting the folder to its
 *  owner (CORE::SetOwnerOnlyAccess()) and making a token file that is the owner's only from its creation on
 *  (CORE::CreateOwnerOnlyFile()). The VFS has no operation that creates a file with restricted access or that tells who
 *  may read one, and the transports read the token with CORE::ReadOwnerOnlyFile() from a path of the disk, which refuses
 *  a file others can read.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchStateFolder
{
    public:

    CWorkbenchStateFolder( void );

    ~CWorkbenchStateFolder();

    /** Opens a folder of the disk, made when it is not there; a relative path is below the working folder. False with the reason */
    bool Open( const CORE::CString& diskFolder, CORE::CString& problem );

    bool Exists( const CORE::CString& fileName ) const;

    /** Writes the text as the file, replacing an earlier one atomically */
    bool Write( const CORE::CString& fileName, const CORE::CString& text );

    /** Gives a file the name of another one of the folder, atomically; it keeps the access it has */
    bool Replace( const CORE::CString& fileName, const CORE::CString& targetName );

    /** True when the file is not there afterwards */
    bool Remove( const CORE::CString& fileName );

    private:

    CWorkbenchStateFolder( const CWorkbenchStateFolder& src );
    CWorkbenchStateFolder& operator=( const CWorkbenchStateFolder& src );

    CORE::CString GetPath( const CORE::CString& fileName ) const;

    CPhotoOutputWriter m_folder;
    bool m_open;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTATEFOLDER_H ? */
