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
    , m_preset()
    , m_machinery()
    , m_values()
    , m_connections()
    , m_transfersConnection()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNPlanSettings::CDRNPlanSettings( const CDRNPlanSettings& src )
    : CORE::CIConfigurable( src )
    , m_preset( src.m_preset )
    , m_machinery( src.m_machinery )
    , m_values( src.m_values )
    , m_connections( src.m_connections )
    , m_transfersConnection( src.m_transfersConnection )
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
        m_preset = src.m_preset;
        m_machinery = src.m_machinery;
        m_values = src.m_values;
        m_connections = src.m_connections;
        m_transfersConnection = src.m_transfersConnection;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const CDRNConnectionSettings*
CDRNPlanSettings::FindConnection( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_connections.size(); ++i )
        if ( m_connections[ i ].m_name == name )
            return &m_connections[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPlanSettings::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    bool totalSuccess = true;
    totalSuccess = cfg.SetAttribute( "preset", m_preset ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "machinery", m_machinery ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "transfersConnection", m_transfersConnection ) && totalSuccess;
    totalSuccess = m_values.SaveConfig( cfg ) && totalSuccess;
    CORE::CDataNode* old = cfg.FindChild( "connections" );
    if ( GUCEF_NULL != old )
        old->DelSubTree();
    else
    if ( m_connections.empty() )
        return totalSuccess;

    CORE::CDataNode* connectionsNode = cfg.FindOrAddChild( "connections" );
    if ( GUCEF_NULL == connectionsNode )
        return false;
    for ( UInt32 i=0; i<m_connections.size(); ++i )
    {
        CORE::CDataNode* child = connectionsNode->AddChild( "connection" );
        totalSuccess = GUCEF_NULL != child && m_connections[ i ].SaveConfig( *child ) && totalSuccess;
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
            if ( !connection.m_name.IsNULLOrEmpty() )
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

    m_preset = cfg.GetAttributeValueOrChildValueByName( "preset" ).AsString( m_preset, true );
    m_machinery = cfg.GetAttributeValueOrChildValueByName( "machinery" ).AsString( m_machinery, true );
    m_transfersConnection = cfg.GetAttributeValueOrChildValueByName( "transfersConnection" ).AsString( m_transfersConnection, true );
    totalSuccess = m_values.LoadConfig( cfg ) && totalSuccess;

    const CORE::CDataNode* connectionsNode = cfg.FindChild( "connections" );
    if ( GUCEF_NULL == connectionsNode )
        return totalSuccess;
    m_connections.clear();
    return LoadConnections( *connectionsNode, m_connections ) && totalSuccess;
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
