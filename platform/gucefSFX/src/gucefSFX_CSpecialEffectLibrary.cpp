/*
 *  gucefSFX: GUCEF module providing engine independent definitions of special effects: visual and audio effect layers, libraries and the interfaces the players use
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "gucefSFX_CSpecialEffectLibrary.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SFX {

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
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: No data store codec for \"" << DataStoreCodecType << "\" is registered" );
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

/*-------------------------------------------------------------------------*/

/** True when the path ends with the extension (with its dot), whatever the case */
bool
HasExtension( const CORE::CString& path, const CORE::CString& extension )
{GUCEF_TRACE;

    return path.Length() > extension.Length() && path.Lowercase().CutChars( path.Length() - extension.Length(), true ) == extension;
}

/*-------------------------------------------------------------------------*/

/** The paths of the files with this extension in a VFS folder */
bool
ListFiles( VFS::CVFS::TStringVector& files, const CORE::CString& vfsDir, bool recursive, const CORE::CString& extension )
{GUCEF_TRACE;

    return VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, vfsDir, recursive, true, CORE::CString( "*" ) + extension, GUCEF_UINT32MAX );
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CSpecialEffectLibrary                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpecialEffectLibrary::CSpecialEffectLibrary( void )
    : m_definitions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpecialEffectLibrary::~CSpecialEffectLibrary()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::Add( const CSpecialEffectDefinition& definition, bool* replaced )
{GUCEF_TRACE;

    if ( GUCEF_NULL != replaced )
        *replaced = false;

    CORE::CString problem;
    if ( !definition.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: Not added, invalid " << problem );
        return false;
    }
    if ( GUCEF_NULL != replaced )
        *replaced = m_definitions.find( definition.id ) != m_definitions.end();

    // the shared pointer of a const type is made from one of the plain type
    CORE::CTSharedPtr< CSpecialEffectDefinition, MT::CMutex > copy( GUCEF_NEW CSpecialEffectDefinition( definition ) );
    m_definitions[ definition.id ] = TSpecialEffectDefinitionPtr( copy );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::Remove( const CORE::CString& id )
{GUCEF_TRACE;

    TDefinitionMap::iterator i = m_definitions.find( id );
    if ( i == m_definitions.end() )
        return false;
    m_definitions.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSpecialEffectLibrary::Clear( void )
{GUCEF_TRACE;

    m_definitions.clear();
}

/*-------------------------------------------------------------------------*/

TSpecialEffectDefinitionPtr
CSpecialEffectLibrary::Find( const CORE::CString& id ) const
{GUCEF_TRACE;

    TDefinitionMap::const_iterator i = m_definitions.find( id );
    if ( i == m_definitions.end() )
        return TSpecialEffectDefinitionPtr();
    return (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::Contains( const CORE::CString& id ) const
{GUCEF_TRACE;

    return m_definitions.find( id ) != m_definitions.end();
}

/*-------------------------------------------------------------------------*/

void
CSpecialEffectLibrary::GetIds( TStringVector& ids ) const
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
CSpecialEffectLibrary::LoadFile( const CORE::CString& vfsPath, bool* replaced )
{GUCEF_TRACE;

    if ( GUCEF_NULL != replaced )
        *replaced = false;

    CORE::CDataNode tree;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, vfsPath, DataStoreCodecType ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: The file " << vfsPath << " cannot be read as " << DataStoreCodecType );
        return false;
    }
    CSpecialEffectDefinition definition;
    if ( !ReadDefinition( tree, definition ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: The file " << vfsPath << " is no valid special effect definition" );
        return false;
    }
    bool existed = false;
    if ( !Add( definition, &existed ) )
        return false;
    if ( GUCEF_NULL != replaced )
        *replaced = existed;
    if ( existed )
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "SpecialEffectLibrary: The file " << vfsPath << " replaced the special effect \"" << definition.id << "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::LoadAudioFile( const CORE::CString& vfsPath, AUDIO::CAudioFxLibrary& audio, bool* replaced )
{GUCEF_TRACE;

    if ( GUCEF_NULL != replaced )
        *replaced = false;

    CORE::CDataNode tree;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, vfsPath, DataStoreCodecType ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: The file " << vfsPath << " cannot be read as " << DataStoreCodecType );
        return false;
    }
    AUDIO::CAudioFxDefinition definition;
    if ( !AUDIO::CAudioFxLibrary::ReadDefinition( tree, definition ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: The file " << vfsPath << " is no valid audio effect definition" );
        return false;
    }
    AUDIO::CAudioFxLibrary::ResolveClips( definition, CORE::StripFilename( vfsPath ) );
    return audio.Add( definition, replaced );
}

/*-------------------------------------------------------------------------*/

UInt32
CSpecialEffectLibrary::LoadDirectory( const CORE::CString& vfsDir, bool recursive, CEffectLibrary* visual, AUDIO::CAudioFxLibrary* audio, TStringVector* failed )
{GUCEF_TRACE;

    UInt32 read = 0;

    {
        const CORE::CString extension = CORE::CString( "." ) + CSpecialEffectDefinition::FileExtension;
        VFS::CVFS::TStringVector files;
        if ( ListFiles( files, vfsDir, recursive, extension ) )
        {
            for ( size_t i=0; i<files.size(); ++i )
            {
                if ( !HasExtension( files[ i ], extension ) )
                    continue;
                if ( LoadFile( files[ i ] ) )
                    ++read;
                else if ( GUCEF_NULL != failed )
                    failed->push_back( files[ i ] );
            }
        }
    }

    if ( GUCEF_NULL != visual )
    {
        const CORE::CString extension = CORE::CString( "." ) + CEffectDefinition::FileExtension;
        VFS::CVFS::TStringVector files;
        if ( ListFiles( files, vfsDir, recursive, extension ) )
        {
            for ( size_t i=0; i<files.size(); ++i )
            {
                if ( !HasExtension( files[ i ], extension ) )
                    continue;
                if ( visual->LoadFile( files[ i ] ) )
                    ++read;
                else if ( GUCEF_NULL != failed )
                    failed->push_back( files[ i ] );
            }
        }
    }

    if ( GUCEF_NULL != audio )
    {
        const CORE::CString extension = ".gupafx";
        VFS::CVFS::TStringVector files;
        if ( ListFiles( files, vfsDir, recursive, extension ) )
        {
            for ( size_t i=0; i<files.size(); ++i )
            {
                if ( !HasExtension( files[ i ], extension ) )
                    continue;
                if ( LoadAudioFile( files[ i ], *audio ) )
                    ++read;
                else if ( GUCEF_NULL != failed )
                    failed->push_back( files[ i ] );
            }
        }
    }
    return read;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::ReadDefinition( const CORE::CDataNode& document, CSpecialEffectDefinition& definition )
{GUCEF_TRACE;

    const CORE::CDataNode* node = FindDocumentNode( document, CSpecialEffectDefinition::FormatName );
    if ( GUCEF_NULL == node )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: The data is no special effect definition, no member \"format\" with value \"" << CSpecialEffectDefinition::FormatName << "\"" );
        return false;
    }
    CSpecialEffectDefinition parsed;
    CORE::CDataNodeSerializableSettings settings;
    if ( !parsed.Deserialize( *node, settings ) )
        return false;
    definition = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::ReadDefinitionFromJson( const CORE::CString& json, CSpecialEffectDefinition& definition )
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
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: The text is not valid JSON" );
        return false;
    }
    return ReadDefinition( tree, definition );
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::WriteDefinitionToJson( const CSpecialEffectDefinition& definition, CORE::CString& json )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupJsonCodec( codec ) )
        return false;

    CORE::CDataNode document( "specialeffect", GUCEF_DATATYPE_OBJECT );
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

}; /* namespace SFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
