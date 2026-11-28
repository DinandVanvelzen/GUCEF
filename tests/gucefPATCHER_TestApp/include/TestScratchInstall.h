/*
 *  gucefPATCHER_TestApp: Application for testing gucefPATCHER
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


#ifndef GUCEF_PATCHER_TESTAPP_TESTSCRATCHINSTALL_H
#define GUCEF_PATCHER_TESTAPP_TESTSCRATCHINSTALL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PatcherTest {

using namespace GUCEF;

/** A file as a test sees it on disk */
struct SDiskFile
{
    CORE::CString content;
    bool executable;

    SDiskFile( void ) : content(), executable( false ) {}
    SDiskFile( const CORE::CString& c, bool x ) : content( c ), executable( x ) {}
    bool operator==( const SDiskFile& other ) const { return content == other.content && executable == other.executable; }
    bool operator!=( const SDiskFile& other ) const { return !( *this == other ); }
};
typedef GUCEF::map< CORE::CString, SDiskFile, PATCHER::CReleaseDocumentRules::SPathLess > TDiskFileMap;

/** The files and directories of a tree on disk, relative to its top */
struct SDiskTree
{
    TDiskFileMap files;
    PATCHER::CReleaseDocumentRules::TPathSet dirs;

    bool operator==( const SDiskTree& other ) const { return files == other.files && dirs == other.dirs; }
    bool operator!=( const SDiskTree& other ) const { return !( *this == other ); }

    /** The first difference with the other tree, for a test message */
    CORE::CString Difference( const SDiskTree& other ) const;
};

/**
 *  A scratch directory (CScopedTestDir) mounted writeable in the global VFS under a unique mount path, for tests that
 *  change an install through the VFS. Setup and inspection go to the file system directly, so what the tests see does
 *  not depend on the VFS they test through.
 */
class CScratchInstall
{
    public:

    explicit CScratchInstall( const CORE::CString& name );

    ~CScratchInstall();

    bool IsMounted( void ) const;

    /** The VFS path of the mount: the install root */
    const CORE::CString& GetRoot( void ) const;

    /** The VFS path of a relative path */
    CORE::CString VfsPath( const CORE::CString& relativePath ) const;

    /** The file system path of a relative path */
    CORE::CString DiskPath( const CORE::CString& relativePath ) const;

    /** Writes a file (zero bytes too) and gives it the executable bit where the platform has one */
    bool WriteFile( const CORE::CString& relativePath, const CORE::CString& content, bool executable = false );

    bool ReadFile( const CORE::CString& relativePath, CORE::CString& content ) const;

    bool FileExists( const CORE::CString& relativePath ) const;

    bool DirExists( const CORE::CString& relativePath ) const;

    bool MakeDir( const CORE::CString& relativePath );

    /** The executable bit, false where the platform has none */
    bool IsExecutable( const CORE::CString& relativePath ) const;

    /** Every file and directory below the relative directory (the root for empty), without the top ".patch" unless asked */
    SDiskTree Snapshot( const CORE::CString& relativeDir = CORE::CString::Empty, bool withEngineDir = false ) const;

    /** Whether the platform keeps an executable bit */
    static bool PlatformHasExecutableBit( void );

    private:

    CScratchInstall( const CScratchInstall& src );
    CScratchInstall& operator=( const CScratchInstall& src );

    void SnapshotDir( const CORE::CString& diskDir, const CORE::CString& relativeDir, bool top, bool withEngineDir, SDiskTree& tree ) const;

    TESTFW::CScopedTestDir m_dir;
    CORE::CString m_archiveName;
    CORE::CString m_root;
    bool m_mounted;
};

} /* namespace PatcherTest */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_TESTAPP_TESTSCRATCHINSTALL_H ? */
