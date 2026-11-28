/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_PATCHER_CAPPLYTRANSACTION_H
#include "gucefPATCHER_CApplyTransaction.h"
#define GUCEF_PATCHER_CAPPLYTRANSACTION_H
#endif /* GUCEF_PATCHER_CAPPLYTRANSACTION_H ? */

#include "gucefPATCHER_CProductUpdaterSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CProductUpdaterSettings::DefaultJobThreadPoolName = "patcher.job";
const CORE::CString CProductUpdaterSettings::DefaultDocumentCodec = "json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
SaveList( CORE::CDataNode& config, const CORE::CString& name, const CORE::CString::StringVector& values )
{GUCEF_TRACE;

    CORE::CDataNode* list = config.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return;
    for ( size_t i=0; i<values.size(); ++i )
        list->AddValueAsChild( values[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
LoadList( const CORE::CDataNode& config, const CORE::CString& name, CORE::CString::StringVector& values )
{GUCEF_TRACE;

    const CORE::CDataNode* list = config.FindChild( name );
    if ( GUCEF_NULL == list )
        return false;
    values.clear();
    CORE::CDataNode::TVariantVector listed = list->GetChildrenValues();
    for ( size_t i=0; i<listed.size(); ++i )
    {
        const CORE::CString value = listed[ i ].AsString( CORE::CString::Empty, true );
        if ( !value.IsNULLOrEmpty() )
            values.push_back( value );
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CProductUpdaterSettings::CProductUpdaterSettings( void )
    : CORE::CIConfigurable()
    , product()
    , channel()
    , installRoot()
    , sources()
    , applyMode( CApplyJournal::MODE_IN_PLACE )
    , keepVersions( CApplyTransaction::DefaultKeepVersions )
    , cpuThreadPoolName( CInstallScanner::DefaultThreadPoolName )
    , cpuThreads( 0 )
    , ioThreadPoolName( CTransferStage::DefaultThreadPoolName )
    , ioThreads( 0 )
    , jobThreadPoolName( DefaultJobThreadPoolName )
    , maxParallelHashes( CInstallScanner::DefaultMaxFilesInFlight )
    , maxParallelFiles( CTransferStage::DefaultMaxParallelFiles )
    , chunkSize( CTransferStage::DefaultChunkSize )
    , bandwidthLimitBytesPerSecond( 0 )
    , retryPolicy( CTransferStage::SSettings().retryPolicy )
    , sourceDemotionMs( CTransferStage::DefaultSourceDemotionMs )
    , freeSpaceMarginBytes( CTransferStage::DefaultFreeSpaceMarginBytes )
    , checkFreeSpace( true )
    , healthSettleMs( 0 )
    , healthTimeoutMs( 60000 )
    , healthPollIntervalMs( 100 )
    , manualHealthDecision( false )
    , protectStoreOwnedComponents( false )
    , excludeStoreOwnedComponents( false )
    , excludedComponents()
    , caseInsensitiveTarget( false )
    , deselectedOptionalComponents()
    , packDelta()
    , documentCodec( DefaultDocumentCodec )
    , progressIntervalMs( 250 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductUpdaterSettings::CProductUpdaterSettings( const CProductUpdaterSettings& src )
    : CORE::CIConfigurable( src )
    , product( src.product )
    , channel( src.channel )
    , installRoot( src.installRoot )
    , sources( src.sources )
    , applyMode( src.applyMode )
    , keepVersions( src.keepVersions )
    , cpuThreadPoolName( src.cpuThreadPoolName )
    , cpuThreads( src.cpuThreads )
    , ioThreadPoolName( src.ioThreadPoolName )
    , ioThreads( src.ioThreads )
    , jobThreadPoolName( src.jobThreadPoolName )
    , maxParallelHashes( src.maxParallelHashes )
    , maxParallelFiles( src.maxParallelFiles )
    , chunkSize( src.chunkSize )
    , bandwidthLimitBytesPerSecond( src.bandwidthLimitBytesPerSecond )
    , retryPolicy( src.retryPolicy )
    , sourceDemotionMs( src.sourceDemotionMs )
    , freeSpaceMarginBytes( src.freeSpaceMarginBytes )
    , checkFreeSpace( src.checkFreeSpace )
    , healthSettleMs( src.healthSettleMs )
    , healthTimeoutMs( src.healthTimeoutMs )
    , healthPollIntervalMs( src.healthPollIntervalMs )
    , manualHealthDecision( src.manualHealthDecision )
    , protectStoreOwnedComponents( src.protectStoreOwnedComponents )
    , excludeStoreOwnedComponents( src.excludeStoreOwnedComponents )
    , excludedComponents( src.excludedComponents )
    , caseInsensitiveTarget( src.caseInsensitiveTarget )
    , deselectedOptionalComponents( src.deselectedOptionalComponents )
    , packDelta( src.packDelta )
    , documentCodec( src.documentCodec )
    , progressIntervalMs( src.progressIntervalMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductUpdaterSettings::~CProductUpdaterSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductUpdaterSettings&
CProductUpdaterSettings::operator=( const CProductUpdaterSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIConfigurable::operator=( src );
        product = src.product;
        channel = src.channel;
        installRoot = src.installRoot;
        sources = src.sources;
        applyMode = src.applyMode;
        keepVersions = src.keepVersions;
        cpuThreadPoolName = src.cpuThreadPoolName;
        cpuThreads = src.cpuThreads;
        ioThreadPoolName = src.ioThreadPoolName;
        ioThreads = src.ioThreads;
        jobThreadPoolName = src.jobThreadPoolName;
        maxParallelHashes = src.maxParallelHashes;
        maxParallelFiles = src.maxParallelFiles;
        chunkSize = src.chunkSize;
        bandwidthLimitBytesPerSecond = src.bandwidthLimitBytesPerSecond;
        retryPolicy = src.retryPolicy;
        sourceDemotionMs = src.sourceDemotionMs;
        freeSpaceMarginBytes = src.freeSpaceMarginBytes;
        checkFreeSpace = src.checkFreeSpace;
        healthSettleMs = src.healthSettleMs;
        healthTimeoutMs = src.healthTimeoutMs;
        healthPollIntervalMs = src.healthPollIntervalMs;
        manualHealthDecision = src.manualHealthDecision;
        protectStoreOwnedComponents = src.protectStoreOwnedComponents;
        excludeStoreOwnedComponents = src.excludeStoreOwnedComponents;
        excludedComponents = src.excludedComponents;
        caseInsensitiveTarget = src.caseInsensitiveTarget;
        deselectedOptionalComponents = src.deselectedOptionalComponents;
        packDelta = src.packDelta;
        documentCodec = src.documentCodec;
        progressIntervalMs = src.progressIntervalMs;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdaterSettings::IsComponentLeftOut( const CReleaseComponent& component ) const
{GUCEF_TRACE;

    return ( excludeStoreOwnedComponents && component.IsStoreOwned() )                                  ||
           excludedComponents.find( component.name ) != excludedComponents.end()                        ||
           ( component.optional && deselectedOptionalComponents.find( component.name ) != deselectedOptionalComponents.end() );
}

/*-------------------------------------------------------------------------*/

CInstallScanner::SSettings
CProductUpdaterSettings::GetScannerSettings( bool verifyMode ) const
{GUCEF_TRACE;

    CInstallScanner::SSettings settings;
    settings.threadPoolName = cpuThreadPoolName;
    settings.threads = cpuThreads;
    settings.maxFilesInFlight = maxParallelHashes;
    settings.chunkSize = chunkSize;
    settings.verifyMode = verifyMode;
    return settings;
}

/*-------------------------------------------------------------------------*/

CTransferStage::SSettings
CProductUpdaterSettings::GetTransferSettings( void ) const
{GUCEF_TRACE;

    CTransferStage::SSettings settings;
    settings.threadPoolName = ioThreadPoolName;
    settings.threads = ioThreads;
    settings.maxParallelFiles = maxParallelFiles;
    settings.chunkSize = chunkSize;
    settings.bandwidthLimitBytesPerSecond = bandwidthLimitBytesPerSecond;
    settings.retryPolicy = retryPolicy;
    settings.sourceDemotionMs = sourceDemotionMs;
    settings.freeSpaceMarginBytes = freeSpaceMarginBytes;
    settings.checkFreeSpace = checkFreeSpace;
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdaterSettings::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    config.SetAttribute( "product", product );
    config.SetAttribute( "channel", channel );
    config.SetAttribute( "installRoot", installRoot );
    SaveList( config, "sources", sources );
    config.SetAttribute( "applyMode", CApplyJournal::ModeToString( applyMode ) );
    config.SetAttribute( "keepVersions", keepVersions );
    config.SetAttribute( "cpuThreadPoolName", cpuThreadPoolName );
    config.SetAttribute( "cpuThreads", cpuThreads );
    config.SetAttribute( "ioThreadPoolName", ioThreadPoolName );
    config.SetAttribute( "ioThreads", ioThreads );
    config.SetAttribute( "jobThreadPoolName", jobThreadPoolName );
    config.SetAttribute( "maxParallelHashes", maxParallelHashes );
    config.SetAttribute( "maxParallelFiles", maxParallelFiles );
    config.SetAttribute( "chunkSize", chunkSize );
    config.SetAttribute( "bandwidthLimitBytesPerSecond", bandwidthLimitBytesPerSecond );
    config.SetAttribute( "retryMaxAttempts", retryPolicy.GetMaxAttempts() );
    config.SetAttribute( "retryBackoffInitialMs", retryPolicy.GetBackoffInitialMs() );
    config.SetAttribute( "retryBackoffMaxMs", retryPolicy.GetBackoffMaxMs() );
    config.SetAttribute( "retryJitterPercent", retryPolicy.GetJitterPercent() );
    config.SetAttribute( "sourceDemotionMs", sourceDemotionMs );
    config.SetAttribute( "freeSpaceMarginBytes", freeSpaceMarginBytes );
    config.SetAttribute( "checkFreeSpace", checkFreeSpace );
    config.SetAttribute( "healthSettleMs", healthSettleMs );
    config.SetAttribute( "healthTimeoutMs", healthTimeoutMs );
    config.SetAttribute( "healthPollIntervalMs", healthPollIntervalMs );
    config.SetAttribute( "manualHealthDecision", manualHealthDecision );
    config.SetAttribute( "protectStoreOwnedComponents", protectStoreOwnedComponents );
    config.SetAttribute( "excludeStoreOwnedComponents", excludeStoreOwnedComponents );
    CORE::CString::StringVector excluded;
    for ( CORE::CString::StringSet::const_iterator i = excludedComponents.begin(); i != excludedComponents.end(); ++i )
        excluded.push_back( (*i) );
    SaveList( config, "excludedComponents", excluded );
    config.SetAttribute( "caseInsensitiveTarget", caseInsensitiveTarget );
    CORE::CString::StringVector deselected;
    for ( CORE::CString::StringSet::const_iterator i = deselectedOptionalComponents.begin(); i != deselectedOptionalComponents.end(); ++i )
        deselected.push_back( (*i) );
    SaveList( config, "deselectedOptionalComponents", deselected );
    CORE::CDataNode* packDeltaNode = config.AddChild( "packDelta", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == packDeltaNode || !packDelta.SaveConfig( *packDeltaNode ) )
        return false;
    config.SetAttribute( "documentCodec", documentCodec );
    config.SetAttribute( "progressIntervalMs", progressIntervalMs );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdaterSettings::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    product = config.GetAttributeValueOrChildValueByName( "product" ).AsString( product, true );
    channel = config.GetAttributeValueOrChildValueByName( "channel" ).AsString( channel, true );
    installRoot = config.GetAttributeValueOrChildValueByName( "installRoot" ).AsString( installRoot, true );
    LoadList( config, "sources", sources );
    const CORE::CString mode = config.GetAttributeValueOrChildValueByName( "applyMode" ).AsString( CORE::CString::Empty, true );
    if ( !mode.IsNULLOrEmpty() && !CApplyJournal::StringToMode( mode, applyMode ) )
        return false;
    keepVersions = config.GetAttributeValueOrChildValueByName( "keepVersions" ).AsUInt32( keepVersions, true );
    cpuThreadPoolName = config.GetAttributeValueOrChildValueByName( "cpuThreadPoolName" ).AsString( cpuThreadPoolName, true );
    cpuThreads = config.GetAttributeValueOrChildValueByName( "cpuThreads" ).AsUInt32( cpuThreads, true );
    ioThreadPoolName = config.GetAttributeValueOrChildValueByName( "ioThreadPoolName" ).AsString( ioThreadPoolName, true );
    ioThreads = config.GetAttributeValueOrChildValueByName( "ioThreads" ).AsUInt32( ioThreads, true );
    jobThreadPoolName = config.GetAttributeValueOrChildValueByName( "jobThreadPoolName" ).AsString( jobThreadPoolName, true );
    maxParallelHashes = config.GetAttributeValueOrChildValueByName( "maxParallelHashes" ).AsUInt32( maxParallelHashes, true );
    maxParallelFiles = config.GetAttributeValueOrChildValueByName( "maxParallelFiles" ).AsUInt32( maxParallelFiles, true );
    chunkSize = config.GetAttributeValueOrChildValueByName( "chunkSize" ).AsUInt32( chunkSize, true );
    bandwidthLimitBytesPerSecond = config.GetAttributeValueOrChildValueByName( "bandwidthLimitBytesPerSecond" ).AsUInt64( bandwidthLimitBytesPerSecond, true );
    retryPolicy.SetMaxAttempts( config.GetAttributeValueOrChildValueByName( "retryMaxAttempts" ).AsUInt32( retryPolicy.GetMaxAttempts(), true ) );
    retryPolicy.SetBackoffInitialMs( config.GetAttributeValueOrChildValueByName( "retryBackoffInitialMs" ).AsUInt64( retryPolicy.GetBackoffInitialMs(), true ) );
    retryPolicy.SetBackoffMaxMs( config.GetAttributeValueOrChildValueByName( "retryBackoffMaxMs" ).AsUInt64( retryPolicy.GetBackoffMaxMs(), true ) );
    retryPolicy.SetJitterPercent( config.GetAttributeValueOrChildValueByName( "retryJitterPercent" ).AsUInt32( retryPolicy.GetJitterPercent(), true ) );
    sourceDemotionMs = config.GetAttributeValueOrChildValueByName( "sourceDemotionMs" ).AsUInt64( sourceDemotionMs, true );
    freeSpaceMarginBytes = config.GetAttributeValueOrChildValueByName( "freeSpaceMarginBytes" ).AsUInt64( freeSpaceMarginBytes, true );
    checkFreeSpace = config.GetAttributeValueOrChildValueByName( "checkFreeSpace" ).AsBool( checkFreeSpace, true );
    healthSettleMs = config.GetAttributeValueOrChildValueByName( "healthSettleMs" ).AsUInt64( healthSettleMs, true );
    healthTimeoutMs = config.GetAttributeValueOrChildValueByName( "healthTimeoutMs" ).AsUInt64( healthTimeoutMs, true );
    healthPollIntervalMs = config.GetAttributeValueOrChildValueByName( "healthPollIntervalMs" ).AsUInt32( healthPollIntervalMs, true );
    manualHealthDecision = config.GetAttributeValueOrChildValueByName( "manualHealthDecision" ).AsBool( manualHealthDecision, true );
    protectStoreOwnedComponents = config.GetAttributeValueOrChildValueByName( "protectStoreOwnedComponents" ).AsBool( protectStoreOwnedComponents, true );
    excludeStoreOwnedComponents = config.GetAttributeValueOrChildValueByName( "excludeStoreOwnedComponents" ).AsBool( excludeStoreOwnedComponents, true );
    CORE::CString::StringVector excludedList;
    if ( LoadList( config, "excludedComponents", excludedList ) )
    {
        excludedComponents.clear();
        for ( size_t i=0; i<excludedList.size(); ++i )
            excludedComponents.insert( excludedList[ i ] );
    }
    caseInsensitiveTarget = config.GetAttributeValueOrChildValueByName( "caseInsensitiveTarget" ).AsBool( caseInsensitiveTarget, true );
    CORE::CString::StringVector deselected;
    if ( LoadList( config, "deselectedOptionalComponents", deselected ) )
    {
        deselectedOptionalComponents.clear();
        for ( size_t i=0; i<deselected.size(); ++i )
            deselectedOptionalComponents.insert( deselected[ i ] );
    }
    const CORE::CDataNode* packDeltaNode = config.FindChild( "packDelta" );
    if ( GUCEF_NULL != packDeltaNode && !packDelta.LoadConfig( *packDeltaNode ) )
        return false;
    documentCodec = config.GetAttributeValueOrChildValueByName( "documentCodec" ).AsString( documentCodec, true );
    progressIntervalMs = config.GetAttributeValueOrChildValueByName( "progressIntervalMs" ).AsUInt32( progressIntervalMs, true );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductUpdaterSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PATCHER::CProductUpdaterSettings";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
