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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#include "gucefPRODMAN_CUpdateServiceSettings.h"
#define GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H ? */

#include "TestUpdateTargetFixture.h"
#include "TestUpdateServiceSettings.h"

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

using namespace GUCEF;
using namespace GUCEF::PRODMAN;
using namespace UpdateTest;

namespace {

/** "café" in UTF-8: a repository id and paths with a multi byte character */
#define CAFE "caf\xC3\xA9"

const char* KeyA = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";

/*-------------------------------------------------------------------------*/

/** The settings of a service of two targets over three repositories, as a settings file has them */
CORE::CString
ExampleJson( void )
{
    return CORE::CString(
        "{"
        "  \"pulseIntervalMs\": 50,"
        "  \"shutdownApplyWaitMs\": 30000,"
        "  \"Pools\": { \"maxParallelPrepares\": 3, \"cpuPool\": \"gup.cpu\", \"cpuThreads\": 2, \"jobPool\": \"gup.job\" },"
        "  \"Repositories\": ["
        "    { \"id\": \"" CAFE "\", \"type\": \"patcher\", \"pointerUri\": \"file:///srv/" CAFE "/repo/\", \"product\": \"gucef-mcp\","
        "      \"channel\": \"stable\", \"trustedKeys\": \"" ) + KeyA + "\", \"minimumSequence\": 4, \"refreshIntervalMs\": 60000 },"
        "    { \"id\": \"mirror\", \"pointerUri\": \"https://mirror.example.org/repo/\", \"product\": \"gucef-mcp\", \"channel\": \"stable\","
        "      \"trustedKeysFile\": \"config/keys.txt\", \"mountPath\": \"mirrors/one\", \"retryInitialMs\": 1000, \"retryMaxMs\": 8000 },"
        "    { \"id\": \"lab\", \"manifestUri\": \"file:///srv/lab/gucef-lablink/manifests/7-x.json\", \"trustedKeys\": \"" + KeyA + "\","
        "      \"blobBase\": \"file:///srv/lab/blobs/\" }"
        "  ],"
        "  \"Targets\": ["
        "    { \"id\": \"mcp\", \"installPath\": \"/opt/gucef-mcp-" CAFE "\", \"repositories\": [ \"" CAFE "\", \"mirror\" ], \"kind\": \"service\","
        "      \"serviceName\": \"gucef-mcp\", \"updateOnStart\": true },"
        "    { \"id\": \"lablink\", \"product\": \"gucef-lablink\", \"installPath\": \"/opt/gucef-lablink\", \"repositories\": [ \"lab\" ],"
        "      \"kind\": \"service\", \"serviceName\": \"gucef-lablink\", \"dependsOn\": [ \"mcp\" ], \"healthType\": \"file\","
        "      \"healthParams\": { \"relativePath\": \"run/healthy\" }, \"installRoot\": \"lab/install\" }"
        "  ],"
        "  \"ServiceControl\": { \"command\": \"/usr/bin/systemctl\", \"scope\": \"user\" },"
        "  \"Health\": { \"httpEnabled\": true, \"port\": 0, \"checkDetails\": \"included\" },"
        "  \"Hub\": { \"enabled\": false, \"discovery\": \"explicit\", \"addresses\": [ \"hub.lab:47810\" ], \"key\": \"" + KeyA + "\" },"
        "  \"Logging\": { \"logFile\": \"/var/log/gup-" CAFE ".txt\", \"minimalLogLevel\": 0, \"maxRolloverFiles\": 3 }"
        "}";
}

/*-------------------------------------------------------------------------*/

bool
JsonToNode( const CORE::CString& json, CORE::CDataNode& node )
{
    CORE::CDynamicBuffer bytes;
    bytes.Append( json.C_String(), json.ByteSize() > 0 ? json.ByteSize() - 1 : 0 );
    node.Clear();
    return PATCHER::CVfsDocumentFile::BytesToNode( bytes, JsonCodec, node );
}

/*-------------------------------------------------------------------------*/

/** Loads the JSON; false when it does not parse or the settings refuse it, with the reason */
bool
LoadJson( const CORE::CString& json, CUpdateServiceSettings& settings, CORE::CString& error )
{
    CORE::CDataNode node;
    if ( !JsonToNode( json, node ) )
    {
        error = "the JSON does not parse";
        return false;
    }
    settings = CUpdateServiceSettings();
    return settings.Load( node, error );
}

/*-------------------------------------------------------------------------*/

/** The example with one piece of text replaced; the replaced text has to be in it */
CORE::CString
ExampleWith( const CORE::CString& what, const CORE::CString& with )
{
    const CORE::CString example = ExampleJson();
    if ( example.HasSubstr( what ) < 0 )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateServiceSettings test: \"" << what << "\" is not in the example" );
    return example.ReplaceSubstr( what, with );
}

/*-------------------------------------------------------------------------*/

/** Whether the example with the replacement is loaded but refused by IsValid() with a reason that has the text */
bool
IsRefused( const CORE::CString& what, const CORE::CString& with, const CORE::CString& reasonHas )
{
    CUpdateServiceSettings settings;
    CORE::CString error;
    if ( !LoadJson( ExampleWith( what, with ), settings, error ) )
    {
        if ( error.HasSubstr( reasonHas ) >= 0 )
            return true;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateServiceSettings test: the load refused with \"" << error << "\", expected \"" << reasonHas << "\"" );
        return false;
    }
    if ( settings.IsValid( error ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateServiceSettings test: the settings with \"" << with << "\" are taken as valid" );
        return false;
    }
    if ( error.HasSubstr( reasonHas ) >= 0 )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateServiceSettings test: refused with \"" << error << "\", expected \"" << reasonHas << "\"" );
    return false;
}

/*-------------------------------------------------------------------------*/

void
PerformParsingTests( void )
{
    GUCEF_TESTFW_TESTCASE( "UpdateServiceSettings: defaults of an empty service" )
    try
    {
        CUpdateServiceSettings settings;
        CORE::CString error;
        ASSERT_TRUE( settings.IsValid( error ) );
        ASSERT_TRUE( 2 == settings.pools.maxParallelPrepares );
        ASSERT_TRUE( settings.serviceControl.scope == "system" && !settings.serviceControl.IsUserScope() );
        ASSERT_FALSE( settings.health.httpEnabled );
        ASSERT_TRUE( settings.health.bindAddress == "127.0.0.1" && CUpdateServiceSettings::DefaultHealthPort == settings.health.port );
        ASSERT_FALSE( settings.hub.enabled );
        ASSERT_TRUE( settings.hub.session == "gucef-lab" );
        ASSERT_TRUE( CUpdateServiceSettings::DefaultPulseIntervalMs == settings.pulseIntervalMs );
        ASSERT_TRUE( CUpdateServiceSettings::DefaultShutdownApplyWaitMs == settings.shutdownApplyWaitMs );

        CUpdateRepositorySettings repository;
        ASSERT_TRUE( repository.type == "patcher" );
        ASSERT_TRUE( CUpdateRepositorySettings::DefaultRetryInitialMs == repository.retryInitialMs );
        ASSERT_TRUE( CUpdateRepositorySettings::DefaultRetryMaxMs == repository.retryMaxMs );
        ASSERT_TRUE( CUpdateRepositorySettings::DefaultRefreshIntervalMs == repository.refreshIntervalMs );

        CUpdateServiceTargetSettings target;
        target.target.id = "t1";
        ASSERT_FALSE( target.updateOnStart );
        ASSERT_TRUE( target.GetEffectiveInstallRoot() == "installs/t1" );
        ASSERT_TRUE( target.GetInstallArchiveName() == "gup-install-t1" );
        ASSERT_TRUE( PATCHER::CApplyJournal::MODE_SIDE_BY_SIDE == target.target.applyMode );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateServiceSettings: the JSON form of every section is read" )
    try
    {
        CUpdateServiceSettings settings;
        CORE::CString error;
        ASSERT_TRUE( LoadJson( ExampleJson(), settings, error ) );
        ASSERT_TRUE( settings.IsValid( error ) );

        ASSERT_TRUE( 50 == settings.pulseIntervalMs && 30000 == settings.shutdownApplyWaitMs );
        ASSERT_TRUE( 3 == settings.pools.maxParallelPrepares && settings.pools.cpuPool == "gup.cpu" && 2 == settings.pools.cpuThreads );
        ASSERT_TRUE( settings.pools.jobPool == "gup.job" && settings.pools.ioPool.IsNULLOrEmpty() );

        ASSERT_TRUE( 3 == settings.repositories.size() );
        const CUpdateRepositorySettings* cafe = settings.FindRepository( CAFE );
        ASSERT_TRUE( GUCEF_NULL != cafe );
        ASSERT_TRUE( cafe->GetMountSetting( "pointerUri" ) == "file:///srv/" CAFE "/repo/" );
        ASSERT_TRUE( cafe->GetSourceUri() == "file:///srv/" CAFE "/repo/" );
        ASSERT_TRUE( cafe->GetProduct() == "gucef-mcp" && cafe->GetChannel() == "stable" );
        ASSERT_TRUE( cafe->GetMountSetting( "minimumSequence" ) == "4" );
        ASSERT_TRUE( 60000 == cafe->refreshIntervalMs );
        ASSERT_TRUE( cafe->GetEffectiveMountPath() == "repositories/" CAFE );
        ASSERT_TRUE( cafe->GetArchiveName() == "gup-repository-" CAFE );
        // the attributes of the class are no mount settings
        ASSERT_TRUE( cafe->GetMountSetting( "id" ).IsNULLOrEmpty() && cafe->GetMountSetting( "refreshIntervalMs" ).IsNULLOrEmpty() );

        const CUpdateRepositorySettings* mirror = settings.FindRepository( "mirror" );
        ASSERT_TRUE( GUCEF_NULL != mirror );
        ASSERT_TRUE( mirror->GetEffectiveMountPath() == "mirrors/one" );
        ASSERT_TRUE( 1000 == mirror->retryInitialMs && 8000 == mirror->retryMaxMs );
        ASSERT_TRUE( mirror->GetMountSetting( "trustedKeysFile" ) == "config/keys.txt" );

        // the archive settings of a mount
        const VFS::CArchiveSettings archive = cafe->GetArchiveSettings();
        ASSERT_TRUE( archive.GetArchiveType() == "patcher" );
        ASSERT_TRUE( archive.GetArchiveName() == "gup-repository-" CAFE );
        ASSERT_TRUE( archive.GetMountPath() == "repositories/" CAFE );
        ASSERT_TRUE( archive.GetActualArchivePath() == "file:///srv/" CAFE "/repo/" );
        ASSERT_FALSE( archive.GetWriteableRequested() );
        ASSERT_TRUE( archive.GetArchiveSpecificSettings().GetValueAlways( "trustedKeys" ).AsString() == KeyA );
        ASSERT_TRUE( archive.GetArchiveSpecificSettings().GetValueAlways( "product" ).AsString() == "gucef-mcp" );

        ASSERT_TRUE( 2 == settings.targets.size() );
        const CUpdateServiceTargetSettings* mcp = settings.FindTarget( "mcp" );
        ASSERT_TRUE( GUCEF_NULL != mcp );
        ASSERT_TRUE( mcp->installPath == "/opt/gucef-mcp-" CAFE );
        ASSERT_TRUE( 2 == mcp->repositories.size() && mcp->repositories[ 0 ] == CAFE && mcp->repositories[ 1 ] == "mirror" );
        ASSERT_TRUE( mcp->updateOnStart );
        ASSERT_TRUE( CUpdateTargetSettings::TARGETKIND_SERVICE == mcp->target.kind && mcp->target.serviceName == "gucef-mcp" );

        ASSERT_TRUE( settings.serviceControl.command == "/usr/bin/systemctl" && settings.serviceControl.IsUserScope() );
        ASSERT_TRUE( settings.health.httpEnabled && 0 == settings.health.port && settings.health.checkDetails == "included" );
        ASSERT_TRUE( settings.hub.discovery == "explicit" && 1 == settings.hub.addresses.size() && settings.hub.key == KeyA );
        ASSERT_TRUE( settings.logging.logFile == "/var/log/gup-" CAFE ".txt" && 0 == settings.logging.minimalLogLevel && 3 == settings.logging.maxRolloverFiles );

        CORE::CString::StringVector users;
        settings.GetTargetsOfRepository( CAFE, users );
        ASSERT_TRUE( 1 == users.size() && users[ 0 ] == "mcp" );
        settings.GetTargetsOfRepository( "nothing", users );
        ASSERT_TRUE( users.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateServiceSettings: the targets of the coordinator get their mounts, product, channel and pools" )
    try
    {
        CUpdateServiceSettings settings;
        CORE::CString error;
        ASSERT_TRUE( LoadJson( ExampleJson(), settings, error ) );

        TUpdateTargetSettingsVector targets;
        ASSERT_TRUE( settings.GetCoordinatorTargets( targets, error ) );
        ASSERT_TRUE( 2 == targets.size() );

        const CUpdateTargetSettings& mcp = targets[ 0 ];
        ASSERT_TRUE( mcp.id == "mcp" );
        ASSERT_TRUE( mcp.installRoot == "installs/mcp" );
        ASSERT_TRUE( 2 == mcp.sources.size() && mcp.sources[ 0 ] == "repositories/" CAFE && mcp.sources[ 1 ] == "mirrors/one" );
        // from the first repository
        ASSERT_TRUE( mcp.product == "gucef-mcp" && mcp.channel == "stable" );
        ASSERT_TRUE( mcp.engine.cpuThreadPoolName == "gup.cpu" && 2 == mcp.engine.cpuThreads && mcp.engine.jobThreadPoolName == "gup.job" );
        ASSERT_TRUE( mcp.engine.ioThreadPoolName == PATCHER::CProductUpdaterSettings().ioThreadPoolName );

        const CUpdateTargetSettings& lablink = targets[ 1 ];
        ASSERT_TRUE( lablink.installRoot == "lab/install" );
        ASSERT_TRUE( 1 == lablink.sources.size() && lablink.sources[ 0 ] == "repositories/lab" );
        ASSERT_TRUE( lablink.product == "gucef-lablink" && lablink.channel.IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == lablink.dependsOn.size() && lablink.dependsOn[ 0 ] == "mcp" );

        CUpdateTargetSettings single;
        ASSERT_TRUE( settings.GetCoordinatorTarget( "lablink", single ) && single.installRoot == "lab/install" );
        ASSERT_FALSE( settings.GetCoordinatorTarget( "ghost", single ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateServiceSettings: a round trip through the configuration form keeps everything" )
    try
    {
        CUpdateServiceSettings settings;
        CORE::CString error;
        ASSERT_TRUE( LoadJson( ExampleJson(), settings, error ) );

        CORE::CDataNode node;
        ASSERT_TRUE( settings.SaveConfig( node ) );
        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( PATCHER::CVfsDocumentFile::NodeToBytes( node, JsonCodec, bytes ) );
        CORE::CDataNode reread;
        ASSERT_TRUE( PATCHER::CVfsDocumentFile::BytesToNode( bytes, JsonCodec, reread ) );
        CUpdateServiceSettings copy;
        ASSERT_TRUE( copy.Load( reread, error ) );
        ASSERT_TRUE( copy.IsValid( error ) );

        ASSERT_TRUE( copy.repositories.size() == settings.repositories.size() && copy.targets.size() == settings.targets.size() );
        for ( size_t i=0; i<settings.repositories.size(); ++i )
        {
            ASSERT_TRUE( copy.repositories[ i ].id == settings.repositories[ i ].id );
            ASSERT_TRUE( copy.repositories[ i ].mountSettings == settings.repositories[ i ].mountSettings );
            ASSERT_TRUE( copy.repositories[ i ].GetEffectiveMountPath() == settings.repositories[ i ].GetEffectiveMountPath() );
        }
        TUpdateTargetSettingsVector before;
        TUpdateTargetSettingsVector after;
        ASSERT_TRUE( settings.GetCoordinatorTargets( before, error ) && copy.GetCoordinatorTargets( after, error ) );
        for ( size_t i=0; i<before.size(); ++i )
        {
            ASSERT_TRUE( before[ i ].id == after[ i ].id && before[ i ].installRoot == after[ i ].installRoot );
            ASSERT_TRUE( before[ i ].sources == after[ i ].sources && before[ i ].healthParams == after[ i ].healthParams );
        }
        ASSERT_TRUE( copy.targets[ 0 ].updateOnStart && copy.targets[ 0 ].installPath == settings.targets[ 0 ].installPath );
        ASSERT_TRUE( copy.serviceControl.scope == "user" && copy.health.checkDetails == "included" && copy.hub.addresses == settings.hub.addresses );
        ASSERT_TRUE( copy.logging.logFile == settings.logging.logFile && copy.pools.cpuPool == "gup.cpu" );

        // a copy and an assignment are the same
        CUpdateServiceSettings assigned;
        assigned = copy;
        ASSERT_TRUE( assigned.repositories.size() == 3 && assigned.FindTarget( "lablink" ) != GUCEF_NULL );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateServiceSettings: the self update, the install lock and the section SelfUpdate are read, resolved for the coordinator and kept by a round trip" )
    try
    {
        const CORE::CString json = CORE::CString(
            "{ \"Repositories\": [ { \"id\": \"gup\", \"pointerUri\": \"file:///srv/repo/\", \"product\": \"GUPPatchingService\", \"channel\": \"stable-amd64\","
            "    \"trustedKeys\": \"" ) + KeyA + "\" } ],"
            "  \"Targets\": ["
            "    { \"id\": \"self\", \"installPath\": \"/opt/gup-patching\", \"repositories\": [ \"gup\" ], \"kind\": \"service\", \"serviceName\": \"gup-patching\", \"selfUpdate\": true },"
            "    { \"id\": \"plain\", \"installPath\": \"/opt/plain\", \"repositories\": [ \"gup\" ], \"kind\": \"none\", \"installLock\": false },"
            "    { \"id\": \"own\", \"installPath\": \"/opt/own\", \"repositories\": [ \"gup\" ], \"kind\": \"none\", \"installLockPath\": \"/var/lock/own.lock\" } ],"
            "  \"SelfUpdate\": { \"launchCommand\": \"none\", \"launchOptions\": [ \"--user\", \"--quiet\" ], \"copyToHelperDirectory\": false, \"keepCopies\": 3 } }";
        CUpdateServiceSettings settings;
        CORE::CString error;
        ASSERT_TRUE( LoadJson( json, settings, error ) );
        ASSERT_TRUE( settings.IsValid( error ) );
        ASSERT_TRUE( settings.selfUpdate.launchCommand == "none" && 2 == settings.selfUpdate.launchOptions.size() && settings.selfUpdate.launchOptions[ 0 ] == "--user" );
        ASSERT_FALSE( settings.selfUpdate.copyToHelperDirectory );
        ASSERT_TRUE( 3 == settings.selfUpdate.keepCopies );
        ASSERT_TRUE( settings.targets[ 0 ].target.selfUpdate && settings.targets[ 0 ].installLock && !settings.targets[ 1 ].installLock );

        TUpdateTargetSettingsVector targets;
        ASSERT_TRUE( settings.GetCoordinatorTargets( targets, error ) && 3 == targets.size() );
        ASSERT_TRUE( targets[ 0 ].selfUpdate && targets[ 0 ].installLockPath.EndsWith( ".update.lock" ) && targets[ 0 ].installLockPath.StartsWith( "/opt/gup-patching" ) );
        ASSERT_TRUE( targets[ 1 ].installLockPath.IsNULLOrEmpty() && !targets[ 1 ].selfUpdate );
        ASSERT_TRUE( targets[ 2 ].installLockPath == "/var/lock/own.lock" );

        // the defaults: a lock, no self update, a launch command of the platform
        CUpdateServiceSettings defaults;
        ASSERT_TRUE( defaults.selfUpdate.launchCommand.IsNULLOrEmpty() && defaults.selfUpdate.copyToHelperDirectory && 1 == defaults.selfUpdate.keepCopies );
        CUpdateServiceTargetSettings plainTarget;
        ASSERT_TRUE( plainTarget.installLock && !plainTarget.target.selfUpdate && plainTarget.target.installLockPath.IsNULLOrEmpty() );

        // an unknown value of the section is refused
        CUpdateServiceSettings refused;
        ASSERT_FALSE( LoadJson( "{ \"SelfUpdate\": { \"launchCommnd\": \"x\" } }", refused, error ) );
        ASSERT_TRUE( error.HasSubstr( "launchCommnd" ) >= 0 );

        // the configuration form keeps all of it
        CORE::CDataNode node;
        ASSERT_TRUE( settings.SaveConfig( node ) );
        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( PATCHER::CVfsDocumentFile::NodeToBytes( node, JsonCodec, bytes ) );
        CORE::CDataNode reread;
        ASSERT_TRUE( PATCHER::CVfsDocumentFile::BytesToNode( bytes, JsonCodec, reread ) );
        CUpdateServiceSettings copy;
        ASSERT_TRUE( copy.Load( reread, error ) && copy.IsValid( error ) );
        ASSERT_TRUE( copy.selfUpdate.launchCommand == "none" && copy.selfUpdate.launchOptions == settings.selfUpdate.launchOptions );
        ASSERT_TRUE( !copy.selfUpdate.copyToHelperDirectory && 3 == copy.selfUpdate.keepCopies );
        ASSERT_TRUE( copy.targets[ 0 ].target.selfUpdate && !copy.targets[ 1 ].installLock && copy.targets[ 2 ].target.installLockPath == "/var/lock/own.lock" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformValidationTests( void )
{
    GUCEF_TESTFW_TESTCASE( "UpdateServiceSettings: unknown sections and values are refused when read" )
    try
    {
        ASSERT_TRUE( IsRefused( "\"Pools\":", "\"Pool\":", "Pool" ) );
        ASSERT_TRUE( IsRefused( "\"scope\": \"user\"", "\"scope\": \"user\", \"scoop\": 1", "scoop" ) );
        ASSERT_TRUE( IsRefused( "\"httpEnabled\"", "\"httpenabled\"", "httpenabled" ) );
        ASSERT_TRUE( IsRefused( "\"Logging\":", "\"Log\":", "Log" ) );
        // a mount setting is one value
        ASSERT_TRUE( IsRefused( "\"blobBase\": \"file:///srv/lab/blobs/\"", "\"blobBase\": { \"a\": 1 }", "cannot be read" ) );
        // a target with a kind that does not exist
        ASSERT_TRUE( IsRefused( "\"kind\": \"service\", \"serviceName\": \"gucef-lablink\"", "\"kind\": \"daemon\", \"serviceName\": \"gucef-lablink\"", "cannot be read" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateServiceSettings: repositories that cannot be mounted as given are refused" )
    try
    {
        ASSERT_TRUE( IsRefused( "\"refreshIntervalMs\": 60000", "\"refreshIntervalMs\": 60000, \"trustedKey\": \"x\"", "trustedKey" ) );
        ASSERT_TRUE( IsRefused( "\"blobBase\": \"file:///srv/lab/blobs/\"", "\"blobBase\": \"file:///srv/lab/blobs/\", \"pointerUri\": \"file:///x/\"", "exactly one" ) );
        ASSERT_TRUE( IsRefused( "\"trustedKeysFile\": \"config/keys.txt\",", "", "trusts no key" ) );
        ASSERT_TRUE( IsRefused( "\"product\": \"gucef-mcp\", \"channel\": \"stable\",      \"trustedKeysFile\"", "\"product\": \"gucef-mcp\", \"trustedKeysFile\"", "only one of product and channel" ) );
        ASSERT_TRUE( IsRefused( "\"minimumSequence\": 4", "\"minimumSequence\": \"four\"", "minimumSequence" ) );
        ASSERT_TRUE( IsRefused( "{ \"id\": \"mirror\"", "{ \"id\": \"" CAFE "\"", "used twice" ) );
        ASSERT_TRUE( IsRefused( "{ \"id\": \"mirror\"", "{ \"id\": \"mir ror\"", "repository id" ) );
        ASSERT_TRUE( IsRefused( "\"mountPath\": \"mirrors/one\"", "\"mountPath\": \"repositories/lab\"", "used twice" ) );
        ASSERT_TRUE( IsRefused( "\"retryInitialMs\": 1000, \"retryMaxMs\": 8000", "\"retryInitialMs\": 9000, \"retryMaxMs\": 8000", "retry interval" ) );
        ASSERT_TRUE( IsRefused( "\"retryInitialMs\": 1000", "\"retryInitialMs\": 0", "retry interval" ) );
        ASSERT_TRUE( IsRefused( "\"pointerUri\": \"https://mirror.example.org/repo/\",", "", "names no URI" ) );

        // another type takes its mount settings as they are
        CUpdateRepositorySettings other;
        other.id = "drn";
        other.type = "drn";
        other.mountSettings[ "uri" ] = "drn://hub/share";
        other.mountSettings[ "anything" ] = "goes";
        CORE::CString reason;
        ASSERT_TRUE( other.IsValid( reason ) );
        ASSERT_TRUE( other.GetSourceUri() == "drn://hub/share" );
        ASSERT_TRUE( CUpdateRepositorySettings::IsValidId( CAFE ) );
        ASSERT_FALSE( CUpdateRepositorySettings::IsValidId( "a/b" ) );
        ASSERT_FALSE( CUpdateRepositorySettings::IsValidId( "" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateServiceSettings: targets that do not fit their repositories or each other are refused" )
    try
    {
        ASSERT_TRUE( IsRefused( "\"repositories\": [ \"lab\" ]", "\"repositories\": [ \"lab\", \"nowhere\" ]", "nowhere" ) );
        ASSERT_TRUE( IsRefused( "\"installPath\": \"/opt/gucef-lablink\"", "\"installPath\": \"/opt/gucef-mcp-" CAFE "\"", "install path" ) );
        ASSERT_TRUE( IsRefused( "\"installPath\": \"/opt/gucef-lablink\",", "", "names no install path" ) );
        ASSERT_TRUE( IsRefused( "\"repositories\": [ \"lab\" ],", "", "reads from no repository" ) );
        ASSERT_TRUE( IsRefused( "\"installRoot\": \"lab/install\"", "\"installRoot\": \"repositories/lab\"", "another mount" ) );
        // the product of the target and of its repository differ
        ASSERT_TRUE( IsRefused( "\"id\": \"mcp\", \"installPath\"", "\"id\": \"mcp\", \"product\": \"other\", \"installPath\"", "holds" ) );
        // a cycle over the two targets
        ASSERT_TRUE( IsRefused( "\"serviceName\": \"gucef-mcp\",", "\"serviceName\": \"gucef-mcp\", \"dependsOn\": [ \"lablink\" ],", "->" ) );
        ASSERT_TRUE( IsRefused( "\"dependsOn\": [ \"mcp\" ]", "\"dependsOn\": [ \"ghost\" ]", "ghost" ) );
        // a target the coordinator refuses on its own
        ASSERT_TRUE( IsRefused( "\"serviceName\": \"gucef-lablink\"", "\"serviceName\": \"\"", "service name" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateServiceSettings: a repository of the source hubShare reads a share of the hub at its mount, needs the section Hub, and refuses URIs of its own" )
    try
    {
        // the mirror reads the share "releases" of the hub instead of its URI: the hub first, a file mirror after it
        const CORE::CString hubMirror = "{ \"id\": \"mirror\", \"source\": \"hubShare\", \"product\": \"gucef-mcp\", \"channel\": \"stable\","
                                        "      \"trustedKeysFile\": \"config/keys.txt\", \"mountPath\": \"mirrors/one\", \"retryInitialMs\": 1000, \"retryMaxMs\": 8000 }";
        const CORE::CString mirror = "{ \"id\": \"mirror\", \"pointerUri\": \"https://mirror.example.org/repo/\", \"product\": \"gucef-mcp\", \"channel\": \"stable\","
                                     "      \"trustedKeysFile\": \"config/keys.txt\", \"mountPath\": \"mirrors/one\", \"retryInitialMs\": 1000, \"retryMaxMs\": 8000 }";
        const CORE::CString withHub = ExampleWith( mirror, hubMirror ).ReplaceSubstr( "\"enabled\": false", "\"enabled\": true" );
        CUpdateServiceSettings settings;
        CORE::CString error;
        ASSERT_TRUE( LoadJson( withHub, settings, error ) );
        ASSERT_TRUE( settings.IsValid( error ) );
        const CUpdateRepositorySettings* repository = settings.FindRepository( "mirror" );
        ASSERT_TRUE( GUCEF_NULL != repository && repository->IsHubShareSource() && repository->GetHubShare() == CUpdateRepositorySettings::DefaultHubShare );
        ASSERT_TRUE( CUpdateRepositorySettings::GetHubShareMountPath( "releases" ) == "hub-shares/releases" );
        ASSERT_TRUE( repository->GetSourceUri() == "vfs:///hub-shares/releases/" );
        const VFS::CArchiveSettings archive = repository->GetArchiveSettings();
        ASSERT_TRUE( archive.GetActualArchivePath() == "vfs:///hub-shares/releases/" && archive.GetMountPath() == "mirrors/one" );
        ASSERT_TRUE( archive.GetArchiveSpecificSettings().GetValueAlways( "pointerUri" ).AsString() == "vfs:///hub-shares/releases/" );
        CORE::CString::StringVector shares;
        settings.GetHubShares( shares );
        ASSERT_TRUE( 1 == shares.size() && shares[ 0 ] == "releases" );
        // the repository of the uri source is not one
        ASSERT_FALSE( settings.FindRepository( "lab" )->IsHubShareSource() );

        // a share of its own name, of more bytes than characters; kept through the configuration form
        ASSERT_TRUE( LoadJson( withHub.ReplaceSubstr( "\"source\": \"hubShare\",", "\"source\": \"hubShare\", \"share\": \"rel-" CAFE "\"," ), settings, error ) );
        ASSERT_TRUE( settings.IsValid( error ) && settings.FindRepository( "mirror" )->GetSourceUri() == "vfs:///hub-shares/rel-" CAFE "/" );
        CORE::CDataNode saved;
        ASSERT_TRUE( settings.SaveConfig( saved ) );
        CUpdateServiceSettings loaded;
        ASSERT_TRUE( loaded.Load( saved, error ) && loaded.IsValid( error ) );
        ASSERT_TRUE( loaded.FindRepository( "mirror" )->IsHubShareSource() && loaded.FindRepository( "mirror" )->share == "rel-" CAFE );
        ASSERT_TRUE( loaded.FindRepository( "mirror" )->mountSettings.end() == loaded.FindRepository( "mirror" )->mountSettings.find( "pointerUri" ) );
        ASSERT_FALSE( loaded.FindRepository( "lab" )->IsHubShareSource() );

        // refused: without the section Hub, with a URI of its own, without the product and channel, a share of another
        // source, a source that is none, a share name with a path character, a share whose mount is a repository's
        ASSERT_TRUE( LoadJson( ExampleWith( mirror, hubMirror ), settings, error ) );
        ASSERT_FALSE( settings.IsValid( error ) );
        ASSERT_TRUE( error.HasSubstr( "section Hub is not enabled" ) >= 0 );
        const char* refusals[][ 3 ] =
        {
            { "\"source\": \"hubShare\",", "\"source\": \"hubShare\", \"pointerUri\": \"file:///x/\",", "names no pointerUri" },
            { "\"source\": \"hubShare\", \"product\": \"gucef-mcp\", \"channel\": \"stable\",", "\"source\": \"hubShare\",", "names the product and the channel" },
            { "\"source\": \"hubShare\",", "\"source\": \"hub\",", "the source \"hub\"" },
            { "\"source\": \"hubShare\",", "\"source\": \"hubShare\", \"share\": \"a/b\",", "path characters" },
            { "\"source\": \"hubShare\",", "\"source\": \"hubShare\", \"mountPath\": \"hub-shares/releases\",", "is the mount path of a repository" }
        };
        for ( size_t i=0; i<sizeof( refusals ) / sizeof( refusals[ 0 ] ); ++i )
        {
            ASSERT_TRUE( LoadJson( withHub.ReplaceSubstr( refusals[ i ][ 0 ], refusals[ i ][ 1 ] ).ReplaceSubstr( "\"mountPath\": \"mirrors/one\", ", "" ), settings, error ) );
            ASSERT_FALSE( settings.IsValid( error ) );
            if ( error.HasSubstr( refusals[ i ][ 2 ] ) < 0 )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateServiceSettings test: refused with \"" << error << "\", expected \"" << refusals[ i ][ 2 ] << "\"" );
            ASSERT_TRUE( error.HasSubstr( refusals[ i ][ 2 ] ) >= 0 );
        }
        ASSERT_TRUE( IsRefused( "\"blobBase\": \"file:///srv/lab/blobs/\"", "\"blobBase\": \"file:///srv/lab/blobs/\", \"share\": \"releases\"", "only a repository of the source" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateServiceSettings: the service sections are checked" )
    try
    {
        ASSERT_TRUE( IsRefused( "\"scope\": \"user\"", "\"scope\": \"global\"", "scope" ) );
        ASSERT_TRUE( IsRefused( "\"checkDetails\": \"included\"", "\"checkDetails\": \"all\"", "checkDetails" ) );
        ASSERT_TRUE( IsRefused( "\"port\": 0", "\"port\": 70000", "65535" ) );
        ASSERT_TRUE( IsRefused( "\"discovery\": \"explicit\"", "\"discovery\": \"dns\"", "discovery" ) );
        ASSERT_TRUE( IsRefused( "[ \"hub.lab:47810\" ]", "[ \"hub.lab\" ]", "host:port" ) );
        ASSERT_TRUE( IsRefused( "[ \"hub.lab:47810\" ]", "[ \"hub.lab:0\" ]", "host:port" ) );
        ASSERT_TRUE( IsRefused( "\"key\": \"0123", "\"key\": \"x123", "64 hex digits" ) );
        ASSERT_TRUE( IsRefused( "\"enabled\": false, \"discovery\": \"explicit\", \"addresses\": [ \"hub.lab:47810\" ]", "\"enabled\": true, \"discovery\": \"explicit\", \"addresses\": [ ]", "names none" ) );
        ASSERT_TRUE( IsRefused( "\"maxParallelPrepares\": 3", "\"maxParallelPrepares\": 0", "maxParallelPrepares" ) );
        ASSERT_TRUE( IsRefused( "\"pulseIntervalMs\": 50", "\"pulseIntervalMs\": 0", "pulseIntervalMs" ) );
        ASSERT_TRUE( IsRefused( "\"shutdownApplyWaitMs\": 30000", "\"shutdownApplyWaitMs\": 90000000", "shutdownApplyWaitMs" ) );

        // an enabled hub with explicit addresses is valid settings, even though this version makes no connection
        CUpdateServiceSettings settings;
        CORE::CString error;
        // an empty value of the file keeps the default address: only the model can lose it
        ASSERT_TRUE( LoadJson( ExampleJson(), settings, error ) && settings.IsValid( error ) );
        settings.health.bindAddress.Clear();
        ASSERT_FALSE( settings.IsValid( error ) );
        ASSERT_TRUE( error.HasSubstr( "bindAddress" ) >= 0 );

        ASSERT_TRUE( LoadJson( ExampleWith( "\"enabled\": false", "\"enabled\": true" ), settings, error ) );
        ASSERT_TRUE( settings.IsValid( error ) && settings.hub.enabled );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUpdateServiceSettingsTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Update Service Settings TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "UpdateServiceSettings" );

    if ( !PrepareCodecs() )
        return;
    PerformParsingTests();
    PerformValidationTests();
}

/*-------------------------------------------------------------------------*/
