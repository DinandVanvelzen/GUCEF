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

#include "gucefPRODMAN_CFleetOrderState.h"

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

CFleetOrderState::CFleetOrderState( void )
    : CORE::CIDataNodeSerializable()
    , order()
    , status( FLEETORDERSTATUS_ACTIVE )
    , statusReason()
    , statusChangedMs( 0 )
    , currentWave( 0 )
    , waveCount( 0 )
    , currentWaveEnded( false )
    , currentWaveEndedMs( 0 )
    , nodes()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<FLEETNODESTATE_COUNT; ++i )
        m_stateCounts[ i ] = 0;
}

/*-------------------------------------------------------------------------*/

CFleetOrderState::CFleetOrderState( const CFleetOrderState& src )
    : CORE::CIDataNodeSerializable( src )
    , order( src.order )
    , status( src.status )
    , statusReason( src.statusReason )
    , statusChangedMs( src.statusChangedMs )
    , currentWave( src.currentWave )
    , waveCount( src.waveCount )
    , currentWaveEnded( src.currentWaveEnded )
    , currentWaveEndedMs( src.currentWaveEndedMs )
    , nodes( src.nodes )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<FLEETNODESTATE_COUNT; ++i )
        m_stateCounts[ i ] = src.m_stateCounts[ i ];
}

/*-------------------------------------------------------------------------*/

CFleetOrderState::~CFleetOrderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetOrderState&
CFleetOrderState::operator=( const CFleetOrderState& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        order = src.order;
        status = src.status;
        statusReason = src.statusReason;
        statusChangedMs = src.statusChangedMs;
        currentWave = src.currentWave;
        waveCount = src.waveCount;
        currentWaveEnded = src.currentWaveEnded;
        currentWaveEndedMs = src.currentWaveEndedMs;
        nodes = src.nodes;
        for ( UInt32 i=0; i<FLEETNODESTATE_COUNT; ++i )
            m_stateCounts[ i ] = src.m_stateCounts[ i ];
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetOrderState::GetStateCount( TFleetNodeState displayState ) const
{GUCEF_TRACE;

    if ( (UInt32) displayState >= (UInt32) FLEETNODESTATE_COUNT )
        return 0;
    return m_stateCounts[ displayState ];
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetOrderState::GetFailureCount( void ) const
{GUCEF_TRACE;

    return m_stateCounts[ FLEETNODESTATE_FAILED ] + m_stateCounts[ FLEETNODESTATE_ROLLED_BACK ];
}

/*-------------------------------------------------------------------------*/

const CFleetNodeOrderState*
CFleetOrderState::FindNode( const CORE::CString& machineId ) const
{GUCEF_TRACE;

    // the nodes are sorted by machine id: search by halves, then look through all in case they are not
    size_t low = 0;
    size_t high = nodes.size();
    while ( low < high )
    {
        size_t middle = low + ( high - low ) / 2;
        if ( nodes[ middle ].machineId < machineId )
            low = middle + 1;
        else
            high = middle;
    }
    if ( low < nodes.size() && nodes[ low ].machineId == machineId )
        return &nodes[ low ];
    for ( size_t i=0; i<nodes.size(); ++i )
        if ( nodes[ i ].machineId == machineId )
            return &nodes[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CFleetOrderState::RecountStates( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<FLEETNODESTATE_COUNT; ++i )
        m_stateCounts[ i ] = 0;
    for ( size_t i=0; i<nodes.size(); ++i )
    {
        TFleetNodeState displayState = nodes[ i ].GetDisplayState();
        if ( (UInt32) displayState < (UInt32) FLEETNODESTATE_COUNT )
            ++m_stateCounts[ displayState ];
    }
}

/*-------------------------------------------------------------------------*/

bool
CFleetOrderState::Serialize( CORE::CDataNode& domRootNode                        ,
                             const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "status", FleetOrderStatusToString( status ) );
    domRootNode.SetAttribute( "statusReason", statusReason );
    domRootNode.SetAttribute( "statusChangedMs", statusChangedMs );
    domRootNode.SetAttribute( "currentWave", currentWave );
    domRootNode.SetAttribute( "waveCount", waveCount );
    domRootNode.SetAttribute( "currentWaveEnded", currentWaveEnded );
    domRootNode.SetAttribute( "currentWaveEndedMs", currentWaveEndedMs );

    CORE::CDataNode* orderNode = domRootNode.AddChild( "order", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == orderNode || !order.Serialize( *orderNode, settings ) )
        return false;

    CORE::CDataNode* nodeList = domRootNode.AddChild( "nodes", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == nodeList )
        return false;
    for ( size_t i=0; i<nodes.size(); ++i )
    {
        CORE::CDataNode* node = nodeList->AddChild( "node", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !nodes[ i ].Serialize( *node, settings ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFleetOrderState::Deserialize( const CORE::CDataNode& domRootNode                  ,
                               const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    status = FLEETORDERSTATUS_ACTIVE;
    bool allRead = TryParseFleetOrderStatus( domRootNode.GetAttributeValueOrChildValueByName( "status" ).AsString( CORE::CString::Empty, true ), status );
    statusReason = domRootNode.GetAttributeValueOrChildValueByName( "statusReason" ).AsString( CORE::CString::Empty, true );
    statusChangedMs = domRootNode.GetAttributeValueOrChildValueByName( "statusChangedMs" ).AsUInt64( 0, true );
    currentWave = domRootNode.GetAttributeValueOrChildValueByName( "currentWave" ).AsUInt32( 0, true );
    waveCount = domRootNode.GetAttributeValueOrChildValueByName( "waveCount" ).AsUInt32( 0, true );
    currentWaveEnded = domRootNode.GetAttributeValueOrChildValueByName( "currentWaveEnded" ).AsBool( false, true );
    currentWaveEndedMs = domRootNode.GetAttributeValueOrChildValueByName( "currentWaveEndedMs" ).AsUInt64( 0, true );

    order = CFleetOrder();
    const CORE::CDataNode* orderNode = domRootNode.FindChild( "order" );
    allRead = GUCEF_NULL != orderNode && order.Deserialize( *orderNode, settings ) && allRead;

    nodes.clear();
    const CORE::CDataNode* nodeList = domRootNode.FindChild( "nodes" );
    if ( GUCEF_NULL != nodeList )
    {
        nodes.reserve( nodeList->GetNrOfDirectChildNodes() );
        for ( CORE::CDataNode::const_iterator i = nodeList->ConstBegin(); i != nodeList->ConstEnd(); ++i )
        {
            CFleetNodeOrderState node;
            if ( node.Deserialize( *(*i), settings ) )
                nodes.push_back( node );
            else
                allRead = false;
        }
    }
    RecountStates();
    return allRead;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CFleetOrderState::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CFleetOrderState( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFleetOrderState::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CFleetOrderState";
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
