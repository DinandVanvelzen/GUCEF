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

#include "gucefDRN_CDRNGridPlanSettings.h"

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

static const char* SendClassNames[ DRN_SENDCLASS_COUNT ] = { "control", "interactive", "state", "background" };

const CORE::CString CDRNGridPlanSettings::ClassTypeName = "GUCEF::DRN::CDRNGridPlanSettings";

/*-------------------------------------------------------------------------*/

CDRNGridPlanSettings::CDRNGridPlanSettings( void )
    : CORE::CIConfigurable()
    , machinery()
    , connection()
    , sendClass( DRN_SENDCLASS_STATE )
    , maxSubscribers( 16 )
    , relevance( false )
    , values()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNGridPlanSettings::CDRNGridPlanSettings( const CDRNGridPlanSettings& src )
    : CORE::CIConfigurable( src )
    , machinery( src.machinery )
    , connection( src.connection )
    , sendClass( src.sendClass )
    , maxSubscribers( src.maxSubscribers )
    , relevance( src.relevance )
    , values( src.values )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNGridPlanSettings::~CDRNGridPlanSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNGridPlanSettings&
CDRNGridPlanSettings::operator=( const CDRNGridPlanSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIConfigurable::operator=( src );
        machinery = src.machinery;
        connection = src.connection;
        sendClass = src.sendClass;
        maxSubscribers = src.maxSubscribers;
        relevance = src.relevance;
        values = src.values;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CDRNGridPlanSettings::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    bool totalSuccess = true;
    totalSuccess = cfg.SetAttribute( "machinery", machinery ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "connection", connection ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "sendClass", CORE::CString( SendClassNames[ sendClass ] ) ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "maxSubscribers", maxSubscribers ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "relevance", relevance ) && totalSuccess;
    return values.SaveConfig( cfg ) && totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CDRNGridPlanSettings::LoadConfig( const CORE::CDataNode& cfg )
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
        if ( !( found[ n ] == "machinery" ) && !( found[ n ] == "connection" ) && !( found[ n ] == "sendClass" ) &&
             !( found[ n ] == "maxSubscribers" ) && !( found[ n ] == "relevance" ) && !CDRNPlanValues::FindValueName( found[ n ], id ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNGridPlanSettings: there is no setting \"" << found[ n ] << "\"" );
            totalSuccess = false;
        }
    }

    machinery = cfg.GetAttributeValueOrChildValueByName( "machinery" ).AsString( machinery, true );
    connection = cfg.GetAttributeValueOrChildValueByName( "connection" ).AsString( connection, true );
    CORE::CString className = cfg.GetAttributeValueOrChildValueByName( "sendClass" ).AsString( CORE::CString::Empty, true );
    if ( !className.IsNULLOrEmpty() )
    {
        UInt32 i = 0;
        while ( i < DRN_SENDCLASS_COUNT && !( className.Lowercase() == SendClassNames[ i ] ) )
            ++i;
        if ( i < DRN_SENDCLASS_COUNT )
        {
            sendClass = (TDRNSendClass) i;
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNGridPlanSettings: there is no send class \"" << className << "\"" );
            totalSuccess = false;
        }
    }
    const CORE::CString subscribersText = cfg.GetAttributeValueOrChildValueByName( "maxSubscribers" ).AsString( CORE::CString::Empty, true );
    if ( !subscribersText.IsNULLOrEmpty() )
    {
        UInt64 count = 0;
        if ( CDRNPlanValues::ParseNumber( subscribersText, GUCEF_UINT32MAX, count ) )
        {
            maxSubscribers = (UInt32) count;
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNGridPlanSettings: maxSubscribers = \"" << subscribersText << "\" is not a whole number" );
            totalSuccess = false;
        }
    }
    const CORE::CString relevanceText = cfg.GetAttributeValueOrChildValueByName( "relevance" ).AsString( CORE::CString::Empty, true );
    if ( !relevanceText.IsNULLOrEmpty() )
    {
        if ( !CDRNPlanValues::ParseFlag( relevanceText, relevance ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNGridPlanSettings: relevance = \"" << relevanceText << "\" is neither true nor false" );
            totalSuccess = false;
        }
    }
    return values.LoadConfig( cfg ) && totalSuccess;
}


const
CORE::CString& CDRNGridPlanSettings::GetClassTypeName( void ) const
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
