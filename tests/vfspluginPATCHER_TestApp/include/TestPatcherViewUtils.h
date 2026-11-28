/*
 *  vfspluginPATCHER_TestApp: tests of the release view VFS plugin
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

#ifndef GUCEF_VFSPLUGIN_PATCHER_TESTAPP_TESTPATCHERVIEWUTILS_H
#define GUCEF_VFSPLUGIN_PATCHER_TESTAPP_TESTPATCHERVIEWUTILS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEMANIFEST_H
#include "gucefPATCHER_CReleaseManifest.h"
#define GUCEF_PATCHER_CRELEASEMANIFEST_H
#endif /* GUCEF_PATCHER_CRELEASEMANIFEST_H ? */

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#include "gucefPATCHER_CChannelPointer.h"
#define GUCEF_PATCHER_CCHANNELPOINTER_H
#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H
#include "vfspluginPATCHER_CPatcherViewArchive.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PatcherViewTest {

using namespace GUCEF;

typedef VFSPLUGIN::PATCHERVIEW::CPatcherViewSettings    TViewSettings;
typedef VFSPLUGIN::PATCHERVIEW::CPatcherViewArchive     TViewArchive;
typedef VFSPLUGIN::PATCHERVIEW::CPatcherViewLoadResult  TLoadResult;

/** Loads a plugin from the directory of the module, debug or release build */
bool LoadTestPlugin( const CORE::CString& pluginName );

/** Whether the codecs the plugin needs are there: ed25519 signatures, the JSON data store codec and zlib */
bool AreRequiredCodecsAvailable( void );

CORE::CString Sha256Hex( const void* data, UInt32 size );
CORE::CString Sha256Hex( const CORE::CDynamicBuffer& data );

/** Bytes that do not repeat, the same for the same seed */
CORE::CDynamicBuffer MakeContent( UInt32 seed, UInt32 size );

/** Text that compresses well, the same for the same seed */
CORE::CDynamicBuffer MakeCompressibleContent( UInt32 seed, UInt32 size );

CORE::CDynamicBuffer TextBuffer( const CORE::CString& text );

bool WriteFileBytes( const CORE::CString& path, const CORE::CDynamicBuffer& content );
bool ReadFileBytes( const CORE::CString& path, CORE::CDynamicBuffer& content );

/** A file:// URI of an absolute path of this file system */
CORE::CString ToFileUri( const CORE::CString& path );

/** zlib through the codec registry (codecspluginZLIB) */
bool ZlibEncode( const CORE::CDynamicBuffer& input, CORE::CDynamicBuffer& output );

/** Serialises a document with the JSON data store codec */
bool ToJsonBytes( const CORE::CIDataNodeSerializable& serializable, CORE::CDynamicBuffer& bytes );

bool SameBytes( const CORE::CDynamicBuffer& a, const CORE::CDynamicBuffer& b );
bool SameBytes( const CORE::CDynamicBuffer& a, UInt32 offset, const void* data, UInt32 size );

/** Reads the whole file of the archive through GetFile(); false when it cannot be opened. The result of the read when asked */
bool ReadArchiveFile( VFS::CArchive& archive, const CORE::CString& path, CORE::CDynamicBuffer& content, VFS::CVfsCallResult* readResult = GUCEF_NULL );

/** Reads a range of a file of the archive: what the access gives after Setpos() */
bool ReadArchiveRange( VFS::CArchive& archive, const CORE::CString& path, UInt64 offset, UInt32 length, CORE::CDynamicBuffer& content );

/** The result that the access of a read of the release view keeps */
VFS::CVfsCallResult GetAccessResult( const CORE::IOAccessPtr& access );

/** An Ed25519 key pair made for a test */
struct STestKey
{
    UInt8 seed[ 32 ];
    CORE::CString publicKeyHex;

    STestKey( void );
    bool Generate( void );
};

/**
 *  A release repository on disk in a folder of its own, laid out as PATCHER::CRepositoryLayout says, made with the classes of
 *  gucefPATCHER: blobs (identity or zlib), the manifest and the channel pointer, both signed with a test key. Files are added,
 *  changed and removed, and Publish() writes a release of them with a sequence.
 */
class CTestRepository
{
    public:

    struct SFile
    {
        CORE::CString path;
        CORE::CDynamicBuffer content;
        bool executable;
        bool zlib;
        CORE::CString component;

        SFile( void );
    };
    typedef GUCEF::vector< SFile > TFileVector;

    struct SPublishOptions
    {
        UInt64 createdUtc;              /**< 0: an hour ago */
        UInt64 expiresUtc;              /**< 0: never */
        bool writePointer;
        bool writeBlobs;
        const STestKey* signingKey;     /**< NULL: the key of the repository */

        SPublishOptions( void );
    };

    static const char* Product;         /**< "testproduct" */
    static const char* Channel;         /**< "stable" */

    explicit CTestRepository( const CORE::CString& baseName );

    /** Whether the keys could be made (the signature codec is there) */
    bool IsUsable( void ) const;

    const STestKey& GetKey( void ) const;
    const STestKey& GetOtherKey( void ) const;

    const CORE::CString& GetRootDir( void ) const;
    CORE::CString GetRootUri( void ) const;
    CORE::CString GetPointerFilePath( void ) const;
    CORE::CString GetPointerUri( void ) const;
    CORE::CString GetBlobFilePath( const CORE::CString& sha256, bool zlib ) const;

    void ClearFiles( void );
    void AddFile( const CORE::CString& path, const CORE::CDynamicBuffer& content, bool executable = false, bool zlib = false, const CORE::CString& component = "main" );
    bool ChangeFile( const CORE::CString& path, const CORE::CDynamicBuffer& content );
    bool RemoveFile( const CORE::CString& path );
    const SFile* FindFile( const CORE::CString& path ) const;
    const TFileVector& GetFiles( void ) const;

    /** The manifest of the files as they are now */
    bool BuildManifest( UInt64 sequence, const SPublishOptions& options, PATCHER::CReleaseManifest& manifest ) const;

    /** Writes the blobs, the manifest and (unless the options say not to) the pointer of a release, all signed */
    bool Publish( UInt64 sequence, const SPublishOptions& options = SPublishOptions() );

    /** Writes the manifest given, signed, at its place: for documents the publish would not make. The URI of it in 'uri' */
    bool WriteManifest( const PATCHER::CReleaseManifest& manifest, const STestKey& key, CORE::CString& filePath, CORE::CString& uri, CORE::CDynamicBuffer& bytes );

    /** Writes the pointer given, signed, at the place of the pointer */
    bool WritePointer( const PATCHER::CChannelPointer& pointer, const STestKey& key, CORE::CDynamicBuffer& bytes );

    /** Writes bytes and their signature as the document kind */
    static bool WriteSigned( const CORE::CString& filePath, const CORE::CDynamicBuffer& bytes, PATCHER::CSignedDocument::TDocumentKind kind, const STestKey& key );

    /** What the latest publish wrote */
    const CORE::CDynamicBuffer& GetLastManifestBytes( void ) const;
    const CORE::CDynamicBuffer& GetLastPointerBytes( void ) const;
    const CORE::CString& GetLastManifestFilePath( void ) const;
    const CORE::CString& GetLastManifestUri( void ) const;
    const PATCHER::CChannelPointer& GetLastPointer( void ) const;

    /** Settings of a mount: the pointer document itself, the repository root with product and channel, the latest manifest */
    TViewSettings MakePointerSettings( void ) const;
    TViewSettings MakeRootSettings( void ) const;
    TViewSettings MakeManifestSettings( void ) const;

    private:

    TESTFW::CScopedTestDir m_dir;
    STestKey m_key;
    STestKey m_otherKey;
    bool m_usable;
    TFileVector m_files;
    CORE::CDynamicBuffer m_lastManifestBytes;
    CORE::CDynamicBuffer m_lastPointerBytes;
    CORE::CString m_lastManifestFilePath;
    CORE::CString m_lastManifestUri;
    PATCHER::CChannelPointer m_lastPointer;
};

/** The files of the standard repository of the tests */
extern const char* const SmallFile;         /**< "a.txt": a short text, identity */
extern const char* const MidFile;           /**< "dir/b.bin": 300000 bytes, identity */
extern const char* const ZlibFile;          /**< "dir/sub/c.txt": 200000 bytes of text, zlib */
extern const char* const RangeFile;         /**< "big/range.bin": 700000 bytes, identity, read by range when verifyInMemoryMaxBytes is below its size */
extern const char* const EmptyFile;         /**< "empty.bin": no bytes */
extern const char* const SharedFileA;       /**< "dup/one.bin" and "dup/two.bin": one zlib blob for both */
extern const char* const SharedFileB;
extern const char* const ExecutableFile;    /**< "bin/tool": executable */
extern const char* const UnicodeDir;        /**< "uni" */
CORE::CString UnicodeFile( void );          /**< "uni/<u umlaut>ber-<katakana fu>.txt" */

/** Adds the files of the standard repository */
void AddStandardFiles( CTestRepository& repository );

/** Flips the bits of one byte of a file on disk; false when the file is shorter */
bool CorruptFileByte( const CORE::CString& path, UInt32 offset );

/** Expects a load to fail: false load, the code, a reason, nothing served */
bool ExpectLoadFailure( const TViewSettings& settings, TLoadResult::TCode expectedCode, const char* caseName );

} /* namespace PatcherViewTest */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_PATCHER_TESTAPP_TESTPATCHERVIEWUTILS_H ? */
