/*
 *  AssetWorkbenchLib: the task data of a session job of the workbench tools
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

#include "AssetWorkbenchLib_CWorkbenchSessionJobTaskData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CWorkbenchSessionJobTaskData::TaskTypePrefix = "AssetWorkbench.SessionJob.";
const CORE::CString CWorkbenchSessionJobTaskData::LaneName = "workbench.session";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchSessionJobTaskData::CWorkbenchSessionJobTaskData( const CORE::CString& taskTypeName )
    : CORE::CIDataNodeSerializableTaskData()
    , kind()
    , resultKey()
    , clientName()
    , channelId( 0 )
    , seatId( 0 )
    , requestId()
    , arguments( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT )
    , state( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT )
    , m_taskTypeName( taskTypeName )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchSessionJobTaskData::CWorkbenchSessionJobTaskData( const CWorkbenchSessionJobTaskData& src )
    : CORE::CIDataNodeSerializableTaskData( src )
    , kind( src.kind )
    , resultKey( src.resultKey )
    , clientName( src.clientName )
    , channelId( src.channelId )
    , seatId( src.seatId )
    , requestId( src.requestId )
    , arguments( src.arguments )
    , state( src.state )
    , m_taskTypeName( src.m_taskTypeName )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchSessionJobTaskData::~CWorkbenchSessionJobTaskData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSessionJobTaskData::SetTaskTypeName( const CORE::CString& taskTypeName )
{GUCEF_TRACE;

    m_taskTypeName = taskTypeName;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSessionJobTaskData::ToPayload( CORE::CDataNode& payload ) const
{GUCEF_TRACE;

    payload.Clear();
    payload.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings settings;
    Serialize( payload, settings );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchSessionJobTaskData::GetTaskTypeName( void ) const
{GUCEF_TRACE;

    return m_taskTypeName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchSessionJobTaskData::GetThreadPoolName( void ) const
{GUCEF_TRACE;

    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionJobTaskData::GetOnlyUseExistingThreadPool( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionJobTaskData::GetTaskCanBeQueued( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchSessionJobTaskData::GetTaskId( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionJobTaskData::Serialize( CORE::CDataNode& domRootNode                        ,
                                         const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "kind", kind );
    domRootNode.SetAttribute( "resultKey", resultKey );
    domRootNode.SetAttribute( "clientName", clientName );
    domRootNode.SetAttribute( "channelId", channelId );
    domRootNode.SetAttribute( "seatId", seatId );
    domRootNode.SetAttribute( "requestId", requestId );
    CORE::CDataNode* argumentsNode = domRootNode.AddChild( "arguments", GUCEF_DATATYPE_OBJECT );
    argumentsNode->Copy( arguments );
    argumentsNode->SetName( "arguments" );
    CORE::CDataNode* stateNode = domRootNode.AddChild( "state", GUCEF_DATATYPE_OBJECT );
    stateNode->Copy( state );
    stateNode->SetName( "state" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionJobTaskData::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                           const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    kind = domRootNode.GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty, true );
    resultKey = domRootNode.GetAttributeValueOrChildValueByName( "resultKey" ).AsString( CORE::CString::Empty, true );
    clientName = domRootNode.GetAttributeValueOrChildValueByName( "clientName" ).AsString( CORE::CString::Empty, true );
    channelId = domRootNode.GetAttributeValueOrChildValueByName( "channelId" ).AsUInt64( 0, true );
    seatId = domRootNode.GetAttributeValueOrChildValueByName( "seatId" ).AsUInt64( 0, true );
    requestId = domRootNode.GetAttributeValueOrChildValueByName( "requestId" ).AsString( CORE::CString::Empty, true );
    const CORE::CDataNode* argumentsNode = domRootNode.FindChild( "arguments" );
    if ( GUCEF_NULL != argumentsNode )
        arguments.Copy( *argumentsNode );
    const CORE::CDataNode* stateNode = domRootNode.FindChild( "state" );
    if ( GUCEF_NULL != stateNode )
        state.Copy( *stateNode );
    return !kind.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CWorkbenchSessionJobTaskData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CWorkbenchSessionJobTaskData( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CWorkbenchSessionJobTaskData::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CWorkbenchSessionJobTaskData::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::ASSETWORKBENCH::CWorkbenchSessionJobTaskData";
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchSessionJobTaskData::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchSessionJobTaskData";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
