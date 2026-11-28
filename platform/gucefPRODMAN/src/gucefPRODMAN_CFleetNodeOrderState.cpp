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

#include "gucefPRODMAN_CFleetNodeOrderState.h"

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

CFleetNodeOrderState::CFleetNodeOrderState( void )
    : CORE::CIDataNodeSerializable()
    , machineId()
    , name()
    , state( FLEETNODESTATE_PENDING )
    , wave( 0 )
    , applyIssued( false )
    , connected( false )
    , detail()
    , lastChangeMs( 0 )
    , lastCommandMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetNodeOrderState::CFleetNodeOrderState( const CFleetNodeOrderState& src )
    : CORE::CIDataNodeSerializable( src )
    , machineId( src.machineId )
    , name( src.name )
    , state( src.state )
    , wave( src.wave )
    , applyIssued( src.applyIssued )
    , connected( src.connected )
    , detail( src.detail )
    , lastChangeMs( src.lastChangeMs )
    , lastCommandMs( src.lastCommandMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetNodeOrderState::~CFleetNodeOrderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetNodeOrderState&
CFleetNodeOrderState::operator=( const CFleetNodeOrderState& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        machineId = src.machineId;
        name = src.name;
        state = src.state;
        wave = src.wave;
        applyIssued = src.applyIssued;
        connected = src.connected;
        detail = src.detail;
        lastChangeMs = src.lastChangeMs;
        lastCommandMs = src.lastCommandMs;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeOrderState::operator==( const CFleetNodeOrderState& other ) const
{GUCEF_TRACE;

    return machineId == other.machineId         &&
           name == other.name                   &&
           state == other.state                 &&
           wave == other.wave                   &&
           applyIssued == other.applyIssued     &&
           connected == other.connected         &&
           detail == other.detail               &&
           lastChangeMs == other.lastChangeMs   &&
           lastCommandMs == other.lastCommandMs;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeOrderState::operator!=( const CFleetNodeOrderState& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

TFleetNodeState
CFleetNodeOrderState::GetDisplayState( void ) const
{GUCEF_TRACE;

    if ( FLEETNODESTATE_PENDING == state && !connected )
        return FLEETNODESTATE_UNREACHABLE;
    return state;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeOrderState::Serialize( CORE::CDataNode& domRootNode                        ,
                                 const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "machineId", machineId );
    domRootNode.SetAttribute( "name", name );
    domRootNode.SetAttribute( "state", FleetNodeStateToString( state ) );
    domRootNode.SetAttribute( "wave", wave );
    domRootNode.SetAttribute( "applyIssued", applyIssued );
    domRootNode.SetAttribute( "connected", connected );
    domRootNode.SetAttribute( "detail", detail );
    domRootNode.SetAttribute( "lastChangeMs", lastChangeMs );
    domRootNode.SetAttribute( "lastCommandMs", lastCommandMs );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeOrderState::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                   const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    machineId = domRootNode.GetAttributeValueOrChildValueByName( "machineId" ).AsString( CORE::CString::Empty, true );
    name = domRootNode.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
    state = FLEETNODESTATE_PENDING;
    bool stateKnown = TryParseFleetNodeState( domRootNode.GetAttributeValueOrChildValueByName( "state" ).AsString( CORE::CString::Empty, true ), state );
    wave = domRootNode.GetAttributeValueOrChildValueByName( "wave" ).AsUInt32( 0, true );
    applyIssued = domRootNode.GetAttributeValueOrChildValueByName( "applyIssued" ).AsBool( false, true );
    connected = domRootNode.GetAttributeValueOrChildValueByName( "connected" ).AsBool( false, true );
    detail = domRootNode.GetAttributeValueOrChildValueByName( "detail" ).AsString( CORE::CString::Empty, true );
    lastChangeMs = domRootNode.GetAttributeValueOrChildValueByName( "lastChangeMs" ).AsUInt64( 0, true );
    lastCommandMs = domRootNode.GetAttributeValueOrChildValueByName( "lastCommandMs" ).AsUInt64( 0, true );
    return !machineId.IsNULLOrEmpty() && stateKnown && FLEETNODESTATE_UNREACHABLE != state;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CFleetNodeOrderState::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CFleetNodeOrderState( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFleetNodeOrderState::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CFleetNodeOrderState";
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
