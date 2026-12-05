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

#include "gucefPRODMAN_CFleetNodeInfo.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetNodeInfo::CFleetNodeInfo( void )
    : CORE::CIDataNodeSerializable()
    , machineId()
    , name()
    , os()
    , arch()
    , capabilities()
    , orderKindMask( 0 )
    , approved( false )
    , connected( false )
    , targets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetNodeInfo::CFleetNodeInfo( const CFleetNodeInfo& src )
    : CORE::CIDataNodeSerializable( src )
    , machineId( src.machineId )
    , name( src.name )
    , os( src.os )
    , arch( src.arch )
    , capabilities( src.capabilities )
    , orderKindMask( src.orderKindMask )
    , approved( src.approved )
    , connected( src.connected )
    , targets( src.targets )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetNodeInfo::~CFleetNodeInfo()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetNodeInfo&
CFleetNodeInfo::operator=( const CFleetNodeInfo& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        machineId = src.machineId;
        name = src.name;
        os = src.os;
        arch = src.arch;
        capabilities = src.capabilities;
        orderKindMask = src.orderKindMask;
        approved = src.approved;
        connected = src.connected;
        targets = src.targets;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeInfo::operator==( const CFleetNodeInfo& other ) const
{GUCEF_TRACE;

    return machineId == other.machineId         &&
           name == other.name                   &&
           os == other.os                       &&
           arch == other.arch                   &&
           capabilities == other.capabilities   &&
           orderKindMask == other.orderKindMask &&
           approved == other.approved           &&
           connected == other.connected         &&
           targets == other.targets;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeInfo::operator!=( const CFleetNodeInfo& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeInfo::SupportsOrderKind( TFleetOrderKind kind ) const
{GUCEF_TRACE;

    return FLEETORDERKIND_UPDATE == kind || 0 != ( orderKindMask & FleetOrderKindBit( kind ) );
}

/*-------------------------------------------------------------------------*/

const CFleetNodeTarget*
CFleetNodeInfo::FindTarget( const CORE::CString& product ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<targets.size(); ++i )
        if ( targets[ i ].product == product )
            return &targets[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeInfo::HasCapability( const CORE::CString& capability ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<capabilities.size(); ++i )
        if ( capabilities[ i ].Equals( capability, false ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeInfo::Serialize( CORE::CDataNode& domRootNode                        ,
                           const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "machineId", machineId );
    domRootNode.SetAttribute( "name", name );
    domRootNode.SetAttribute( "os", os );
    domRootNode.SetAttribute( "arch", arch );
    domRootNode.SetAttribute( "approved", approved );
    domRootNode.SetAttribute( "connected", connected );
    if ( !domRootNode.SetValuesOfChildByName( "capabilities", capabilities ) )
        return false;
    if ( 0 != orderKindMask )
    {
        CORE::CString::StringVector kinds;
        for ( UInt32 k=0; k<(UInt32) FLEETORDERKIND_COUNT; ++k )
            if ( 0 != ( orderKindMask & FleetOrderKindBit( (TFleetOrderKind) k ) ) )
                kinds.push_back( FleetOrderKindToString( (TFleetOrderKind) k ) );
        if ( !domRootNode.SetValuesOfChildByName( "orderKinds", kinds ) )
            return false;
    }

    CORE::CDataNode* targetList = domRootNode.AddChild( "targets", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == targetList )
        return false;
    for ( size_t i=0; i<targets.size(); ++i )
    {
        CORE::CDataNode* targetNode = targetList->AddChild( "target", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == targetNode || !targets[ i ].Serialize( *targetNode, settings ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeInfo::Deserialize( const CORE::CDataNode& domRootNode                  ,
                             const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    machineId = domRootNode.GetAttributeValueOrChildValueByName( "machineId" ).AsString( CORE::CString::Empty, true );
    name = domRootNode.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
    os = domRootNode.GetAttributeValueOrChildValueByName( "os" ).AsString( CORE::CString::Empty, true );
    arch = domRootNode.GetAttributeValueOrChildValueByName( "arch" ).AsString( CORE::CString::Empty, true );
    approved = domRootNode.GetAttributeValueOrChildValueByName( "approved" ).AsBool( false, true );
    connected = domRootNode.GetAttributeValueOrChildValueByName( "connected" ).AsBool( false, true );
    capabilities.clear();
    domRootNode.GetValuesOfChildByName( "capabilities", capabilities );
    orderKindMask = 0;
    CORE::CString::StringVector kinds;
    domRootNode.GetValuesOfChildByName( "orderKinds", kinds );
    for ( size_t k=0; k<kinds.size(); ++k )
    {
        TFleetOrderKind kind = FLEETORDERKIND_UPDATE;
        if ( TryParseFleetOrderKind( kinds[ k ], kind ) )
            orderKindMask |= FleetOrderKindBit( kind );
    }

    bool allRead = true;
    targets.clear();
    const CORE::CDataNode* targetList = domRootNode.FindChild( "targets" );
    if ( GUCEF_NULL != targetList )
    {
        for ( CORE::CDataNode::const_iterator i = targetList->ConstBegin(); i != targetList->ConstEnd(); ++i )
        {
            CFleetNodeTarget target;
            if ( target.Deserialize( *(*i), settings ) )
                targets.push_back( target );
            else
                allRead = false;
        }
    }
    return !machineId.IsNULLOrEmpty() && allRead;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CFleetNodeInfo::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CFleetNodeInfo( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFleetNodeInfo::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CFleetNodeInfo";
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
