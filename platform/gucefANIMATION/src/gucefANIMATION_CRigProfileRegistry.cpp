/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include <algorithm>

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#include "gucefANIMATION_CAnimationJsonCodec.h"
#define GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#endif /* GUCEF_ANIMATION_CANIMATIONJSONCODEC_H ? */

#ifndef GUCEF_ANIMATION_CRIGBUILTINDATA_H
#include "gucefANIMATION_CRigBuiltInData.h"
#define GUCEF_ANIMATION_CRIGBUILTINDATA_H
#endif /* GUCEF_ANIMATION_CRIGBUILTINDATA_H ? */

#include "gucefANIMATION_CRigProfileRegistry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CRigProfileRegistry::DefaultSearchPath = "animation/rigprofiles";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
HasExtension( const CORE::CString& lowerPath, const char* extension )
{GUCEF_TRACE;

    return lowerPath.EndsWith( CORE::CString( "." ) + extension );
}

/*-------------------------------------------------------------------------*/

static bool
StoreDefinitionFile( const CORE::CString& folder, const CORE::CString& id, const char* extension, const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    const CORE::CString path = folder + "/" + id + "." + extension;
    if ( VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( path, data, 0, true ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigProfileRegistry: Failed to store \"" << path << "\"" );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigProfileRegistry::CRigProfileRegistry( bool registerBuiltIns )
    : m_lock()
    , m_profiles()
    , m_profileOrder()
    , m_aliasTables()
    , m_synonyms()
{GUCEF_TRACE;

    CORE::CTSharedPtr< CRigSynonymTable, MT::CMutex > none( GUCEF_NEW CRigSynonymTable() );
    m_synonyms = TRigSynonymTablePtr( none );

    if ( !registerBuiltIns )
        return;
    TProfileVector profiles;
    CRigBuiltInData::CreateProfiles( profiles );
    for ( size_t i=0; i<profiles.size(); ++i )
        RegisterProfile( profiles[ i ] );
    TAliasTableVector tables;
    CRigBuiltInData::CreateAliasTables( tables );
    for ( size_t i=0; i<tables.size(); ++i )
        RegisterAliasTable( tables[ i ] );
    SetSynonymTable( CRigBuiltInData::CreateSynonymTable() );
}

/*-------------------------------------------------------------------------*/

CRigProfileRegistry::~CRigProfileRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CRigProfileRegistry::RegisterProfile( const TRigProfilePtr& profile )
{GUCEF_TRACE;

    if ( profile.IsNULL() || !profile->IsFinalized() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigProfileRegistry: Only finalised profiles can be registered" );
        return false;
    }
    MT::CObjectScopeLock lock( &m_lock );
    if ( m_profiles.find( profile->id ) == m_profiles.end() )
        m_profileOrder.push_back( profile->id );
    m_profiles[ profile->id ] = profile;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProfileRegistry::RegisterAliasTable( const TRigAliasTablePtr& table, TStringVector* problems )
{GUCEF_TRACE;

    if ( table.IsNULL() )
        return false;
    TRigProfilePtr profile;
    if ( TryGetProfile( table->profileId, profile ) )
    {
        if ( !table->ValidateAgainst( *profile, problems ) )
            return false;
    }
    else
    if ( !table->Validate( problems ) )
        return false;

    MT::CObjectScopeLock lock( &m_lock );
    m_aliasTables[ table->id ] = table;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProfileRegistry::SetSynonymTable( const TRigSynonymTablePtr& table )
{GUCEF_TRACE;

    if ( table.IsNULL() )
        return false;
    MT::CObjectScopeLock lock( &m_lock );
    m_synonyms = table;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProfileRegistry::UnregisterProfile( const CORE::CString& id )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    if ( 0 == m_profiles.erase( id ) )
        return false;
    m_profileOrder.erase( std::remove( m_profileOrder.begin(), m_profileOrder.end(), id ), m_profileOrder.end() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProfileRegistry::UnregisterAliasTable( const CORE::CString& id )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    return 0 != m_aliasTables.erase( id );
}

/*-------------------------------------------------------------------------*/

bool
CRigProfileRegistry::TryGetProfile( const CORE::CString& id, TRigProfilePtr& profile ) const
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    TProfileMap::const_iterator i = m_profiles.find( id );
    if ( i == m_profiles.end() )
        return false;
    profile = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProfileRegistry::TryGetAliasTable( const CORE::CString& id, TRigAliasTablePtr& table ) const
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    TAliasTableMap::const_iterator i = m_aliasTables.find( id );
    if ( i == m_aliasTables.end() )
        return false;
    table = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

TRigSynonymTablePtr
CRigProfileRegistry::GetSynonymTable( void ) const
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    return m_synonyms;
}

/*-------------------------------------------------------------------------*/

void
CRigProfileRegistry::ObtainProfiles( TProfileVector& profiles ) const
{GUCEF_TRACE;

    profiles.clear();
    MT::CObjectScopeLock lock( &m_lock );
    for ( size_t i=0; i<m_profileOrder.size(); ++i )
    {
        TProfileMap::const_iterator found = m_profiles.find( m_profileOrder[ i ] );
        if ( found != m_profiles.end() )
            profiles.push_back( (*found).second );
    }
}

/*-------------------------------------------------------------------------*/

void
CRigProfileRegistry::ObtainProfileIds( TStringVector& ids ) const
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    ids = m_profileOrder;
}

/*-------------------------------------------------------------------------*/

void
CRigProfileRegistry::ObtainAliasTableIds( TStringVector& ids ) const
{GUCEF_TRACE;

    ids.clear();
    MT::CObjectScopeLock lock( &m_lock );
    TAliasTableMap::const_iterator i = m_aliasTables.begin();
    while ( i != m_aliasTables.end() )
    {
        ids.push_back( (*i).first );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CRigProfileRegistry::ObtainAliasTablesOfProfile( const CRigProfile& profile, TAliasTableVector& tables ) const
{GUCEF_TRACE;

    tables.clear();
    GUCEF::set< CORE::CString > taken;
    MT::CObjectScopeLock lock( &m_lock );
    for ( size_t i=0; i<profile.aliasTableIds.size(); ++i )
    {
        TAliasTableMap::const_iterator found = m_aliasTables.find( profile.aliasTableIds[ i ] );
        if ( found != m_aliasTables.end() && (*found).second->profileId == profile.id && taken.insert( (*found).first ).second )
            tables.push_back( (*found).second );
    }
    TAliasTableMap::const_iterator i = m_aliasTables.begin();
    while ( i != m_aliasTables.end() )
    {
        if ( (*i).second->profileId == profile.id && taken.insert( (*i).first ).second )
            tables.push_back( (*i).second );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CRigProfileRegistry::LoadFile( const CORE::CString& path, TStringVector& problems )
{GUCEF_TRACE;

    CORE::CDynamicBuffer data;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( data, path ) || 0 == data.GetDataSize() )
    {
        problems.push_back( path + ": cannot be read" );
        return false;
    }
    CORE::CDynamicBufferAccess access( data );
    const CORE::CString lowerPath = path.Lowercase();
    CAnimationJsonCodec codec;
    if ( HasExtension( lowerPath, CAnimationJsonCodec::RigProfileFileExtension ) )
    {
        CORE::CTSharedPtr< CRigProfile, MT::CMutex > profile( GUCEF_NEW CRigProfile() );
        if ( codec.ReadRigProfile( access, *profile.GetPointerAlways() ) && RegisterProfile( TRigProfilePtr( profile ) ) )
            return true;
        problems.push_back( path + ": not a valid rig profile" );
    }
    else
    if ( HasExtension( lowerPath, CAnimationJsonCodec::RigAliasFileExtension ) )
    {
        CORE::CTSharedPtr< CRigAliasTable, MT::CMutex > table( GUCEF_NEW CRigAliasTable() );
        if ( codec.ReadRigAliasTable( access, *table.GetPointerAlways() ) && RegisterAliasTable( TRigAliasTablePtr( table ) ) )
            return true;
        problems.push_back( path + ": not a valid alias table" );
    }
    else
    {
        CORE::CTSharedPtr< CRigSynonymTable, MT::CMutex > table( GUCEF_NEW CRigSynonymTable() );
        if ( codec.ReadRigSynonymTable( access, *table.GetPointerAlways() ) && SetSynonymTable( TRigSynonymTablePtr( table ) ) )
            return true;
        problems.push_back( path + ": not a valid synonym table" );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CRigProfileRegistry::LoadFromVfsPath( const CORE::CString& path, TStringVector* problems, UInt32* loaded )
{GUCEF_TRACE;

    TStringVector found;
    UInt32 count = 0;
    VFS::CVFS::TStringVector files;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.DirExists( path ) || !vfs.GetFileList( files, path, true, true, CORE::CString::Empty ) )
        found.push_back( path + ": the folder cannot be listed" );
    std::sort( files.begin(), files.end() );

    // profiles first, so the alias tables are checked against the profiles of the same folder
    const char* const extensions[ 3 ] = { CAnimationJsonCodec::RigProfileFileExtension, CAnimationJsonCodec::RigAliasFileExtension,
                                          CAnimationJsonCodec::RigSynonymFileExtension };
    for ( UInt32 e=0; e<3; ++e )
    {
        for ( size_t i=0; i<files.size(); ++i )
        {
            if ( HasExtension( files[ i ].Lowercase(), extensions[ e ] ) && LoadFile( files[ i ], found ) )
                ++count;
        }
    }

    for ( size_t i=0; i<found.size(); ++i )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigProfileRegistry: " << found[ i ] );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "RigProfileRegistry: Loaded " << count << " rig definitions from \"" << path << "\"" );
    if ( GUCEF_NULL != problems )
        problems->insert( problems->end(), found.begin(), found.end() );
    if ( GUCEF_NULL != loaded )
        *loaded = count;
    return found.empty();
}

/*-------------------------------------------------------------------------*/

bool
CRigProfileRegistry::SaveToVfsPath( const CORE::CString& path ) const
{GUCEF_TRACE;

    CAnimationJsonCodec codec;
    bool success = true;

    TProfileVector profiles;
    ObtainProfiles( profiles );
    for ( size_t i=0; i<profiles.size(); ++i )
    {
        CORE::CDynamicBuffer data;
        {
            CORE::CDynamicBufferAccess access( &data, false );
            success = codec.WriteRigProfile( *profiles[ i ], access ) && success;
        }
        success = StoreDefinitionFile( path, profiles[ i ]->id, CAnimationJsonCodec::RigProfileFileExtension, data ) && success;
    }

    TStringVector ids;
    ObtainAliasTableIds( ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        TRigAliasTablePtr table;
        if ( !TryGetAliasTable( ids[ i ], table ) )
            continue;
        CORE::CDynamicBuffer data;
        {
            CORE::CDynamicBufferAccess access( &data, false );
            success = codec.WriteRigAliasTable( *table, access ) && success;
        }
        success = StoreDefinitionFile( path, table->id, CAnimationJsonCodec::RigAliasFileExtension, data ) && success;
    }

    const TRigSynonymTablePtr synonyms = GetSynonymTable();
    if ( !synonyms->id.IsNULLOrEmpty() )
    {
        CORE::CDynamicBuffer data;
        {
            CORE::CDynamicBufferAccess access( &data, false );
            success = codec.WriteRigSynonymTable( *synonyms, access ) && success;
        }
        success = StoreDefinitionFile( path, synonyms->id, CAnimationJsonCodec::RigSynonymFileExtension, data ) && success;
    }
    return success;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
