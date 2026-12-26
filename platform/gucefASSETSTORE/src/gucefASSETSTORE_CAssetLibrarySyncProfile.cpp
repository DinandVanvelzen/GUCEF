/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
 *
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

#ifndef GUCEF_ASSETSTORE_CASSETDIGEST_H
#include "gucefASSETSTORE_CAssetDigest.h"
#define GUCEF_ASSETSTORE_CASSETDIGEST_H
#endif /* GUCEF_ASSETSTORE_CASSETDIGEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREJSON_H
#include "gucefASSETSTORE_CAssetStoreJson.h"
#define GUCEF_ASSETSTORE_CASSETSTOREJSON_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREJSON_H ? */

#include "gucefASSETSTORE_CAssetLibrarySyncProfile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetLibrarySyncProfile::OnStaleKeep = "keep";
const CORE::CString CAssetLibrarySyncProfile::OnStaleReport = "report";
const CORE::CString CAssetLibrarySyncProfile::OrderNewest = "newest";
const CORE::CString CAssetLibrarySyncProfile::OrderOldest = "oldest";
const CORE::CString CAssetLibrarySyncProfile::OrderSmallest = "smallest";
const CORE::CString CAssetLibrarySyncProfile::OrderStore = "store";

/*-------------------------------------------------------------------------*/

CAssetLibrarySyncProfile::CAssetLibrarySyncProfile( void )
    : CORE::CIDataNodeSerializable()
    , m_enabled( false )
    , m_schedule()
    , m_formats()
    , m_listingTypes()
    , m_licenceClasses()
    , m_maxItemBytes( 0 )
    , m_minItemBytes( 0 )
    , m_skipUnknownSize( false )
    , m_onStale( OnStaleKeep )
    , m_order( OrderNewest )
    , m_adoptExisting( true )
    , m_maxSyncAttempts( 0 )
    , m_retryBackoffMinutes( 15 )
    , m_maxInFlightPerStore( 0 )
    , m_reservePercent( 0 )
    , m_reserveBytes( 0 )
    , m_diskFactor( 2.0 )
    , m_unknownSizeEstimateBytes( 1024ULL * 1024 * 1024 )
    , m_maxItemsPerHour( 0 )
    , m_maxItemsPerDay( 0 )
    , m_maxBytesPerDay( 0 )
    , m_maxStagedBytes( 0 )
    , m_maxPendingIngests( 8 )
    , m_enrichInFlight( 1 )
    , m_indexAfter( true )
    , m_planMaxAgeMinutes( 1440 )
    , m_detailsMaxAgeDays( 14 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetLibrarySyncProfile::~CAssetLibrarySyncProfile()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetLibrarySyncProfile::IsValid( CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    CORE::CCronSchedule cron;
    if ( !m_schedule.IsNULLOrEmpty() && !cron.FromCronString( m_schedule ) )
        reason = "schedule \"" + m_schedule + "\" is not a cron expression (minute hour day-of-month month day-of-week, UTC)";
    else
    if ( OnStaleKeep != m_onStale && OnStaleReport != m_onStale )
        reason = "onStale \"" + m_onStale + "\" is not known: keep or report (replace is not built in this version)";
    else
    if ( OrderNewest != m_order && OrderOldest != m_order && OrderSmallest != m_order && OrderStore != m_order )
        reason = "order \"" + m_order + "\" is not known: newest, oldest, smallest or store";
    else
    if ( m_diskFactor < 1.0 )
        reason = "diskFactor is below 1";
    else
    if ( m_reservePercent > 100 )
        reason = "reservePercent is above 100";
    return reason.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetLibrarySyncProfile::GetPlanFingerprint( void ) const
{GUCEF_TRACE;

    // the members that shape a plan, in a fixed order; the sets are ordered already
    CORE::CDataNodeSerializableSettings settings;
    CORE::CDataNode formatsNode( "formats", GUCEF_DATATYPE_OBJECT );
    m_formats.Serialize( formatsNode, settings );
    CORE::CString text;
    CAssetStoreJson::ToText( formatsNode, text );
    text += "\n";
    for ( CORE::CString::StringSet::const_iterator i = m_listingTypes.begin(); i != m_listingTypes.end(); ++i )
        text += (*i) + ",";
    text += "\n";
    for ( CORE::CString::StringSet::const_iterator i = m_licenceClasses.begin(); i != m_licenceClasses.end(); ++i )
        text += (*i) + ",";
    text += "\n" + CORE::ToString( m_maxItemBytes ) + "\n" + CORE::ToString( m_minItemBytes ) + "\n" + CORE::ToString( m_skipUnknownSize ) +
            "\n" + m_onStale + "\n" + CORE::ToString( m_adoptExisting );
    CAssetDigest digest( CAssetDigest::Sha256 );
    const UInt32 size = text.ByteSize();
    digest.Update( text.C_String(), size > 0 ? size - 1 : 0 );
    return digest.FinalHex();
}

/*-------------------------------------------------------------------------*/

bool
CAssetLibrarySyncProfile::Serialize( CORE::CDataNode& domRootNode                        ,
                                     const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = domRootNode.SetAttribute( "enabled", m_enabled );
    if ( !m_schedule.IsNULLOrEmpty() )
        success = domRootNode.SetAttribute( "schedule", m_schedule ) && success;
    CORE::CDataNode* formatsNode = domRootNode.AddChild( "formats", GUCEF_DATATYPE_OBJECT );
    success = GUCEF_NULL != formatsNode && m_formats.Serialize( *formatsNode, settings ) && success;
    success = domRootNode.SetValuesOfChildByName( "listingTypes", m_listingTypes ) && success;
    success = domRootNode.SetValuesOfChildByName( "licenceClasses", m_licenceClasses ) && success;
    success = domRootNode.SetAttribute( "maxItemBytes", m_maxItemBytes ) && success;
    success = domRootNode.SetAttribute( "minItemBytes", m_minItemBytes ) && success;
    success = domRootNode.SetAttribute( "skipUnknownSize", m_skipUnknownSize ) && success;
    success = domRootNode.SetAttribute( "onStale", m_onStale ) && success;
    success = domRootNode.SetAttribute( "order", m_order ) && success;
    success = domRootNode.SetAttribute( "adoptExisting", m_adoptExisting ) && success;
    success = domRootNode.SetAttribute( "maxSyncAttempts", m_maxSyncAttempts ) && success;
    success = domRootNode.SetAttribute( "retryBackoffMinutes", m_retryBackoffMinutes ) && success;
    success = domRootNode.SetAttribute( "maxInFlightPerStore", m_maxInFlightPerStore ) && success;
    success = domRootNode.SetAttribute( "reservePercent", m_reservePercent ) && success;
    success = domRootNode.SetAttribute( "reserveBytes", m_reserveBytes ) && success;
    success = domRootNode.SetAttribute( "diskFactor", CORE::CVariant( m_diskFactor ) ) && success;
    success = domRootNode.SetAttribute( "unknownSizeEstimateBytes", m_unknownSizeEstimateBytes ) && success;
    success = domRootNode.SetAttribute( "maxItemsPerHour", m_maxItemsPerHour ) && success;
    success = domRootNode.SetAttribute( "maxItemsPerDay", m_maxItemsPerDay ) && success;
    success = domRootNode.SetAttribute( "maxBytesPerDay", m_maxBytesPerDay ) && success;
    success = domRootNode.SetAttribute( "maxStagedBytes", m_maxStagedBytes ) && success;
    success = domRootNode.SetAttribute( "maxPendingIngests", m_maxPendingIngests ) && success;
    success = domRootNode.SetAttribute( "enrichInFlight", m_enrichInFlight ) && success;
    success = domRootNode.SetAttribute( "indexAfter", m_indexAfter ) && success;
    success = domRootNode.SetAttribute( "planMaxAgeMinutes", m_planMaxAgeMinutes ) && success;
    success = domRootNode.SetAttribute( "detailsMaxAgeDays", m_detailsMaxAgeDays ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLibrarySyncProfile::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                       const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_enabled = domRootNode.GetAttributeValueOrChildValueByName( "enabled" ).AsBool( m_enabled, true );
    m_schedule = domRootNode.GetAttributeValueOrChildValueByName( "schedule" ).AsString( m_schedule, true );
    const CORE::CDataNode* formatsNode = domRootNode.FindChild( "formats" );
    if ( GUCEF_NULL != formatsNode )
        m_formats.Deserialize( *formatsNode, settings );
    if ( GUCEF_NULL != domRootNode.FindChild( "listingTypes" ) )
    {
        m_listingTypes.clear();
        domRootNode.GetValuesOfChildByName( "listingTypes", m_listingTypes );
    }
    if ( GUCEF_NULL != domRootNode.FindChild( "licenceClasses" ) )
    {
        m_licenceClasses.clear();
        domRootNode.GetValuesOfChildByName( "licenceClasses", m_licenceClasses );
    }
    m_maxItemBytes = domRootNode.GetAttributeValueOrChildValueByName( "maxItemBytes" ).AsUInt64( m_maxItemBytes, true );
    m_minItemBytes = domRootNode.GetAttributeValueOrChildValueByName( "minItemBytes" ).AsUInt64( m_minItemBytes, true );
    m_skipUnknownSize = domRootNode.GetAttributeValueOrChildValueByName( "skipUnknownSize" ).AsBool( m_skipUnknownSize, true );
    m_onStale = domRootNode.GetAttributeValueOrChildValueByName( "onStale" ).AsString( m_onStale, true );
    m_order = domRootNode.GetAttributeValueOrChildValueByName( "order" ).AsString( m_order, true );
    m_adoptExisting = domRootNode.GetAttributeValueOrChildValueByName( "adoptExisting" ).AsBool( m_adoptExisting, true );
    m_maxSyncAttempts = domRootNode.GetAttributeValueOrChildValueByName( "maxSyncAttempts" ).AsUInt32( m_maxSyncAttempts, true );
    m_retryBackoffMinutes = domRootNode.GetAttributeValueOrChildValueByName( "retryBackoffMinutes" ).AsUInt32( m_retryBackoffMinutes, true );
    m_maxInFlightPerStore = domRootNode.GetAttributeValueOrChildValueByName( "maxInFlightPerStore" ).AsUInt32( m_maxInFlightPerStore, true );
    m_reservePercent = domRootNode.GetAttributeValueOrChildValueByName( "reservePercent" ).AsUInt32( m_reservePercent, true );
    m_reserveBytes = domRootNode.GetAttributeValueOrChildValueByName( "reserveBytes" ).AsUInt64( m_reserveBytes, true );
    m_diskFactor = domRootNode.GetAttributeValueOrChildValueByName( "diskFactor" ).AsFloat64( m_diskFactor, true );
    m_unknownSizeEstimateBytes = domRootNode.GetAttributeValueOrChildValueByName( "unknownSizeEstimateBytes" ).AsUInt64( m_unknownSizeEstimateBytes, true );
    m_maxItemsPerHour = domRootNode.GetAttributeValueOrChildValueByName( "maxItemsPerHour" ).AsUInt32( m_maxItemsPerHour, true );
    m_maxItemsPerDay = domRootNode.GetAttributeValueOrChildValueByName( "maxItemsPerDay" ).AsUInt32( m_maxItemsPerDay, true );
    m_maxBytesPerDay = domRootNode.GetAttributeValueOrChildValueByName( "maxBytesPerDay" ).AsUInt64( m_maxBytesPerDay, true );
    m_maxStagedBytes = domRootNode.GetAttributeValueOrChildValueByName( "maxStagedBytes" ).AsUInt64( m_maxStagedBytes, true );
    m_maxPendingIngests = domRootNode.GetAttributeValueOrChildValueByName( "maxPendingIngests" ).AsUInt32( m_maxPendingIngests, true );
    m_enrichInFlight = domRootNode.GetAttributeValueOrChildValueByName( "enrichInFlight" ).AsUInt32( m_enrichInFlight, true );
    m_indexAfter = domRootNode.GetAttributeValueOrChildValueByName( "indexAfter" ).AsBool( m_indexAfter, true );
    m_planMaxAgeMinutes = domRootNode.GetAttributeValueOrChildValueByName( "planMaxAgeMinutes" ).AsUInt32( m_planMaxAgeMinutes, true );
    m_detailsMaxAgeDays = domRootNode.GetAttributeValueOrChildValueByName( "detailsMaxAgeDays" ).AsUInt32( m_detailsMaxAgeDays, true );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetLibrarySyncProfile::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetLibrarySyncProfile( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CAssetLibrarySyncProfile::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CAssetLibrarySyncProfile::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::ASSETSTORE::CAssetLibrarySyncProfile";
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetLibrarySyncProfile::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetLibrarySyncProfile";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
