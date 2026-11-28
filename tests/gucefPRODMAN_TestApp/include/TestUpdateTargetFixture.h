/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETFIXTURE_H
#define GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETFIXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CISERVICECONTROL_H
#include "gucefCORE_CIServiceControl.h"
#define GUCEF_CORE_CISERVICECONTROL_H
#endif /* GUCEF_CORE_CISERVICECONTROL_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_PATCHER_ITRANSFERREADHOOK_H
#include "gucefPATCHER_ITransferReadHook.h"
#define GUCEF_PATCHER_ITRANSFERREADHOOK_H
#endif /* GUCEF_PATCHER_ITRANSFERREADHOOK_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATE_H
#include "gucefPATCHER_CInstallState.h"
#define GUCEF_PATCHER_CINSTALLSTATE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATE_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#include "gucefPRODMAN_CUpdateCoordinator.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H
#include "gucefPRODMAN_IUpdateHealthProbeFactory.h"
#define GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H
#endif /* GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the update coordinator tests share: scratch directories mounted in the VFS (one per install and one per
 *  release source), a release source that is a plain directory with the documents of the engine, a fake service
 *  control, a scripted health probe factory and helpers that pump a coordinator.
 *
 *  The release source is the minimum of the engine's own fixture (tests/gucefPATCHER_TestApp TestReleaseSource):
 *  the files of the release under the source's mount and .release/manifest.json and .release/pointer.json.
 */
namespace UpdateTest {

using namespace GUCEF;

extern const char* JsonCodec;

/** Loads the plugins the tests need (JSON); false when the JSON codec is not there */
bool PrepareCodecs( void );

/** PrepareCodecs() and the Ed25519 signature codec of the signed documents of the product layer; false when one is not there */
bool PrepareProductCodecs( void );

/** A signing key of a fixed seed: signs documents and makes the key set that trusts it */
class CTestKey
{
    public:

    explicit CTestKey( UInt8 fill );

    const UInt8* GetSeed( void ) const;

    const CORE::CString& GetPublicKeyHex( void ) const;

    const CORE::CString& GetKeyId( void ) const;

    /** The set of keys that trusts this key for the period (0: no limit) */
    PATCHER::CTrustedKeySet MakeKeySet( UInt64 validFromUtc = 0, UInt64 validToUtc = 0 ) const;

    private:

    UInt8 m_seed[ PATCHER::CSignedDocument::PrivateKeySeedSize ];
    CORE::CString m_publicKeyHex;
    CORE::CString m_keyId;
};

/** The bytes of a document through the JSON codec */
bool DocumentBytes( const CORE::CIDataNodeSerializable& document, CORE::CDynamicBuffer& bytes );

/** Signs the bytes as the kind of document with the key: the signature file as published beside the document */
bool SignBytes( const CORE::CDynamicBuffer& bytes, PATCHER::CSignedDocument::TDocumentKind kind, const CTestKey& key, CORE::CDynamicBuffer& signatureFile );

/** Writes the document and, when a key is given, its signature file ("<path>.sig"), atomically, at a VFS path */
bool WriteSignedDocument( const CORE::CString& vfsPath, const CORE::CIDataNodeSerializable& document, PATCHER::CSignedDocument::TDocumentKind kind, const CTestKey* key );

bool IsCodecAvailable( const char* codecName );

/** UTC milliseconds now */
UInt64 NowUtcMs( void );

/** A file of a release */
struct SReleaseFile
{
    CORE::CString path;
    CORE::CString content;
    bool executable;

    SReleaseFile( void ) : path(), content(), executable( false ) {}
    SReleaseFile( const CORE::CString& p, const CORE::CString& c, bool x = false ) : path( p ), content( c ), executable( x ) {}
};
typedef GUCEF::vector< SReleaseFile > TReleaseFileVector;

/** The SHA-256 of the bytes of the text, as 64 lower case hex digits */
CORE::CString Sha256OfText( const CORE::CString& text );

/** A release of the given sequence with files whose content tells the sequence; also a file with a multi byte name */
TReleaseFileVector MakeReleaseFiles( UInt64 sequence, UInt32 extraFiles = 0, UInt32 extraFileSize = 0 );

/** A scratch directory (CScopedTestDir) mounted writeable in the global VFS under a unique mount path */
class CScratchDir
{
    public:

    explicit CScratchDir( const CORE::CString& name );

    ~CScratchDir();

    bool IsMounted( void ) const;

    /** The VFS path of the mount */
    const CORE::CString& GetRoot( void ) const;

    /** The file system path of a relative path, the directory itself for empty */
    CORE::CString DiskPath( const CORE::CString& relativePath = CORE::CString::Empty ) const;

    bool WriteFile( const CORE::CString& relativePath, const CORE::CString& content );

    bool ReadFile( const CORE::CString& relativePath, CORE::CString& content ) const;

    bool FileExists( const CORE::CString& relativePath ) const;

    /** Whether a file below the relative directory has a name with the suffix */
    bool HasFileWithSuffix( const CORE::CString& relativeDir, const CORE::CString& suffix ) const;

    private:

    CScratchDir( const CScratchDir& src );
    CScratchDir& operator=( const CScratchDir& src );

    TESTFW::CScopedTestDir m_dir;
    CORE::CString m_archiveName;
    CORE::CString m_root;
    bool m_mounted;
};

/** The files of one component of a release, with its owner (PATCHER::CReleaseComponent::OwnershipLauncher or OwnershipStore) */
struct SReleaseComponent
{
    CORE::CString name;
    CORE::CString ownership;
    TReleaseFileVector files;

    SReleaseComponent( void ) : name(), ownership(), files() {}
    SReleaseComponent( const CORE::CString& n, const CORE::CString& o, const TReleaseFileVector& f ) : name( n ), ownership( o ), files( f ) {}
};
typedef GUCEF::vector< SReleaseComponent > TReleaseComponentVector;

/** A release source: a plain directory in the VFS that holds one release (the newest published) */
class CReleaseSourceDir
{
    public:

    explicit CReleaseSourceDir( const CORE::CString& name );

    const CORE::CString& GetPrefix( void ) const;

    CScratchDir& Dir( void );

    /**
     *  Writes the files and the documents of a release; files of an earlier release stay, they are not in the manifest
     *
     *  @param manifestSha256 receives the SHA-256 of the manifest bytes, the digest an order names
     */
    bool Publish( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence, const TReleaseFileVector& files,
                  CORE::CString* manifestSha256 = GUCEF_NULL );

    /** Publish() for a release of several components, each with its owner */
    bool PublishComponents( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence, const TReleaseComponentVector& components,
                            CORE::CString* manifestSha256 = GUCEF_NULL );

    /** A delta file of a pack: the versions it leads between and its content */
    struct SPackDeltaSpec
    {
        CORE::CString fromVersion;
        CORE::CString toVersion;
        CORE::CString content;
        SPackDeltaSpec( void ) : fromVersion(), toVersion(), content() {}
        SPackDeltaSpec( const CORE::CString& from, const CORE::CString& to, const CORE::CString& text ) : fromVersion( from ), toVersion( to ), content( text ) {}
    };
    typedef GUCEF::vector< SPackDeltaSpec > TPackDeltaSpecVector;

    /**
     *  Publishes a release as Publish() does, and says that the file 'packPath' of it (one of the files) is a pack of the kind
     *  "guppack" at the version given, with the delta files given as its links (written where the release view serves them)
     */
    bool PublishWithPack( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence, const TReleaseFileVector& files,
                          const CORE::CString& packPath, const CORE::CString& packVersion, const TPackDeltaSpecVector& deltas,
                          CORE::CString* manifestSha256 = GUCEF_NULL );

    /** Takes the release away: nothing is published any more, a source that is not there (the repository is unreachable) */
    void Withdraw( void );

    private:

    CScratchDir m_dir;
};

/** An install: a scratch directory mounted in the VFS */
class CInstallDir : public CScratchDir
{
    public:

    explicit CInstallDir( const CORE::CString& name );

    /** The content directory of a side by side install, relative to the root: "current" */
    static CORE::CString ContentDir( void );

    /** Whether the content of the install is exactly the files given (side by side: below current) */
    bool HasRelease( const TReleaseFileVector& files, CORE::CString& difference ) const;

    /** The install state as the engine keeps it */
    PATCHER::CInstallState LoadState( void ) const;
};

/**
 *  A service control that records every call, keeps a state per service and can be told to fail. A stop of a
 *  service with a main process (a real child of the test) that is told to fail keeps failing while that process
 *  runs, as a service manager waiting for a process that does not end does; once the process is gone it succeeds.
 *  A start can write a file on the file system (a health file). Thread safe.
 */
class CFakeServiceControl : public CORE::CIServiceControl
{
    public:

    CFakeServiceControl( void );

    virtual ~CFakeServiceControl();

    virtual bool GetState( const CORE::CString& serviceName, TServiceState& state ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetMainProcessId( const CORE::CString& serviceName, CORE::TProcessId& processId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Start( const CORE::CString& serviceName, UInt32 timeoutInMs = 30000 ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Stop( const CORE::CString& serviceName, UInt32 timeoutInMs = 30000 ) GUCEF_VIRTUAL_OVERRIDE;

    /** The calls so far as "stop:<name>", "start:<name>", "pid:<name>", "state:<name>", separated by ',' */
    CORE::CString Calls( void ) const;

    /** Only the stops and starts */
    CORE::CString StopsAndStarts( void ) const;

    void ClearCalls( void );

    /** Stops of the service fail (while its main process runs, when it has one) */
    void SetStopFails( const CORE::CString& serviceName, bool fails );

    /** The next this many starts of the service fail */
    void FailNextStarts( const CORE::CString& serviceName, UInt32 count );

    void SetMainProcessId( const CORE::CString& serviceName, CORE::TProcessId pid );

    /** A start of the service writes this file (file system path) */
    void SetStartWritesFile( const CORE::CString& serviceName, const CORE::CString& diskPath );

    void SetRunning( const CORE::CString& serviceName, bool running );

    bool IsRunning( const CORE::CString& serviceName ) const;

    /** How long each stop and start takes, to stretch applies */
    void SetCallDelayMs( UInt32 delayMs );

    private:

    void Record( const CORE::CString& call );

    CORE::CString::StringVector m_calls;
    CORE::CString::StringSet m_running;
    CORE::CString::StringSet m_stopFails;
    GUCEF::map< CORE::CString, UInt32 > m_startFailures;
    GUCEF::map< CORE::CString, CORE::TProcessId > m_mainPids;
    CORE::CString::StringMap m_startFiles;
    UInt32 m_callDelayMs;
    mutable MT::CMutex m_lock;
};

/** A probe that answers what it is told */
class CScriptedProbe : public PATCHER::IUpdateHealthProbe
{
    public:

    explicit CScriptedProbe( THealth health ) : PATCHER::IUpdateHealthProbe(), m_health( health ) {}

    virtual THealth Check( UInt64 nowMs, CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE
    {
        detail = "the scripted probe says " + CORE::CString( HealthToString( m_health ) );
        return m_health;
    }

    private:

    THealth m_health;
};

/** Makes scripted probes: healthy, unless the target id is told to be unhealthy */
class CScriptedProbeFactory : public PRODMAN::IUpdateHealthProbeFactory
{
    public:

    CScriptedProbeFactory( void );

    virtual ~CScriptedProbeFactory();

    void SetUnhealthy( const CORE::CString& targetId, bool unhealthy );

    virtual PATCHER::IUpdateHealthProbe* CreateHealthProbe( const PRODMAN::CUpdateTargetSettings& target, UInt64 applyStartUtcMs, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyHealthProbe( PATCHER::IUpdateHealthProbe* probe ) GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetCreated( void ) const;

    UInt32 GetDestroyed( void ) const;

    private:

    CORE::CString::StringSet m_unhealthy;
    UInt32 m_created;
    UInt32 m_destroyed;
    mutable MT::CMutex m_lock;
};

/** Makes every read from a source take a while, so a prepare can be caught in the middle */
class CSlowReadHook : public PATCHER::ITransferReadHook
{
    public:

    explicit CSlowReadHook( UInt32 delayMs ) : PATCHER::ITransferReadHook(), m_delayMs( delayMs ), m_reads( 0 ), m_lock() {}

    virtual bool OnSourceRead( const CORE::CString& sourcePrefix, const CORE::CString& path, UInt64 offset, UInt32 bytes ) GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetReads( void ) const;

    private:

    UInt32 m_delayMs;
    UInt32 m_reads;
    mutable MT::CMutex m_lock;
};

/** The settings of a target of the tests: side by side, small timeouts and retries, test pools */
PRODMAN::CUpdateTargetSettings MakeTarget( const CORE::CString& id                  ,
                                           const CORE::CString& product             ,
                                           const CInstallDir& install               ,
                                           const CReleaseSourceDir& source          ,
                                           PRODMAN::CUpdateTargetSettings::TTargetKind kind = PRODMAN::CUpdateTargetSettings::TARGETKIND_SERVICE );

/** What a pump waits for */
class CCondition
{
    public:
    virtual ~CCondition() {}
    virtual bool IsMet( void ) = 0;
};

/** The target is idle in the state */
class CTargetStateIs : public CCondition
{
    public:
    CTargetStateIs( PRODMAN::CUpdateTarget& target, PRODMAN::CUpdateTarget::TState state ) : m_target( target ), m_state( state ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return !m_target.IsBusy() && m_state == m_target.GetState(); }
    private:
    PRODMAN::CUpdateTarget& m_target;
    PRODMAN::CUpdateTarget::TState m_state;
};

/** The target runs no job */
class CTargetIdle : public CCondition
{
    public:
    explicit CTargetIdle( PRODMAN::CUpdateTarget& target ) : m_target( target ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return !m_target.IsBusy(); }
    private:
    PRODMAN::CUpdateTarget& m_target;
};

/** No target of the coordinator runs a job and no request waits */
class CCoordinatorIdle : public CCondition
{
    public:
    explicit CCoordinatorIdle( PRODMAN::CUpdateCoordinator& coordinator ) : m_coordinator( coordinator ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE;
    private:
    PRODMAN::CUpdateCoordinator& m_coordinator;
};

/** Pumps the pulse generator and a standalone target until the condition holds; false on the time out */
bool PumpTargetUntil( CORE::PulseGeneratorPtr pulse, PRODMAN::CUpdateTarget& target, CCondition& condition, UInt32 timeoutMs = 60000, UInt64 fixedNowUtcMs = 0 );

/**
 *  Pumps the pulse generator and the coordinator (and the extra pump, when given) until the condition holds; false on
 *  the time out. The coordinator is given fixedNowUtcMs as its time when it is not 0, else the real UTC time
 */
bool PumpCoordinatorUntil( CORE::PulseGeneratorPtr pulse, PRODMAN::CUpdateCoordinator& coordinator, CCondition& condition,
                           UInt32 timeoutMs = 60000, UInt64 fixedNowUtcMs = 0 );

/** Pumps a while */
void PumpCoordinatorFor( CORE::PulseGeneratorPtr pulse, PRODMAN::CUpdateCoordinator& coordinator, UInt32 milliseconds, UInt64 fixedNowUtcMs = 0 );

/** A process that sleeps for a minute: its executable and arguments */
void GetSleeperCommand( CORE::CString& exe, CORE::CProcess::TStringVector& args );

} /* namespace UpdateTest */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETFIXTURE_H ? */
