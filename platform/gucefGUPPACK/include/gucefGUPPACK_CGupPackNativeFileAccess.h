/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#define GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#include "gucefGUPPACK_IGupPackFileAccess.h"
#define GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#endif /* GUCEF_GUPPACK_IGUPPACKFILEACCESS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The file access of tools and tests: the files of the operating system, through the file classes of gucefCORE.
 *  A file that is a symbolic link or a reparse point is not opened for reading.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackNativeFileAccess : public IGupPackFileAccess
{
    public:

    CGupPackNativeFileAccess( void );

    virtual ~CGupPackNativeFileAccess() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::IOAccessPtr OpenForRead( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::IOAccessPtr Create( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool FileExists( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Rename( const CORE::CString& fromPath, const CORE::CString& toPath ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Delete( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DirectoryExists( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MakeDirectory( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DeleteDirectory( const CORE::CString& path, bool recursive ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool WriteAtomically( const CORE::CString& path, const void* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;

    /** a shared instance for the callers that have no access of their own to supply */
    static TGupPackFileAccessPtr Make( void );

    private:

    CGupPackNativeFileAccess( const CGupPackNativeFileAccess& src );
    CGupPackNativeFileAccess& operator=( const CGupPackNativeFileAccess& src );

    /** the kind of the directory entry that a path names, found without following a link */
    enum EEntryKind
    {
        ENTRY_MISSING = 0 ,
        ENTRY_PLAIN_FILE  ,
        ENTRY_OTHER
    };

    static EEntryKind GetEntryKind( const CORE::CString& path );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H ? */
