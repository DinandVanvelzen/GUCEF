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

#include "gucefDRN_CDRNLeaderRankingSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CDRNLeaderRankingSettings::ClassTypeName = "GUCEF::DRN::CDRNLeaderRankingSettings";

/*-------------------------------------------------------------------------*/

static bool
IsWithin( UInt32 value, UInt32 low, UInt32 high, const char* name, CORE::CString* whyNot )
{GUCEF_TRACE;

    if ( value >= low && value <= high )
        return true;
    if ( GUCEF_NULL != whyNot )
        *whyNot = CORE::CString( name ) + " is " + CORE::ToString( value ) + ", not within " + CORE::ToString( low ) + " to " + CORE::ToString( high );
    return false;
}

/*-------------------------------------------------------------------------*/

static UInt64
GetSum( const GUCEF::map< CORE::CString, UInt32 >& numbers )
{GUCEF_TRACE;

    UInt64 sum = 0;
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator i=numbers.begin(); i!=numbers.end(); ++i )
        sum += (*i).second;
    return sum;
}

/*-------------------------------------------------------------------------*/

static bool
SaveNumbers( CORE::CDataNode& cfg, const char* listName, const GUCEF::map< CORE::CString, UInt32 >& numbers )
{GUCEF_TRACE;

    CORE::CDataNode* listNode = cfg.FindOrAddChild( listName );
    if ( GUCEF_NULL == listNode )
        return false;
    listNode->DelSubTree();
    bool totalSuccess = true;
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator i=numbers.begin(); i!=numbers.end(); ++i )
    {
        CORE::CDataNode* node = listNode->AddChild( "Entry" );
        totalSuccess = GUCEF_NULL != node && node->SetAttribute( "name", (*i).first ) && node->SetAttribute( "value", (*i).second ) && totalSuccess;
    }
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

/** A list that is there replaces all numbers */
static void
LoadNumbers( const CORE::CDataNode& cfg, const char* listName, GUCEF::map< CORE::CString, UInt32 >& numbers )
{GUCEF_TRACE;

    const CORE::CDataNode* listNode = cfg.FindChild( listName );
    if ( GUCEF_NULL == listNode )
        return;
    numbers.clear();
    for ( CORE::CDataNode::const_iterator i=listNode->ConstBegin(); i!=listNode->ConstEnd(); ++i )
    {
        CORE::CString name = (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
        if ( !name.IsNULLOrEmpty() )
            numbers[ name ] = (*i)->GetAttributeValueOrChildValueByName( "value" ).AsUInt32( 0, true );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNLeaderRankingSettings::CDRNLeaderRankingSettings( void )
    : CORE::CIConfigurable()
    , m_qualityWeight( 60 )
    , m_typeWeight( 15 )
    , m_directWeight( 15 )
    , m_incomingWeight( 10 )
    , m_worstLinkWeight( 2 )
    , m_averageLinkWeight( 1 )
    , m_networkStep( 50 )
    , m_relayOnlyDeduction( 100 )
    , m_ramWeight( 25 )
    , m_coresWeight( 25 )
    , m_slowClockWeight( 20 )
    , m_fastClockWeight( 30 )
    , m_ramLimitMiB( 32768 )
    , m_coresLimit( 16 )
    , m_slowClockLimitMHz( 4000 )
    , m_fastClockLimitMHz( 6000 )
    , m_channelTypePoints()
    , m_figureWeights()
{GUCEF_TRACE;

    m_channelTypePoints[ "udp" ] = 1000;
    m_channelTypePoints[ "eos-p2p" ] = 800;
    m_channelTypePoints[ "tcp" ] = 500;
    m_channelTypePoints[ "websocket" ] = 400;
    m_channelTypePoints[ "*" ] = 300;
}

/*-------------------------------------------------------------------------*/

CDRNLeaderRankingSettings::CDRNLeaderRankingSettings( const CDRNLeaderRankingSettings& src )
    : CORE::CITypeNamed( src )
    , CORE::CIConfigurable( src )
    , m_qualityWeight( src.m_qualityWeight )
    , m_typeWeight( src.m_typeWeight )
    , m_directWeight( src.m_directWeight )
    , m_incomingWeight( src.m_incomingWeight )
    , m_worstLinkWeight( src.m_worstLinkWeight )
    , m_averageLinkWeight( src.m_averageLinkWeight )
    , m_networkStep( src.m_networkStep )
    , m_relayOnlyDeduction( src.m_relayOnlyDeduction )
    , m_ramWeight( src.m_ramWeight )
    , m_coresWeight( src.m_coresWeight )
    , m_slowClockWeight( src.m_slowClockWeight )
    , m_fastClockWeight( src.m_fastClockWeight )
    , m_ramLimitMiB( src.m_ramLimitMiB )
    , m_coresLimit( src.m_coresLimit )
    , m_slowClockLimitMHz( src.m_slowClockLimitMHz )
    , m_fastClockLimitMHz( src.m_fastClockLimitMHz )
    , m_channelTypePoints( src.m_channelTypePoints )
    , m_figureWeights( src.m_figureWeights )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLeaderRankingSettings::~CDRNLeaderRankingSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLeaderRankingSettings&
CDRNLeaderRankingSettings::operator=( const CDRNLeaderRankingSettings& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        CORE::CIConfigurable::operator=( src );
        m_qualityWeight = src.m_qualityWeight;
        m_typeWeight = src.m_typeWeight;
        m_directWeight = src.m_directWeight;
        m_incomingWeight = src.m_incomingWeight;
        m_worstLinkWeight = src.m_worstLinkWeight;
        m_averageLinkWeight = src.m_averageLinkWeight;
        m_networkStep = src.m_networkStep;
        m_relayOnlyDeduction = src.m_relayOnlyDeduction;
        m_ramWeight = src.m_ramWeight;
        m_coresWeight = src.m_coresWeight;
        m_slowClockWeight = src.m_slowClockWeight;
        m_fastClockWeight = src.m_fastClockWeight;
        m_ramLimitMiB = src.m_ramLimitMiB;
        m_coresLimit = src.m_coresLimit;
        m_slowClockLimitMHz = src.m_slowClockLimitMHz;
        m_fastClockLimitMHz = src.m_fastClockLimitMHz;
        m_channelTypePoints = src.m_channelTypePoints;
        m_figureWeights = src.m_figureWeights;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderRankingSettings::IsValid( CORE::CString* whyNot ) const
{GUCEF_TRACE;

    if ( !IsWithin( m_qualityWeight, 0, 100, "qualityWeight", whyNot ) || !IsWithin( m_typeWeight, 0, 100, "typeWeight", whyNot ) ||
         !IsWithin( m_directWeight, 0, 100, "directWeight", whyNot ) || !IsWithin( m_incomingWeight, 0, 100, "incomingWeight", whyNot ) ||
         !IsWithin( m_qualityWeight + m_typeWeight + m_directWeight + m_incomingWeight, 100, 100, "the sum of the weights of a link", whyNot ) ||
         !IsWithin( m_worstLinkWeight, 0, 1000, "worstLinkWeight", whyNot ) || !IsWithin( m_averageLinkWeight, 0, 1000, "averageLinkWeight", whyNot ) ||
         !IsWithin( m_worstLinkWeight + m_averageLinkWeight, 1, 2000, "worstLinkWeight + averageLinkWeight", whyNot ) ||
         !IsWithin( m_networkStep, 1, 1001, "networkStep", whyNot ) || !IsWithin( m_relayOnlyDeduction, 0, 1000, "relayOnlyDeduction", whyNot ) ||
         !IsWithin( m_ramWeight, 0, 100, "ramWeight", whyNot ) || !IsWithin( m_coresWeight, 0, 100, "coresWeight", whyNot ) ||
         !IsWithin( m_slowClockWeight, 0, 100, "slowClockWeight", whyNot ) || !IsWithin( m_fastClockWeight, 0, 100, "fastClockWeight", whyNot ) ||
         !IsWithin( m_ramWeight + m_coresWeight + m_slowClockWeight + m_fastClockWeight, 100, 100, "the sum of the weights of the machine", whyNot ) ||
         !IsWithin( m_ramLimitMiB, 1, 0x7FFFFFFF, "ramLimitMiB", whyNot ) || !IsWithin( m_coresLimit, 1, 65536, "coresLimit", whyNot ) ||
         !IsWithin( m_slowClockLimitMHz, 1, 1000000, "slowClockLimitMHz", whyNot ) || !IsWithin( m_fastClockLimitMHz, 1, 1000000, "fastClockLimitMHz", whyNot ) ||
         !IsWithin( (UInt32) m_channelTypePoints.size(), 0, DRN_MAX_LEADER_CHANNEL_TYPES, "the number of channel types", whyNot ) ||
         !IsWithin( (UInt32) m_figureWeights.size(), 0, DRN_MAX_LEADER_FIGURES, "the number of figures", whyNot ) )
        return false;
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator i=m_channelTypePoints.begin(); i!=m_channelTypePoints.end(); ++i )
    {
        if ( !IsWithin( (*i).second, 0, 1000, "channelTypePoints", whyNot ) )
            return false;
    }
    if ( GetSum( m_figureWeights ) > 100 )
    {
        if ( GUCEF_NULL != whyNot )
            *whyNot = "the weights of the figures of the application are more than 100 together";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderRankingSettings::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    bool totalSuccess = true;
    totalSuccess = cfg.SetAttribute( "qualityWeight", m_qualityWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "typeWeight", m_typeWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "directWeight", m_directWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "incomingWeight", m_incomingWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "worstLinkWeight", m_worstLinkWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "averageLinkWeight", m_averageLinkWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "networkStep", m_networkStep ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "relayOnlyDeduction", m_relayOnlyDeduction ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "ramWeight", m_ramWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "coresWeight", m_coresWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "slowClockWeight", m_slowClockWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "fastClockWeight", m_fastClockWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "ramLimitMiB", m_ramLimitMiB ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "coresLimit", m_coresLimit ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "slowClockLimitMHz", m_slowClockLimitMHz ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "fastClockLimitMHz", m_fastClockLimitMHz ) && totalSuccess;
    totalSuccess = SaveNumbers( cfg, "ChannelTypePoints", m_channelTypePoints ) && totalSuccess;
    totalSuccess = SaveNumbers( cfg, "FigureWeights", m_figureWeights ) && totalSuccess;
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderRankingSettings::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    m_qualityWeight = cfg.GetAttributeValueOrChildValueByName( "qualityWeight" ).AsUInt32( m_qualityWeight, true );
    m_typeWeight = cfg.GetAttributeValueOrChildValueByName( "typeWeight" ).AsUInt32( m_typeWeight, true );
    m_directWeight = cfg.GetAttributeValueOrChildValueByName( "directWeight" ).AsUInt32( m_directWeight, true );
    m_incomingWeight = cfg.GetAttributeValueOrChildValueByName( "incomingWeight" ).AsUInt32( m_incomingWeight, true );
    m_worstLinkWeight = cfg.GetAttributeValueOrChildValueByName( "worstLinkWeight" ).AsUInt32( m_worstLinkWeight, true );
    m_averageLinkWeight = cfg.GetAttributeValueOrChildValueByName( "averageLinkWeight" ).AsUInt32( m_averageLinkWeight, true );
    m_networkStep = cfg.GetAttributeValueOrChildValueByName( "networkStep" ).AsUInt32( m_networkStep, true );
    m_relayOnlyDeduction = cfg.GetAttributeValueOrChildValueByName( "relayOnlyDeduction" ).AsUInt32( m_relayOnlyDeduction, true );
    m_ramWeight = cfg.GetAttributeValueOrChildValueByName( "ramWeight" ).AsUInt32( m_ramWeight, true );
    m_coresWeight = cfg.GetAttributeValueOrChildValueByName( "coresWeight" ).AsUInt32( m_coresWeight, true );
    m_slowClockWeight = cfg.GetAttributeValueOrChildValueByName( "slowClockWeight" ).AsUInt32( m_slowClockWeight, true );
    m_fastClockWeight = cfg.GetAttributeValueOrChildValueByName( "fastClockWeight" ).AsUInt32( m_fastClockWeight, true );
    m_ramLimitMiB = cfg.GetAttributeValueOrChildValueByName( "ramLimitMiB" ).AsUInt32( m_ramLimitMiB, true );
    m_coresLimit = cfg.GetAttributeValueOrChildValueByName( "coresLimit" ).AsUInt32( m_coresLimit, true );
    m_slowClockLimitMHz = cfg.GetAttributeValueOrChildValueByName( "slowClockLimitMHz" ).AsUInt32( m_slowClockLimitMHz, true );
    m_fastClockLimitMHz = cfg.GetAttributeValueOrChildValueByName( "fastClockLimitMHz" ).AsUInt32( m_fastClockLimitMHz, true );
    LoadNumbers( cfg, "ChannelTypePoints", m_channelTypePoints );
    LoadNumbers( cfg, "FigureWeights", m_figureWeights );
    return IsValid();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNLeaderRankingSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderRankingSettings::GetChannelTypePoints( const CORE::CString& channelType ) const
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, UInt32 >::const_iterator found = m_channelTypePoints.find( channelType );
    if ( m_channelTypePoints.end() == found )
        found = m_channelTypePoints.find( "*" );
    return m_channelTypePoints.end() == found ? 0 : (*found).second;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderRankingSettings::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_qualityWeight );
    writer.WriteVarUInt32( m_typeWeight );
    writer.WriteVarUInt32( m_directWeight );
    writer.WriteVarUInt32( m_incomingWeight );
    writer.WriteVarUInt32( m_worstLinkWeight );
    writer.WriteVarUInt32( m_averageLinkWeight );
    writer.WriteVarUInt32( m_networkStep );
    writer.WriteVarUInt32( m_relayOnlyDeduction );
    writer.WriteVarUInt32( m_ramWeight );
    writer.WriteVarUInt32( m_coresWeight );
    writer.WriteVarUInt32( m_slowClockWeight );
    writer.WriteVarUInt32( m_fastClockWeight );
    writer.WriteVarUInt32( m_ramLimitMiB );
    writer.WriteVarUInt32( m_coresLimit );
    writer.WriteVarUInt32( m_slowClockLimitMHz );
    writer.WriteVarUInt32( m_fastClockLimitMHz );
    CDRNLeadershipProtocol::WriteNamedNumbers( writer, m_channelTypePoints );
    CDRNLeadershipProtocol::WriteNamedNumbers( writer, m_figureWeights );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderRankingSettings::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( m_qualityWeight ) ||
         !reader.ReadVarUInt32( m_typeWeight ) ||
         !reader.ReadVarUInt32( m_directWeight ) ||
         !reader.ReadVarUInt32( m_incomingWeight ) ||
         !reader.ReadVarUInt32( m_worstLinkWeight ) ||
         !reader.ReadVarUInt32( m_averageLinkWeight ) ||
         !reader.ReadVarUInt32( m_networkStep ) ||
         !reader.ReadVarUInt32( m_relayOnlyDeduction ) ||
         !reader.ReadVarUInt32( m_ramWeight ) ||
         !reader.ReadVarUInt32( m_coresWeight ) ||
         !reader.ReadVarUInt32( m_slowClockWeight ) ||
         !reader.ReadVarUInt32( m_fastClockWeight ) ||
         !reader.ReadVarUInt32( m_ramLimitMiB ) ||
         !reader.ReadVarUInt32( m_coresLimit ) ||
         !reader.ReadVarUInt32( m_slowClockLimitMHz ) ||
         !reader.ReadVarUInt32( m_fastClockLimitMHz ) )
        return false;
    return CDRNLeadershipProtocol::ReadNamedNumbers( reader, m_channelTypePoints, DRN_MAX_LEADER_CHANNEL_TYPES ) &&
           CDRNLeadershipProtocol::ReadNamedNumbers( reader, m_figureWeights, DRN_MAX_LEADER_FIGURES ) &&
           IsValid();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
