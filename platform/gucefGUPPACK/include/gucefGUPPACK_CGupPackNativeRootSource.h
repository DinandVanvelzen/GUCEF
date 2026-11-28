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

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEROOTSOURCE_H
#define GUCEF_GUPPACK_CGUPPACKNATIVEROOTSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#include "gucefGUPPACK_IGupPackRootSource.h"
#define GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  A root of files of the operating system: a directory with everything below it, and files that are added one by one
 *  under a name of the root. Symbolic links are not followed.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackNativeRootSource : public IGupPackRootSource
{
    public:

    CGupPackNativeRootSource( void );

    /** a root that is the directory and everything below it */
    explicit CGupPackNativeRootSource( const CORE::CString& directory );

    virtual ~CGupPackNativeRootSource() GUCEF_VIRTUAL_OVERRIDE;

    /** adds a directory and everything below it; its content appears under the root */
    void AddDirectory( const CORE::CString& directory );

    /** adds a file under a path of the root; the path is made canonical, a path that cannot be one is refused */
    bool AddFile( const CORE::CString& rootPath, const CORE::CString& nativePath );

    virtual bool Enumerate( TEntryVector& entries ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::IOAccessPtr OpenFile( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetContentDigest( const CORE::CString& path, UInt8* digest32 ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool AllowsParallelReads( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual TGupPackReaderPtr GetPackReader( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetEntryBlocks( const CORE::CString& path, TBlockVector& blocks, UInt32& offsetInFirstBlock ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ReadStoredBlock( UInt32 blockIndex, CORE::CDynamicBuffer& stored ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetErrorMessage( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGupPackNativeRootSource( const CGupPackNativeRootSource& src );
    CGupPackNativeRootSource& operator=( const CGupPackNativeRootSource& src );

    typedef GUCEF::map< CORE::CString, CORE::CString >  TPathMap;

    bool Scan( const CORE::CString& directory, const CORE::CString& rootPath, TEntryVector& entries, TPathMap& files );
    bool Resolve( const CORE::CString& path, CORE::CString& nativePath );

    private:

    GUCEF::vector< CORE::CString > m_directories;
    TPathMap m_files;                       /**< files that were added by name */
    TPathMap m_found;                       /**< the files below the directories, as of the last Enumerate() */
    CORE::CString m_error;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEROOTSOURCE_H ? */
