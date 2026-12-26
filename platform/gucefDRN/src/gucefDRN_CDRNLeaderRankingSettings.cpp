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
    , qualityWeight( 60 )
    , typeWeight( 15 )
    , directWeight( 15 )
    , incomingWeight( 10 )
    , worstLinkWeight( 2 )
    , averageLinkWeight( 1 )
    , networkStep( 50 )
    , relayOnlyDeduction( 100 )
    , ramWeight( 25 )
    , coresWeight( 25 )
    , slowClockWeight( 20 )
    , fastClockWeight( 30 )
    , ramLimitMiB( 32768 )
    , coresLimit( 16 )
    , slowClockLimitMHz( 4000 )
    , fastClockLimitMHz( 6000 )
    , channelTypePoints()
    , figureWeights()
{GUCEF_TRACE;

    channelTypePoints[ "udp" ] = 1000;
    channelTypePoints[ "eos-p2p" ] = 800;
    channelTypePoints[ "tcp" ] = 500;
    channelTypePoints[ "websocket" ] = 400;
    channelTypePoints[ "*" ] = 300;
}

/*-------------------------------------------------------------------------*/

CDRNLeaderRankingSettings::CDRNLeaderRankingSettings( const CDRNLeaderRankingSettings& src )
    : CORE::CITypeNamed( src )
    , CORE::CIConfigurable( src )
    , qualityWeight( src.qualityWeight )
    , typeWeight( src.typeWeight )
    , directWeight( src.directWeight )
    , incomingWeight( src.incomingWeight )
    , worstLinkWeight( src.worstLinkWeight )
    , averageLinkWeight( src.averageLinkWeight )
    , networkStep( src.networkStep )
    , relayOnlyDeduction( src.relayOnlyDeduction )
    , ramWeight( src.ramWeight )
    , coresWeight( src.coresWeight )
    , slowClockWeight( src.slowClockWeight )
    , fastClockWeight( src.fastClockWeight )
    , ramLimitMiB( src.ramLimitMiB )
    , coresLimit( src.coresLimit )
    , slowClockLimitMHz( src.slowClockLimitMHz )
    , fastClockLimitMHz( src.fastClockLimitMHz )
    , channelTypePoints( src.channelTypePoints )
    , figureWeights( src.figureWeights )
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
        qualityWeight = src.qualityWeight;
        typeWeight = src.typeWeight;
        directWeight = src.directWeight;
        incomingWeight = src.incomingWeight;
        worstLinkWeight = src.worstLinkWeight;
        averageLinkWeight = src.averageLinkWeight;
        networkStep = src.networkStep;
        relayOnlyDeduction = src.relayOnlyDeduction;
        ramWeight = src.ramWeight;
        coresWeight = src.coresWeight;
        slowClockWeight = src.slowClockWeight;
        fastClockWeight = src.fastClockWeight;
        ramLimitMiB = src.ramLimitMiB;
        coresLimit = src.coresLimit;
        slowClockLimitMHz = src.slowClockLimitMHz;
        fastClockLimitMHz = src.fastClockLimitMHz;
        channelTypePoints = src.channelTypePoints;
        figureWeights = src.figureWeights;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderRankingSettings::IsValid( CORE::CString* whyNot ) const
{GUCEF_TRACE;

    if ( !IsWithin( qualityWeight, 0, 100, "qualityWeight", whyNot ) || !IsWithin( typeWeight, 0, 100, "typeWeight", whyNot ) ||
         !IsWithin( directWeight, 0, 100, "directWeight", whyNot ) || !IsWithin( incomingWeight, 0, 100, "incomingWeight", whyNot ) ||
         !IsWithin( qualityWeight + typeWeight + directWeight + incomingWeight, 100, 100, "the sum of the weights of a link", whyNot ) ||
         !IsWithin( worstLinkWeight, 0, 1000, "worstLinkWeight", whyNot ) || !IsWithin( averageLinkWeight, 0, 1000, "averageLinkWeight", whyNot ) ||
         !IsWithin( worstLinkWeight + averageLinkWeight, 1, 2000, "worstLinkWeight + averageLinkWeight", whyNot ) ||
         !IsWithin( networkStep, 1, 1001, "networkStep", whyNot ) || !IsWithin( relayOnlyDeduction, 0, 1000, "relayOnlyDeduction", whyNot ) ||
         !IsWithin( ramWeight, 0, 100, "ramWeight", whyNot ) || !IsWithin( coresWeight, 0, 100, "coresWeight", whyNot ) ||
         !IsWithin( slowClockWeight, 0, 100, "slowClockWeight", whyNot ) || !IsWithin( fastClockWeight, 0, 100, "fastClockWeight", whyNot ) ||
         !IsWithin( ramWeight + coresWeight + slowClockWeight + fastClockWeight, 100, 100, "the sum of the weights of the machine", whyNot ) ||
         !IsWithin( ramLimitMiB, 1, 0x7FFFFFFF, "ramLimitMiB", whyNot ) || !IsWithin( coresLimit, 1, 65536, "coresLimit", whyNot ) ||
         !IsWithin( slowClockLimitMHz, 1, 1000000, "slowClockLimitMHz", whyNot ) || !IsWithin( fastClockLimitMHz, 1, 1000000, "fastClockLimitMHz", whyNot ) ||
         !IsWithin( (UInt32) channelTypePoints.size(), 0, DRN_MAX_LEADER_CHANNEL_TYPES, "the number of channel types", whyNot ) ||
         !IsWithin( (UInt32) figureWeights.size(), 0, DRN_MAX_LEADER_FIGURES, "the number of figures", whyNot ) )
        return false;
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator i=channelTypePoints.begin(); i!=channelTypePoints.end(); ++i )
    {
        if ( !IsWithin( (*i).second, 0, 1000, "channelTypePoints", whyNot ) )
            return false;
    }
    if ( GetSum( figureWeights ) > 100 )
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
    totalSuccess = cfg.SetAttribute( "qualityWeight", qualityWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "typeWeight", typeWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "directWeight", directWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "incomingWeight", incomingWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "worstLinkWeight", worstLinkWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "averageLinkWeight", averageLinkWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "networkStep", networkStep ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "relayOnlyDeduction", relayOnlyDeduction ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "ramWeight", ramWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "coresWeight", coresWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "slowClockWeight", slowClockWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "fastClockWeight", fastClockWeight ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "ramLimitMiB", ramLimitMiB ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "coresLimit", coresLimit ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "slowClockLimitMHz", slowClockLimitMHz ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "fastClockLimitMHz", fastClockLimitMHz ) && totalSuccess;
    totalSuccess = SaveNumbers( cfg, "ChannelTypePoints", channelTypePoints ) && totalSuccess;
    totalSuccess = SaveNumbers( cfg, "FigureWeights", figureWeights ) && totalSuccess;
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderRankingSettings::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    qualityWeight = cfg.GetAttributeValueOrChildValueByName( "qualityWeight" ).AsUInt32( qualityWeight, true );
    typeWeight = cfg.GetAttributeValueOrChildValueByName( "typeWeight" ).AsUInt32( typeWeight, true );
    directWeight = cfg.GetAttributeValueOrChildValueByName( "directWeight" ).AsUInt32( directWeight, true );
    incomingWeight = cfg.GetAttributeValueOrChildValueByName( "incomingWeight" ).AsUInt32( incomingWeight, true );
    worstLinkWeight = cfg.GetAttributeValueOrChildValueByName( "worstLinkWeight" ).AsUInt32( worstLinkWeight, true );
    averageLinkWeight = cfg.GetAttributeValueOrChildValueByName( "averageLinkWeight" ).AsUInt32( averageLinkWeight, true );
    networkStep = cfg.GetAttributeValueOrChildValueByName( "networkStep" ).AsUInt32( networkStep, true );
    relayOnlyDeduction = cfg.GetAttributeValueOrChildValueByName( "relayOnlyDeduction" ).AsUInt32( relayOnlyDeduction, true );
    ramWeight = cfg.GetAttributeValueOrChildValueByName( "ramWeight" ).AsUInt32( ramWeight, true );
    coresWeight = cfg.GetAttributeValueOrChildValueByName( "coresWeight" ).AsUInt32( coresWeight, true );
    slowClockWeight = cfg.GetAttributeValueOrChildValueByName( "slowClockWeight" ).AsUInt32( slowClockWeight, true );
    fastClockWeight = cfg.GetAttributeValueOrChildValueByName( "fastClockWeight" ).AsUInt32( fastClockWeight, true );
    ramLimitMiB = cfg.GetAttributeValueOrChildValueByName( "ramLimitMiB" ).AsUInt32( ramLimitMiB, true );
    coresLimit = cfg.GetAttributeValueOrChildValueByName( "coresLimit" ).AsUInt32( coresLimit, true );
    slowClockLimitMHz = cfg.GetAttributeValueOrChildValueByName( "slowClockLimitMHz" ).AsUInt32( slowClockLimitMHz, true );
    fastClockLimitMHz = cfg.GetAttributeValueOrChildValueByName( "fastClockLimitMHz" ).AsUInt32( fastClockLimitMHz, true );
    LoadNumbers( cfg, "ChannelTypePoints", channelTypePoints );
    LoadNumbers( cfg, "FigureWeights", figureWeights );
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

    GUCEF::map< CORE::CString, UInt32 >::const_iterator found = channelTypePoints.find( channelType );
    if ( channelTypePoints.end() == found )
        found = channelTypePoints.find( "*" );
    return channelTypePoints.end() == found ? 0 : (*found).second;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderRankingSettings::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( qualityWeight );
    writer.WriteVarUInt32( typeWeight );
    writer.WriteVarUInt32( directWeight );
    writer.WriteVarUInt32( incomingWeight );
    writer.WriteVarUInt32( worstLinkWeight );
    writer.WriteVarUInt32( averageLinkWeight );
    writer.WriteVarUInt32( networkStep );
    writer.WriteVarUInt32( relayOnlyDeduction );
    writer.WriteVarUInt32( ramWeight );
    writer.WriteVarUInt32( coresWeight );
    writer.WriteVarUInt32( slowClockWeight );
    writer.WriteVarUInt32( fastClockWeight );
    writer.WriteVarUInt32( ramLimitMiB );
    writer.WriteVarUInt32( coresLimit );
    writer.WriteVarUInt32( slowClockLimitMHz );
    writer.WriteVarUInt32( fastClockLimitMHz );
    CDRNLeadershipProtocol::WriteNamedNumbers( writer, channelTypePoints );
    CDRNLeadershipProtocol::WriteNamedNumbers( writer, figureWeights );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderRankingSettings::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( qualityWeight ) ||
         !reader.ReadVarUInt32( typeWeight ) ||
         !reader.ReadVarUInt32( directWeight ) ||
         !reader.ReadVarUInt32( incomingWeight ) ||
         !reader.ReadVarUInt32( worstLinkWeight ) ||
         !reader.ReadVarUInt32( averageLinkWeight ) ||
         !reader.ReadVarUInt32( networkStep ) ||
         !reader.ReadVarUInt32( relayOnlyDeduction ) ||
         !reader.ReadVarUInt32( ramWeight ) ||
         !reader.ReadVarUInt32( coresWeight ) ||
         !reader.ReadVarUInt32( slowClockWeight ) ||
         !reader.ReadVarUInt32( fastClockWeight ) ||
         !reader.ReadVarUInt32( ramLimitMiB ) ||
         !reader.ReadVarUInt32( coresLimit ) ||
         !reader.ReadVarUInt32( slowClockLimitMHz ) ||
         !reader.ReadVarUInt32( fastClockLimitMHz ) )
        return false;
    return CDRNLeadershipProtocol::ReadNamedNumbers( reader, channelTypePoints, DRN_MAX_LEADER_CHANNEL_TYPES ) &&
           CDRNLeadershipProtocol::ReadNamedNumbers( reader, figureWeights, DRN_MAX_LEADER_FIGURES ) &&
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
