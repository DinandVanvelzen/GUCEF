/*
 *  gucefMcpWeb: MCP server with tools that search the web and read pages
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

#include <string>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_COM_CIMCPTOOL_H
#include "gucefCOM_CIMcpTool.h"
#define GUCEF_COM_CIMCPTOOL_H
#endif /* GUCEF_COM_CIMCPTOOL_H ? */

#ifndef GUCEF_COM_CMCPTOOLREGISTRY_H
#include "gucefCOM_CMcpToolRegistry.h"
#define GUCEF_COM_CMCPTOOLREGISTRY_H
#endif /* GUCEF_COM_CMCPTOOLREGISTRY_H ? */

#ifndef GUCEF_COM_CMCPTOOLRESULT_H
#include "gucefCOM_CMcpToolResult.h"
#define GUCEF_COM_CMCPTOOLRESULT_H
#endif /* GUCEF_COM_CMCPTOOLRESULT_H ? */

#ifndef GUCEF_COM_CMCPTOOLDESCRIPTOR_H
#include "gucefCOM_CMcpToolDescriptor.h"
#define GUCEF_COM_CMCPTOOLDESCRIPTOR_H
#endif /* GUCEF_COM_CMCPTOOLDESCRIPTOR_H ? */

#ifndef GUCEF_COM_CMCPSCHEMABUILDER_H
#include "gucefCOM_CMcpSchemaBuilder.h"
#define GUCEF_COM_CMCPSCHEMABUILDER_H
#endif /* GUCEF_COM_CMCPSCHEMABUILDER_H ? */

#include "gucefMcpWeb_Tools.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpWeb {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

// a model has limited room: what one call returns is bounded
const UInt32 DefaultHits = 6;
const UInt32 MaxHits = 10;
const size_t MaxSnippetBytes = 400;
const size_t PageChunkBytes = 6000;

/** The first 'maxBytes' of a text, not cut inside a UTF-8 character */
CORE::CString
Shorten( const CORE::CString& text, size_t maxBytes )
{
    const std::string& all = text.STL_String();
    if ( all.size() <= maxBytes )
        return text;
    size_t length = maxBytes;
    while ( length > 0 && 0x80 == ( (unsigned char) all[ length ] & 0xC0 ) )
        --length;
    return CORE::CString( all.substr( 0, length ) + "..." );
}

/*-------------------------------------------------------------------------*/

class CWebTool : public COM::CIMcpTool
{
    public:

    virtual COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return COM::MCP_EXECUTION_THREAD_POOL;
    }
};

/*-------------------------------------------------------------------------*/

class CSearchTool : public CWebTool
{
    public:

    explicit CSearchTool( const CSearxngClient& search ) : m_search( search ) {}

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = "web_search";
        descriptor.description = "Searches the web. Gives titles, addresses and short pieces of text of what was found; read a page with web_read for more.";
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.openWorld = true;
        descriptor.inputSchema = COM::CMcpSchemaBuilder::Object();
        COM::CMcpSchemaBuilder::AddProperty( descriptor.inputSchema, "query", COM::CMcpSchemaBuilder::String( 1, 400, "What to search for" ), true );
        COM::CMcpSchemaBuilder::AddProperty( descriptor.inputSchema, "count", COM::CMcpSchemaBuilder::Integer( 1, MaxHits, "How many results, default 6" ) );
        COM::CMcpSchemaBuilder::AddProperty( descriptor.inputSchema, "language", COM::CMcpSchemaBuilder::String( 0, 10, "Language of the results, such as en or nl; leave out for any" ) );
        return true;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context       ,
                                            const CORE::CDataNode& arguments       ,
                                            COM::CMcpToolResult& result            ,
                                            COM::CMcpInputRequired& inputRequired  ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CORE::CString query = arguments.GetAttributeValue( "query" ).AsString();
        const CORE::CString language = arguments.GetAttributeValue( "language" ).AsString();
        const UInt32 count = arguments.GetAttributeValue( "count" ).AsUInt32( DefaultHits );

        SSearchResults found;
        CORE::CString error;
        if ( !m_search.Search( query, language, count, GUCEF_NULL, found, error ) )
        {
            result.SetError( error );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        CORE::CString text;
        for ( size_t i=0; i<found.answers.size(); ++i )
            text += "Answer: " + Shorten( found.answers[ i ], 2 * MaxSnippetBytes ) + "\n";
        for ( size_t i=0; i<found.hits.size(); ++i )
        {
            const SSearchHit& hit = found.hits[ i ];
            text += CORE::UInt32ToString( (UInt32) i+1 ) + ". " + Shorten( hit.title, 200 ) + "\n   " + Shorten( hit.url, 500 ) + "\n";
            if ( !hit.published.IsNULLOrEmpty() )
                text += "   Published: " + Shorten( hit.published, 40 ) + "\n";
            if ( !hit.snippet.IsNULLOrEmpty() )
                text += "   " + Shorten( hit.snippet, MaxSnippetBytes ) + "\n";
        }
        if ( text.IsNULLOrEmpty() )
        {
            if ( !found.unavailable.empty() )
            {
                result.SetError( CORE::CString( "Nothing was found, and some search engines did not answer: try again later" ) );
                return COM::MCP_EXECUTE_COMPLETE;
            }
            text = "Nothing was found.";
        }
        result.AddText( text );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    private:

    const CSearxngClient& m_search;
};

/*-------------------------------------------------------------------------*/

class CReadTool : public CWebTool
{
    public:

    explicit CReadTool( const CPageFetcher& fetcher ) : m_fetcher( fetcher ) {}

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = "web_read";
        descriptor.description = "Reads a web page of the public internet as text. A long page comes in parts.";
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.openWorld = true;
        descriptor.inputSchema = COM::CMcpSchemaBuilder::Object();
        COM::CMcpSchemaBuilder::AddProperty( descriptor.inputSchema, "url", COM::CMcpSchemaBuilder::String( 1, 2000, "The address, http or https" ), true );
        COM::CMcpSchemaBuilder::AddProperty( descriptor.inputSchema, "offset", COM::CMcpSchemaBuilder::Integer( 0, 10000000, "Where the next part starts, as an earlier call told" ) );
        return true;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context       ,
                                            const CORE::CDataNode& arguments       ,
                                            COM::CMcpToolResult& result            ,
                                            COM::CMcpInputRequired& inputRequired  ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CORE::CString url = arguments.GetAttributeValue( "url" ).AsString();
        size_t offset = arguments.GetAttributeValue( "offset" ).AsUInt32( 0 );

        SPage page;
        CORE::CString error;
        if ( !m_fetcher.Fetch( url, GUCEF_NULL, page, error ) )
        {
            result.SetError( error );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        const std::string& all = page.text.STL_String();
        if ( offset > all.size() )
            offset = all.size();
        while ( offset < all.size() && 0x80 == ( (unsigned char) all[ offset ] & 0xC0 ) )
            ++offset;
        size_t end = all.size();
        if ( end - offset > PageChunkBytes )
        {
            end = offset + PageChunkBytes;
            while ( end > offset && 0x80 == ( (unsigned char) all[ end ] & 0xC0 ) )
                --end;
        }

        CORE::CString text = "Address: " + page.url + "\n";
        if ( !page.title.IsNULLOrEmpty() )
            text += "Title: " + page.title + "\n";
        text += "\n" + CORE::CString( all.substr( offset, end - offset ) );
        if ( end < all.size() )
            text += "\n\n(there is more: call web_read again with offset " + CORE::UInt32ToString( (UInt32) end ) + ")";
        else
        if ( page.truncated )
            text += "\n\n(the rest of the page is too long to read)";
        else
        if ( all.empty() )
            text += "(the page has no text; it may need a browser to show it)";
        result.AddText( text );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    private:

    const CPageFetcher& m_fetcher;
};

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
RegisterWebTools( COM::CMcpServer& server, const CSearxngClient& search, const CPageFetcher& fetcher, CORE::CString& error )
{GUCEF_TRACE;

    return server.GetToolRegistry().Register( COM::CIMcpToolPtr( GUCEF_NEW CSearchTool( search ) ), error ) &&
           server.GetToolRegistry().Register( COM::CIMcpToolPtr( GUCEF_NEW CReadTool( fetcher ) ), error );
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpWeb */

/*-------------------------------------------------------------------------*/
