/*
 *  vfspluginGIT_TestApp: tests of the git VFS plugin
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

#ifndef GUCEF_VFSPLUGIN_GIT_TESTAPP_TESTGITUTILS_H
#define GUCEF_VFSPLUGIN_GIT_TESTAPP_TESTGITUTILS_H

#include <string>
#include <vector>

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CARCHIVE_H
#include "gucefVFS_CArchive.h"
#define GUCEF_VFS_CARCHIVE_H
#endif /* GUCEF_VFS_CARCHIVE_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace GitTest {

using namespace GUCEF;

typedef CORE::CProcess::TStringVector TArgs;

/** Whether the git program can be started */
bool IsGitAvailable( void );

/**
 *  Runs git with the arguments in the directory, with an environment that does not read the configuration of the user and does not
 *  prompt. 'extraEnv' is added. The output of the program is given when asked. True when git ended with exit code 0.
 */
bool RunGit( const CORE::CString& workDir, const TArgs& args, std::string* output = GUCEF_NULL, const CORE::CProcess::TStringMap* extraEnv = GUCEF_NULL );

TArgs MakeArgs( const char* a, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL, const char* d = GUCEF_NULL, const char* e = GUCEF_NULL, const char* f = GUCEF_NULL, const char* g = GUCEF_NULL );

/** The environment that every git program of the tests gets */
CORE::CProcess::TStringMap TestGitEnvironment( void );

/** Deterministic bytes: the same seed and size always give the same content */
void MakeContent( UInt32 seed, UInt32 size, CORE::CDynamicBuffer& content );

bool SameBytes( const CORE::CDynamicBuffer& a, const CORE::CDynamicBuffer& b );
bool SameBytes( const CORE::CDynamicBuffer& a, UInt32 offset, const void* data, UInt32 size );

bool ReadArchiveFile( VFS::CArchive& archive, const CORE::CString& path, CORE::CDynamicBuffer& content );
bool ReadArchiveRange( VFS::CArchive& archive, const CORE::CString& path, UInt64 offset, UInt32 length, CORE::CDynamicBuffer& content );

/** The names of a listing without the trailing separators, as a set */
CORE::CString::StringSet ListFiles( VFS::CArchive& archive, const CORE::CString& location, bool recursive );
CORE::CString::StringSet ListDirs( VFS::CArchive& archive, const CORE::CString& location, bool recursive );
CORE::CString::StringSet MakeSet( const char* a, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL, const char* d = GUCEF_NULL, const char* e = GUCEF_NULL, const char* f = GUCEF_NULL, const char* g = GUCEF_NULL, const char* h = GUCEF_NULL );

/** A repository in a temporary directory, made with the git program, removed with the object */
class CTestGitRepo
{
    public:

    /** A repository with a work tree, or a bare one */
    CTestGitRepo( const CORE::CString& baseName, bool bare = false );
    ~CTestGitRepo();

    bool IsUsable( void ) const { return m_usable; }
    const CORE::CString& GetPath( void ) const { return m_path; }
    /** The URL of the repository for a file:// remote */
    CORE::CString GetFileUrl( void ) const;

    bool WriteFile( const CORE::CString& path, const CORE::CDynamicBuffer& content );
    bool WriteText( const CORE::CString& path, const char* text );
    bool RemoveFile( const CORE::CString& path );
    bool Git( const TArgs& args, std::string* output = GUCEF_NULL );
    /** Adds everything and commits with a fixed author and a time that grows with every commit; the commit id */
    CORE::CString Commit( const char* message );
    bool Tag( const char* name, bool annotated );
    bool CreateBranch( const char* name );
    bool Checkout( const char* name );
    bool SetExecutable( const CORE::CString& path );
    /** A symbolic link entry that goes into the next commit, made without a link on disk, so that every platform can do it */
    bool AddSymlinkEntry( const CORE::CString& path, const char* target );
    CORE::CString Rev( const char* spec );
    /** Whether the object is in the repository, without fetching it from a remote */
    bool HasObject( const CORE::CString& id );

    private:

    CTestGitRepo( const CTestGitRepo& src );
    CTestGitRepo& operator=( const CTestGitRepo& src );

    TESTFW::CScopedTestDir m_dir;
    CORE::CString m_path;
    bool m_usable;
    UInt32 m_commitCount;
    std::vector< std::string > m_pendingIndexInfo;      /**< entries that go into the index at the next commit, after everything of the work tree */
    std::vector< std::string > m_pendingExecutables;
};

/** What the standard repository holds */
struct SStandardRepo
{
    CORE::CString commit1;          /**< main at v1.0 */
    CORE::CString commit2;          /**< main at v2.0, the head */
    CORE::CString commitFeature;    /**< feature/x */
    CORE::CDynamicBuffer binary;    /**< bin/data.bin: every byte value, NUL included */
    CORE::CDynamicBuffer big;       /**< big.bin: a few MiB */
    CORE::CDynamicBuffer sub;       /**< sub/dir/deep.txt */
};

/**
 *  Two commits on main (tags v1.0 lightweight, v2.0 annotated) and a branch feature/x from the first one:
 *  v1.0: README.md "hello v1", src/main.cpp, docs/guide.txt, bin/data.bin, big.bin, run.sh (executable), empty.txt, link (a symlink entry), sub/dir/deep.txt
 *  v2.0: README.md "hello v2", src/extra.cpp added, docs/guide.txt removed
 *  feature/x: v1.0 and feature.txt
 */
bool BuildStandardRepo( CTestGitRepo& repo, SStandardRepo& info );

/** A git daemon on a local port that serves the repositories below a directory; stops with the object */
class CTestGitDaemon
{
    public:

    CTestGitDaemon( const CORE::CString& baseDir );
    ~CTestGitDaemon();
    /** Starts the daemon and waits until it serves the repository, which has to exist below the directory */
    bool Start( const char* probeRepo, bool allowPush = false );
    UInt16 GetPort( void ) const { return m_port; }
    CORE::CString GetUrl( const char* repoName ) const;

    private:

    CORE::CString m_baseDir;
    UInt16 m_port;
    CORE::CProcess m_process;
};

/** The python program that serves the repositories below a directory over http with basic authentication: arguments are the directory, the port and 'user:token'; it lets git http-backend handle pushes too */
const char* GetHttpServerScript( void );

}; /* namespace GitTest */

#endif /* GUCEF_VFSPLUGIN_GIT_TESTAPP_TESTGITUTILS_H ? */
