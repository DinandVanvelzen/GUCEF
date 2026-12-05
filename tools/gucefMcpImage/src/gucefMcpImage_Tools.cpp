/*
 *  gucefMcpImage: MCP server with a tool that makes pictures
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

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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

#ifndef GUCEF_COM_CMCPCONTENT_H
#include "gucefCOM_CMcpContent.h"
#define GUCEF_COM_CMCPCONTENT_H
#endif /* GUCEF_COM_CMCPCONTENT_H ? */

#ifndef GUCEF_COM_CMCPREQUESTCONTEXT_H
#include "gucefCOM_CMcpRequestContext.h"
#define GUCEF_COM_CMCPREQUESTCONTEXT_H
#endif /* GUCEF_COM_CMCPREQUESTCONTEXT_H ? */

#include "gucefMcpImage_Tools.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpImage {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 MaxPromptLength = 2000;

/** Whether the client that asked stopped waiting */
class CContextCancelQuery : public WEB::CIHttpClientCancelQuery
{
    public:

    explicit CContextCancelQuery( const COM::CMcpRequestContext& context ) : m_context( context ) {}

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return m_context.IsCancellationRequested();
    }

    private:

    const COM::CMcpRequestContext& m_context;
};

/*-------------------------------------------------------------------------*/

class CGenerateTool : public COM::CIMcpTool
{
    public:

    CGenerateTool( CIImageGenerator& generator, const SImageToolSettings& settings )
        : m_generator( generator ), m_settings( settings ), m_lock(), m_waiting( 0 ) {}

    virtual COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return COM::MCP_EXECUTION_THREAD_POOL;
    }

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = "image_generate";
        descriptor.description = "Makes a picture and shows it to the person who asked, in their chat; you do not see it. "
                                 "Takes half a minute to a minute. Write the prompt in English, as a detailed description of the picture.";
        // the picture goes to the person in the conversation: nothing outside it changes
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.openWorld = false;
        descriptor.inputSchema = COM::CMcpSchemaBuilder::Object();
        COM::CMcpSchemaBuilder::AddProperty( descriptor.inputSchema, "prompt", COM::CMcpSchemaBuilder::String( 1, MaxPromptLength,
            "What the picture shows, in English and in detail: the subject, what it does, the setting, the style (photo, "
            "illustration, watercolour, 3D render, ...), composition, light and colours. Text that has to appear in the "
            "picture goes between double quotes, exactly as it has to be written." ), true );
        CORE::CString::StringVector shapes;
        shapes.push_back( "square" );
        shapes.push_back( "portrait" );
        shapes.push_back( "landscape" );
        shapes.push_back( "tall" );
        shapes.push_back( "wide" );
        COM::CMcpSchemaBuilder::AddProperty( descriptor.inputSchema, "shape", COM::CMcpSchemaBuilder::Enum( shapes,
            "square (default); portrait and landscape are 3:4 and 4:3; tall and wide are about 9:16 and 16:9" ) );
        COM::CMcpSchemaBuilder::AddProperty( descriptor.inputSchema, "seed", COM::CMcpSchemaBuilder::Integer( 0, 2147483646,
            "Leave out for a new picture. The seed of an earlier picture with a changed prompt gives a variation of it" ) );
        return true;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context       ,
                                            const CORE::CDataNode& arguments       ,
                                            COM::CMcpToolResult& result            ,
                                            COM::CMcpInputRequired& inputRequired  ) GUCEF_VIRTUAL_OVERRIDE
    {
        SImageRequest request;
        request.prompt = arguments.GetAttributeValue( "prompt" ).AsString().Trim( true ).Trim( false );
        CORE::CString shape = arguments.GetAttributeValue( "shape" ).AsString();
        if ( shape.IsNULLOrEmpty() )
            shape = "square";
        const CORE::CVariant& seed = arguments.GetAttributeValue( "seed" );
        request.seed = seed.IsInitialized() ? seed.AsInt64( -1 ) : -1;
        if ( request.prompt.IsNULLOrEmpty() || request.prompt.Length() > MaxPromptLength )
        {
            result.SetError( "The prompt has to say what the picture shows, in at most " + CORE::UInt32ToString( MaxPromptLength ) + " characters" );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        if ( !SizeOfShape( shape, request.width, request.height ) )
        {
            result.SetError( "The shape is square, portrait, landscape, tall or wide" );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        {
            MT::CScopeMutex lock( m_lock );
            if ( m_waiting >= m_settings.maxWaiting )
            {
                result.SetError( "Too many pictures are being made at the moment: try again in a few minutes" );
                return COM::MCP_EXECUTE_COMPLETE;
            }
            ++m_waiting;
        }
        CContextCancelQuery cancel( context );
        SImageResult made;
        CORE::CString error;
        const bool generated = m_generator.Generate( request, &cancel, made, error );
        {
            MT::CScopeMutex lock( m_lock );
            --m_waiting;
        }
        // what was asked stays out of the log
        if ( !generated )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpImage: No picture: " + error );
            result.SetError( error.IsNULLOrEmpty() ? CORE::CString( "The picture could not be made" ) : error );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpImage: Made a picture of " + CORE::UInt32ToString( request.width ) + "x" +
                          CORE::UInt32ToString( request.height ) + " in " + CORE::UInt32ToString( made.millisecondsTaken ) + " ms (" +
                          CORE::UInt32ToString( made.bytes.GetDataSize() ) + " bytes)" );
        result.AddContent( COM::CMcpContent::Image( made.bytes, made.mimeType ) );
        result.AddText( "The picture is made and shown to the person (" + CORE::UInt32ToString( request.width ) + "x" + CORE::UInt32ToString( request.height ) +
                        ( made.seed >= 0 ? ", seed " + CORE::Int64ToString( made.seed ) : CORE::CString::Empty ) +
                        "). You cannot see it: say in a sentence what you made, without a link." );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    private:

    CIImageGenerator& m_generator;
    SImageToolSettings m_settings;
    MT::CMutex m_lock;
    UInt32 m_waiting;
};

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
SizeOfShape( const CORE::CString& shape, UInt32& width, UInt32& height )
{GUCEF_TRACE;

    if ( "square" == shape )            { width = 1024; height = 1024; }
    else if ( "portrait" == shape )     { width = 896;  height = 1152; }
    else if ( "landscape" == shape )    { width = 1152; height = 896; }
    else if ( "tall" == shape )         { width = 768;  height = 1344; }
    else if ( "wide" == shape )         { width = 1344; height = 768; }
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
RegisterImageTools( COM::CMcpServer& server, CIImageGenerator& generator, const SImageToolSettings& settings, CORE::CString& error )
{GUCEF_TRACE;

    return server.GetToolRegistry().Register( COM::CIMcpToolPtr( GUCEF_NEW CGenerateTool( generator, settings ) ), error );
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpImage */

/*-------------------------------------------------------------------------*/
