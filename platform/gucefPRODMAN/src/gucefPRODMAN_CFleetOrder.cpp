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

#include "gucefPRODMAN_CFleetOrder.h"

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

const UInt32 CFleetOrder::CurrentVersion;
const UInt32 CFleetOrder::MaxIdLength;

static const UInt32 Sha256HexDigits = 64;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Visible ASCII without spaces and of a bounded length: an id that is safe in logs, keys and file names */
static bool
IsPlainId( const CORE::CString& text )
{GUCEF_TRACE;

    UInt32 length = text.Length();
    if ( 0 == length || length > CFleetOrder::MaxIdLength )
        return false;
    const char* chars = text.C_String();
    for ( UInt32 i=0; i<length; ++i )
        if ( chars[ i ] < 0x21 || chars[ i ] > 0x7E )
            return false;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetOrder::CFleetOrder( void )
    : CORE::CIDataNodeSerializable()
    , orderId()
    , createdUtcMs( 0 )
    , deadlineUtcMs( 0 )
    , product()
    , channel()
    , kind( FLEETORDERKIND_UPDATE )
    , sequence( 0 )
    , manifestSha256()
    , selector()
    , mode( FLEETORDERMODE_PREPARE_AND_APPLY )
    , strategy( FLEETORDERSTRATEGY_ALL_AT_ONCE )
    , canaryNames()
    , waveSizeCount( 0 )
    , waveSizePercent( 0 )
    , pauseBetweenWavesMs( 0 )
    , abortFailureCount( 0 )
    , abortFailurePercent( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetOrder::CFleetOrder( const CFleetOrder& src )
    : CORE::CIDataNodeSerializable( src )
    , orderId( src.orderId )
    , createdUtcMs( src.createdUtcMs )
    , deadlineUtcMs( src.deadlineUtcMs )
    , product( src.product )
    , channel( src.channel )
    , kind( src.kind )
    , sequence( src.sequence )
    , manifestSha256( src.manifestSha256 )
    , selector( src.selector )
    , mode( src.mode )
    , strategy( src.strategy )
    , canaryNames( src.canaryNames )
    , waveSizeCount( src.waveSizeCount )
    , waveSizePercent( src.waveSizePercent )
    , pauseBetweenWavesMs( src.pauseBetweenWavesMs )
    , abortFailureCount( src.abortFailureCount )
    , abortFailurePercent( src.abortFailurePercent )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetOrder::~CFleetOrder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetOrder&
CFleetOrder::operator=( const CFleetOrder& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        orderId = src.orderId;
        createdUtcMs = src.createdUtcMs;
        deadlineUtcMs = src.deadlineUtcMs;
        product = src.product;
        channel = src.channel;
        kind = src.kind;
        sequence = src.sequence;
        manifestSha256 = src.manifestSha256;
        selector = src.selector;
        mode = src.mode;
        strategy = src.strategy;
        canaryNames = src.canaryNames;
        waveSizeCount = src.waveSizeCount;
        waveSizePercent = src.waveSizePercent;
        pauseBetweenWavesMs = src.pauseBetweenWavesMs;
        abortFailureCount = src.abortFailureCount;
        abortFailurePercent = src.abortFailurePercent;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CFleetOrder::operator==( const CFleetOrder& other ) const
{GUCEF_TRACE;

    return orderId == other.orderId                         &&
           createdUtcMs == other.createdUtcMs               &&
           deadlineUtcMs == other.deadlineUtcMs             &&
           product == other.product                         &&
           channel == other.channel                         &&
           kind == other.kind                               &&
           sequence == other.sequence                       &&
           manifestSha256 == other.manifestSha256           &&
           selector == other.selector                       &&
           mode == other.mode                               &&
           strategy == other.strategy                       &&
           canaryNames == other.canaryNames                 &&
           waveSizeCount == other.waveSizeCount             &&
           waveSizePercent == other.waveSizePercent         &&
           pauseBetweenWavesMs == other.pauseBetweenWavesMs &&
           abortFailureCount == other.abortFailureCount     &&
           abortFailurePercent == other.abortFailurePercent;
}

/*-------------------------------------------------------------------------*/

bool
CFleetOrder::operator!=( const CFleetOrder& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CFleetOrder::IsValid( CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    if ( !IsPlainId( orderId ) )
        reason = "the order id is missing, too long or holds spaces or control characters";
    else
    if ( !IsPlainId( product ) )
        reason = "the product is missing, too long or holds spaces or control characters";
    else
    if ( !IsPlainId( channel ) )
        reason = "the channel is missing, too long or holds spaces or control characters";
    else
    if ( (UInt32) kind >= (UInt32) FLEETORDERKIND_COUNT )
        reason = "the kind is not known";
    else
    if ( FLEETORDERKIND_UPDATE == kind && 0 == sequence )
        reason = "the sequence must be above 0";
    else
    if ( FLEETORDERKIND_UPDATE == kind && !CORE::IsLowerHexDigest( manifestSha256, Sha256HexDigits ) )
        reason = "the manifest digest must be 64 lower case hex digits";
    else
    if ( FLEETORDERKIND_UPDATE != kind && 0 == sequence && !manifestSha256.IsNULLOrEmpty() )
        reason = "a " + FleetOrderKindToString( kind ) + " of any installed release (sequence 0) names no manifest digest";
    else
    if ( FLEETORDERKIND_UPDATE != kind && 0 != sequence && !CORE::IsLowerHexDigest( manifestSha256, Sha256HexDigits ) )
        reason = "the manifest digest of the release to " + FleetOrderKindToString( kind ) + " must be 64 lower case hex digits";
    else
    if ( FLEETORDERKIND_UPDATE != kind && FLEETORDERMODE_PREPARE_AND_APPLY != mode )
        reason = "a " + FleetOrderKindToString( kind ) + " has nothing to stage: its mode is prepare and apply";
    else
    if ( selector.IsEmpty() )
        reason = "the selector names no targets";
    else
    if ( mode != FLEETORDERMODE_PREPARE_ONLY && mode != FLEETORDERMODE_PREPARE_AND_APPLY )
        reason = "the mode is not known";
    else
    if ( strategy != FLEETORDERSTRATEGY_ALL_AT_ONCE && strategy != FLEETORDERSTRATEGY_WAVES )
        reason = "the strategy is not known";
    else
    if ( waveSizePercent > 100 )
        reason = "the wave size percentage is above 100";
    else
    if ( abortFailurePercent > 100 )
        reason = "the failure percentage is above 100";
    else
    if ( FLEETORDERSTRATEGY_WAVES == strategy && 0 == waveSizeCount && 0 == waveSizePercent )
        reason = "the waves strategy needs a wave size, as a count or a percentage";
    else
    if ( 0 != deadlineUtcMs && deadlineUtcMs <= createdUtcMs )
        reason = "the deadline is not after the creation time";
    return reason.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CFleetOrder::IsValid( void ) const
{GUCEF_TRACE;

    CORE::CString reason;
    return IsValid( reason );
}

/*-------------------------------------------------------------------------*/

bool
CFleetOrder::Serialize( CORE::CDataNode& domRootNode                        ,
                        const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    // a kind an older reader does not know is a document it refuses, not an update
    domRootNode.SetAttribute( "version", FLEETORDERKIND_UPDATE == kind ? (UInt32) 1 : CurrentVersion );
    domRootNode.SetAttribute( "orderId", orderId );
    domRootNode.SetAttribute( "kind", FleetOrderKindToString( kind ) );
    domRootNode.SetAttribute( "createdUtcMs", createdUtcMs );
    domRootNode.SetAttribute( "deadlineUtcMs", deadlineUtcMs );
    domRootNode.SetAttribute( "product", product );
    domRootNode.SetAttribute( "channel", channel );
    domRootNode.SetAttribute( "sequence", sequence );
    domRootNode.SetAttribute( "manifestSha256", manifestSha256 );
    domRootNode.SetAttribute( "mode", FleetOrderModeToString( mode ) );

    CORE::CDataNode* selectorNode = domRootNode.AddChild( "targets", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == selectorNode || !selector.Serialize( *selectorNode, settings ) )
        return false;

    CORE::CDataNode* strategyNode = domRootNode.AddChild( "strategy", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == strategyNode )
        return false;
    strategyNode->SetAttribute( "type", FleetOrderStrategyToString( strategy ) );
    strategyNode->SetAttribute( "waveSizeCount", waveSizeCount );
    strategyNode->SetAttribute( "waveSizePercent", waveSizePercent );
    strategyNode->SetAttribute( "pauseBetweenWavesMs", pauseBetweenWavesMs );
    if ( !strategyNode->SetValuesOfChildByName( "canary", canaryNames ) )
        return false;

    CORE::CDataNode* abortNode = domRootNode.AddChild( "abort", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == abortNode )
        return false;
    abortNode->SetAttribute( "failureCount", abortFailureCount );
    abortNode->SetAttribute( "failurePercent", abortFailurePercent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFleetOrder::Deserialize( const CORE::CDataNode& domRootNode                  ,
                          const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    UInt32 version = domRootNode.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true );
    if ( version < 1 || version > CurrentVersion )
        return false;

    orderId = domRootNode.GetAttributeValueOrChildValueByName( "orderId" ).AsString( CORE::CString::Empty, true );
    createdUtcMs = domRootNode.GetAttributeValueOrChildValueByName( "createdUtcMs" ).AsUInt64( 0, true );
    deadlineUtcMs = domRootNode.GetAttributeValueOrChildValueByName( "deadlineUtcMs" ).AsUInt64( 0, true );
    product = domRootNode.GetAttributeValueOrChildValueByName( "product" ).AsString( CORE::CString::Empty, true );
    channel = domRootNode.GetAttributeValueOrChildValueByName( "channel" ).AsString( CORE::CString::Empty, true );
    sequence = domRootNode.GetAttributeValueOrChildValueByName( "sequence" ).AsUInt64( 0, true );
    manifestSha256 = domRootNode.GetAttributeValueOrChildValueByName( "manifestSha256" ).AsString( CORE::CString::Empty, true );

    kind = FLEETORDERKIND_UPDATE;
    bool known = true;
    const CORE::CString kindText = domRootNode.GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty, true );
    if ( !kindText.IsNULLOrEmpty() )
        known = TryParseFleetOrderKind( kindText, kind );
    const CORE::CString modeText = domRootNode.GetAttributeValueOrChildValueByName( "mode" ).AsString( CORE::CString::Empty, true );
    if ( !modeText.IsNULLOrEmpty() || FLEETORDERKIND_UPDATE == kind )
        known = TryParseFleetOrderMode( modeText, mode ) && known;
    else
        mode = FLEETORDERMODE_PREPARE_AND_APPLY;

    selector = CFleetTargetSelector();
    const CORE::CDataNode* selectorNode = domRootNode.FindChild( "targets" );
    if ( GUCEF_NULL != selectorNode )
        selector.Deserialize( *selectorNode, settings );

    strategy = FLEETORDERSTRATEGY_ALL_AT_ONCE;
    waveSizeCount = 0;
    waveSizePercent = 0;
    pauseBetweenWavesMs = 0;
    canaryNames.clear();
    const CORE::CDataNode* strategyNode = domRootNode.FindChild( "strategy" );
    if ( GUCEF_NULL != strategyNode )
    {
        known = TryParseFleetOrderStrategy( strategyNode->GetAttributeValueOrChildValueByName( "type" ).AsString( CORE::CString::Empty, true ), strategy ) && known;
        waveSizeCount = strategyNode->GetAttributeValueOrChildValueByName( "waveSizeCount" ).AsUInt32( 0, true );
        waveSizePercent = strategyNode->GetAttributeValueOrChildValueByName( "waveSizePercent" ).AsUInt32( 0, true );
        pauseBetweenWavesMs = strategyNode->GetAttributeValueOrChildValueByName( "pauseBetweenWavesMs" ).AsUInt64( 0, true );
        strategyNode->GetStringListByName( "canary", canaryNames );
    }

    abortFailureCount = 0;
    abortFailurePercent = 0;
    const CORE::CDataNode* abortNode = domRootNode.FindChild( "abort" );
    if ( GUCEF_NULL != abortNode )
    {
        abortFailureCount = abortNode->GetAttributeValueOrChildValueByName( "failureCount" ).AsUInt32( 0, true );
        abortFailurePercent = abortNode->GetAttributeValueOrChildValueByName( "failurePercent" ).AsUInt32( 0, true );
    }
    return known;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CFleetOrder::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CFleetOrder( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFleetOrder::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CFleetOrder";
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
