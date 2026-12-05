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

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSAUDITANNOTATOR_H
#define GUCEF_ASSETSTORE_CASSETTOOLSAUDITANNOTATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

#ifndef GUCEF_COM_CMCPJSONLINESAUDITLOG_H
#include "gucefCOM_CMcpJsonLinesAuditLog.h"
#define GUCEF_COM_CMCPJSONLINESAUDITLOG_H
#endif /* GUCEF_COM_CMCPJSONLINESAUDITLOG_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#include "gucefASSETSTORE_CAssetToolContext.h"
#define GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The audit of the asset tools: subscribes to the AuditEvent of a COM::CMcpServer and writes one JSON line per record
 *  through its COM::CMcpJsonLinesAuditLog (GetLog(): a rolling file or a stream), the members of the record
 *  (CMcpAuditRecord::ToDataNode(), with the client name and version the client reported) and:
 *
 *  - "host": the kind of host that serves the tools ("standalone", "headless", "gui", "service");
 *  - "subject": a device principal "drn:<deviceId>" is written as "device:<deviceId>";
 *  - "details": the facts the tools noted for the request (CAssetToolContext::AddAuditNote(): packIds, storeAssetIds, setId,
 *    jobId, changeTokenDigest, elicitationOutcome, authorKind, authorClient, ...), every value redacted.
 *
 *  The record never holds the arguments, only their digest and the redacted preview of gucefCOM. Annotate() makes the
 *  object without writing it. Records arrive on the thread that raises the event; writing is thread safe.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetToolsAuditAnnotator : public CORE::CObserver
{
    public:

    static const CORE::CString HostStandalone;      /**< "standalone" */
    static const CORE::CString HostHeadless;        /**< "headless" */
    static const CORE::CString HostGui;             /**< "gui" */
    static const CORE::CString HostService;         /**< "service" */

    /** 'context' is the context of the asset tool set whose notes are added; it has to outlive the annotator */
    CAssetToolsAuditAnnotator( CAssetToolContext& context, const CORE::CString& host );

    /** The notes of another context of the same server are added too (not owned, it has to outlive the annotator); before Attach() */
    void AddNoteContext( CAssetToolContext& context );

    virtual ~CAssetToolsAuditAnnotator() GUCEF_VIRTUAL_OVERRIDE;

    /** Subscribes to the AuditEvent of the server, which has to outlive the attachment or call Detach() first */
    bool Attach( COM::CMcpServer& server );

    void Detach( void );

    /** Where the lines go: SetOutput() or OpenRollingFile() of the log */
    COM::CMcpJsonLinesAuditLog& GetLog( void );

    /** The annotated object of a record; takes the notes of its request from the context */
    bool Annotate( const COM::CMcpAuditRecord& record, CORE::CDataNode& node );

    const CORE::CString& GetHost( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAssetToolsAuditAnnotator( const CAssetToolsAuditAnnotator& src );              /**< not implemented */
    CAssetToolsAuditAnnotator& operator=( const CAssetToolsAuditAnnotator& src );   /**< not implemented */

    void OnAuditEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CAssetToolContext& m_context;
    GUCEF::vector< CAssetToolContext* > m_noteContexts;
    CORE::CString m_host;
    COM::CMcpJsonLinesAuditLog m_log;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETTOOLSAUDITANNOTATOR_H ? */
