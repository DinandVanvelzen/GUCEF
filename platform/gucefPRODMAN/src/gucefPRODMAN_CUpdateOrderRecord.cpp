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

#include "gucefPRODMAN_CUpdateOrderRecord.h"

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

const UInt32 CUpdateOrderRecord::CurrentVersion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUpdateOrderRecord::CUpdateOrderRecord( void )
    : CORE::CIDataNodeSerializable()
    , orderId()
    , targetId()
    , product()
    , channel()
    , kind( FLEETORDERKIND_UPDATE )
    , sequence( 0 )
    , manifestSha256()
    , state( FLEETNODESTATE_PENDING )
    , detail()
    , verifiedSequence( 0 )
    , updatedUtcMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateOrderRecord::CUpdateOrderRecord( const CUpdateOrderRecord& src )
    : CORE::CIDataNodeSerializable( src )
    , orderId( src.orderId )
    , targetId( src.targetId )
    , product( src.product )
    , channel( src.channel )
    , kind( src.kind )
    , sequence( src.sequence )
    , manifestSha256( src.manifestSha256 )
    , state( src.state )
    , detail( src.detail )
    , verifiedSequence( src.verifiedSequence )
    , updatedUtcMs( src.updatedUtcMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateOrderRecord::~CUpdateOrderRecord()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateOrderRecord&
CUpdateOrderRecord::operator=( const CUpdateOrderRecord& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        orderId = src.orderId;
        targetId = src.targetId;
        product = src.product;
        channel = src.channel;
        kind = src.kind;
        sequence = src.sequence;
        manifestSha256 = src.manifestSha256;
        state = src.state;
        detail = src.detail;
        verifiedSequence = src.verifiedSequence;
        updatedUtcMs = src.updatedUtcMs;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateOrderRecord::operator==( const CUpdateOrderRecord& other ) const
{GUCEF_TRACE;

    return orderId == other.orderId && targetId == other.targetId && product == other.product && channel == other.channel &&
           kind == other.kind && sequence == other.sequence && manifestSha256 == other.manifestSha256 && state == other.state && detail == other.detail &&
           verifiedSequence == other.verifiedSequence && updatedUtcMs == other.updatedUtcMs;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateOrderRecord::operator!=( const CUpdateOrderRecord& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateOrderRecord::IsTerminal( void ) const
{GUCEF_TRACE;

    return IsFleetNodeStateTerminal( state );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateOrderRecord::Serialize( CORE::CDataNode& domRootNode                        ,
                               const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "version", FLEETORDERKIND_UPDATE == kind ? (UInt32) 1 : CurrentVersion );
    if ( FLEETORDERKIND_UPDATE != kind )
        domRootNode.SetAttribute( "kind", FleetOrderKindToString( kind ) );
    domRootNode.SetAttribute( "orderId", orderId );
    domRootNode.SetAttribute( "targetId", targetId );
    domRootNode.SetAttribute( "product", product );
    domRootNode.SetAttribute( "channel", channel );
    domRootNode.SetAttribute( "sequence", sequence );
    domRootNode.SetAttribute( "manifestSha256", manifestSha256 );
    domRootNode.SetAttribute( "state", FleetNodeStateToString( state ) );
    domRootNode.SetAttribute( "detail", detail );
    domRootNode.SetAttribute( "verifiedSequence", verifiedSequence );
    domRootNode.SetAttribute( "updatedUtcMs", updatedUtcMs );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateOrderRecord::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                 const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const UInt32 version = domRootNode.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true );
    if ( version < 1 || version > CurrentVersion )
        return false;
    orderId = domRootNode.GetAttributeValueOrChildValueByName( "orderId" ).AsString( CORE::CString::Empty, true );
    targetId = domRootNode.GetAttributeValueOrChildValueByName( "targetId" ).AsString( CORE::CString::Empty, true );
    product = domRootNode.GetAttributeValueOrChildValueByName( "product" ).AsString( CORE::CString::Empty, true );
    channel = domRootNode.GetAttributeValueOrChildValueByName( "channel" ).AsString( CORE::CString::Empty, true );
    sequence = domRootNode.GetAttributeValueOrChildValueByName( "sequence" ).AsUInt64( 0, true );
    manifestSha256 = domRootNode.GetAttributeValueOrChildValueByName( "manifestSha256" ).AsString( CORE::CString::Empty, true );
    kind = FLEETORDERKIND_UPDATE;
    const CORE::CString kindText = domRootNode.GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty, true );
    if ( !kindText.IsNULLOrEmpty() && !TryParseFleetOrderKind( kindText, kind ) )
        return false;
    detail = domRootNode.GetAttributeValueOrChildValueByName( "detail" ).AsString( CORE::CString::Empty, true );
    verifiedSequence = domRootNode.GetAttributeValueOrChildValueByName( "verifiedSequence" ).AsUInt64( 0, true );
    updatedUtcMs = domRootNode.GetAttributeValueOrChildValueByName( "updatedUtcMs" ).AsUInt64( 0, true );
    const bool known = TryParseFleetNodeState( domRootNode.GetAttributeValueOrChildValueByName( "state" ).AsString( CORE::CString::Empty, true ), state );
    return known && !orderId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CUpdateOrderRecord::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CUpdateOrderRecord( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateOrderRecord::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CUpdateOrderRecord";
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
