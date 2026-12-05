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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREJSON_H
#include "gucefASSETSTORE_CAssetStoreJson.h"
#define GUCEF_ASSETSTORE_CASSETSTOREJSON_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREJSON_H ? */

#include "gucefASSETSTORE_CCookedScriptNameIndex.h"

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

const CORE::CString CCookedScriptNameIndex::FileName = "material-names.json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCookedScriptNameIndex::SConflict::SConflict( void )
    : name()
    , otherPackId()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCookedScriptNameIndex::CCookedScriptNameIndex( void )
    : m_packOfName()
    , m_namesOfPack()
    , m_complete( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CCookedScriptNameIndex::ReadNames( const CORE::CString& vfsPath, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( vfsPath.IsNULLOrEmpty() || !vfs.FileExists( vfsPath ) )
        return true;
    CORE::CDynamicBuffer bytes;
    if ( !vfs.LoadFile( bytes, vfsPath, "rb" ) )
        return false;
    const CORE::CString text( static_cast< const char* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize() );
    CORE::CDataNode document;
    if ( !CAssetStoreJson::FromText( text, document ) )
        return false;
    const CORE::CDataNode* list = document.FindChild( "names" );
    if ( GUCEF_NULL == list )
        return true;
    CORE::CDataNode::const_iterator i = list->ConstBegin();
    while ( i != list->ConstEnd() )
    {
        const CORE::CString name = (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
        if ( !name.IsNULLOrEmpty() )
            names.push_back( name );
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CCookedScriptNameIndex::Register( const CORE::CString& packId, const CORE::CString::StringVector& names, TConflictVector& conflicts )
{GUCEF_TRACE;

    conflicts.clear();
    Unregister( packId );
    CORE::CString::StringVector& own = m_namesOfPack[ packId ];
    for ( size_t n=0; n<names.size(); ++n )
    {
        TStringMap::const_iterator holder = m_packOfName.find( names[ n ] );
        if ( m_packOfName.end() != holder && (*holder).second != packId )
        {
            SConflict conflict;
            conflict.name = names[ n ];
            conflict.otherPackId = (*holder).second;
            conflicts.push_back( conflict );
            continue;
        }
        m_packOfName[ names[ n ] ] = packId;
        own.push_back( names[ n ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CCookedScriptNameIndex::Unregister( const CORE::CString& packId )
{GUCEF_TRACE;

    TPackNamesMap::iterator i = m_namesOfPack.find( packId );
    if ( m_namesOfPack.end() == i )
        return;
    for ( size_t n=0; n<(*i).second.size(); ++n )
    {
        TStringMap::iterator holder = m_packOfName.find( (*i).second[ n ] );
        if ( m_packOfName.end() != holder && (*holder).second == packId )
            m_packOfName.erase( holder );
    }
    m_namesOfPack.erase( i );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedScriptNameIndex::FindPack( const CORE::CString& name ) const
{GUCEF_TRACE;

    TStringMap::const_iterator i = m_packOfName.find( name );
    return m_packOfName.end() != i ? (*i).second : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool CCookedScriptNameIndex::IsComplete( void ) const { return m_complete; }
void CCookedScriptNameIndex::SetComplete( bool complete ) { m_complete = complete; }
UInt32 CCookedScriptNameIndex::GetNameCount( void ) const { return (UInt32) m_packOfName.size(); }

/*-------------------------------------------------------------------------*/

void
CCookedScriptNameIndex::Clear( void )
{GUCEF_TRACE;

    m_packOfName.clear();
    m_namesOfPack.clear();
    m_complete = false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
