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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#include "gucefAGENTIC_CFileAgentSessionStore.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

CFileAgentSessionStore::CFileAgentSessionStore( const CORE::CString& directory )
    : CIAgentSessionStore()
    , m_lock()
    , m_directory( directory )
{
}

/*-------------------------------------------------------------------------*/

CFileAgentSessionStore::~CFileAgentSessionStore()
{
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFileAgentSessionStore::PathOf( const CORE::CString& sessionKey ) const
{GUCEF_TRACE;

    UInt8 digest[ CORE::CSha256::DigestSize ];
    CORE::CSha256::Hash( sessionKey.C_String(), sessionKey.ByteSize()-1, digest );
    return CORE::CombinePath( m_directory, CORE::ConvertBytesToLowerHexString( digest, CORE::CSha256::DigestSize ) + ".json" );
}

/*-------------------------------------------------------------------------*/

bool
CFileAgentSessionStore::Load( const CORE::CString& sessionKey, TChatMessageVector& messages )
{GUCEF_TRACE;

    messages.clear();
    MT::CScopeMutex lock( m_lock );
    const CORE::CString path = PathOf( sessionKey );
    if ( !CORE::FileExists( path ) )
        return true;

    CORE::CString text;
    CORE::CDataNode root;
    if ( !CORE::LoadTextFileAsString( path, text ) || !COM::CJsonRpcEndpoint::ParseJsonText( text, root ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AgentSessionStore: Cannot read " + path );
        return false;
    }
    const CORE::CDataNode* list = root.FindChild( "messages" );
    const CORE::CDataNode* node = GUCEF_NULL != list ? list->GetFirstChild() : GUCEF_NULL;
    while ( GUCEF_NULL != node )
    {
        CChatMessage message;
        message.role = node->GetAttributeValue( "role" ).AsString();
        message.content = node->GetAttributeValue( "content" ).AsString();
        message.fromOutside = node->GetAttributeValue( "fromOutside" ).AsBool( false );
        if ( ( CChatMessage::RoleUser == message.role || CChatMessage::RoleAssistant == message.role ) && !message.content.IsNULLOrEmpty() )
            messages.push_back( message );
        node = node->GetNext();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFileAgentSessionStore::Save( const CORE::CString& sessionKey, const TChatMessageVector& messages )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const CORE::CString path = PathOf( sessionKey );

    CORE::CDataNode root( GUCEF_DATATYPE_OBJECT );
    root.SetAttribute( "version", (UInt32) 1 );
    root.SetAttribute( "key", sessionKey );
    CORE::CDataNode* list = root.AddChild( "messages", GUCEF_DATATYPE_ARRAY );
    UInt32 kept = 0;
    for ( size_t i=0; i<messages.size(); ++i )
    {
        const CChatMessage& message = messages[ i ];
        if ( ( CChatMessage::RoleUser != message.role && CChatMessage::RoleAssistant != message.role ) || message.content.IsNULLOrEmpty() )
            continue;
        CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "role", message.role );
        node->SetAttribute( "content", message.content );
        if ( message.fromOutside )
            node->SetAttribute( "fromOutside", true );
        ++kept;
    }
    if ( 0 == kept )
        return !CORE::FileExists( path ) || CORE::DeleteFile( path );

    CORE::CString text;
    if ( !CORE::CreateDirs( m_directory ) || !CORE::SetOwnerOnlyAccess( m_directory ) ||
         !COM::CJsonRpcEndpoint::ToJsonText( root, text ) ||
         !CORE::WriteFileAtomically( path, text.C_String(), text.ByteSize()-1 ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AgentSessionStore: Cannot write " + path );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFileAgentSessionStore::ListKeys( CORE::CString::StringVector& sessionKeys )
{GUCEF_TRACE;

    sessionKeys.clear();
    MT::CScopeMutex lock( m_lock );
    if ( m_directory.IsNULLOrEmpty() || !CORE::DirExists( m_directory ) )
        return true;

    CORE::CString::StringVector names;
    CORE::CFileSystemIterator iterator;
    if ( iterator.FindFirst( m_directory ) )
    {
        do
        {
            const CORE::CString name = iterator.GetResourceName();
            if ( iterator.IsAFile() && name.EndsWith( ".json" ) )
                names.push_back( name );
        }
        while ( iterator.FindNext() );
        iterator.FindClose();
    }

    bool allRead = true;
    for ( size_t i=0; i<names.size(); ++i )
    {
        const CORE::CString path = CORE::CombinePath( m_directory, names[ i ] );
        CORE::CString text;
        CORE::CDataNode root;
        if ( !CORE::LoadTextFileAsString( path, text ) || !COM::CJsonRpcEndpoint::ParseJsonText( text, root ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AgentSessionStore: Cannot read " + path );
            allRead = false;
            continue;
        }
        const CORE::CString key = root.GetAttributeValue( "key" ).AsString();
        // only a file that is where its key puts it is a session of this store
        if ( !key.IsNULLOrEmpty() && PathOf( key ) == path )
            sessionKeys.push_back( key );
    }
    return allRead;
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
