/*
 *  GUPPatchingService_TestApp: Application for testing GUPPatchingService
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

#ifndef GUPPATCHINGSERVICE_TESTAPP_TESTGUPFIXTURE_H
#define GUPPATCHINGSERVICE_TESTAPP_TESTGUPFIXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHER_H
#include "gucefPATCHER_CReleasePublisher.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHER_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHER_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GupTest {

using namespace GUCEF;

/** "café" in UTF-8, for the names of paths in the tests */
#define GUPTEST_CAFE "caf\xC3\xA9"

/** Loads the plugins the tests need in this process (JSON, ed25519); false when one is not there */
bool PrepareCodecs( void );

/** The built tool beside the test application, empty when it is not there */
CORE::CString FindTool( void );

/** What a run of the tool gave */
struct SToolRun
{
    Int32 exitCode;             /**< -1000 when it could not be started or did not end in time */
    CORE::CString output;       /**< its standard output and error, the console answers of a verb */

    SToolRun( void ) : exitCode( -1000 ), output() {}

    bool Has( const CORE::CString& text ) const;
};

/** What a test keeps going while it waits for the tool (an in-process hub the tool talks to) */
class CIToolWaitPump
{
    public:
    virtual ~CIToolWaitPump() {}
    virtual void Pump( void ) = 0;
};

/**
 *  Runs the tool to its end with the arguments, its console on standard error (GUCEF_CONSOLE_LOGGER=stderr, read
 *  through a pipe, so no window and no terminal output), and collects what it wrote; 'pump' (may be GUCEF_NULL) is
 *  pumped while it waits
 */
bool RunTool( const CORE::CProcess::TStringVector& arguments, SToolRun& run, UInt32 timeoutMs = 180000, CIToolWaitPump* pump = GUCEF_NULL );

/** As RunTool() for the executable at the path: the publisher tool is run this way */
bool RunToolFile( const CORE::CString& tool, const CORE::CProcess::TStringVector& arguments, SToolRun& run, UInt32 timeoutMs = 180000, CIToolWaitPump* pump = GUCEF_NULL );

/** The executable with the name beside the test application, empty when it is not there */
CORE::CString FindNamedTool( const CORE::CString& name );

/** A text file of the file system; empty when it is not there */
CORE::CString ReadTextFile( const CORE::CString& path );

bool WriteTextFile( const CORE::CString& path, const CORE::CString& text );

/** Whether a file below the directory, at any depth, has a name that ends with the suffix */
bool HasFileEndingWith( const CORE::CString& directory, const CORE::CString& suffix );

/** The JSON object in the output of a verb (from the first '{' to the last '}'), parsed */
bool ParseJsonOutput( const CORE::CString& output, CORE::CDataNode& root );

/** The object of the target with the id in the "targets" list of a status, GUCEF_NULL when there is none */
const CORE::CDataNode* FindStatusTarget( const CORE::CDataNode& status, const CORE::CString& targetId );

/** A target of the settings a test writes */
struct STargetSpec
{
    CORE::CString id;
    CORE::CString product;
    CORE::CString serviceName;                  /**< a service of the fake systemctl; empty for kind none */
    CORE::CString::StringVector dependsOn;
    CORE::CString healthFile;                   /**< relative path of a file health check; empty for none */
    UInt32 healthTimeoutMs;
    bool updateOnStart;
    CORE::CString policy;                       /**< "automatic" (the default), "downloadOnly" or "manual" */
    CORE::CString forcePush;                    /**< "accept" or "refuse"; empty: not written (the default of the settings) */
    bool selfUpdate;                            /**< the target is the service itself: its apply is handed to the helper */
    CORE::CString launch;                       /**< the JSON object of the launch plan; empty: the target has none */
    CORE::CString engineJson;                   /**< the JSON object of the child "engine" (the advanced settings of the engine, for example "packDelta"); empty: not written */

    STargetSpec( void ) : id(), product(), serviceName(), dependsOn(), healthFile(), healthTimeoutMs( 1500 ), updateOnStart( false ), policy( "automatic" ), forcePush(), selfUpdate( false ), launch(), engineJson() {}
};
typedef GUCEF::vector< STargetSpec > TTargetSpecVector;

/** The settings a test writes */
struct SConfigSpec
{
    TTargetSpecVector targets;
    CORE::CString trustedKey;                   /**< empty: the key of the world */
    CORE::CString repositoryUri;                /**< empty: the repository of the world */
    UInt32 refreshIntervalMs;                   /**< 0: never */
    UInt32 retryInitialMs;
    bool healthHttp;
    UInt16 healthPort;
    CORE::CString hubSection;                   /**< the JSON object of the section Hub; empty: no section */
    CORE::CString selfUpdateSection;            /**< the JSON object of the section SelfUpdate; empty: no section */
    CORE::CString contentUpdateSection;         /**< the JSON object of the section contentUpdate (what the guppack strategy trusts); empty: no section */

    SConfigSpec( void ) : targets(), trustedKey(), repositoryUri(), refreshIntervalMs( 0 ), retryInitialMs( 1000 ), healthHttp( false ), healthPort( 0 ), hubSection(), selfUpdateSection(), contentUpdateSection() {}
};

/**
 *  The world of a test of the tool: a scratch directory (with a multi byte name) holding a release repository that
 *  is published to with PATCHER::CReleasePublisher and a key of the world, the install directories of the targets,
 *  a fake systemctl that keeps the state of its services in files and records every stop and start in a log, and
 *  the settings file of the tool. Removed by the destructor.
 */
class CServiceWorld
{
    public:

    explicit CServiceWorld( const CORE::CString& name );

    ~CServiceWorld();

    /** The scratch directory, the key and the fake systemctl are there */
    bool IsReady( void ) const;

    const CORE::CString& GetRoot( void ) const;

    CORE::CString GetRepositoryDir( void ) const;

    /** file:// URI of the repository root, with the trailing '/' */
    CORE::CString GetRepositoryUri( void ) const;

    /** The install directory of a target */
    CORE::CString GetInstallDir( const CORE::CString& targetId ) const;

    /** A file of the active release of a target (side by side: below "current") */
    CORE::CString GetInstalledFile( const CORE::CString& targetId, const CORE::CString& relativePath ) const;

    const CORE::CString& GetPublicKeyHex( void ) const;

    /**
     *  Publishes release 'sequence' of the product on the channel "stable": files whose content names the product and
     *  sequence; 'manifestSha256' (may be GUCEF_NULL) receives the digest of the manifest, what a force push order names
     */
    bool Publish( const CORE::CString& product, UInt64 sequence, CORE::CString* manifestSha256 = GUCEF_NULL );

    /**
     *  Publishes a release as Publish() does, with one more file, data/game.guppack, whose bytes are given; the publisher makes the delta
     *  of the pack against the previous release with the strategies of the registry and the policy of the pack settings (its scratch
     *  directory is made in the world)
     */
    bool PublishWithPack( const CORE::CString& product, UInt64 sequence, const CORE::CDynamicBuffer& pack, const PATCHER::CContentUpdateRegistry* registry,
                          const PATCHER::CPackDeltaPublishSettings& packDelta, PATCHER::CReleasePublishResult& result );

    /** The content of the file data/config.txt of a release */
    static CORE::CString ConfigTextOf( const CORE::CString& product, UInt64 sequence );

    /** The relative paths of the files of every release */
    static void GetReleaseFilePaths( CORE::CString::StringVector& paths );

    /** Whether the install of the target holds exactly the release */
    bool HasInstalledRelease( const CORE::CString& targetId, const CORE::CString& product, UInt64 sequence ) const;

    /** Makes a service of the fake systemctl, running or not */
    bool AddService( const CORE::CString& name, bool running );

    bool IsServiceRunning( const CORE::CString& name ) const;

    /** The stops and starts the fake systemctl got, as "stop:a,start:a" */
    CORE::CString GetControlCalls( void ) const;

    void ClearControlCalls( void );

    /** Writes the settings file of the spec */
    bool WriteConfig( const SConfigSpec& spec );

    const CORE::CString& GetConfigPath( void ) const;

    /** The arguments of a run of a verb with the settings of the world and a log file of its own */
    CORE::CProcess::TStringVector Arguments( const char* verb, const CORE::CString& target = CORE::CString::Empty );

    /** Runs the verb; its exit code, the output in 'run' */
    Int32 Run( const char* verb, const CORE::CString& target, SToolRun& run );

    private:

    CServiceWorld( const CServiceWorld& src );
    CServiceWorld& operator=( const CServiceWorld& src );

    bool WriteFakeSystemctl( void );

    TESTFW::CScopedTestDir m_dir;
    CORE::CString m_root;
    CORE::CString m_publicKeyHex;
    UInt8 m_seed[ PATCHER::CSignedDocument::PrivateKeySeedSize ];
    CORE::CString m_configPath;
    UInt32 m_runs;
    bool m_ready;
};

} /* namespace GupTest */

/*-------------------------------------------------------------------------*/

#endif /* GUPPATCHINGSERVICE_TESTAPP_TESTGUPFIXTURE_H ? */
