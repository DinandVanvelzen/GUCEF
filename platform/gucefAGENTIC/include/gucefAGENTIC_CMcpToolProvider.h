/*
 *  gucefAGENTIC: GUCEF module providing agents that use language models and tools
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

#ifndef GUCEF_AGENTIC_CMCPTOOLPROVIDER_H
#define GUCEF_AGENTIC_CMCPTOOLPROVIDER_H

#ifndef GUCEF_AGENTIC_MACROS_H
#include "gucefAGENTIC_macros.h"
#define GUCEF_AGENTIC_MACROS_H
#endif /* GUCEF_AGENTIC_MACROS_H ? */

#ifndef GUCEF_COM_CMCPCLIENT_H
#include "gucefCOM_CMcpClient.h"
#define GUCEF_COM_CMCPCLIENT_H
#endif /* GUCEF_COM_CMCPCLIENT_H ? */

#include <set>

#include "gucefAGENTIC_CIAgentToolProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/**
 *  The tools of an MCP server.
 *
 *  By default only the tools the server marks as read only are offered, and only an offered tool can be called: a model
 *  cannot reach another one by naming it. This is no substitute for a server that checks the rights of the token.
 */
class GUCEF_AGENTIC_EXPORT_CPP CMcpToolProvider : public CIAgentToolProvider
{
    public:

    static const UInt32 DefaultMaxResultBytes;      /**< 16384 */
    static const UInt32 DefaultListMaxAgeInMs;      /**< 300000 */
    static const UInt32 MaxAttachmentBytes;         /**< 33554432: a larger image of a result is left out */

    /**
     *  @param client           a client that has its settings
     *  @param allowChanges     true: also offer the tools that change something
     */
    CMcpToolProvider( const COM::CMcpClientPtr& client, bool allowChanges = false );
    virtual ~CMcpToolProvider() GUCEF_VIRTUAL_OVERRIDE;

    /** Offers only the tools with these names; empty (default): all that pass the read only rule */
    void SetOnlyTools( const CORE::CString::StringSet& names );

    /** For a server whose results hold text from outside, such as web pages, see ReturnsUntrustedContent(). Default false */
    void SetResultsAreUntrusted( bool untrusted );

    virtual bool ReturnsUntrustedContent( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  For a server whose text is from outside but whose pictures are not, such as the asset store: its pictures are
     *  shown to the person although its results are untrusted (see MayShowAttachments()). Default false
     */
    void SetPicturesAreShown( bool shown );

    /** True when the results are not untrusted, or SetPicturesAreShown() said so */
    virtual bool MayShowAttachments( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Whether it offers the tools that change something: allowChanges of the constructor */
    virtual bool CanChangeThings( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** A longer result is cut off: a model has limited room */
    void SetMaxResultBytes( UInt32 maxBytes );

    virtual bool ListTools( TChatToolVector& tools, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CallTool( const CToolCall& call                              ,
                           const WEB::CIHttpClientCancelQuery* cancel         ,
                           CORE::CString& result                              ) GUCEF_VIRTUAL_OVERRIDE;

    /** The images of the result (PNG, JPEG, WebP or GIF) become attachments; the model gets the text */
    virtual bool CallToolWithAttachments( const CToolCall& call                       ,
                                          const WEB::CIHttpClientCancelQuery* cancel  ,
                                          CORE::CString& result                       ,
                                          UInt32& inputTokens                         ,
                                          UInt32& outputTokens                        ,
                                          TAgentAttachmentVector& attachments         ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The image blocks of the content array of a tool result as attachments. A block that is not an image of an
     *  allowed type, has no data or is larger than MaxAttachmentBytes is left out. Public for the tests.
     *  @return how many were added
     */
    static UInt32 ImagesOfContent( const CORE::CDataNode& content, TAgentAttachmentVector& attachments );

    private:

    bool Call( const CToolCall& call, const WEB::CIHttpClientCancelQuery* cancel, CORE::CString& result, TAgentAttachmentVector* attachments );

    /** Asks the server for its tools when the list is old. m_lock is held */
    bool RefreshList( CORE::CString& error );

    CORE::CString Shorten( const CORE::CString& text ) const;

    mutable MT::CMutex m_lock;
    COM::CMcpClientPtr m_client;
    bool m_allowChanges;
    bool m_untrusted;
    bool m_picturesShown;
    CORE::CString::StringSet m_onlyTools;
    UInt32 m_maxResultBytes;
    TChatToolVector m_tools;            /**< those offered */
    UInt64 m_listedAtTicks;             /**< 0: not listed yet */
};

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CMCPTOOLPROVIDER_H ? */
