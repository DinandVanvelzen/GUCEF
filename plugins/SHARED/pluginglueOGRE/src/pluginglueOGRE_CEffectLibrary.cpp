/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "pluginglueOGRE_CEffectLibrary.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const DataStoreCodecType = "json";

/*-------------------------------------------------------------------------*/

bool
LookupJsonCodec( CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec )
{GUCEF_TRACE;

    if ( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( DataStoreCodecType, codec, false ) && !codec.IsNULL() )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectLibrary: No data store codec for \"" << DataStoreCodecType << "\" is registered" );
    return false;
}

/*-------------------------------------------------------------------------*/

/** The first node of the tree, the given one included, that has the format member with this value */
const CORE::CDataNode*
FindDocumentNode( const CORE::CDataNode& node, const CORE::CString& format )
{GUCEF_TRACE;

    if ( node.GetAttributeValueOrChildValueByName( "format" ).AsString( CORE::CString::Empty, true ) == format )
        return &node;
    CORE::CDataNode::const_iterator i = node.ConstBegin();
    while ( i != node.ConstEnd() )
    {
        const CORE::CDataNode* found = FindDocumentNode( *(*i), format );
        if ( GUCEF_NULL != found )
            return found;
        ++i;
    }
    return GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEffectLibrary::CEffectLibrary( void )
    : m_definitions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectLibrary::~CEffectLibrary()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CEffectLibrary::Add( const CEffectDefinition& definition )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !definition.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectLibrary: Not added, invalid " << problem );
        return false;
    }
    // the shared pointer of a const type is made from one of the plain type
    CORE::CTSharedPtr< CEffectDefinition, MT::CMutex > copy( GUCEF_NEW CEffectDefinition( definition ) );
    m_definitions[ definition.id ] = TEffectDefinitionPtr( copy );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLibrary::Add( const TEffectDefinitionPtr& definition )
{GUCEF_TRACE;

    if ( definition.IsNULL() )
        return false;
    CORE::CString problem;
    if ( !definition->Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectLibrary: Not added, invalid " << problem );
        return false;
    }
    m_definitions[ definition->id ] = definition;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLibrary::Remove( const CORE::CString& id )
{GUCEF_TRACE;

    TDefinitionMap::iterator i = m_definitions.find( id );
    if ( i == m_definitions.end() )
        return false;
    m_definitions.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CEffectLibrary::Clear( void )
{GUCEF_TRACE;

    m_definitions.clear();
}

/*-------------------------------------------------------------------------*/

TEffectDefinitionPtr
CEffectLibrary::Find( const CORE::CString& id ) const
{GUCEF_TRACE;

    TDefinitionMap::const_iterator i = m_definitions.find( id );
    if ( i == m_definitions.end() )
        return TEffectDefinitionPtr();
    return (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLibrary::Contains( const CORE::CString& id ) const
{GUCEF_TRACE;

    return m_definitions.find( id ) != m_definitions.end();
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectLibrary::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_definitions.size();
}

/*-------------------------------------------------------------------------*/

void
CEffectLibrary::GetIds( TStringVector& ids ) const
{GUCEF_TRACE;

    ids.clear();
    TDefinitionMap::const_iterator i = m_definitions.begin();
    while ( i != m_definitions.end() )
    {
        ids.push_back( (*i).first );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CEffectLibrary::LoadFile( const CORE::CString& vfsPath, bool* replaced )
{GUCEF_TRACE;

    if ( GUCEF_NULL != replaced )
        *replaced = false;

    CORE::CDataNode tree;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, vfsPath, DataStoreCodecType ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectLibrary: The file " << vfsPath << " cannot be read as " << DataStoreCodecType );
        return false;
    }
    CEffectDefinition definition;
    if ( !ReadDefinition( tree, definition ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectLibrary: The file " << vfsPath << " is no valid effect definition" );
        return false;
    }
    const bool existed = Contains( definition.id );
    if ( !Add( definition ) )
        return false;
    if ( GUCEF_NULL != replaced )
        *replaced = existed;
    if ( existed )
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "EffectLibrary: The file " << vfsPath << " replaced the effect \"" << definition.id << "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectLibrary::LoadDirectory( const CORE::CString& vfsDir, bool recursive, TStringVector* failed )
{GUCEF_TRACE;

    VFS::CVFS::TStringVector files;
    const CORE::CString extension = CORE::CString( "." ) + CEffectDefinition::FileExtension;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, vfsDir, recursive, true, CORE::CString( "*" ) + extension, GUCEF_UINT32MAX ) )
        return 0;

    UInt32 read = 0;
    for ( size_t i=0; i<files.size(); ++i )
    {
        const CORE::CString& path = files[ i ];
        if ( path.Length() <= extension.Length() || path.Lowercase().CutChars( path.Length() - extension.Length(), true ) != extension )
            continue;
        if ( LoadFile( path ) )
            ++read;
        else if ( GUCEF_NULL != failed )
            failed->push_back( path );
    }
    return read;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLibrary::SaveFile( const CEffectDefinition& definition, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CDataNode document( "effect", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings settings;
    if ( !definition.Serialize( document, settings ) )
        return false;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( vfsPath, document, DataStoreCodecType, true ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectLibrary: The effect \"" << definition.id << "\" cannot be written to " << vfsPath );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLibrary::ReadDefinition( const CORE::CDataNode& document, CEffectDefinition& definition )
{GUCEF_TRACE;

    const CORE::CDataNode* node = FindDocumentNode( document, CEffectDefinition::FormatName );
    if ( GUCEF_NULL == node )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectLibrary: The data is no effect definition, no member \"format\" with value \"" << CEffectDefinition::FormatName << "\"" );
        return false;
    }
    CEffectDefinition parsed;
    CORE::CDataNodeSerializableSettings settings;
    if ( !parsed.Deserialize( *node, settings ) )
        return false;
    definition = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLibrary::ReadDefinitionFromJson( const CORE::CString& json, CEffectDefinition& definition )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupJsonCodec( codec ) )
        return false;

    CORE::CDataNode tree;
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( json.ByteSize() - 1, json.C_String() );
    CORE::CDynamicBufferAccess access( buffer );
    if ( !codec->BuildDataTree( &tree, &access ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectLibrary: The text is not valid JSON" );
        return false;
    }
    return ReadDefinition( tree, definition );
}

/*-------------------------------------------------------------------------*/

bool
CEffectLibrary::WriteDefinitionToJson( const CEffectDefinition& definition, CORE::CString& json )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupJsonCodec( codec ) )
        return false;

    CORE::CDataNode document( "effect", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings settings;
    if ( !definition.Serialize( document, settings ) )
        return false;

    CORE::CDynamicBuffer buffer;
    {
        CORE::CDynamicBufferAccess access( &buffer, false );
        if ( !codec->StoreDataTree( &document, &access ) )
            return false;
    }
    UInt32 size = buffer.GetDataSize();
    const char* data = static_cast< const char* >( buffer.GetConstBufferPtr() );
    while ( size > 0 && '\0' == data[ size-1 ] )
        --size;
    json = CORE::CString( data, size );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
