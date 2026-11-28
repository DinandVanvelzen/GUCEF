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

#ifndef GUCEF_PATCHER_TESTAPP_TESTPUBLISHERFIXTURE_H
#define GUCEF_PATCHER_TESTAPP_TESTPUBLISHERFIXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#include "gucefPATCHER_CChannelPointer.h"
#define GUCEF_PATCHER_CCHANNELPOINTER_H
#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHER_H
#include "gucefPATCHER_CReleasePublisher.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHER_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PatcherTest {

using namespace GUCEF;

/**
 *  A source tree and a repository on disk for the publisher tests: a scratch directory with the directories 'source'
 *  and 'repository', each mounted in the VFS under a unique name, and a signing key made for the fixture.
 *  The source is written with the file functions of gucefCORE (the test is the outside world); the publisher sees
 *  it through the VFS. Everything is unmounted and deleted by the destructor.
 */
class CPublisherFixture
{
    public:

    explicit CPublisherFixture( const char* name );

    ~CPublisherFixture();

    /** The mounts are there and the key was made */
    bool IsReady( void ) const;

    const CORE::CString& GetRootDir( void ) const;
    CORE::CString GetSourceDir( void ) const;
    CORE::CString GetRepositoryDir( void ) const;
    const CORE::CString& GetSourceVfsPath( void ) const;
    const CORE::CString& GetRepositoryVfsPath( void ) const;

    /** A path of the operating system below the source or the repository */
    CORE::CString SourceFile( const CORE::CString& relativePath ) const;
    CORE::CString RepositoryFile( const CORE::CString& relativePath ) const;

    bool WriteSourceFile( const CORE::CString& relativePath, const CORE::CString& content ) const;
    bool WriteSourceBytes( const CORE::CString& relativePath, const void* data, UInt32 size ) const;

    /** A file of pseudo random bytes from the seed, written in pieces */
    bool WritePseudoRandomFile( const CORE::CString& relativePath, UInt64 size, UInt32 seed ) const;

    /** A file of zeros that has its last byte only: sparse where the file system can */
    bool WriteSparseFile( const CORE::CString& relativePath, UInt64 size ) const;

    bool SetExecutable( const CORE::CString& relativePath ) const;

    bool DeleteSourceFile( const CORE::CString& relativePath ) const;

    /** Settings of a publish of the source into the repository, with a fixed creation time */
    PATCHER::CReleasePublisherSettings MakeSettings( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence ) const;

    bool Publish( const PATCHER::CReleasePublisherSettings& settings, PATCHER::CReleasePublishResult& result ) const;

    /** Publishes with the strategies that make the deltas of packs */
    bool Publish( const PATCHER::CReleasePublisherSettings& settings, PATCHER::CReleasePublishResult& result, const PATCHER::CContentUpdateRegistry* registry ) const;

    const UInt8* GetSeed( void ) const;
    const CORE::CString& GetPublicKeyHex( void ) const;
    const PATCHER::CTrustedKeySet& GetTrustedKeys( void ) const;

    PATCHER::CReleaseRepository GetRepository( void ) const;

    /** Files below blobs/: the blobs, the leaf hash files, the temporary files */
    UInt32 CountBlobs( void ) const;
    UInt32 CountTreeFiles( void ) const;
    UInt32 CountTemporaryFiles( void ) const;

    bool ReadRepositoryFile( const CORE::CString& relativePath, CORE::CDynamicBuffer& bytes ) const;
    bool WriteRepositoryFile( const CORE::CString& relativePath, const CORE::CDynamicBuffer& bytes ) const;
    bool DeleteRepositoryFile( const CORE::CString& relativePath ) const;

    /** Verifies the repository with the key of the fixture */
    bool VerifyRepository( bool deep, PATCHER::CRepositoryVerifier::SReport& report ) const;

    private:

    CPublisherFixture( const CPublisherFixture& src );
    CPublisherFixture& operator=( const CPublisherFixture& src );

    TESTFW::CScopedTestDir m_dir;
    CORE::CString m_sourceVfsPath;
    CORE::CString m_repositoryVfsPath;
    UInt8 m_seed[ PATCHER::CSignedDocument::PrivateKeySeedSize ];
    CORE::CString m_publicKeyHex;
    PATCHER::CTrustedKeySet m_keys;
    bool m_ready;
};

/** The SHA-256 of a file of the operating system as hex; empty when it cannot be read */
CORE::CString Sha256OfFile( const CORE::CString& path );

/** The root of the DRN hash tree of a file of the operating system, computed serially, as hex */
CORE::CString MerkleRootOfFile( const CORE::CString& path );

/** The manifest the pointer of the channel names, read from the repository and checked against its signature */
bool ReadPublishedManifest( const CPublisherFixture& fixture, const CORE::CString& product, const CORE::CString& channel,
                            PATCHER::CReleaseManifest& manifest, CORE::CDynamicBuffer& manifestBytes, PATCHER::CChannelPointer& pointer );

} /* namespace PatcherTest */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_TESTAPP_TESTPUBLISHERFIXTURE_H ? */
