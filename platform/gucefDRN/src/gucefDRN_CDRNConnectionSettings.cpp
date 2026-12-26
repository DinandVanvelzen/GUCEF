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

#include "gucefDRN_CDRNConnectionSettings.h"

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

const CORE::CString CDRNConnectionSettings::ClassTypeName = "GUCEF::DRN::CDRNConnectionSettings";
const CORE::CString CDRNConnectionSettings::MainConnectionName = "main";

/*-------------------------------------------------------------------------*/

CDRNConnectionSettings::CDRNConnectionSettings( void )
    : CORE::CIConfigurable()
    , name()
    , machinery()
    , open( DRN_CONNECTIONOPEN_ON_DEMAND )
    , closeAfterIdleMs( 30000 )
    , topology( DRN_CONNECTIONTOPOLOGY_AS_SESSION )
    , channel()
    , yieldTo()
    , values()
{GUCEF_TRACE;

    yieldTo.push_back( "main" );
}

/*-------------------------------------------------------------------------*/

CDRNConnectionSettings::CDRNConnectionSettings( const CORE::CString& connectionName )
    : CORE::CIConfigurable()
    , name( connectionName )
    , machinery()
    , open( DRN_CONNECTIONOPEN_ON_DEMAND )
    , closeAfterIdleMs( 30000 )
    , topology( DRN_CONNECTIONTOPOLOGY_AS_SESSION )
    , channel()
    , yieldTo()
    , values()
{GUCEF_TRACE;

    if ( IsMain() )
        open = DRN_CONNECTIONOPEN_AT_JOIN;
    else
        yieldTo.push_back( "main" );
}

/*-------------------------------------------------------------------------*/

CDRNConnectionSettings::CDRNConnectionSettings( const CDRNConnectionSettings& src )
    : CORE::CIConfigurable( src )
    , name( src.name )
    , machinery( src.machinery )
    , open( src.open )
    , closeAfterIdleMs( src.closeAfterIdleMs )
    , topology( src.topology )
    , channel( src.channel )
    , yieldTo( src.yieldTo )
    , values( src.values )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNConnectionSettings::~CDRNConnectionSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNConnectionSettings&
CDRNConnectionSettings::operator=( const CDRNConnectionSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIConfigurable::operator=( src );
        name = src.name;
        machinery = src.machinery;
        open = src.open;
        closeAfterIdleMs = src.closeAfterIdleMs;
        topology = src.topology;
        channel = src.channel;
        yieldTo = src.yieldTo;
        values = src.values;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnectionSettings::IsMain( void ) const
{GUCEF_TRACE;

    return name == "main";
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnectionSettings::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    bool totalSuccess = true;
    totalSuccess = cfg.SetAttribute( "name", name ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "machinery", machinery ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "open", CORE::CString( DRN_CONNECTIONOPEN_AT_JOIN == open ? "atJoin" : "onDemand" ) ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "closeAfterIdleMs", closeAfterIdleMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "topology", CORE::CString( DRN_CONNECTIONTOPOLOGY_DIRECT == topology ? "direct" : "asSession" ) ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "channel", channel ) && totalSuccess;
    CORE::CString names;
    for ( UInt32 i=0; i<yieldTo.size(); ++i )
    {
        if ( 0 != i )
            names += ',';
        names += yieldTo[ i ];
    }
    totalSuccess = cfg.SetAttribute( "yieldTo", names ) && totalSuccess;
    return values.SaveConfig( cfg ) && totalSuccess;
}

/*-------------------------------------------------------------------------*/

/** Whether a configuration names nothing beside the given settings and the tuning values */
static bool
HasKnownNamesOnly( const CORE::CDataNode& cfg, const char* const* names, UInt32 count )
{GUCEF_TRACE;

    bool known = true;
    CORE::CString::StringVector found;
    for ( UInt32 i=0; GUCEF_NULL != cfg.GetAttribute( i ); ++i )
        found.push_back( cfg.GetAttribute( i )->first );
    CORE::CDataNode::const_iterator child = cfg.ConstBegin();
    while ( child != cfg.ConstEnd() )
    {
        if ( GUCEF_NULL != (*child) && !(*child)->GetName().IsNULLOrEmpty() )
            found.push_back( (*child)->GetName() );
        ++child;
    }
    for ( UInt32 i=0; i<found.size(); ++i )
    {
        TDRNPlanValue id;
        UInt32 n = 0;
        while ( n < count && !( found[ i ] == names[ n ] ) )
            ++n;
        if ( n == count && !CDRNPlanValues::FindValueName( found[ i ], id ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNConnectionSettings: there is no setting \"" << found[ i ] << "\"" );
            known = false;
        }
    }
    return known;
}


bool
CDRNConnectionSettings::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    CORE::CString newName = cfg.GetAttributeValueOrChildValueByName( "name" ).AsString( name, true );
    if ( newName.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNConnectionSettings: a connection without a name" );
        return false;
    }
    *this = CDRNConnectionSettings( newName );

    static const char* const names[] = { "name", "machinery", "open", "closeAfterIdleMs", "topology", "channel", "yieldTo" };
    bool totalSuccess = HasKnownNamesOnly( cfg, names, sizeof( names ) / sizeof( names[ 0 ] ) );
    machinery = cfg.GetAttributeValueOrChildValueByName( "machinery" ).AsString( machinery, true );
    CORE::CString openText = cfg.GetAttributeValueOrChildValueByName( "open" ).AsString( CORE::CString::Empty, true );
    if ( openText.Lowercase() == "atjoin" )
        open = DRN_CONNECTIONOPEN_AT_JOIN;
    else
    if ( openText.Lowercase() == "ondemand" )
        open = DRN_CONNECTIONOPEN_ON_DEMAND;
    else
    if ( !openText.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNConnectionSettings: open = \"" << openText << "\" is neither atJoin nor onDemand" );
        totalSuccess = false;
    }
    const CORE::CString idleText = cfg.GetAttributeValueOrChildValueByName( "closeAfterIdleMs" ).AsString( CORE::CString::Empty, true );
    if ( !idleText.IsNULLOrEmpty() )
    {
        UInt64 idle = 0;
        if ( CDRNPlanValues::ParseNumber( idleText, GUCEF_UINT32MAX, idle ) )
        {
            closeAfterIdleMs = (UInt32) idle;
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNConnectionSettings: closeAfterIdleMs = \"" << idleText << "\" is not a whole number" );
            totalSuccess = false;
        }
    }
    CORE::CString topologyText = cfg.GetAttributeValueOrChildValueByName( "topology" ).AsString( CORE::CString::Empty, true );
    if ( topologyText.Lowercase() == "direct" )
        topology = DRN_CONNECTIONTOPOLOGY_DIRECT;
    else
    if ( topologyText.Lowercase() == "assession" )
        topology = DRN_CONNECTIONTOPOLOGY_AS_SESSION;
    else
    if ( !topologyText.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNConnectionSettings: topology = \"" << topologyText << "\" is neither asSession nor direct" );
        totalSuccess = false;
    }
    channel = cfg.GetAttributeValueOrChildValueByName( "channel" ).AsString( channel, true );
    const CORE::CDataNode* yieldNode = cfg.FindChild( "yieldTo" );
    if ( GUCEF_NULL != yieldNode && GUCEF_DATATYPE_ARRAY == yieldNode->GetNodeType() )
    {
        yieldTo.clear();
        CORE::CDataNode::const_iterator entry = yieldNode->ConstBegin();
        while ( entry != yieldNode->ConstEnd() )
        {
            yieldTo.push_back( (*entry)->GetValue().AsString() );
            ++entry;
        }
    }
    else
    if ( GUCEF_NULL != cfg.GetAttribute( CORE::CString( "yieldTo" ) ) || GUCEF_NULL != yieldNode )
    {
        const CORE::CString list = cfg.GetAttributeValueOrChildValueByName( "yieldTo" ).AsString( CORE::CString::Empty, true );
        yieldTo.clear();
        if ( !list.IsNULLOrEmpty() )
        {
            yieldTo = list.ParseElements( ',', false );
            for ( UInt32 i=0; i<yieldTo.size(); ++i )
                yieldTo[ i ] = yieldTo[ i ].Trim( true ).Trim( false );
        }
    }
    return values.LoadConfig( cfg ) && totalSuccess;
}


const
CORE::CString& CDRNConnectionSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
