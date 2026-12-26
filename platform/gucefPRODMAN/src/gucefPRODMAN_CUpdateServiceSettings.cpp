/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#include "gucefPRODMAN_CUpdateCoordinator.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CINSTALLUPDATELOCK_H
#include "gucefPRODMAN_CInstallUpdateLock.h"
#define GUCEF_PRODMAN_CINSTALLUPDATELOCK_H
#endif /* GUCEF_PRODMAN_CINSTALLUPDATELOCK_H ? */

#include "gucefPRODMAN_CUpdateServiceSettings.h"

#ifndef GUCEF_DRN_CDRNTHROUGHPUTMACHINERY_H
#include "gucefDRN_CDRNThroughputMachinery.h"
#define GUCEF_DRN_CDRNTHROUGHPUTMACHINERY_H
#endif /* GUCEF_DRN_CDRNTHROUGHPUTMACHINERY_H ? */

#ifndef GUCEF_DRNUTILS_CREMOTESERVICECONNECTIONSETTINGS_H
#include "gucefDRNUTILS_CRemoteServiceConnectionSettings.h"
#define GUCEF_DRNUTILS_CREMOTESERVICECONNECTIONSETTINGS_H
#endif /* GUCEF_DRNUTILS_CREMOTESERVICECONNECTIONSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt16 CUpdateServiceSettings::DefaultHealthPort;
const UInt32 CUpdateServiceSettings::DefaultPulseIntervalMs;
const UInt32 CUpdateServiceSettings::MaxPulseIntervalMs;
const UInt32 CUpdateServiceSettings::DefaultShutdownApplyWaitMs;
const UInt32 CUpdateServiceSettings::MaxShutdownApplyWaitMs;
const UInt32 CUpdateServiceSettings::MaxRepositories;
const UInt32 CUpdateServiceSettings::MaxTargets;
const CORE::CString CUpdateServiceSettings::DefaultHubSession = "gucef-lab";
const CORE::CString CUpdateServiceSettings::DefaultHubService = "gucef.patch";
const CORE::CString CUpdateServiceSettings::DefaultHubCredentialsSlot = "hub";
const CORE::CString CUpdateServiceSettings::DefaultHubDiscoveryServiceType = "_gucef-patch._tcp";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const SectionKeys[] = { "Pools", "Repositories", "Targets", "ServiceControl", "SelfUpdate", "Health", "Hub", "Logging", "contentUpdate", "pulseIntervalMs", "shutdownApplyWaitMs" };
const char* const PoolsKeys[] = { "maxParallelPrepares", "cpuPool", "cpuThreads", "ioPool", "ioThreads", "jobPool" };
const char* const ServiceControlKeys[] = { "command", "scope" };
const char* const SelfUpdateKeys[] = { "launchCommand", "launchOptions", "copyToHelperDirectory", "keepCopies" };
const char* const HealthKeys[] = { "httpEnabled", "bindAddress", "port", "checkDetails", "checkIntervalMs", "stalenessMs" };
const char* const HubKeys[] = { "enabled", "discovery", "addresses", "key", "service", "session", "credentials", "credentialDirectory", "name",
                                "discoveryServiceType", "pollIntervalMs", "reconnectBaseMs", "reconnectMaxMs", "plan", "refusedRetryMs",
                                "unsupportedRetryMs", "discoveryIntervalMs" };
const char* const LoggingKeys[] = { "logFile", "minimalLogLevel", "maxRolloverFiles" };

#define GUP_ARRAY_COUNT( a ) ( (UInt32) ( sizeof( a ) / sizeof( a[ 0 ] ) ) )

/*-------------------------------------------------------------------------*/

UInt32
ByteLength( const CORE::CString& text )
{GUCEF_TRACE;

    // ByteSize() counts the terminating null
    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

bool
IsKey( const CORE::CString& name, const char* const* keys, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        if ( name == keys[ i ] )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** Whether every attribute and child of the node is one of the keys */
bool
CheckKeys( const CORE::CDataNode& node, const CORE::CString& section, const char* const* keys, UInt32 count, CORE::CString& error )
{GUCEF_TRACE;

    for ( CORE::CDataNode::TAttributeMap::const_iterator a = node.AttributeBegin(); a != node.AttributeEnd(); ++a )
    {
        if ( !IsKey( (*a).first, keys, count ) )
        {
            error = "the settings have the unknown value \"" + (*a).first + "\"" + ( section.IsNULLOrEmpty() ? CORE::CString::Empty : " in the section " + section );
            return false;
        }
    }
    for ( CORE::CDataNode::const_iterator c = node.ConstBegin(); c != node.ConstEnd(); ++c )
    {
        if ( !IsKey( (*c)->GetName(), keys, count ) )
        {
            error = "the settings have the unknown section or value \"" + (*c)->GetName() + "\"" + ( section.IsNULLOrEmpty() ? CORE::CString::Empty : " in the section " + section );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** "host:port" with a host and a port of 1 to 65535 */
bool
IsHostAndPort( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 bytes = ByteLength( text );
    const char* chars = text.C_String();
    Int32 colon = -1;
    for ( UInt32 i=0; i<bytes; ++i )
        if ( ':' == chars[ i ] )
            colon = (Int32) i;
    if ( colon <= 0 || (UInt32) colon + 1 >= bytes || bytes - (UInt32) colon - 1 > 5 )
        return false;
    UInt32 port = 0;
    for ( UInt32 i=(UInt32) colon + 1; i<bytes; ++i )
    {
        if ( chars[ i ] < '0' || chars[ i ] > '9' )
            return false;
        port = port * 10 + (UInt32) ( chars[ i ] - '0' );
    }
    return port >= 1 && port <= 65535;
}

/*-------------------------------------------------------------------------*/

CORE::CString
NormalisedVfsPath( const CORE::CString& path )
{GUCEF_TRACE;

    return PATCHER::CReleaseRepository::NormaliseVfsPath( path ).Lowercase();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUpdateServiceSettings::SPools::SPools( void )
    : maxParallelPrepares( CUpdateCoordinator::DefaultMaxParallelPrepares )
    , cpuPool()
    , cpuThreads( 0 )
    , ioPool()
    , ioThreads( 0 )
    , jobPool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateServiceSettings::SServiceControl::SServiceControl( void )
    : command()
    , scope( "system" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceSettings::SServiceControl::IsUserScope( void ) const
{GUCEF_TRACE;

    return scope.Equals( "user", false );
}

/*-------------------------------------------------------------------------*/

CUpdateServiceSettings::SSelfUpdate::SSelfUpdate( void )
    : launchCommand()
    , launchOptions()
    , copyToHelperDirectory( true )
    , keepCopies( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateServiceSettings::SHealth::SHealth( void )
    : httpEnabled( false )
    , bindAddress( "127.0.0.1" )
    , port( DefaultHealthPort )
    , checkDetails( "automatic" )
    , checkIntervalMs( 1000 )
    , stalenessMs( 10000 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateServiceSettings::SHub::SHub( void )
    : enabled( false )
    , discovery( "mdns" )
    , addresses()
    , key()
    , service( DefaultHubService )
    , session( DefaultHubSession )
    , credentials( DefaultHubCredentialsSlot )
    , credentialDirectory()
    , name()
    , discoveryServiceType( DefaultHubDiscoveryServiceType )
    , pollIntervalMs( 60000 )
    , reconnectBaseMs( 500 )
    , reconnectMaxMs( 30000 )
    , refusedRetryMs( 3600000 )
    , unsupportedRetryMs( 3600000 )
    , discoveryIntervalMs( 60000 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceSettings::SHub::IsValid( CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( !discovery.Equals( "mdns", false ) && !discovery.Equals( "explicit", false ) )
    {
        reason = "the section Hub has the discovery \"" + discovery + "\": it is \"mdns\" or \"explicit\"";
        return false;
    }
    if ( discovery.Equals( "explicit", false ) && enabled && addresses.empty() )
    {
        reason = "the section Hub asks for explicit addresses but names none";
        return false;
    }
    for ( size_t i=0; i<addresses.size(); ++i )
    {
        if ( !IsHostAndPort( addresses[ i ] ) )
        {
            reason = "the section Hub has the address \"" + addresses[ i ] + "\", which is not host:port";
            return false;
        }
    }
    CORE::CString planProblem;
    if ( !DRNUTILS::CRemoteServiceConnectionSettings::CheckLinkPlan( DRNUTILS::CRemoteServiceConnectionSettings::MakeLinkPlan( plan, DRN::CDRNThroughputMachinery::MachineryName ), planProblem ) )
    {
        reason = "the section Hub has a plan that cannot be used: " + planProblem;
        return false;
    }
    if ( !key.IsNULLOrEmpty() && !CORE::IsLowerHexDigest( key.Lowercase(), 64 ) )
    {
        reason = "the section Hub has a key that is not 64 hex digits";
        return false;
    }
    if ( session.IsNULLOrEmpty() )
    {
        reason = "the section Hub names no session";
        return false;
    }
    if ( service.IsNULLOrEmpty() )
    {
        reason = "the section Hub names no service";
        return false;
    }
    if ( credentials.IsNULLOrEmpty() )
    {
        reason = "the section Hub names no credentials slot";
        return false;
    }
    if ( name.Length() > 64 )   // characters (code points), as the pairing counts the name of a device
    {
        reason = "the section Hub has a name of more than 64 characters";
        return false;
    }
    if ( discovery.Equals( "mdns", false ) && discoveryServiceType.IsNULLOrEmpty() )
    {
        reason = "the section Hub looks on the local network but names no discoveryServiceType";
        return false;
    }
    if ( pollIntervalMs < 1000 || pollIntervalMs > 86400000 )
    {
        reason = "the section Hub has a pollIntervalMs outside 1000 to 86400000";
        return false;
    }
    if ( reconnectBaseMs < 10 || reconnectMaxMs < reconnectBaseMs || reconnectMaxMs > 3600000 )
    {
        reason = "the section Hub has reconnect times outside 10 <= reconnectBaseMs <= reconnectMaxMs <= 3600000";
        return false;
    }
    if ( refusedRetryMs < 1000 || unsupportedRetryMs < 1000 || discoveryIntervalMs < 1000 )
    {
        reason = "the section Hub has a refusedRetryMs, unsupportedRetryMs or discoveryIntervalMs below 1000";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CUpdateServiceSettings::SLogging::SLogging( void )
    : logFile()
    , minimalLogLevel( CORE::LOGLEVEL_BELOW_NORMAL )
    , maxRolloverFiles( 10 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateServiceSettings::CUpdateServiceSettings( void )
    : CORE::CIDataNodeSerializable()
    , pools()
    , repositories()
    , targets()
    , serviceControl()
    , selfUpdate()
    , health()
    , hub()
    , logging()
    , hasContentUpdate( false )
    , contentUpdate()
    , pulseIntervalMs( DefaultPulseIntervalMs )
    , shutdownApplyWaitMs( DefaultShutdownApplyWaitMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateServiceSettings::CUpdateServiceSettings( const CUpdateServiceSettings& src )
    : CORE::CIDataNodeSerializable( src )
    , pools( src.pools )
    , repositories( src.repositories )
    , targets( src.targets )
    , serviceControl( src.serviceControl )
    , selfUpdate( src.selfUpdate )
    , health( src.health )
    , hub( src.hub )
    , logging( src.logging )
    , hasContentUpdate( src.hasContentUpdate )
    , contentUpdate( src.contentUpdate )
    , pulseIntervalMs( src.pulseIntervalMs )
    , shutdownApplyWaitMs( src.shutdownApplyWaitMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateServiceSettings::~CUpdateServiceSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateServiceSettings&
CUpdateServiceSettings::operator=( const CUpdateServiceSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        pools = src.pools;
        repositories = src.repositories;
        targets = src.targets;
        serviceControl = src.serviceControl;
        selfUpdate = src.selfUpdate;
        health = src.health;
        hub = src.hub;
        logging = src.logging;
        hasContentUpdate = src.hasContentUpdate;
        contentUpdate = src.contentUpdate;
        pulseIntervalMs = src.pulseIntervalMs;
        shutdownApplyWaitMs = src.shutdownApplyWaitMs;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const CUpdateRepositorySettings*
CUpdateServiceSettings::FindRepository( const CORE::CString& repositoryId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<repositories.size(); ++i )
        if ( repositories[ i ].id == repositoryId )
            return &repositories[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CUpdateServiceTargetSettings*
CUpdateServiceSettings::FindTarget( const CORE::CString& targetId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<targets.size(); ++i )
        if ( targets[ i ].target.id == targetId )
            return &targets[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CUpdateServiceSettings::GetTargetsOfRepository( const CORE::CString& repositoryId, CORE::CString::StringVector& targetIds ) const
{GUCEF_TRACE;

    targetIds.clear();
    for ( size_t i=0; i<targets.size(); ++i )
    {
        const CORE::CString::StringVector& used = targets[ i ].repositories;
        for ( size_t r=0; r<used.size(); ++r )
        {
            if ( used[ r ] == repositoryId )
            {
                targetIds.push_back( targets[ i ].target.id );
                break;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceSettings::ResolveTarget( const CUpdateServiceTargetSettings& serviceTarget, CUpdateTargetSettings& coordinatorTarget, CORE::CString& error ) const
{GUCEF_TRACE;

    error.Clear();
    coordinatorTarget = serviceTarget.target;
    const CORE::CString who = "the target \"" + serviceTarget.target.id + "\" ";
    coordinatorTarget.installRoot = serviceTarget.GetEffectiveInstallRoot();
    if ( coordinatorTarget.installLockPath.IsNULLOrEmpty() && serviceTarget.installLock && !serviceTarget.installPath.IsNULLOrEmpty() )
        coordinatorTarget.installLockPath = CInstallUpdateLock::GetLockFilePath( CORE::RelativePath( serviceTarget.installPath ) );

    CORE::CString::StringVector sources;
    for ( size_t r=0; r<serviceTarget.repositories.size(); ++r )
    {
        const CUpdateRepositorySettings* repository = FindRepository( serviceTarget.repositories[ r ] );
        if ( GUCEF_NULL == repository )
        {
            error = who + "reads from the repository \"" + serviceTarget.repositories[ r ] + "\", which is not in the settings";
            return false;
        }
        sources.push_back( repository->GetEffectiveMountPath() );

        // the product and channel the repository holds, when the target names none
        const CORE::CString product = repository->GetProduct();
        const CORE::CString channel = repository->GetChannel();
        if ( coordinatorTarget.product.IsNULLOrEmpty() )
            coordinatorTarget.product = product;
        if ( coordinatorTarget.channel.IsNULLOrEmpty() )
            coordinatorTarget.channel = channel;
        if ( !product.IsNULLOrEmpty() && product != coordinatorTarget.product )
        {
            error = who + "is of the product \"" + coordinatorTarget.product + "\" but its repository \"" + repository->id + "\" holds \"" + product + "\"";
            return false;
        }
        if ( !channel.IsNULLOrEmpty() && !coordinatorTarget.channel.IsNULLOrEmpty() && channel != coordinatorTarget.channel )
        {
            error = who + "follows the channel \"" + coordinatorTarget.channel + "\" but its repository \"" + repository->id + "\" holds \"" + channel + "\"";
            return false;
        }
    }
    if ( coordinatorTarget.sources.empty() )
        coordinatorTarget.sources = sources;

    if ( !pools.cpuPool.IsNULLOrEmpty() )
        coordinatorTarget.engine.cpuThreadPoolName = pools.cpuPool;
    if ( 0 != pools.cpuThreads )
        coordinatorTarget.engine.cpuThreads = pools.cpuThreads;
    if ( !pools.ioPool.IsNULLOrEmpty() )
        coordinatorTarget.engine.ioThreadPoolName = pools.ioPool;
    if ( 0 != pools.ioThreads )
        coordinatorTarget.engine.ioThreads = pools.ioThreads;
    if ( !pools.jobPool.IsNULLOrEmpty() )
        coordinatorTarget.engine.jobThreadPoolName = pools.jobPool;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceSettings::GetCoordinatorTarget( const CORE::CString& targetId, CUpdateTargetSettings& coordinatorTarget ) const
{GUCEF_TRACE;

    const CUpdateServiceTargetSettings* serviceTarget = FindTarget( targetId );
    CORE::CString error;
    return GUCEF_NULL != serviceTarget && ResolveTarget( *serviceTarget, coordinatorTarget, error );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceSettings::GetCoordinatorTargets( TUpdateTargetSettingsVector& coordinatorTargets, CORE::CString& error ) const
{GUCEF_TRACE;

    coordinatorTargets.clear();
    if ( !IsValid( error ) )
        return false;
    for ( size_t i=0; i<targets.size(); ++i )
    {
        CUpdateTargetSettings target;
        if ( !ResolveTarget( targets[ i ], target, error ) )
        {
            coordinatorTargets.clear();
            return false;
        }
        coordinatorTargets.push_back( target );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUpdateServiceSettings::GetHubShares( CORE::CString::StringVector& shares ) const
{GUCEF_TRACE;

    shares.clear();
    CORE::CString::StringSet seen;
    for ( size_t i=0; i<repositories.size(); ++i )
    {
        if ( !repositories[ i ].IsHubShareSource() )
            continue;
        const CORE::CString share = repositories[ i ].GetHubShare();
        if ( seen.insert( share ).second )
            shares.push_back( share );
    }
}
/*-------------------------------------------------------------------------*/

bool
CUpdateServiceSettings::IsValid( CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    if ( repositories.size() > MaxRepositories || targets.size() > MaxTargets )
    {
        reason = "the settings have more than " + CORE::ToString( MaxRepositories ) + " repositories or " + CORE::ToString( MaxTargets ) + " targets";
        return false;
    }

    // the repositories, each and together
    CORE::CString::StringSet repositoryIds;
    CORE::CString::StringSet mountPaths;
    for ( size_t i=0; i<repositories.size(); ++i )
    {
        if ( !repositories[ i ].IsValid( reason ) )
            return false;
        if ( !repositoryIds.insert( repositories[ i ].id ).second )
        {
            reason = "the repository id \"" + repositories[ i ].id + "\" is used twice";
            return false;
        }
        if ( !mountPaths.insert( NormalisedVfsPath( repositories[ i ].GetEffectiveMountPath() ) ).second )
        {
            reason = "the mount path \"" + repositories[ i ].GetEffectiveMountPath() + "\" of the repository \"" + repositories[ i ].id + "\" is used twice";
            return false;
        }
    }

    // the shares of the hub: read over the link to the hub, each mounted once beside the repositories
    CORE::CString::StringVector hubShares;
    GetHubShares( hubShares );
    if ( !hubShares.empty() && !hub.enabled )
    {
        reason = "a repository reads the share \"" + hubShares[ 0 ] + "\" of the fleet hub (the source \"" + CUpdateRepositorySettings::HubShareSource +
                 "\"), but the section Hub is not enabled";
        return false;
    }
    for ( size_t i=0; i<hubShares.size(); ++i )
    {
        const CORE::CString shareMount = CUpdateRepositorySettings::GetHubShareMountPath( hubShares[ i ] );
        if ( !mountPaths.insert( NormalisedVfsPath( shareMount ) ).second )
        {
            reason = "the mount path \"" + shareMount + "\" of the share \"" + hubShares[ i ] + "\" of the hub is the mount path of a repository";
            return false;
        }
    }

    // the targets, each and together
    CORE::CString::StringSet installPaths;
    TUpdateTargetSettingsVector resolved;
    for ( size_t i=0; i<targets.size(); ++i )
    {
        const CUpdateServiceTargetSettings& target = targets[ i ];
        const CORE::CString who = "the target \"" + target.target.id + "\" ";
        if ( target.installPath.IsNULLOrEmpty() )
        {
            reason = who + "names no install path";
            return false;
        }
        if ( !installPaths.insert( CORE::RelativePath( target.installPath ) ).second )
        {
            reason = who + "has the install path \"" + target.installPath + "\" of another target";
            return false;
        }
        if ( target.repositories.empty() && target.target.sources.empty() )
        {
            reason = who + "reads from no repository";
            return false;
        }
        if ( !mountPaths.insert( NormalisedVfsPath( target.GetEffectiveInstallRoot() ) ).second )
        {
            reason = who + "has the install mount \"" + target.GetEffectiveInstallRoot() + "\", which another mount uses";
            return false;
        }
        CUpdateTargetSettings coordinatorTarget;
        if ( !ResolveTarget( target, coordinatorTarget, reason ) )
            return false;
        resolved.push_back( coordinatorTarget );
    }
    if ( !CUpdateCoordinator::ValidateTargets( resolved, reason ) )
        return false;

    // the sections
    if ( 0 == pools.maxParallelPrepares )
    {
        reason = "the section Pools allows no prepare at all (maxParallelPrepares 0)";
        return false;
    }
    if ( !serviceControl.scope.Equals( "system", false ) && !serviceControl.scope.Equals( "user", false ) )
    {
        reason = "the section ServiceControl has the scope \"" + serviceControl.scope + "\": it is \"system\" or \"user\"";
        return false;
    }
    if ( !health.checkDetails.Equals( "automatic", false ) && !health.checkDetails.Equals( "included", false ) && !health.checkDetails.Equals( "omitted", false ) )
    {
        reason = "the section Health has the checkDetails \"" + health.checkDetails + "\": it is \"automatic\", \"included\" or \"omitted\"";
        return false;
    }
    if ( health.httpEnabled && health.bindAddress.IsNULLOrEmpty() )
    {
        reason = "the section Health enables the HTTP endpoints without a bindAddress";
        return false;
    }
    if ( 0 == health.checkIntervalMs || health.checkIntervalMs > MaxPulseIntervalMs * 6 )
    {
        reason = "the section Health has a checkIntervalMs of 0 or above one minute";
        return false;
    }
    if ( !hub.IsValid( reason ) )
        return false;
    if ( 0 == pulseIntervalMs || pulseIntervalMs > MaxPulseIntervalMs )
    {
        reason = "the pulseIntervalMs is 0 or above " + CORE::ToString( MaxPulseIntervalMs );
        return false;
    }
    if ( shutdownApplyWaitMs > MaxShutdownApplyWaitMs )
    {
        reason = "the shutdownApplyWaitMs is above one day";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceSettings::Load( const CORE::CDataNode& config, CORE::CString& error )
{GUCEF_TRACE;

    error.Clear();
    if ( !CheckKeys( config, CORE::CString::Empty, SectionKeys, GUP_ARRAY_COUNT( SectionKeys ), error ) )
        return false;

    pulseIntervalMs = config.GetAttributeValueOrChildValueByName( "pulseIntervalMs" ).AsUInt32( pulseIntervalMs, true );
    shutdownApplyWaitMs = config.GetAttributeValueOrChildValueByName( "shutdownApplyWaitMs" ).AsUInt32( shutdownApplyWaitMs, true );

    const CORE::CDataNode* contentUpdateSection = config.FindChild( "contentUpdate" );
    hasContentUpdate = GUCEF_NULL != contentUpdateSection;
    if ( hasContentUpdate )
        contentUpdate = *contentUpdateSection;

    const CORE::CDataNode* section = config.FindChild( "Pools" );
    if ( GUCEF_NULL != section )
    {
        if ( !CheckKeys( *section, "Pools", PoolsKeys, GUP_ARRAY_COUNT( PoolsKeys ), error ) )
            return false;
        pools.maxParallelPrepares = section->GetAttributeValueOrChildValueByName( "maxParallelPrepares" ).AsUInt32( pools.maxParallelPrepares, true );
        pools.cpuPool = section->GetAttributeValueOrChildValueByName( "cpuPool" ).AsString( pools.cpuPool, true );
        pools.cpuThreads = section->GetAttributeValueOrChildValueByName( "cpuThreads" ).AsUInt32( pools.cpuThreads, true );
        pools.ioPool = section->GetAttributeValueOrChildValueByName( "ioPool" ).AsString( pools.ioPool, true );
        pools.ioThreads = section->GetAttributeValueOrChildValueByName( "ioThreads" ).AsUInt32( pools.ioThreads, true );
        pools.jobPool = section->GetAttributeValueOrChildValueByName( "jobPool" ).AsString( pools.jobPool, true );
    }

    section = config.FindChild( "ServiceControl" );
    if ( GUCEF_NULL != section )
    {
        if ( !CheckKeys( *section, "ServiceControl", ServiceControlKeys, GUP_ARRAY_COUNT( ServiceControlKeys ), error ) )
            return false;
        serviceControl.command = section->GetAttributeValueOrChildValueByName( "command" ).AsString( serviceControl.command, true );
        serviceControl.scope = section->GetAttributeValueOrChildValueByName( "scope" ).AsString( serviceControl.scope, true );
    }

    section = config.FindChild( "SelfUpdate" );
    if ( GUCEF_NULL != section )
    {
        if ( !CheckKeys( *section, "SelfUpdate", SelfUpdateKeys, GUP_ARRAY_COUNT( SelfUpdateKeys ), error ) )
            return false;
        selfUpdate.launchCommand = section->GetAttributeValueOrChildValueByName( "launchCommand" ).AsString( selfUpdate.launchCommand, true );
        if ( GUCEF_NULL != section->FindChild( "launchOptions" ) || !section->GetAttributeValueOrChildValueByName( "launchOptions" ).IsNULLOrEmpty() )
            section->GetStringListByName( "launchOptions", selfUpdate.launchOptions );
        selfUpdate.copyToHelperDirectory = section->GetAttributeValueOrChildValueByName( "copyToHelperDirectory" ).AsBool( selfUpdate.copyToHelperDirectory, true );
        selfUpdate.keepCopies = section->GetAttributeValueOrChildValueByName( "keepCopies" ).AsUInt32( selfUpdate.keepCopies, true );
    }

    section = config.FindChild( "Health" );
    if ( GUCEF_NULL != section )
    {
        if ( !CheckKeys( *section, "Health", HealthKeys, GUP_ARRAY_COUNT( HealthKeys ), error ) )
            return false;
        health.httpEnabled = section->GetAttributeValueOrChildValueByName( "httpEnabled" ).AsBool( health.httpEnabled, true );
        health.bindAddress = section->GetAttributeValueOrChildValueByName( "bindAddress" ).AsString( health.bindAddress, true );
        const UInt32 port = section->GetAttributeValueOrChildValueByName( "port" ).AsUInt32( health.port, true );
        if ( port > 65535 )
        {
            error = "the section Health has the port " + CORE::ToString( port ) + ", above 65535";
            return false;
        }
        health.port = (UInt16) port;
        health.checkDetails = section->GetAttributeValueOrChildValueByName( "checkDetails" ).AsString( health.checkDetails, true );
        health.checkIntervalMs = section->GetAttributeValueOrChildValueByName( "checkIntervalMs" ).AsUInt32( health.checkIntervalMs, true );
        health.stalenessMs = section->GetAttributeValueOrChildValueByName( "stalenessMs" ).AsUInt32( health.stalenessMs, true );
    }

    section = config.FindChild( "Hub" );
    if ( GUCEF_NULL != section )
    {
        if ( !CheckKeys( *section, "Hub", HubKeys, GUP_ARRAY_COUNT( HubKeys ), error ) )
            return false;
        hub.enabled = section->GetAttributeValueOrChildValueByName( "enabled" ).AsBool( hub.enabled, true );
        hub.discovery = section->GetAttributeValueOrChildValueByName( "discovery" ).AsString( hub.discovery, true );
        if ( GUCEF_NULL != section->FindChild( "addresses" ) || !section->GetAttributeValueOrChildValueByName( "addresses" ).IsNULLOrEmpty() )
            section->GetStringListByName( "addresses", hub.addresses );
        hub.key = section->GetAttributeValueOrChildValueByName( "key" ).AsString( hub.key, true );
        hub.service = section->GetAttributeValueOrChildValueByName( "service" ).AsString( hub.service, true );
        hub.session = section->GetAttributeValueOrChildValueByName( "session" ).AsString( hub.session, true );
        hub.credentials = section->GetAttributeValueOrChildValueByName( "credentials" ).AsString( hub.credentials, true );
        hub.credentialDirectory = section->GetAttributeValueOrChildValueByName( "credentialDirectory" ).AsString( hub.credentialDirectory, true );
        hub.name = section->GetAttributeValueOrChildValueByName( "name" ).AsString( hub.name, true );
        hub.discoveryServiceType = section->GetAttributeValueOrChildValueByName( "discoveryServiceType" ).AsString( hub.discoveryServiceType, true );
        hub.pollIntervalMs = section->GetAttributeValueOrChildValueByName( "pollIntervalMs" ).AsUInt32( hub.pollIntervalMs, true );
        hub.reconnectBaseMs = section->GetAttributeValueOrChildValueByName( "reconnectBaseMs" ).AsUInt32( hub.reconnectBaseMs, true );
        hub.reconnectMaxMs = section->GetAttributeValueOrChildValueByName( "reconnectMaxMs" ).AsUInt32( hub.reconnectMaxMs, true );
        hub.refusedRetryMs = section->GetAttributeValueOrChildValueByName( "refusedRetryMs" ).AsUInt32( hub.refusedRetryMs, true );
        hub.unsupportedRetryMs = section->GetAttributeValueOrChildValueByName( "unsupportedRetryMs" ).AsUInt32( hub.unsupportedRetryMs, true );
        hub.discoveryIntervalMs = section->GetAttributeValueOrChildValueByName( "discoveryIntervalMs" ).AsUInt32( hub.discoveryIntervalMs, true );
        if ( !DRNUTILS::CRemoteServiceConnectionSettings::LoadPlanSection( *section, "plan", hub.plan ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UpdateServiceSettings: the section Hub has a plan that cannot be read" );
            return false;
        }
    }

    section = config.FindChild( "Logging" );
    if ( GUCEF_NULL != section )
    {
        if ( !CheckKeys( *section, "Logging", LoggingKeys, GUP_ARRAY_COUNT( LoggingKeys ), error ) )
            return false;
        logging.logFile = section->GetAttributeValueOrChildValueByName( "logFile" ).AsString( logging.logFile, true );
        logging.minimalLogLevel = section->GetAttributeValueOrChildValueByName( "minimalLogLevel" ).AsInt32( logging.minimalLogLevel, true );
        logging.maxRolloverFiles = section->GetAttributeValueOrChildValueByName( "maxRolloverFiles" ).AsUInt32( logging.maxRolloverFiles, true );
    }

    section = config.FindChild( "Repositories" );
    if ( GUCEF_NULL != section )
    {
        repositories.clear();
        UInt32 index = 0;
        for ( CORE::CDataNode::const_iterator i = section->ConstBegin(); i != section->ConstEnd(); ++i, ++index )
        {
            CUpdateRepositorySettings repository;
            if ( !repository.LoadConfig( *(*i) ) )
            {
                error = "the repository " + CORE::ToString( index + 1 ) + " of the section Repositories cannot be read (a mount setting is not one value)";
                return false;
            }
            repositories.push_back( repository );
        }
    }

    section = config.FindChild( "Targets" );
    if ( GUCEF_NULL != section )
    {
        targets.clear();
        UInt32 index = 0;
        for ( CORE::CDataNode::const_iterator i = section->ConstBegin(); i != section->ConstEnd(); ++i, ++index )
        {
            CUpdateServiceTargetSettings target;
            if ( !target.LoadConfig( *(*i) ) )
            {
                error = "the target " + CORE::ToString( index + 1 ) + " of the section Targets cannot be read (an unknown kind, health type, policy, force push policy or apply mode)";
                return false;
            }
            targets.push_back( target );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceSettings::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    return Serialize( config, CORE::CDataNodeSerializableSettings() );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceSettings::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    CORE::CString error;
    return Load( config, error );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceSettings::Serialize( CORE::CDataNode& domRootNode                        ,
                                   const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "pulseIntervalMs", pulseIntervalMs );
    domRootNode.SetAttribute( "shutdownApplyWaitMs", shutdownApplyWaitMs );

    CORE::CDataNode* node = domRootNode.AddChild( "Pools", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "maxParallelPrepares", pools.maxParallelPrepares );
    node->SetAttribute( "cpuPool", pools.cpuPool );
    node->SetAttribute( "cpuThreads", pools.cpuThreads );
    node->SetAttribute( "ioPool", pools.ioPool );
    node->SetAttribute( "ioThreads", pools.ioThreads );
    node->SetAttribute( "jobPool", pools.jobPool );

    node = domRootNode.AddChild( "Repositories", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == node )
        return false;
    for ( size_t i=0; i<repositories.size(); ++i )
    {
        CORE::CDataNode* element = node->AddChild( "repository", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == element || !repositories[ i ].Serialize( *element, settings ) )
            return false;
    }

    node = domRootNode.AddChild( "Targets", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == node )
        return false;
    for ( size_t i=0; i<targets.size(); ++i )
    {
        CORE::CDataNode* element = node->AddChild( "target", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == element || !targets[ i ].Serialize( *element, settings ) )
            return false;
    }

    node = domRootNode.AddChild( "ServiceControl", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "command", serviceControl.command );
    node->SetAttribute( "scope", serviceControl.scope );

    if ( hasContentUpdate )
    {
        node = domRootNode.AddChild( "contentUpdate", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node )
            return false;
        node->Copy( contentUpdate );
    }

    node = domRootNode.AddChild( "SelfUpdate", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "launchCommand", selfUpdate.launchCommand );
    node->SetAttribute( "copyToHelperDirectory", selfUpdate.copyToHelperDirectory );
    node->SetAttribute( "keepCopies", selfUpdate.keepCopies );
    if ( !node->SetValuesOfChildByName( "launchOptions", selfUpdate.launchOptions ) )
        return false;

    node = domRootNode.AddChild( "Health", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "httpEnabled", health.httpEnabled );
    node->SetAttribute( "bindAddress", health.bindAddress );
    node->SetAttribute( "port", (UInt32) health.port );
    node->SetAttribute( "checkDetails", health.checkDetails );
    node->SetAttribute( "checkIntervalMs", health.checkIntervalMs );
    node->SetAttribute( "stalenessMs", health.stalenessMs );

    node = domRootNode.AddChild( "Hub", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "enabled", hub.enabled );
    node->SetAttribute( "discovery", hub.discovery );
    if ( !node->SetValuesOfChildByName( "addresses", hub.addresses ) )
        return false;
    node->SetAttribute( "key", hub.key );
    node->SetAttribute( "service", hub.service );
    node->SetAttribute( "session", hub.session );
    node->SetAttribute( "credentials", hub.credentials );
    node->SetAttribute( "credentialDirectory", hub.credentialDirectory );
    node->SetAttribute( "name", hub.name );
    node->SetAttribute( "discoveryServiceType", hub.discoveryServiceType );
    node->SetAttribute( "pollIntervalMs", hub.pollIntervalMs );
    node->SetAttribute( "reconnectBaseMs", hub.reconnectBaseMs );
    node->SetAttribute( "reconnectMaxMs", hub.reconnectMaxMs );
    node->SetAttribute( "refusedRetryMs", hub.refusedRetryMs );
    node->SetAttribute( "unsupportedRetryMs", hub.unsupportedRetryMs );
    node->SetAttribute( "discoveryIntervalMs", hub.discoveryIntervalMs );
    if ( !DRNUTILS::CRemoteServiceConnectionSettings::SavePlanSection( *node, "plan", hub.plan ) )
        return false;

    node = domRootNode.AddChild( "Logging", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "logFile", logging.logFile );
    node->SetAttribute( "minimalLogLevel", logging.minimalLogLevel );
    node->SetAttribute( "maxRolloverFiles", logging.maxRolloverFiles );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceSettings::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                     const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CORE::CString error;
    return Load( domRootNode, error );
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CUpdateServiceSettings::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CUpdateServiceSettings( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateServiceSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CUpdateServiceSettings";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
