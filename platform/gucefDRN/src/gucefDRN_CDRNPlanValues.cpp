/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CDRNPlanValues.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* PlanValueNames[ DRN_PLANVALUE_COUNT ] =
{
    "controller",
    "ackDelayUs",
    "ackEveryPackets",
    "minRetransmitTimeoutUs",
    "allowedQueueUs",
    "collectDelayUs",
    "redundancy",
    "linkTimeoutUs",
    "echoIntervalUs",
    "maxPacketSize",
    "maxBytesPerSecond",
    "maxBytesPerTick",
    "fixedBytesPerSecond",
    "initialPackets",
    "weightInteractive",
    "weightState",
    "weightBackground",
    "gridSendIntervalUs",
    "gridMaxBytesPerTick",
    "gridMaxBytesPerSecond",
    "gridRelevanceIntervalUs",
    "maxProbeIntervalUs",
    "maxStateBytesPerSecond",
    "probeFromOldest",
    "steadyProbingUs",
    "leastLatencyBytesPerSecond"
};

const CORE::CString CDRNPlanValues::ClassTypeName = "GUCEF::DRN::CDRNPlanValues";

/*-------------------------------------------------------------------------*/

CDRNPlanValues::CDRNPlanValues( void )
    : CORE::CIConfigurable()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

CDRNPlanValues::CDRNPlanValues( const CDRNPlanValues& src )
    : CORE::CIConfigurable( src )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DRN_PLANVALUE_COUNT; ++i )
    {
        m_values[ i ] = src.m_values[ i ];
        m_origins[ i ] = src.m_origins[ i ];
    }
}

/*-------------------------------------------------------------------------*/

CDRNPlanValues::~CDRNPlanValues()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNPlanValues&
CDRNPlanValues::operator=( const CDRNPlanValues& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIConfigurable::operator=( src );
        for ( UInt32 i=0; i<DRN_PLANVALUE_COUNT; ++i )
        {
            m_values[ i ] = src.m_values[ i ];
            m_origins[ i ] = src.m_origins[ i ];
        }
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CDRNPlanValues::Clear( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DRN_PLANVALUE_COUNT; ++i )
        Unset( (TDRNPlanValue) i );
}

/*-------------------------------------------------------------------------*/

void
CDRNPlanValues::Set( TDRNPlanValue id, const CORE::CVariant& value, TDRNPlanValueOrigin origin )
{GUCEF_TRACE;

    m_values[ id ] = value;
    m_origins[ id ] = origin;
}

/*-------------------------------------------------------------------------*/

void
CDRNPlanValues::Unset( TDRNPlanValue id )
{GUCEF_TRACE;

    m_values[ id ].Clear();
    m_origins[ id ] = DRN_PLANORIGIN_NONE;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPlanValues::IsSet( TDRNPlanValue id ) const
{GUCEF_TRACE;

    return DRN_PLANORIGIN_NONE != m_origins[ id ];
}

/*-------------------------------------------------------------------------*/

TDRNPlanValueOrigin
CDRNPlanValues::GetOrigin( TDRNPlanValue id ) const
{GUCEF_TRACE;

    return m_origins[ id ];
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPlanValues::GetNumber( TDRNPlanValue id, UInt64 defaultValue ) const
{GUCEF_TRACE;

    return IsSet( id ) ? m_values[ id ].AsUInt64( defaultValue, true ) : defaultValue;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNPlanValues::GetText( TDRNPlanValue id, const CORE::CString& defaultValue ) const
{GUCEF_TRACE;

    return IsSet( id ) ? m_values[ id ].AsString( defaultValue, true ) : defaultValue;
}

/*-------------------------------------------------------------------------*/

void
CDRNPlanValues::Merge( const CDRNPlanValues& other )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DRN_PLANVALUE_COUNT; ++i )
        if ( other.IsSet( (TDRNPlanValue) i ) )
            Set( (TDRNPlanValue) i, other.m_values[ i ], other.m_origins[ i ] );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNPlanValues::Describe( void ) const
{GUCEF_TRACE;

    CORE::CString text;
    for ( UInt32 i=0; i<DRN_PLANVALUE_COUNT; ++i )
    {
        if ( !IsSet( (TDRNPlanValue) i ) )
            continue;
        text += "  ";
        text += PlanValueNames[ i ];
        text += " = ";
        text += m_values[ i ].AsString();
        text += " (";
        text += GetOriginName( m_origins[ i ] );
        text += ")\n";
    }
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPlanValues::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    bool totalSuccess = true;
    for ( UInt32 i=0; i<DRN_PLANVALUE_COUNT; ++i )
        if ( DRN_PLANORIGIN_SETTING == m_origins[ i ] || DRN_PLANORIGIN_CONNECTION == m_origins[ i ] )
            totalSuccess = cfg.SetAttribute( PlanValueNames[ i ], m_values[ i ] ) && totalSuccess;
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPlanValues::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    bool totalSuccess = true;
    for ( UInt32 i=0; i<DRN_PLANVALUE_COUNT; ++i )
    {
        const TDRNPlanValue id = (TDRNPlanValue) i;
        const CORE::CDataNode::TKeyValuePair* attribute = cfg.GetAttribute( CORE::CString( PlanValueNames[ i ] ) );
        const CORE::CDataNode* child = cfg.FindChild( PlanValueNames[ i ] );
        if ( GUCEF_NULL == attribute && GUCEF_NULL == child )
            continue;

        CDRNPlanValues loaded;
        loaded.Set( id, GUCEF_NULL != attribute ? attribute->second : child->GetValue(), DRN_PLANORIGIN_SETTING );
        CORE::CString whyNot;
        if ( loaded.Check( id, whyNot ) )
        {
            Merge( loaded );
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNPlanValues: " << whyNot );
            totalSuccess = false;
        }
    }
    return totalSuccess;
}


bool
CDRNPlanValues::FindValueName( const CORE::CString& name, TDRNPlanValue& id )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DRN_PLANVALUE_COUNT; ++i )
    {
        if ( name == PlanValueNames[ i ] )
        {
            id = (TDRNPlanValue) i;
            return true;
        }
    }
    return false;
}


bool
CDRNPlanValues::IsGridValue( TDRNPlanValue id )
{GUCEF_TRACE;

    return id >= DRN_PLANVALUE_GRID_SEND_INTERVAL_US && id <= DRN_PLANVALUE_GRID_RELEVANCE_US;
}


bool
CDRNPlanValues::Check( TDRNPlanValue id, CORE::CString& whyNot ) const
{GUCEF_TRACE;

    if ( !IsSet( id ) )
        return true;
    if ( DRN_PLANVALUE_CONTROLLER == id )
    {
        if ( !m_values[ id ].AsString().IsNULLOrEmpty() )
            return true;
        whyNot = "controller has no name";
        return false;
    }

    if ( DRN_PLANVALUE_PROBE_FROM_OLDEST == id )
    {
        bool flag = false;
        if ( ParseFlag( m_values[ id ], flag ) )
            return true;
        whyNot = CORE::CString( PlanValueNames[ id ] ) + " = \"" + m_values[ id ].AsString() + "\" is neither true nor false";
        return false;
    }

    UInt64 maximum = GUCEF_UINT32MAX;
    switch ( id )
    {
        case DRN_PLANVALUE_LINK_TIMEOUT_US:
        case DRN_PLANVALUE_ECHO_INTERVAL_US:
        case DRN_PLANVALUE_MAX_BYTES_PER_SECOND:
        case DRN_PLANVALUE_MAX_BYTES_PER_TICK:
        case DRN_PLANVALUE_FIXED_BYTES_PER_SECOND:
        case DRN_PLANVALUE_GRID_SEND_INTERVAL_US:
        case DRN_PLANVALUE_GRID_BYTES_PER_TICK:
        case DRN_PLANVALUE_GRID_BYTES_PER_SECOND:
        case DRN_PLANVALUE_GRID_RELEVANCE_US:
        case DRN_PLANVALUE_STATE_BYTES_PER_SECOND:
        case DRN_PLANVALUE_LEAST_LATENCY_BYTES:
            maximum = GUCEF_UINT64MAX;
            break;
        default:
            break;
    }

    UInt64 number = 0;
    if ( ParseNumber( m_values[ id ], maximum, number ) )
        return true;
    whyNot = CORE::CString( PlanValueNames[ id ] ) + " = \"" + m_values[ id ].AsString() + "\" is not a whole number from 0 to " + CORE::ToString( maximum );
    return false;
}


bool
CDRNPlanValues::ParseFlag( const CORE::CVariant& value, bool& flag )
{GUCEF_TRACE;

    const CORE::CString text = value.AsString().Lowercase();
    if ( text == "true" || text == "1" || text == "yes" )
        flag = true;
    else
    if ( text == "false" || text == "0" || text == "no" )
        flag = false;
    else
        return false;
    return true;
}


bool
CDRNPlanValues::ParseNumber( const CORE::CVariant& value, UInt64 maximum, UInt64& number )
{GUCEF_TRACE;

    const CORE::CString text = value.AsString();
    const char* digits = text.C_String();
    if ( GUCEF_NULL == digits || '\0' == *digits )
        return false;

    UInt64 result = 0;
    for ( ; '\0' != *digits; ++digits )
    {
        if ( *digits < '0' || *digits > '9' )
            return false;
        const UInt64 digit = (UInt64) ( *digits - '0' );
        if ( result > ( maximum - digit ) / 10 )
            return false;
        result = result * 10 + digit;
    }
    number = result;
    return true;
}


const
CORE::CString& CDRNPlanValues::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------*/

const char*
CDRNPlanValues::GetValueName( TDRNPlanValue id )
{GUCEF_TRACE;

    return PlanValueNames[ id ];
}

/*-------------------------------------------------------------------------*/

const char*
CDRNPlanValues::GetOriginName( TDRNPlanValueOrigin origin )
{GUCEF_TRACE;

    switch ( origin )
    {
        case DRN_PLANORIGIN_DEFAULT: return "default";
        case DRN_PLANORIGIN_MACHINERY: return "machinery";
        case DRN_PLANORIGIN_PRESET: return "preset";
        case DRN_PLANORIGIN_BASE_SETTING: return "node, session or grid settings";
        case DRN_PLANORIGIN_SETTING: return "setting";
        case DRN_PLANORIGIN_CONNECTION: return "setting of the connection or grid";
        case DRN_PLANORIGIN_PEER: return "peer";
        default: return "not set";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
