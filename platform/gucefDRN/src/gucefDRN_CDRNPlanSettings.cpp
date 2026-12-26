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

#include "gucefDRN_CDRNPlanSettings.h"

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

const CORE::CString CDRNPlanSettings::ClassTypeName = "GUCEF::DRN::CDRNPlanSettings";

/*-------------------------------------------------------------------------*/

CDRNPlanSettings::CDRNPlanSettings( void )
    : CORE::CIConfigurable()
    , preset()
    , machinery()
    , values()
    , connections()
    , transfersConnection()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNPlanSettings::CDRNPlanSettings( const CDRNPlanSettings& src )
    : CORE::CIConfigurable( src )
    , preset( src.preset )
    , machinery( src.machinery )
    , values( src.values )
    , connections( src.connections )
    , transfersConnection( src.transfersConnection )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNPlanSettings::~CDRNPlanSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNPlanSettings&
CDRNPlanSettings::operator=( const CDRNPlanSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIConfigurable::operator=( src );
        preset = src.preset;
        machinery = src.machinery;
        values = src.values;
        connections = src.connections;
        transfersConnection = src.transfersConnection;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const CDRNConnectionSettings*
CDRNPlanSettings::FindConnection( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<connections.size(); ++i )
        if ( connections[ i ].name == name )
            return &connections[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPlanSettings::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    bool totalSuccess = true;
    totalSuccess = cfg.SetAttribute( "preset", preset ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "machinery", machinery ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "transfersConnection", transfersConnection ) && totalSuccess;
    totalSuccess = values.SaveConfig( cfg ) && totalSuccess;
    CORE::CDataNode* old = cfg.FindChild( "connections" );
    if ( GUCEF_NULL != old )
        old->DelSubTree();
    else
    if ( connections.empty() )
        return totalSuccess;

    CORE::CDataNode* connectionsNode = cfg.FindOrAddChild( "connections" );
    if ( GUCEF_NULL == connectionsNode )
        return false;
    for ( UInt32 i=0; i<connections.size(); ++i )
    {
        CORE::CDataNode* child = connectionsNode->AddChild( "connection" );
        totalSuccess = GUCEF_NULL != child && connections[ i ].SaveConfig( *child ) && totalSuccess;
    }
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

/**
 *  The connections below a node. A codec can give several "connection" children as one array of nodes without a name,
 *  and the section "connections" itself as such an array
 */
static bool
LoadConnections( const CORE::CDataNode& list, TDRNConnectionSettingsVector& connections )
{GUCEF_TRACE;

    bool totalSuccess = true;
    CORE::CDataNode::const_iterator i = list.ConstBegin();
    while ( i != list.ConstEnd() )
    {
        const CORE::CDataNode* child = (*i);
        ++i;
        if ( GUCEF_NULL == child )
            continue;
        if ( !child->GetName().IsNULLOrEmpty() && !( child->GetName() == "connection" ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNPlanSettings: \"" << child->GetName() << "\" among the connections is not a connection" );
            totalSuccess = false;
        }
        else
        if ( GUCEF_DATATYPE_ARRAY == child->GetNodeType() )
        {
            totalSuccess = LoadConnections( *child, connections ) && totalSuccess;
        }
        else
        {
            CDRNConnectionSettings connection;
            totalSuccess = connection.LoadConfig( *child ) && totalSuccess;
            if ( !connection.name.IsNULLOrEmpty() )
                connections.push_back( connection );
        }
    }
    return totalSuccess;
}


bool
CDRNPlanSettings::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    bool totalSuccess = true;
    CORE::CString::StringVector found;
    for ( UInt32 n=0; GUCEF_NULL != cfg.GetAttribute( n ); ++n )
        found.push_back( cfg.GetAttribute( n )->first );
    CORE::CDataNode::const_iterator entry = cfg.ConstBegin();
    while ( entry != cfg.ConstEnd() )
    {
        if ( GUCEF_NULL != (*entry) && !(*entry)->GetName().IsNULLOrEmpty() )
            found.push_back( (*entry)->GetName() );
        ++entry;
    }
    for ( UInt32 n=0; n<found.size(); ++n )
    {
        TDRNPlanValue id;
        if ( !( found[ n ] == "preset" ) && !( found[ n ] == "machinery" ) && !( found[ n ] == "transfersConnection" ) &&
             !( found[ n ] == "connections" ) && !CDRNPlanValues::FindValueName( found[ n ], id ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNPlanSettings: there is no setting \"" << found[ n ] << "\"" );
            totalSuccess = false;
        }
    }

    preset = cfg.GetAttributeValueOrChildValueByName( "preset" ).AsString( preset, true );
    machinery = cfg.GetAttributeValueOrChildValueByName( "machinery" ).AsString( machinery, true );
    transfersConnection = cfg.GetAttributeValueOrChildValueByName( "transfersConnection" ).AsString( transfersConnection, true );
    totalSuccess = values.LoadConfig( cfg ) && totalSuccess;

    const CORE::CDataNode* connectionsNode = cfg.FindChild( "connections" );
    if ( GUCEF_NULL == connectionsNode )
        return totalSuccess;
    connections.clear();
    return LoadConnections( *connectionsNode, connections ) && totalSuccess;
}


const
CORE::CString& CDRNPlanSettings::GetClassTypeName( void ) const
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
