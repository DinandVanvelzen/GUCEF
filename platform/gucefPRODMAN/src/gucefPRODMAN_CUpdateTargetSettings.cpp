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

#ifndef GUCEF_CORE_CCRONSCHEDULE_H
#include "gucefCORE_CCronSchedule.h"
#define GUCEF_CORE_CCRONSCHEDULE_H
#endif /* GUCEF_CORE_CCRONSCHEDULE_H ? */

#ifndef GUCEF_CORE_CISERVICECONTROL_H
#include "gucefCORE_CIServiceControl.h"
#define GUCEF_CORE_CISERVICECONTROL_H
#endif /* GUCEF_CORE_CISERVICECONTROL_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CUpdateTargetSettings.h"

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

const UInt32 CUpdateTargetSettings::CurrentVersion;
const UInt32 CUpdateTargetSettings::MaxIdLength;
const UInt64 CUpdateTargetSettings::MaxTimeoutMs = 24ULL * 60ULL * 60ULL * 1000ULL;
const UInt32 CUpdateTargetSettings::DefaultGracefulStopTimeoutMs;
const UInt32 CUpdateTargetSettings::DefaultStartTimeoutMs;
const UInt32 CUpdateTargetSettings::DefaultForcedStopWaitMs;

static const UInt32 MaxHealthParams = 32;
static const UInt32 MinutesPerDay = 24 * 60;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The number of bytes of the text, without the terminating null */
UInt32
ByteLength( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 size = text.ByteSize();
    return size > 0 ? size - 1 : 0;
}

/*-------------------------------------------------------------------------*/

/** Visible ASCII without spaces and of a bounded length: an id that is safe in logs, keys and file names */
bool
IsPlainId( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 bytes = ByteLength( text );
    if ( 0 == bytes || bytes > CUpdateTargetSettings::MaxIdLength )
        return false;
    const char* chars = text.C_String();
    for ( UInt32 i=0; i<bytes; ++i )
    {
        const unsigned char c = (unsigned char) chars[ i ];
        if ( c <= 32 || c >= 127 || '/' == c || '\\' == c )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsTimeoutSane( UInt64 timeoutMs, bool zeroAllowed )
{GUCEF_TRACE;

    if ( 0 == timeoutMs )
        return zeroAllowed;
    return timeoutMs <= CUpdateTargetSettings::MaxTimeoutMs;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUpdateTargetSettings::CUpdateTargetSettings( void )
    : CORE::CIDataNodeSerializable()
    , id()
    , product()
    , channel()
    , installRoot()
    , sources()
    , kind( TARGETKIND_NONE )
    , serviceName()
    , processImageDirectory()
    , dependsOn()
    , gracefulStopTimeoutMs( DefaultGracefulStopTimeoutMs )
    , forceAfterTimeout( true )
    , forcedStopWaitMs( DefaultForcedStopWaitMs )
    , startTimeoutMs( DefaultStartTimeoutMs )
    , healthType( HEALTHTYPE_NONE )
    , healthSettleMs( 0 )
    , healthTimeoutMs( 60000 )
    , healthParams()
    , scheduleCron()
    , windowStartUtc()
    , windowEndUtc()
    , policy( UPDATEPOLICY_AUTOMATIC )
    , forcePush( FLEETFORCEPUSH_REFUSE )
    , applyMode( PATCHER::CApplyJournal::MODE_SIDE_BY_SIDE )
    , bandwidthLimitBytesPerSecond( 0 )
    , maxParallelFiles( 0 )
    , installLockPath()
    , selfUpdate( false )
    , launch()
    , engine()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateTargetSettings::CUpdateTargetSettings( const CUpdateTargetSettings& src )
    : CORE::CIDataNodeSerializable( src )
    , id( src.id )
    , product( src.product )
    , channel( src.channel )
    , installRoot( src.installRoot )
    , sources( src.sources )
    , kind( src.kind )
    , serviceName( src.serviceName )
    , processImageDirectory( src.processImageDirectory )
    , dependsOn( src.dependsOn )
    , gracefulStopTimeoutMs( src.gracefulStopTimeoutMs )
    , forceAfterTimeout( src.forceAfterTimeout )
    , forcedStopWaitMs( src.forcedStopWaitMs )
    , startTimeoutMs( src.startTimeoutMs )
    , healthType( src.healthType )
    , healthSettleMs( src.healthSettleMs )
    , healthTimeoutMs( src.healthTimeoutMs )
    , healthParams( src.healthParams )
    , scheduleCron( src.scheduleCron )
    , windowStartUtc( src.windowStartUtc )
    , windowEndUtc( src.windowEndUtc )
    , policy( src.policy )
    , forcePush( src.forcePush )
    , applyMode( src.applyMode )
    , bandwidthLimitBytesPerSecond( src.bandwidthLimitBytesPerSecond )
    , maxParallelFiles( src.maxParallelFiles )
    , installLockPath( src.installLockPath )
    , selfUpdate( src.selfUpdate )
    , launch( src.launch )
    , engine( src.engine )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateTargetSettings::~CUpdateTargetSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateTargetSettings&
CUpdateTargetSettings::operator=( const CUpdateTargetSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        id = src.id;
        product = src.product;
        channel = src.channel;
        installRoot = src.installRoot;
        sources = src.sources;
        kind = src.kind;
        serviceName = src.serviceName;
        processImageDirectory = src.processImageDirectory;
        dependsOn = src.dependsOn;
        gracefulStopTimeoutMs = src.gracefulStopTimeoutMs;
        forceAfterTimeout = src.forceAfterTimeout;
        forcedStopWaitMs = src.forcedStopWaitMs;
        startTimeoutMs = src.startTimeoutMs;
        healthType = src.healthType;
        healthSettleMs = src.healthSettleMs;
        healthTimeoutMs = src.healthTimeoutMs;
        healthParams = src.healthParams;
        scheduleCron = src.scheduleCron;
        windowStartUtc = src.windowStartUtc;
        windowEndUtc = src.windowEndUtc;
        policy = src.policy;
        forcePush = src.forcePush;
        applyMode = src.applyMode;
        bandwidthLimitBytesPerSecond = src.bandwidthLimitBytesPerSecond;
        maxParallelFiles = src.maxParallelFiles;
        installLockPath = src.installLockPath;
        selfUpdate = src.selfUpdate;
        launch = src.launch;
        engine = src.engine;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTargetSettings::IsValid( CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    if ( !IsPlainId( id ) )
    {
        reason = "the id \"" + id + "\" is empty, too long or has characters other than visible ASCII";
        return false;
    }
    const CORE::CString who = "the target \"" + id + "\" ";
    if ( product.IsNULLOrEmpty() )
    {
        reason = who + "names no product";
        return false;
    }
    if ( installRoot.IsNULLOrEmpty() )
    {
        reason = who + "names no install root";
        return false;
    }
    if ( sources.empty() )
    {
        reason = who + "names no source";
        return false;
    }
    for ( size_t i=0; i<sources.size(); ++i )
    {
        if ( sources[ i ].IsNULLOrEmpty() )
        {
            reason = who + "has an empty source";
            return false;
        }
    }
    switch ( kind )
    {
        case TARGETKIND_SERVICE:
        {
            if ( !CORE::CIServiceControl::IsValidServiceName( serviceName ) )
            {
                reason = who + "is a service with the invalid service name \"" + serviceName + "\"";
                return false;
            }
            break;
        }
        case TARGETKIND_PROCESS:
        {
            if ( processImageDirectory.IsNULLOrEmpty() )
            {
                reason = who + "is a process without a process image directory";
                return false;
            }
            break;
        }
        default:
            break;
    }
    for ( size_t i=0; i<dependsOn.size(); ++i )
    {
        if ( !IsPlainId( dependsOn[ i ] ) )
        {
            reason = who + "depends on the invalid id \"" + dependsOn[ i ] + "\"";
            return false;
        }
        if ( dependsOn[ i ] == id )
        {
            reason = who + "depends on itself";
            return false;
        }
    }
    if ( !IsTimeoutSane( gracefulStopTimeoutMs, false ) || !IsTimeoutSane( forcedStopWaitMs, false ) || !IsTimeoutSane( startTimeoutMs, false ) )
    {
        reason = who + "has a stop or start timeout of 0 or above one day";
        return false;
    }
    if ( !IsTimeoutSane( healthTimeoutMs, true ) || healthSettleMs > MaxTimeoutMs )
    {
        reason = who + "has a health timeout or settle time above one day";
        return false;
    }
    if ( 0 != healthTimeoutMs && healthSettleMs > healthTimeoutMs )
    {
        reason = who + "has a health settle time longer than its health timeout: no release could be kept";
        return false;
    }
    if ( HEALTHTYPE_FILE == healthType )
    {
        CORE::CString::StringMap::const_iterator path = healthParams.find( "path" );
        CORE::CString::StringMap::const_iterator relative = healthParams.find( "relativePath" );
        if ( ( path == healthParams.end() || (*path).second.IsNULLOrEmpty() ) && ( relative == healthParams.end() || (*relative).second.IsNULLOrEmpty() ) )
        {
            reason = who + "has a file health check without the parameter \"path\" or \"relativePath\"";
            return false;
        }
    }
    if ( healthParams.size() > MaxHealthParams )
    {
        reason = who + "has too many health parameters";
        return false;
    }
    if ( !scheduleCron.IsNULLOrEmpty() )
    {
        CORE::CCronSchedule cron;
        if ( !cron.FromCronString( scheduleCron ) || !cron.IsValid() )
        {
            reason = who + "has the schedule \"" + scheduleCron + "\" that is not a valid cron expression";
            return false;
        }
    }
    if ( windowStartUtc.IsNULLOrEmpty() != windowEndUtc.IsNULLOrEmpty() )
    {
        reason = who + "has a maintenance window with only one end";
        return false;
    }
    if ( HasMaintenanceWindow() )
    {
        UInt32 start = 0;
        UInt32 end = 0;
        if ( !ParseTimeOfDay( windowStartUtc, start ) || !ParseTimeOfDay( windowEndUtc, end ) )
        {
            reason = who + "has a maintenance window \"" + windowStartUtc + "\" to \"" + windowEndUtc + "\" that is not two times HH:MM";
            return false;
        }
        if ( start == end )
        {
            reason = who + "has a maintenance window of no length; leave both ends empty for always";
            return false;
        }
    }
    if ( launch != CLaunchDescriptor() )
    {
        CORE::CString launchReason;
        if ( !launch.IsValid( launchReason ) )
        {
            reason = who + "has an invalid launch plan: " + launchReason;
            return false;
        }
    }
    CORE::CString packDeltaReason;
    if ( !engine.packDelta.IsValid( packDeltaReason ) )
    {
        reason = who + "has invalid settings for the pack deltas: " + packDeltaReason;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

PATCHER::CProductUpdaterSettings
CUpdateTargetSettings::GetUpdaterSettings( void ) const
{GUCEF_TRACE;

    PATCHER::CProductUpdaterSettings settings( engine );
    settings.product = product;
    settings.channel = channel;
    settings.installRoot = installRoot;
    settings.sources = sources;
    settings.applyMode = applyMode;
    settings.bandwidthLimitBytesPerSecond = bandwidthLimitBytesPerSecond;
    if ( maxParallelFiles > 0 )
        settings.maxParallelFiles = maxParallelFiles;
    settings.healthSettleMs = healthSettleMs;
    settings.healthTimeoutMs = healthTimeoutMs;
    // the coordinator decides on its pulse; a manual decision of the engine would leave an apply open
    settings.manualHealthDecision = false;
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTargetSettings::HasMaintenanceWindow( void ) const
{GUCEF_TRACE;

    return !windowStartUtc.IsNULLOrEmpty() || !windowEndUtc.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTargetSettings::IsInMaintenanceWindow( UInt64 nowUtcMs ) const
{GUCEF_TRACE;

    if ( !HasMaintenanceWindow() )
        return true;
    UInt32 start = 0;
    UInt32 end = 0;
    if ( !ParseTimeOfDay( windowStartUtc, start ) || !ParseTimeOfDay( windowEndUtc, end ) )
        return false;
    const UInt32 minuteOfDay = (UInt32) ( ( nowUtcMs / 60000ULL ) % MinutesPerDay );
    return IsMinuteInWindow( minuteOfDay, start, end );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTargetSettings::HasSchedule( void ) const
{GUCEF_TRACE;

    return !scheduleCron.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTargetSettings::ParseTimeOfDay( const CORE::CString& text, UInt32& minutesAfterMidnight )
{GUCEF_TRACE;

    minutesAfterMidnight = 0;
    const UInt32 bytes = ByteLength( text );
    if ( bytes < 4 || bytes > 5 )
        return false;
    const char* chars = text.C_String();
    const UInt32 colon = bytes - 3;
    if ( ':' != chars[ colon ] )
        return false;
    UInt32 hours = 0;
    for ( UInt32 i=0; i<colon; ++i )
    {
        if ( chars[ i ] < '0' || chars[ i ] > '9' )
            return false;
        hours = hours * 10 + (UInt32) ( chars[ i ] - '0' );
    }
    UInt32 minutes = 0;
    for ( UInt32 i=colon+1; i<bytes; ++i )
    {
        if ( chars[ i ] < '0' || chars[ i ] > '9' )
            return false;
        minutes = minutes * 10 + (UInt32) ( chars[ i ] - '0' );
    }
    if ( hours > 23 || minutes > 59 )
        return false;
    minutesAfterMidnight = hours * 60 + minutes;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTargetSettings::IsMinuteInWindow( UInt32 minuteOfDay, UInt32 startMinute, UInt32 endMinute )
{GUCEF_TRACE;

    if ( startMinute < endMinute )
        return minuteOfDay >= startMinute && minuteOfDay < endMinute;
    if ( startMinute > endMinute )
        return minuteOfDay >= startMinute || minuteOfDay < endMinute;
    return false;
}

/*-------------------------------------------------------------------------*/

const char*
CUpdateTargetSettings::TargetKindToString( TTargetKind targetKind )
{GUCEF_TRACE;

    switch ( targetKind )
    {
        case TARGETKIND_SERVICE: return "service";
        case TARGETKIND_PROCESS: return "process";
        case TARGETKIND_STDIO_CLIENT: return "stdioClient";
        case TARGETKIND_NONE:
        default: return "none";
    }
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTargetSettings::TryParseTargetKind( const CORE::CString& text, TTargetKind& targetKind )
{GUCEF_TRACE;

    const CORE::CString lower = text.Lowercase();
    if ( "service" == lower ) { targetKind = TARGETKIND_SERVICE; return true; }
    if ( "process" == lower ) { targetKind = TARGETKIND_PROCESS; return true; }
    if ( "stdioclient" == lower || "stdio_client" == lower ) { targetKind = TARGETKIND_STDIO_CLIENT; return true; }
    if ( "none" == lower ) { targetKind = TARGETKIND_NONE; return true; }
    return false;
}

/*-------------------------------------------------------------------------*/

const char*
CUpdateTargetSettings::HealthTypeToString( THealthType type )
{GUCEF_TRACE;

    switch ( type )
    {
        case HEALTHTYPE_FILE: return "file";
        case HEALTHTYPE_PROCESS: return "process";
        case HEALTHTYPE_EXTERNAL: return "external";
        case HEALTHTYPE_NONE:
        default: return "none";
    }
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTargetSettings::TryParseHealthType( const CORE::CString& text, THealthType& type )
{GUCEF_TRACE;

    const CORE::CString lower = text.Lowercase();
    if ( "file" == lower ) { type = HEALTHTYPE_FILE; return true; }
    if ( "process" == lower ) { type = HEALTHTYPE_PROCESS; return true; }
    if ( "external" == lower ) { type = HEALTHTYPE_EXTERNAL; return true; }
    if ( "none" == lower ) { type = HEALTHTYPE_NONE; return true; }
    return false;
}

/*-------------------------------------------------------------------------*/

const char*
CUpdateTargetSettings::UpdatePolicyToString( TUpdatePolicy updatePolicy )
{GUCEF_TRACE;

    switch ( updatePolicy )
    {
        case UPDATEPOLICY_DOWNLOAD_ONLY: return "downloadOnly";
        case UPDATEPOLICY_MANUAL: return "manual";
        case UPDATEPOLICY_AUTOMATIC:
        default: return "automatic";
    }
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTargetSettings::TryParseUpdatePolicy( const CORE::CString& text, TUpdatePolicy& updatePolicy )
{GUCEF_TRACE;

    const CORE::CString lower = text.Lowercase();
    if ( "automatic" == lower ) { updatePolicy = UPDATEPOLICY_AUTOMATIC; return true; }
    if ( "downloadonly" == lower || "download_only" == lower ) { updatePolicy = UPDATEPOLICY_DOWNLOAD_ONLY; return true; }
    if ( "manual" == lower ) { updatePolicy = UPDATEPOLICY_MANUAL; return true; }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTargetSettings::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    return Serialize( config, settings );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTargetSettings::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    return Deserialize( config, settings );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTargetSettings::Serialize( CORE::CDataNode& domRootNode                        ,
                                  const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "version", CurrentVersion );
    domRootNode.SetAttribute( "id", id );
    domRootNode.SetAttribute( "product", product );
    domRootNode.SetAttribute( "channel", channel );
    domRootNode.SetAttribute( "installRoot", installRoot );
    if ( !domRootNode.SetValuesOfChildByName( "sources", sources ) )
        return false;
    domRootNode.SetAttribute( "kind", TargetKindToString( kind ) );
    domRootNode.SetAttribute( "serviceName", serviceName );
    domRootNode.SetAttribute( "processImageDirectory", processImageDirectory );
    if ( !domRootNode.SetValuesOfChildByName( "dependsOn", dependsOn ) )
        return false;
    domRootNode.SetAttribute( "gracefulStopTimeoutMs", gracefulStopTimeoutMs );
    domRootNode.SetAttribute( "forceAfterTimeout", forceAfterTimeout );
    domRootNode.SetAttribute( "forcedStopWaitMs", forcedStopWaitMs );
    domRootNode.SetAttribute( "startTimeoutMs", startTimeoutMs );
    domRootNode.SetAttribute( "healthType", HealthTypeToString( healthType ) );
    domRootNode.SetAttribute( "healthSettleMs", healthSettleMs );
    domRootNode.SetAttribute( "healthTimeoutMs", healthTimeoutMs );
    PATCHER::CReleaseDocumentRules::WriteStringMap( domRootNode, "healthParams", healthParams );
    domRootNode.SetAttribute( "scheduleCron", scheduleCron );
    domRootNode.SetAttribute( "windowStartUtc", windowStartUtc );
    domRootNode.SetAttribute( "windowEndUtc", windowEndUtc );
    domRootNode.SetAttribute( "policy", UpdatePolicyToString( policy ) );
    domRootNode.SetAttribute( "forcePush", FleetForcePushPolicyToString( forcePush ) );
    domRootNode.SetAttribute( "applyMode", PATCHER::CApplyJournal::ModeToString( applyMode ) );
    domRootNode.SetAttribute( "bandwidthLimitBytesPerSecond", bandwidthLimitBytesPerSecond );
    domRootNode.SetAttribute( "maxParallelFiles", maxParallelFiles );
    domRootNode.SetAttribute( "installLockPath", installLockPath );
    domRootNode.SetAttribute( "selfUpdate", selfUpdate );
    if ( launch != CLaunchDescriptor() )
    {
        CORE::CDataNode* launchNode = domRootNode.AddChild( "launch", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == launchNode || !launch.Serialize( *launchNode, settings ) )
            return false;
    }

    CORE::CDataNode* engineNode = domRootNode.AddChild( "engine", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == engineNode )
        return false;
    return engine.SaveConfig( *engineNode );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateTargetSettings::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                    const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const UInt32 version = domRootNode.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( CurrentVersion, true );
    if ( version < 1 || version > CurrentVersion )
        return false;

    bool known = true;
    id = domRootNode.GetAttributeValueOrChildValueByName( "id" ).AsString( id, true );
    product = domRootNode.GetAttributeValueOrChildValueByName( "product" ).AsString( product, true );
    channel = domRootNode.GetAttributeValueOrChildValueByName( "channel" ).AsString( channel, true );
    installRoot = domRootNode.GetAttributeValueOrChildValueByName( "installRoot" ).AsString( installRoot, true );
    if ( GUCEF_NULL != domRootNode.FindChild( "sources" ) || !domRootNode.GetAttributeValueOrChildValueByName( "sources" ).IsNULLOrEmpty() )
        domRootNode.GetStringListByName( "sources", sources );

    const CORE::CString kindText = domRootNode.GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty, true );
    if ( !kindText.IsNULLOrEmpty() )
        known = TryParseTargetKind( kindText, kind ) && known;
    serviceName = domRootNode.GetAttributeValueOrChildValueByName( "serviceName" ).AsString( serviceName, true );
    processImageDirectory = domRootNode.GetAttributeValueOrChildValueByName( "processImageDirectory" ).AsString( processImageDirectory, true );
    if ( GUCEF_NULL != domRootNode.FindChild( "dependsOn" ) || !domRootNode.GetAttributeValueOrChildValueByName( "dependsOn" ).IsNULLOrEmpty() )
        domRootNode.GetStringListByName( "dependsOn", dependsOn );
    gracefulStopTimeoutMs = domRootNode.GetAttributeValueOrChildValueByName( "gracefulStopTimeoutMs" ).AsUInt32( gracefulStopTimeoutMs, true );
    forceAfterTimeout = domRootNode.GetAttributeValueOrChildValueByName( "forceAfterTimeout" ).AsBool( forceAfterTimeout, true );
    forcedStopWaitMs = domRootNode.GetAttributeValueOrChildValueByName( "forcedStopWaitMs" ).AsUInt32( forcedStopWaitMs, true );
    startTimeoutMs = domRootNode.GetAttributeValueOrChildValueByName( "startTimeoutMs" ).AsUInt32( startTimeoutMs, true );

    const CORE::CString healthText = domRootNode.GetAttributeValueOrChildValueByName( "healthType" ).AsString( CORE::CString::Empty, true );
    if ( !healthText.IsNULLOrEmpty() )
        known = TryParseHealthType( healthText, healthType ) && known;
    healthSettleMs = domRootNode.GetAttributeValueOrChildValueByName( "healthSettleMs" ).AsUInt64( healthSettleMs, true );
    healthTimeoutMs = domRootNode.GetAttributeValueOrChildValueByName( "healthTimeoutMs" ).AsUInt64( healthTimeoutMs, true );
    if ( GUCEF_NULL != domRootNode.FindChild( "healthParams" ) )
        known = PATCHER::CReleaseDocumentRules::ReadStringMap( domRootNode, "healthParams", MaxHealthParams, healthParams ) && known;

    scheduleCron = domRootNode.GetAttributeValueOrChildValueByName( "scheduleCron" ).AsString( scheduleCron, true );
    windowStartUtc = domRootNode.GetAttributeValueOrChildValueByName( "windowStartUtc" ).AsString( windowStartUtc, true );
    windowEndUtc = domRootNode.GetAttributeValueOrChildValueByName( "windowEndUtc" ).AsString( windowEndUtc, true );

    const CORE::CString policyText = domRootNode.GetAttributeValueOrChildValueByName( "policy" ).AsString( CORE::CString::Empty, true );
    if ( !policyText.IsNULLOrEmpty() )
        known = TryParseUpdatePolicy( policyText, policy ) && known;
    const CORE::CString forcePushText = domRootNode.GetAttributeValueOrChildValueByName( "forcePush" ).AsString( CORE::CString::Empty, true );
    if ( !forcePushText.IsNULLOrEmpty() )
        known = TryParseFleetForcePushPolicy( forcePushText, forcePush ) && known;
    const CORE::CString modeText = domRootNode.GetAttributeValueOrChildValueByName( "applyMode" ).AsString( CORE::CString::Empty, true );
    if ( !modeText.IsNULLOrEmpty() )
        known = PATCHER::CApplyJournal::StringToMode( modeText, applyMode ) && known;
    bandwidthLimitBytesPerSecond = domRootNode.GetAttributeValueOrChildValueByName( "bandwidthLimitBytesPerSecond" ).AsUInt64( bandwidthLimitBytesPerSecond, true );
    maxParallelFiles = domRootNode.GetAttributeValueOrChildValueByName( "maxParallelFiles" ).AsUInt32( maxParallelFiles, true );
    installLockPath = domRootNode.GetAttributeValueOrChildValueByName( "installLockPath" ).AsString( installLockPath, true );
    selfUpdate = domRootNode.GetAttributeValueOrChildValueByName( "selfUpdate" ).AsBool( selfUpdate, true );

    const CORE::CDataNode* launchNode = domRootNode.FindChild( "launch" );
    if ( GUCEF_NULL != launchNode )
        known = launch.Deserialize( *launchNode, settings ) && known;

    const CORE::CDataNode* engineNode = domRootNode.FindChild( "engine" );
    if ( GUCEF_NULL != engineNode )
        known = engine.LoadConfig( *engineNode ) && known;
    return known;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CUpdateTargetSettings::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CUpdateTargetSettings( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateTargetSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CUpdateTargetSettings";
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
