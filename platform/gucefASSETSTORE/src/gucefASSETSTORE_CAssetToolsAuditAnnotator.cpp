/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#include "gucefASSETSTORE_CAssetToolsAuditAnnotator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetToolsAuditAnnotator::HostStandalone = "standalone";
const CORE::CString CAssetToolsAuditAnnotator::HostHeadless = "headless";
const CORE::CString CAssetToolsAuditAnnotator::HostGui = "gui";
const CORE::CString CAssetToolsAuditAnnotator::HostService = "service";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetToolsAuditAnnotator::CAssetToolsAuditAnnotator( CAssetToolContext& context, const CORE::CString& host )
    : CORE::CObserver()
    , m_context( context )
    , m_noteContexts()
    , m_host( host )
    , m_log()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetToolsAuditAnnotator::~CAssetToolsAuditAnnotator()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    m_log.Close();
}

/*-------------------------------------------------------------------------*/

void
CAssetToolsAuditAnnotator::AddNoteContext( CAssetToolContext& context )
{GUCEF_TRACE;

    if ( &context != &m_context )
        m_noteContexts.push_back( &context );
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolsAuditAnnotator::Attach( COM::CMcpServer& server )
{GUCEF_TRACE;

    typedef CORE::CTEventHandlerFunctor< CAssetToolsAuditAnnotator > TEventCallback;
    TEventCallback callback( this, &CAssetToolsAuditAnnotator::OnAuditEvent );
    SubscribeTo( &server, COM::CMcpServer::AuditEvent, callback );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetToolsAuditAnnotator::Detach( void )
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

COM::CMcpJsonLinesAuditLog&
CAssetToolsAuditAnnotator::GetLog( void )
{GUCEF_TRACE;

    return m_log;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetToolsAuditAnnotator::GetHost( void ) const
{GUCEF_TRACE;

    return m_host;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolsAuditAnnotator::Annotate( const COM::CMcpAuditRecord& record, CORE::CDataNode& node )
{GUCEF_TRACE;

    if ( !record.ToDataNode( node ) )
        return false;
    node.SetAttribute( "host", m_host );
    if ( 0 == record.subject.HasSubstr( "drn:", true ) )
        node.SetAttribute( "subject", "device:" + record.subject.CutChars( 4, true ) );
    CORE::CString::StringMap notes;
    m_context.TakeAuditNotes( record.channelId, record.requestId, notes );
    for ( size_t i=0; i<m_noteContexts.size(); ++i )
    {
        CORE::CString::StringMap more;
        if ( m_noteContexts[ i ]->TakeAuditNotes( record.channelId, record.requestId, more ) )
            for ( CORE::CString::StringMap::const_iterator n=more.begin(); n!=more.end(); ++n )
                notes[ (*n).first ] = (*n).second;
    }
    if ( !notes.empty() )
    {
        CORE::CDataNode* details = node.AddChild( "details", GUCEF_DATATYPE_OBJECT );
        for ( CORE::CString::StringMap::const_iterator i=notes.begin(); i!=notes.end(); ++i )
            details->SetAttribute( (*i).first, m_context.GetRedaction().ForResult( (*i).second ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetToolsAuditAnnotator::OnAuditEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const COM::TMcpAuditEventData* data = static_cast< const COM::TMcpAuditEventData* >( eventData );
    if ( GUCEF_NULL == data )
        return;
    CORE::CDataNode node;
    CORE::CString line;
    if ( !Annotate( data->GetData(), node ) || !COM::CJsonRpcEndpoint::ToJsonText( node, line ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetToolsAuditAnnotator: An audit record could not be annotated" );
        return;
    }
    m_log.WriteJsonLine( line );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetToolsAuditAnnotator::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetToolsAuditAnnotator";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
