/*
 *  gucefGUPPACK_TestApp: GUCEF tests of the guppack library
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

#ifndef GUCEF_GUPPACK_TESTAPP_TESTPACKMOUNTS_H
#define GUCEF_GUPPACK_TESTAPP_TESTPACKMOUNTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSET_H
#include "gucefGUPPACK_CGupPackSet.h"
#define GUCEF_GUPPACK_CGUPPACKSET_H
#endif /* GUCEF_GUPPACK_CGUPPACKSET_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H
#include "gucefGUPPACK_CGupPackDirectoryTree.h"
#define GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H
#endif /* GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKLOADER_H
#include "gucefGUPPACK_CGupPackLoader.h"
#define GUCEF_GUPPACK_CGUPPACKLOADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKLOADER_H ? */

#ifndef GUCEF_GUPPACK_TESTAPP_TESTMOUNTSETTINGS_H
#include "TestMountSettings.h"
#define GUCEF_GUPPACK_TESTAPP_TESTMOUNTSETTINGS_H
#endif /* GUCEF_GUPPACK_TESTAPP_TESTMOUNTSETTINGS_H ? */

#ifndef GUCEF_GUPPACK_TESTAPP_TESTPACKRESOURCE_H
#include "TestPackResource.h"
#define GUCEF_GUPPACK_TESTAPP_TESTPACKRESOURCE_H
#endif /* GUCEF_GUPPACK_TESTAPP_TESTPACKRESOURCE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A place that packs are mounted at, for the tests of the library: the part of the mount behaviour of a VFS that the
 *  tests of the format need, built from the library alone. A mount is a pack set that is loaded by the loader of the
 *  library from a file, with the options of the mount settings, and the paths below its mount path are served from it.
 *  Roots give the directories that a leading alias of an archive path stands for.
 */
class CTestPackMounts
{
    public:

    typedef GUCEF::vector< GUCEF::CORE::CString > TStringVector;

    CTestPackMounts( void );

    ~CTestPackMounts();

    /** makes the alias stand for the directory in the archive paths of mounts */
    bool AddRoot( const GUCEF::CORE::CString& directory ,
                  const GUCEF::CORE::CString& name      ,
                  bool writeable                        ,
                  bool recursive                        ,
                  const GUCEF::CORE::CString& alias     );

    bool MountArchive( const GUCEF::CORE::CString& name        ,
                       const GUCEF::CORE::CString& archivePath ,
                       const GUCEF::CORE::CString& type        ,
                       const GUCEF::CORE::CString& mountPath   ,
                       bool writeable                          ,
                       bool autoMount                          );

    bool MountArchive( const CTestMountSettings& settings );

    bool UnmountArchiveByName( const GUCEF::CORE::CString& name );

    bool FileExists( const GUCEF::CORE::CString& path ) const;

    bool DirExists( const GUCEF::CORE::CString& path ) const;

    GUCEF::UInt64 GetFileSize( const GUCEF::CORE::CString& path ) const;

    /** lists the files below a location, the names that the path of a listed file has when 'includePath' is set are '/<mount path>/<path>' */
    void GetFileList( TStringVector& list                        ,
                      const GUCEF::CORE::CString& location       ,
                      bool recursive                             ,
                      bool includePath                           ,
                      const GUCEF::CORE::CString::StringSet& filters ) const;

    void GetDirList( TStringVector& list                         ,
                     const GUCEF::CORE::CString& location        ,
                     bool recursive                              ,
                     bool includePath                            ,
                     const GUCEF::CORE::CString::StringSet& filters ) const;

    /** the SHA-256 of the content of a file, into 32 bytes */
    bool GetFileSha256( const GUCEF::CORE::CString& path, GUCEF::UInt8* digest32 ) const;

    TTestPackResourcePtr GetFile( const GUCEF::CORE::CString& path ,
                                  const char* mode                 ,
                                  bool overwrite                   ) const;

    private:

    class CMount
    {
        public:

        CMount( void );

        GUCEF::CORE::CString name;
        GUCEF::CORE::CString mountPath;
        GUCEF::GUPPACK::CGupPackSet set;
        GUCEF::GUPPACK::CGupPackDirectoryTree tree;
    };

    typedef GUCEF::CORE::CTSharedPtr< CMount, GUCEF::MT::CMutex > TMountPtr;

    CTestPackMounts( const CTestPackMounts& src );
    CTestPackMounts& operator=( const CTestPackMounts& src );

    static GUCEF::CORE::CString NormalizePath( const GUCEF::CORE::CString& path );
    GUCEF::CORE::CString ResolveArchivePath( const GUCEF::CORE::CString& path ) const;
    TMountPtr FindMount( const GUCEF::CORE::CString& path, GUCEF::CORE::CString& pathInMount ) const;
    void ListDirectory( TStringVector& list, const CMount& mount, const GUCEF::CORE::CString& dirKey, const GUCEF::CORE::CString& rootKey, const GUCEF::CORE::CString& relativePrefix, bool wantDirs, bool recursive, bool includePath ) const;

    private:

    mutable GUCEF::MT::CMutex m_lock;
    GUCEF::vector< GUCEF::CORE::CString > m_rootDirectories;
    GUCEF::vector< GUCEF::CORE::CString > m_rootAliases;
    GUCEF::vector< TMountPtr > m_mounts;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_TESTAPP_TESTPACKMOUNTS_H ? */
