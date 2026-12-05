/*
 *  gucefVFS: GUCEF module implementing a Virtual File System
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

#include <utility>
#include <algorithm>
#include <string.h>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFSTHREADPOLICY_H
#include "gucefVFS_CVfsThreadPolicy.h"
#define GUCEF_VFS_CVFSTHREADPOLICY_H
#endif /* GUCEF_VFS_CVFSTHREADPOLICY_H ? */

#ifndef GUCEF_VFS_CVFSTHREADPOLICYREGISTRY_H
#include "gucefVFS_CVfsThreadPolicyRegistry.h"
#define GUCEF_VFS_CVFSTHREADPOLICYREGISTRY_H
#endif /* GUCEF_VFS_CVFSTHREADPOLICYREGISTRY_H ? */

#include "gucefVFS_CVfsSubArchiveHost.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CVfsSubArchiveHost::DefaultMaxOpenSubArchives = 64;
const UInt32 CVfsSubArchiveHost::DefaultMaxOpenSubArchivesPerOwner = 16;
const UInt32 CVfsSubArchiveHost::DefaultSubArchiveIdleSeconds = 600;
const UInt32 CVfsSubArchiveHost::DefaultSubArchiveRecheckMs = 250;
const UInt32 CVfsSubArchiveHost::MaxRevisionBytes = 128;
const UInt32 CVfsSubArchiveHost::MaxRememberedFailures = 256;
const CORE::CString CVfsSubArchiveHost::MountNamePrefix = "subarchive:";

/** How long a call waits for the call that is changing the same pack, in milliseconds */
static const UInt32 GateWaitInMs = 120000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CVfsSubArchiveHost::CHolder::CHolder( void )
    : found( false )
    , archiveName()
    , mountPath()
    , remainder()
    , nativePath()
    , remote( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVfsSubArchiveHost::CPack::CPack( const CORE::CString& path )
    : gate()
    , filePath( path )
    , folderPath( path + "/" )
    , mountName( MakeMountName( path ) )
    , archiveType()
    , holderName()
    , revision()
    , owners()
    , demandOwners()
    , use()
    , closing( false )
    , lastUsedMs( 0 )
    , lastCheckedMs( 0 )
    , rechecking( false )
    , remountQueued( false )
    , mounted( false )
    , external( false )
    , opening( false )
    , users( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVfsSubArchiveHost::CVfsSubArchiveHost( CVFS& vfs )
    : CORE::CObservingNotifier()
    , m_vfs( &vfs )
    , m_lock()
    , m_packs()
    , m_failures()
    , m_changeSerial( 0 )
    , m_onDemand( true )
    , m_resourceTypes()
    , m_recheckThreads()
    , m_timerLock()
    , m_timer( GUCEF_NULL )
    , m_enabled( true )
    , m_maxOpen( DefaultMaxOpenSubArchives )
    , m_maxOpenPerOwner( DefaultMaxOpenSubArchivesPerOwner )
    , m_idleSeconds( DefaultSubArchiveIdleSeconds )
    , m_recheckMs( DefaultSubArchiveRecheckMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVfsSubArchiveHost::~CVfsSubArchiveHost()
{GUCEF_TRACE;

    UnmountAll();

    MT::CScopeMutex lock( m_timerLock );
    if ( GUCEF_NULL != m_timer )
    {
        m_timer->SetEnabled( false );
        UnsubscribeFrom( m_timer );
        GUCEF_DELETE m_timer;
        m_timer = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CVfsSubArchiveHost::MakeMountName( const CORE::CString& filePath )
{GUCEF_TRACE;

    return MountNamePrefix + filePath;
}

/*-------------------------------------------------------------------------*/

UInt64
CVfsSubArchiveHost::NowMs( void )
{GUCEF_TRACE;

    return MT::PrecisionTickCount() * 1000 / MT::PrecisionTimerResolution();
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::SetEnabled( bool enabled )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_enabled = enabled;
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::IsEnabled( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_enabled;
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::SetOnDemandEnabled( bool enabled )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_onDemand = enabled;
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::IsOnDemandEnabled( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_onDemand && m_enabled;
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::SetMaxOpenSubArchives( UInt32 maxOpen )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_maxOpen = maxOpen;
}

/*-------------------------------------------------------------------------*/

UInt32
CVfsSubArchiveHost::GetMaxOpenSubArchives( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_maxOpen;
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::SetMaxOpenSubArchivesPerOwner( UInt32 maxOpen )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_maxOpenPerOwner = maxOpen;
}

/*-------------------------------------------------------------------------*/

UInt32
CVfsSubArchiveHost::GetMaxOpenSubArchivesPerOwner( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_maxOpenPerOwner;
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::SetSubArchiveIdleSeconds( UInt32 seconds )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_idleSeconds = seconds;
    }
    UpdateTimer();
}

/*-------------------------------------------------------------------------*/

UInt32
CVfsSubArchiveHost::GetSubArchiveIdleSeconds( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_idleSeconds;
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::SetSubArchiveRecheckMs( UInt32 milliseconds )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_recheckMs = milliseconds;
}

/*-------------------------------------------------------------------------*/

UInt32
CVfsSubArchiveHost::GetSubArchiveRecheckMs( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_recheckMs;
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::LoadConfig( const CORE::CDataNode& vfsNode )
{GUCEF_TRACE;

    const CORE::CDataNode* node = vfsNode.FindChild( "SubArchives", false );
    if ( GUCEF_NULL == node )
        return true;

    SetEnabled( node->GetAttributeValueOrChildValueByName( "enabled" ).AsBool( IsEnabled(), true ) );
    bool onDemand = true;
    {
        MT::CScopeMutex lock( m_lock );
        onDemand = m_onDemand;
    }
    SetOnDemandEnabled( node->GetAttributeValueOrChildValueByName( "onDemandSubArchives" ).AsBool( onDemand, true ) );
    SetMaxOpenSubArchives( node->GetAttributeValueOrChildValueByName( "maxOpenSubArchives" ).AsUInt32( GetMaxOpenSubArchives(), true ) );
    SetMaxOpenSubArchivesPerOwner( node->GetAttributeValueOrChildValueByName( "maxOpenSubArchivesPerOwner" ).AsUInt32( GetMaxOpenSubArchivesPerOwner(), true ) );
    SetSubArchiveIdleSeconds( node->GetAttributeValueOrChildValueByName( "subArchiveIdleSeconds" ).AsUInt32( GetSubArchiveIdleSeconds(), true ) );
    SetSubArchiveRecheckMs( node->GetAttributeValueOrChildValueByName( "subArchiveRecheckMs" ).AsUInt32( GetSubArchiveRecheckMs(), true ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::SaveConfig( CORE::CDataNode& vfsNode ) const
{GUCEF_TRACE;

    while ( vfsNode.DelChild( "SubArchives" ) ) {}

    CORE::CDataNode* node = vfsNode.AddChild( "SubArchives" );
    if ( GUCEF_NULL == node )
        return false;

    bool totalSuccess = true;
    totalSuccess = node->SetAttribute( "enabled", IsEnabled() ) && totalSuccess;
    bool onDemand = true;
    {
        MT::CScopeMutex lock( m_lock );
        onDemand = m_onDemand;
    }
    totalSuccess = node->SetAttribute( "onDemandSubArchives", onDemand ) && totalSuccess;
    totalSuccess = node->SetAttribute( "maxOpenSubArchives", GetMaxOpenSubArchives() ) && totalSuccess;
    totalSuccess = node->SetAttribute( "maxOpenSubArchivesPerOwner", GetMaxOpenSubArchivesPerOwner() ) && totalSuccess;
    totalSuccess = node->SetAttribute( "subArchiveIdleSeconds", GetSubArchiveIdleSeconds() ) && totalSuccess;
    totalSuccess = node->SetAttribute( "subArchiveRecheckMs", GetSubArchiveRecheckMs() ) && totalSuccess;
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

CVfsSubArchiveHost::TPackPtr
CVfsSubArchiveHost::AcquirePack( const CORE::CString& filePath, bool createWhenMissing ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );

    TPackMap::iterator i = m_packs.find( filePath );
    if ( i != m_packs.end() )
    {
        ++(*i).second->users;
        return (*i).second;
    }
    if ( !createWhenMissing )
        return TPackPtr();

    TPackPtr pack( GUCEF_NEW CPack( filePath ) );
    pack->users = 1;
    m_packs[ filePath ] = pack;
    return pack;
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::ReleasePack( TPackPtr pack ) const
{GUCEF_TRACE;

    if ( pack.IsNULL() )
        return;

    MT::CScopeMutex lock( m_lock );

    if ( pack->users > 0 )
        --pack->users;
    if ( 0 == pack->users && !pack->mounted && !pack->opening )
        m_packs.erase( pack->filePath );
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::IsStillMounted( TPackPtr pack ) const
{GUCEF_TRACE;

    bool mounted = false;
    bool external = false;
    CORE::CString mountName;
    {
        MT::CScopeMutex lock( m_lock );
        mounted = pack->mounted;
        external = pack->external;
        mountName = pack->mountName;
    }
    if ( !mounted )
        return false;

    const bool present = external ? m_vfs->IsMountedArchive( pack->filePath ) : !m_vfs->GetMountedArchive( mountName ).IsNULL();
    if ( !present )
    {
        // unmounted behind our back: by name, or because the archive that holds it went
        MT::CScopeMutex lock( m_lock );
        pack->mounted = false;
        pack->external = false;
        pack->owners.clear();
        pack->demandOwners.clear();
        m_changeSerial.FetchAdd( 1 );
    }
    return present;
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::UnmountPack( TPackPtr pack )
{GUCEF_TRACE;

    bool owned = false;
    CORE::CString mountName;
    {
        MT::CScopeMutex lock( m_lock );
        owned = pack->mounted && !pack->external;
        mountName = pack->mountName;
        pack->closing = true;
    }

    if ( owned )
    {
        // the packs that were opened from inside this one go first, through the VFS
        m_vfs->UnmountArchiveByName( mountName );
        if ( !m_vfs->GetMountedArchive( mountName ).IsNULL() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "VfsSubArchiveHost: The archive \"" << mountName << "\" did not unmount, it stays open" );
            MT::CScopeMutex lock( m_lock );
            pack->closing = false;
            return false;
        }
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "VfsSubArchiveHost: Closed \"" << pack->folderPath << "\"" );
    }

    {
        MT::CScopeMutex lock( m_lock );
        pack->mounted = false;
        pack->external = false;
        pack->owners.clear();
        pack->demandOwners.clear();
        pack->closing = false;
    }
    m_changeSerial.FetchAdd( 1 );
    UpdateTimer();
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CVfsSubArchiveHost::ComposeRevision( const CORE::CString& packRevision, UInt64 size, bool hasSize, UInt64 modifiedMs, bool hasModified )
{GUCEF_TRACE;

    const CORE::CString own = ( hasSize ? CORE::UInt64ToString( size ) : CORE::CString( "?" ) ) + ":" +
                              ( hasModified ? CORE::UInt64ToString( modifiedMs ) : CORE::CString( "?" ) );
    const CORE::CString composed = packRevision.IsNULLOrEmpty() ? own : packRevision + "/" + own;
    const UInt32 bytes = composed.ByteSize() - 1;
    if ( bytes <= MaxRevisionBytes )
        return composed;

    // a pack inside a pack inside a pack: the revision does not grow with the depth, it is a hash of what it would have been
    CORE::CSha256 sha;
    sha.Update( composed.C_String(), bytes );
    UInt8 digest[ CORE::CSha256::DigestSize ];
    sha.Final( digest );
    return "h:" + CORE::Base16Encode( digest, 16 ).Lowercase();
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::GetFileRevision( const CORE::CString& filePath, CORE::CString& revision ) const
{GUCEF_TRACE;

    CORE::CResourceMetaData metaData;
    if ( !m_vfs->GetFileMetaDataAsMounted( filePath, metaData ) )
        return false;

    // a file inside an open pack: the revision of the pack is part of it
    revision = ComposeRevision( metaData.hasVersion ? metaData.version : CORE::CString::Empty                                                        ,
                                metaData.resourceSizeInBytes, metaData.hasResourceSizeInBytes                                                        ,
                                metaData.hasModifiedDateTime ? metaData.modifiedDateTime.ToUnixEpochBasedTicksInMillisecs() : 0, metaData.hasModifiedDateTime );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::GetPackRevisionByMountName( const CORE::CString& mountName, CORE::CString& revision ) const
{GUCEF_TRACE;

    if ( !mountName.StartsWith( MountNamePrefix ) )
        return false;

    TPackPtr pack = AcquirePack( mountName.CutChars( MountNamePrefix.Length(), true ), false );
    if ( pack.IsNULL() )
        return false;

    bool found = false;
    {
        MT::CScopeMutex lock( m_lock );
        if ( pack->mounted && !pack->external && pack->mountName == mountName )
        {
            revision = pack->revision;
            found = true;
        }
    }
    ReleasePack( pack );
    return found;
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::HasPacks( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return !m_packs.empty();
}

/*-------------------------------------------------------------------------*/

static bool
IsOuterFirst( const CORE::CString& a, const CORE::CString& b )
{
    return a.Length() < b.Length();
}

void
CVfsSubArchiveHost::RecheckPacksOfPath( const CORE::CString& conformedPath )
{GUCEF_TRACE;

    // the calls that a recheck makes itself (the revision of the file of a pack) do not recheck: the packs around it come first in the list below
    const TThreadId thisThread = MT::GetCurrentThreadID();
    GUCEF::vector< TPackPtr > due;
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_packs.empty() || std::find( m_recheckThreads.begin(), m_recheckThreads.end(), thisThread ) != m_recheckThreads.end() )
            return;

        const UInt64 now = NowMs();
        TPackMap::iterator i = m_packs.begin();
        while ( i != m_packs.end() )
        {
            TPackPtr& pack = (*i).second;
            if ( pack->mounted && !pack->external && !pack->opening && !pack->closing && conformedPath.StartsWith( pack->folderPath ) )
            {
                pack->lastUsedMs = now;
                if ( !pack->rechecking && ( 0 == m_recheckMs || now >= pack->lastCheckedMs + m_recheckMs ) &&
                     !( pack->remountQueued && CVfsGlobal::Instance()->GetThreadPolicyRegistry().GetCurrent().NeverWaits() ) )
                {
                    ++pack->users;
                    due.push_back( pack );
                }
            }
            ++i;
        }
    }

    // the pack around another one first: when that one is mounted again, the packs inside it are opened again by it
    for ( size_t outer=0; outer<due.size(); ++outer )
        for ( size_t inner=outer+1; inner<due.size(); ++inner )
            if ( IsOuterFirst( due[ inner ]->folderPath, due[ outer ]->folderPath ) )
            {
                TPackPtr swap = due[ outer ];
                due[ outer ] = due[ inner ];
                due[ inner ] = swap;
            }

    if ( due.empty() )
        return;

    {
        MT::CScopeMutex lock( m_lock );
        m_recheckThreads.push_back( thisThread );
    }
    try
    {
        for ( size_t d=0; d<due.size(); ++d )
        {
            RecheckPack( due[ d ] );
            ReleasePack( due[ d ] );
        }
    }
    catch ( ... )
    {
        MT::CScopeMutex lock( m_lock );
        m_recheckThreads.erase( std::find( m_recheckThreads.begin(), m_recheckThreads.end(), thisThread ) );
        throw;
    }
    {
        MT::CScopeMutex lock( m_lock );
        m_recheckThreads.erase( std::find( m_recheckThreads.begin(), m_recheckThreads.end(), thisThread ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::RecheckPack( TPackPtr pack )
{GUCEF_TRACE;

    static const char* const recheckOwner = "~recheck";

    CORE::CString filePath;
    CORE::CString mountedRevision;
    {
        MT::CScopeMutex lock( m_lock );
        if ( !pack->mounted || pack->external || pack->opening || pack->rechecking )
            return;
        pack->rechecking = true;
        pack->lastCheckedMs = NowMs();
        filePath = pack->filePath;
        mountedRevision = pack->revision;
    }

    // the file as it is now, with the revision of the packs around it
    CORE::CString currentRevision;
    const bool exists = GetFileRevision( filePath, currentRevision );
    if ( exists && currentRevision == mountedRevision )
    {
        MT::CScopeMutex lock( m_lock );
        pack->rechecking = false;
        return;
    }

    // a thread that must not wait mounts nothing: the pack stays as it was until a pool task has mounted it again
    const CVfsThreadPolicy policy = CVfsGlobal::Instance()->GetThreadPolicyRegistry().GetCurrent();
    if ( policy.NeverWaits() )
    {
        const bool fetch = MISSACTION_FAIL_AND_FETCH == policy.missAction;
        {
            MT::CScopeMutex lock( m_lock );
            pack->rechecking = false;
            if ( fetch )
                pack->remountQueued = true;
            else
                pack->lastCheckedMs = 0;        // the next call that may wait looks again at once
        }
        if ( fetch && !m_vfs->QueueSubArchiveRemount( filePath ) )
        {
            MT::CScopeMutex lock( m_lock );
            pack->remountQueued = false;
        }
        return;
    }

    // the pack and the packs that are open inside it: what they were leased to
    typedef GUCEF::vector< std::pair< CORE::CString, CORE::CString::StringSet > > TLeaseList;
    TLeaseList leases;
    {
        MT::CScopeMutex lock( m_lock );
        TPackMap::iterator i = m_packs.begin();
        while ( i != m_packs.end() )
        {
            TPackPtr& other = (*i).second;
            if ( other->mounted && !other->external && other->folderPath.StartsWith( pack->folderPath ) )
                leases.push_back( std::make_pair( other->filePath, other->owners ) );
            ++i;
        }
    }
    for ( size_t a=0; a<leases.size(); ++a )
        for ( size_t b=a+1; b<leases.size(); ++b )
            if ( leases[ b ].first.Length() < leases[ a ].first.Length() )
                std::swap( leases[ a ], leases[ b ] );

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "VfsSubArchiveHost: The file of \"" << pack->folderPath << "\" " << ( exists ? "changed" : "is gone" ) << " while the pack was open, the pack is mounted again" );

    // an open of each lease does it: the first one finds the pack of the old revision and replaces it, the others add their lease
    for ( size_t l=0; l<leases.size(); ++l )
    {
        const bool idle = leases[ l ].second.empty();
        CORE::CString::StringSet owners = leases[ l ].second;
        if ( idle )
            owners.insert( recheckOwner );

        bool opened = true;
        CORE::CString::StringSet::const_iterator o = owners.begin();
        while ( opened && o != owners.end() )
        {
            CORE::CString folder;
            opened = m_vfs->OpenSubArchive( leases[ l ].first, (*o), CORE::CString::Empty, folder ).IsSuccess();
            ++o;
        }
        if ( idle && opened )
            m_vfs->CloseSubArchive( leases[ l ].first, recheckOwner );
    }

    MT::CScopeMutex lock( m_lock );
    pack->rechecking = false;
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::RemountIfChanged( const CORE::CString& filePath )
{GUCEF_TRACE;

    TPackPtr pack = AcquirePack( filePath, false );
    if ( pack.IsNULL() )
        return;

    CORE::CString folderPath;
    {
        MT::CScopeMutex lock( m_lock );
        pack->remountQueued = false;
        pack->lastCheckedMs = 0;
        folderPath = pack->folderPath;
    }
    ReleasePack( pack );
    RecheckPacksOfPath( folderPath );
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::IsOpenAndCurrent( const CORE::CString& filePath ) const
{GUCEF_TRACE;

    TPackPtr pack = AcquirePack( filePath, false );
    if ( !pack.IsNULL() )
    {
        const bool open = IsStillMounted( pack );
        bool external = false;
        CORE::CString revision;
        {
            MT::CScopeMutex lock( m_lock );
            external = pack->external;
            revision = pack->revision;
        }
        ReleasePack( pack );
        if ( open )
        {
            CORE::CString currentRevision;
            return external || ( GetFileRevision( filePath, currentRevision ) && currentRevision == revision );
        }
    }

    // a mount of somebody else at the folder path of the file: an open takes a lease on that, it mounts nothing
    return m_vfs->IsMountedArchive( filePath );
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::GetOpenRevision( const CORE::CString& filePath, CORE::CString& revision ) const
{GUCEF_TRACE;

    TPackPtr pack = AcquirePack( filePath, false );
    if ( pack.IsNULL() )
        return false;

    bool found = false;
    {
        MT::CScopeMutex lock( m_lock );
        if ( pack->mounted && !pack->external )
        {
            revision = pack->revision;
            found = true;
        }
    }
    ReleasePack( pack );
    return found;
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::IsOpen( const CORE::CString& filePath ) const
{GUCEF_TRACE;

    TPackPtr pack = AcquirePack( filePath, false );
    if ( !pack.IsNULL() )
    {
        const bool open = IsStillMounted( pack );
        ReleasePack( pack );
        if ( open )
            return true;
    }

    // a mount of somebody else at the folder path of the file counts as open
    return m_vfs->IsMountedArchive( filePath );
}

/*-------------------------------------------------------------------------*/

UInt32
CVfsSubArchiveHost::GetLeaseCount( const CORE::CString& filePath, const CORE::CString& leaseOwner ) const
{GUCEF_TRACE;

    TPackPtr pack = AcquirePack( filePath, false );
    if ( pack.IsNULL() )
        return 0;

    UInt32 count = 0;
    {
        MT::CScopeMutex lock( m_lock );
        if ( leaseOwner.IsNULLOrEmpty() )
            count = (UInt32) pack->owners.size();
        else
            count = pack->owners.find( leaseOwner ) != pack->owners.end() ? 1 : 0;
    }
    ReleasePack( pack );
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CVfsSubArchiveHost::GetOpenCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );

    UInt32 count = 0;
    TPackMap::iterator i = m_packs.begin();
    while ( i != m_packs.end() )
    {
        TPackPtr& pack = (*i).second;
        if ( pack->mounted && !pack->external )
            ++count;
        ++i;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::TypeLoadsFromResource( const CORE::CString& archiveType ) const
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        TTypeFlagMap::const_iterator i = m_resourceTypes.find( archiveType );
        if ( i != m_resourceTypes.end() )
            return (*i).second;
    }

    // the archive is made without the lock of this host held: making one may take other locks
    bool loads = false;
    CVFS::TArchivePtr archive = m_vfs->CreateArchive( archiveType );
    if ( !archive.IsNULL() )
        loads = archive->CanLoadFromResource();

    MT::CScopeMutex lock( m_lock );
    m_resourceTypes[ archiveType ] = loads;
    return loads;
}

/*-------------------------------------------------------------------------*/

CVfsCallResult
CVfsSubArchiveHost::GetState( const CORE::CString& filePath, const CHolder& holder, CORE::TSubArchiveState& state ) const
{GUCEF_TRACE;

    state = CORE::SUBARCHIVESTATE_UNKNOWN;
    if ( !IsEnabled() )
        return CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_SUPPORTED, "opening archives as folders is switched off" );

    if ( !holder.found )
    {
        if ( m_vfs->DirExistsAsMounted( filePath ) )
            return CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_A_FILE, "\"" + filePath + "\" is a directory" );
        return CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_FOUND, "\"" + filePath + "\" is not there" );
    }

    if ( IsOpen( filePath ) )
    {
        state = CORE::SUBARCHIVESTATE_OPEN;
        return CVfsCallResult();
    }

    CORE::CString archiveType;
    if ( !m_vfs->TryGetArchiveTypeForFile( filePath, archiveType ) )
    {
        state = CORE::SUBARCHIVESTATE_NOT_ARCHIVE;
        return CVfsCallResult();
    }

    // a file of the native file system is read by path, a file inside another archive needs a type that loads from a resource
    if ( !holder.nativePath.IsNULLOrEmpty() || TypeLoadsFromResource( archiveType ) )
        state = CORE::SUBARCHIVESTATE_CAN_OPEN;
    else
        state = CORE::SUBARCHIVESTATE_NOT_ARCHIVE;
    return CVfsCallResult();
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::IsHeldLocked( const CPack& pack ) const
{GUCEF_TRACE;

    if ( !pack.owners.empty() || ( !pack.use.IsNULL() && pack.use->IsHeld() ) )
        return true;

    // a pack with a pack open inside it stays: closing it would take the one inside with it
    TPackMap::const_iterator i = m_packs.begin();
    while ( i != m_packs.end() )
    {
        const CPack* other = (*i).second.GetPointerAlways();
        if ( other != &pack && ( ( other->mounted && !other->external ) || other->opening ) && other->filePath.StartsWith( pack.folderPath ) )
            return true;
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt64
CVfsSubArchiveHost::IdleSinceLocked( const CPack& pack ) const
{GUCEF_TRACE;

    const UInt64 released = pack.use.IsNULL() ? 0 : pack.use->GetLastReleaseMs();
    return released > pack.lastUsedMs ? released : pack.lastUsedMs;
}

/*-------------------------------------------------------------------------*/

UInt32
CVfsSubArchiveHost::CountOfOwnerLocked( const CORE::CString& owner, const CPack* except ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    TPackMap::const_iterator i = m_packs.begin();
    while ( i != m_packs.end() )
    {
        const CPack* other = (*i).second.GetPointerAlways();
        if ( other != except && other->mounted && ( other->owners.find( owner ) != other->owners.end() || other->demandOwners.find( owner ) != other->demandOwners.end() ) )
            ++count;
        ++i;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::GiveUpOneOfOwner( TPackPtr except, const CORE::CString& owner )
{GUCEF_TRACE;

    CORE::CString::StringSet skip;
    while ( true )
    {
        TPackPtr victim;
        {
            MT::CScopeMutex lock( m_lock );
            TPackMap::iterator i = m_packs.begin();
            while ( i != m_packs.end() )
            {
                TPackPtr& pack = (*i).second;
                if ( pack.GetPointerAlways() != except.GetPointerAlways() && pack->mounted && !pack->opening && !pack->closing &&
                     pack->demandOwners.find( owner ) != pack->demandOwners.end() && pack->owners.find( owner ) == pack->owners.end() &&
                     ( pack->use.IsNULL() || !pack->use->IsHeld() ) && skip.find( pack->filePath ) == skip.end() )
                {
                    // one with a pack of the same party open inside it cannot go before that one
                    bool outer = false;
                    TPackMap::iterator n = m_packs.begin();
                    while ( n != m_packs.end() && !outer )
                    {
                        const CPack* inner = (*n).second.GetPointerAlways();
                        outer = inner != pack.GetPointerAlways() && ( inner->mounted || inner->opening ) && inner->filePath.StartsWith( pack->folderPath );
                        ++n;
                    }
                    if ( !outer && ( victim.IsNULL() || IdleSinceLocked( *pack.GetPointerAlways() ) < IdleSinceLocked( *victim.GetPointerAlways() ) ) )
                        victim = pack;
                }
                ++i;
            }
            if ( victim.IsNULL() )
                return false;
            ++victim->users;
        }

        bool givenUp = false;
        {
            MT::TLockStatus status = MT::LOCKSTATUS_UNDEFINED;
            MT::CScopeMutex gateLock( victim->gate, 0, status );
            if ( gateLock.IsLocked() )
            {
                bool close = false;
                {
                    MT::CScopeMutex lock( m_lock );
                    if ( victim->mounted && 0 != victim->demandOwners.erase( owner ) )
                    {
                        givenUp = true;
                        close = victim->demandOwners.empty() && !victim->external && !IsHeldLocked( *victim.GetPointerAlways() );
                        if ( close )
                            victim->closing = true;
                    }
                }
                if ( close )
                {
                    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "VfsSubArchiveHost: Closing \"" << victim->folderPath << "\", \"" << owner << "\" has as many archives open as it may" );
                    UnmountPack( victim );
                }
            }
        }
        if ( !givenUp )
            skip.insert( victim->filePath );
        ReleasePack( victim );
        if ( givenUp )
            return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::MakeOwnerRoom( TPackPtr pack, const CORE::CString& owner, CVfsCallResult& failure )
{GUCEF_TRACE;

    if ( owner.IsNULLOrEmpty() )
        return true;

    while ( true )
    {
        UInt32 ofOwner = 0;
        {
            MT::CScopeMutex lock( m_lock );
            if ( pack->mounted && ( pack->owners.find( owner ) != pack->owners.end() || pack->demandOwners.find( owner ) != pack->demandOwners.end() ) )
                return true;        // it counts already
            ofOwner = CountOfOwnerLocked( owner, pack.GetPointerAlways() );
            if ( 0 == m_maxOpenPerOwner || ofOwner < m_maxOpenPerOwner )
                return true;
        }
        if ( !GiveUpOneOfOwner( pack, owner ) )
        {
            failure = CVfsCallResult( CORE::FILESYSTEMACCESS_ARCHIVE_LIMIT_REACHED, "the owner \"" + owner + "\" holds " + CORE::ToString( ofOwner ) + " archives open, the most it may" );
            return false;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::CountFor( TPackPtr pack, const CORE::CString& onBehalfOf, CVfsCallResult& failure )
{GUCEF_TRACE;

    if ( onBehalfOf.IsNULLOrEmpty() )
        return true;
    if ( !MakeOwnerRoom( pack, onBehalfOf, failure ) )
        return false;

    MT::CScopeMutex lock( m_lock );
    if ( pack->mounted && !pack->external )
        pack->demandOwners.insert( onBehalfOf );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::TryReserve( TPackPtr pack, const CORE::CString& owner, bool& noRoom, bool& ownerFull )
{GUCEF_TRACE;

    noRoom = false;
    ownerFull = false;

    MT::CScopeMutex lock( m_lock );

    UInt32 total = 0;
    TPackMap::iterator i = m_packs.begin();
    while ( i != m_packs.end() )
    {
        TPackPtr& other = (*i).second;
        if ( other.GetPointerAlways() != pack.GetPointerAlways() && ( ( other->mounted && !other->external ) || other->opening ) )
            ++total;
        ++i;
    }

    if ( !owner.IsNULLOrEmpty() && m_maxOpenPerOwner > 0 && CountOfOwnerLocked( owner, pack.GetPointerAlways() ) >= m_maxOpenPerOwner )
    {
        ownerFull = true;
        return false;
    }
    if ( m_maxOpen > 0 && total >= m_maxOpen )
    {
        noRoom = true;
        return false;
    }

    pack->opening = true;
    pack->use = CVfsSubArchiveUsePtr( GUCEF_NEW CVfsSubArchiveUse() );
    return true;
}

/*-------------------------------------------------------------------------*/

CVfsSubArchiveHost::TPackPtr
CVfsSubArchiveHost::FindEvictionCandidate( TPackPtr except, const CORE::CString::StringSet& skip ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );

    TPackPtr best;
    TPackMap::iterator i = m_packs.begin();
    while ( i != m_packs.end() )
    {
        TPackPtr& pack = (*i).second;
        if ( pack.GetPointerAlways() != except.GetPointerAlways() && pack->mounted && !pack->external && !pack->opening && !pack->closing &&
             !IsHeldLocked( *pack.GetPointerAlways() ) && skip.find( pack->filePath ) == skip.end() )
        {
            if ( best.IsNULL() || IdleSinceLocked( *pack.GetPointerAlways() ) < IdleSinceLocked( *best.GetPointerAlways() ) )
                best = pack;
        }
        ++i;
    }

    if ( !best.IsNULL() )
        ++best->users;
    return best;
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::MakeRoom( TPackPtr pack, const CORE::CString& owner, CVfsCallResult& failure )
{GUCEF_TRACE;

    CORE::CString::StringSet skip;
    while ( true )
    {
        bool noRoom = false;
        bool ownerFull = false;
        if ( TryReserve( pack, owner, noRoom, ownerFull ) )
            return true;
        if ( ownerFull )
        {
            if ( !MakeOwnerRoom( pack, owner, failure ) )
                return false;
            continue;
        }

        // the least recently used pack that nobody holds goes
        TPackPtr victim = FindEvictionCandidate( pack, skip );
        if ( victim.IsNULL() )
        {
            failure = CVfsCallResult( CORE::FILESYSTEMACCESS_ARCHIVE_LIMIT_REACHED, "the limit of " + CORE::ToString( GetMaxOpenSubArchives() ) + " open archives is reached and every one of them is held" );
            return false;
        }

        bool unmounted = false;
        {
            MT::TLockStatus status = MT::LOCKSTATUS_UNDEFINED;
            MT::CScopeMutex gateLock( victim->gate, 0, status );
            if ( gateLock.IsLocked() )
            {
                bool stillFree = false;
                {
                    MT::CScopeMutex lock( m_lock );
                    stillFree = victim->mounted && !victim->opening && !IsHeldLocked( *victim.GetPointerAlways() );
                    if ( stillFree )
                        victim->closing = true;
                }
                if ( stillFree )
                {
                    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "VfsSubArchiveHost: Closing \"" << victim->folderPath << "\" to make room" );
                    unmounted = UnmountPack( victim );
                }
            }
        }
        if ( !unmounted )
            skip.insert( victim->filePath );
        ReleasePack( victim );
    }
}

/*-------------------------------------------------------------------------*/

CVfsCallResult
CVfsSubArchiveHost::MountPack( TPackPtr pack, const CHolder& holder )
{GUCEF_TRACE;

    const bool native = !holder.nativePath.IsNULLOrEmpty();
    bool mounted = false;

    if ( native )
    {
        CArchiveSettings settings;
        settings.SetArchiveName( pack->mountName );
        settings.SetArchivePath( pack->filePath );
        settings.SetActualArchivePath( holder.nativePath );
        settings.SetArchiveType( pack->archiveType );
        settings.SetMountPath( pack->folderPath );
        settings.SetWriteableRequested( false );
        settings.SetAutoMountSubArchives( false );
        settings.SetParentArchiveName( holder.archiveName );
        mounted = m_vfs->MountArchive( settings );
    }
    else
    {
        if ( !TypeLoadsFromResource( pack->archiveType ) )
        {
            const CORE::CString reason = "the archive type \"" + pack->archiveType + "\" cannot load an archive that is inside another archive";
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "VfsSubArchiveHost: \"" << pack->filePath << "\" is not opened: " << reason );
            return CVfsCallResult( CORE::FILESYSTEMACCESS_ARCHIVE_TYPE_UNSUPPORTED, reason );
        }

        TBasicVfsResourcePtr resource = m_vfs->GetFileAsMounted( pack->filePath );
        if ( resource.IsNULL() )
            return CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "\"" + pack->filePath + "\" could not be opened for reading" );

        CArchiveSettings parentSettings;
        parentSettings.SetArchiveName( holder.archiveName );
        parentSettings.SetMountPath( holder.mountPath );
        CArchiveSettings settings = CVFS::MakeSubArchiveSettings( parentSettings, holder.remainder, pack->archiveType );
        settings.SetArchiveName( pack->mountName );
        settings.SetMountPath( pack->folderPath );
        settings.SetAutoMountSubArchives( false );
        settings.SetAutoMountSubArchivesIsRecursive( false );
        mounted = m_vfs->MountArchive( settings, resource );
    }

    if ( mounted )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "VfsSubArchiveHost: Opened \"" << pack->filePath << "\" as a folder" );
        return CVfsCallResult();
    }

    // why: the archive type said so when it loaded and failed (its own words are in the VFS log), else the VFS refused the mount
    const CORE::CString reason = m_vfs->GetLastMountFailureReason();
    const CORE::CString detail = m_vfs->GetLastMountFailureDetail();
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VfsSubArchiveHost: \"" << pack->filePath << "\" could not be opened as a folder: " << reason );

    if ( reason.StartsWith( "Failed to load archive" ) )
    {
        // an archive type that cannot load from a resource only answers false, and gives no reason
        if ( !native && detail.IsNULLOrEmpty() )
            return CVfsCallResult( CORE::FILESYSTEMACCESS_ARCHIVE_TYPE_UNSUPPORTED, "the archive type \"" + pack->archiveType + "\" did not load the archive from inside another archive and gave no reason: " + reason );
        return CVfsCallResult( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED, reason );
    }
    return CVfsCallResult( CORE::FILESYSTEMACCESS_ACCESS_DENIED, reason );
}

/*-------------------------------------------------------------------------*/

CVfsCallResult
CVfsSubArchiveHost::Open( const CORE::CString& filePath        ,
                          const CHolder& holder                ,
                          const CORE::CString& leaseOwner      ,
                          const CORE::CString& expectedRevision,
                          CORE::CString& folderPath            )
{GUCEF_TRACE;

    return OpenPack( filePath, holder, leaseOwner, expectedRevision, false, CORE::CString::Empty, GUCEF_NULL, folderPath );
}

/*-------------------------------------------------------------------------*/

CVfsCallResult
CVfsSubArchiveHost::OpenOnDemand( const CORE::CString& filePath, const CHolder& holder, const CORE::CString& onBehalfOf, CVfsSubArchivePin& pin )
{GUCEF_TRACE;

    if ( !IsOnDemandEnabled() )
        return CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_SUPPORTED, "opening archives on demand is switched off" );

    CORE::CString folderPath;
    return OpenPack( filePath, holder, CORE::CString::Empty, CORE::CString::Empty, true, onBehalfOf, &pin, folderPath );
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::TryHoldOpenPack( const CORE::CString& path, UInt32 folderBytes, const CORE::CString& onBehalfOf, CVfsSubArchivePin& pin, CVfsCallResult& failure )
{GUCEF_TRACE;

    TPackPtr pack;
    bool newParty = false;
    {
        MT::CScopeMutex lock( m_lock );
        TPackMap::iterator i = m_packs.begin();
        while ( i != m_packs.end() )
        {
            TPackPtr& candidate = (*i).second;
            if ( candidate->mounted && !candidate->external && !candidate->closing && candidate->folderPath.ByteSize() == folderBytes + 1 &&
                 0 == memcmp( candidate->folderPath.C_String(), path.C_String(), folderBytes ) )
            {
                candidate->lastUsedMs = NowMs();
                pin.Hold( candidate->use );
                newParty = !onBehalfOf.IsNULLOrEmpty() && candidate->owners.find( onBehalfOf ) == candidate->owners.end() &&
                           candidate->demandOwners.find( onBehalfOf ) == candidate->demandOwners.end();
                if ( newParty )
                {
                    pack = candidate;
                    ++pack->users;
                }
                else
                {
                    return true;
                }
                break;
            }
            ++i;
        }
    }
    if ( !newParty )
        return false;

    CountFor( pack, onBehalfOf, failure );
    ReleasePack( pack );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::IsPackMountName( const CORE::CString& mountName )
{GUCEF_TRACE;

    return mountName.ByteSize() > MountNamePrefix.ByteSize() && 0 == memcmp( mountName.C_String(), MountNamePrefix.C_String(), MountNamePrefix.ByteSize() - 1 );
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveHost::TryHoldByMountName( const CORE::CString& mountName, CVfsSubArchivePin& pin ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TPackMap::iterator i = m_packs.begin();
    while ( i != m_packs.end() )
    {
        TPackPtr& pack = (*i).second;
        if ( pack->mountName == mountName )
        {
            // the mount is published before the open that made it is done
            if ( !( pack->mounted || pack->opening ) || pack->external || pack->closing )
                return false;
            pin.Hold( pack->use );
            return true;
        }
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::ReleaseOnDemand( const CORE::CString& onBehalfOf )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TPackMap::iterator i = m_packs.begin();
    while ( i != m_packs.end() )
    {
        (*i).second->demandOwners.erase( onBehalfOf );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CVfsSubArchiveHost::GetOnDemandCount( const CORE::CString& onBehalfOf ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    UInt32 count = 0;
    TPackMap::iterator i = m_packs.begin();
    while ( i != m_packs.end() )
    {
        if ( (*i).second->mounted && (*i).second->demandOwners.find( onBehalfOf ) != (*i).second->demandOwners.end() )
            ++count;
        ++i;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CVfsSubArchiveHost::GetChangeSerial( void ) const
{GUCEF_TRACE;

    return m_changeSerial.Load();
}

/*-------------------------------------------------------------------------*/

CVfsCallResult
CVfsSubArchiveHost::OpenPack( const CORE::CString& filePath        ,
                              const CHolder& holder                ,
                              const CORE::CString& leaseOwner      ,
                              const CORE::CString& expectedRevision,
                              bool onDemand                        ,
                              const CORE::CString& onBehalfOf      ,
                              CVfsSubArchivePin* pin               ,
                              CORE::CString& folderPath            )
{GUCEF_TRACE;

    folderPath.Clear();
    if ( !IsEnabled() )
        return CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_SUPPORTED, "opening archives as folders is switched off" );
    if ( filePath.IsNULLOrEmpty() )
        return CVfsCallResult( CORE::FILESYSTEMACCESS_INVALID_PATH, "the path of the file is empty" );

    CVfsCallResult result;
    TPackPtr pack = AcquirePack( filePath, true );
    try
    {
        // one call at a time changes a path: the others wait here and then find the pack open
        MT::TLockStatus status = MT::LOCKSTATUS_UNDEFINED;
        MT::CScopeMutex gateLock( pack->gate, GateWaitInMs, status );
        if ( !gateLock.IsLocked() )
        {
            result = CVfsCallResult( CORE::FILESYSTEMACCESS_REMOTE_CAPLIMIT_RETRY_LATER, "another call is busy with \"" + filePath + "\"" );
        }
        else
        {
            IsStillMounted( pack );

            CORE::CString currentRevision;
            const bool exists = holder.found && GetFileRevision( filePath, currentRevision );
            bool mountedNow = false;
            {
                MT::CScopeMutex lock( m_lock );
                mountedNow = pack->mounted;
                pack->lastCheckedMs = NowMs();
            }

            if ( !exists )
            {
                if ( mountedNow )
                    UnmountPack( pack );
                if ( !holder.found && m_vfs->DirExistsAsMounted( filePath ) )
                    result = CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_A_FILE, "\"" + filePath + "\" is a directory" );
                else
                    result = CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_FOUND, "\"" + filePath + "\" is not there" );
            }
            else
            if ( !expectedRevision.IsNULLOrEmpty() && expectedRevision != currentRevision )
            {
                result = CVfsCallResult( CORE::FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED, "\"" + filePath + "\" is not the revision that was expected" );
            }
            else
            {
                // the file moved on since the pack was mounted: the old pack goes, the new revision is mounted below
                bool ours = false;
                CORE::CString mountedRevision;
                CORE::CString::StringSet keptOwners;        // a pack that is mounted again keeps the leases it had, whatever made it change
                CORE::CString::StringSet keptDemandOwners;
                {
                    MT::CScopeMutex lock( m_lock );
                    ours = pack->mounted && !pack->external;
                    mountedRevision = pack->revision;
                    if ( ours )
                    {
                        keptOwners = pack->owners;
                        keptDemandOwners = pack->demandOwners;
                    }
                }
                if ( ours && mountedRevision != currentRevision )
                {
                    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "VfsSubArchiveHost: \"" << filePath << "\" changed, the open archive is closed" );
                    if ( !UnmountPack( pack ) )
                        result = CVfsCallResult( CORE::FILESYSTEMACCESS_IN_USE, "the open archive of \"" + filePath + "\" could not be closed after the file changed" );
                }

                if ( result.IsSuccess() )
                {
                    const CORE::CString& counted = onDemand ? onBehalfOf : leaseOwner;
                    bool leased = false;
                    bool alreadyMounted = false;
                    {
                        MT::CScopeMutex lock( m_lock );
                        alreadyMounted = pack->mounted;
                    }
                    if ( alreadyMounted )
                    {
                        if ( MakeOwnerRoom( pack, counted, result ) )
                        {
                            MT::CScopeMutex lock( m_lock );
                            if ( pack->mounted )
                            {
                                if ( !leaseOwner.IsNULLOrEmpty() )
                                    pack->owners.insert( leaseOwner );
                                if ( onDemand && !onBehalfOf.IsNULLOrEmpty() && !pack->external )
                                    pack->demandOwners.insert( onBehalfOf );
                                pack->lastUsedMs = NowMs();
                                if ( GUCEF_NULL != pin && !pack->external )
                                    pin->Hold( pack->use );
                                leased = true;
                            }
                        }
                    }

                    if ( !leased && result.IsSuccess() )
                    {
                        if ( m_vfs->IsMountedArchive( filePath ) )
                        {
                            // mounted by somebody else at the folder path (an auto mounted sub archive): it counts as open, it is not ours to close
                            if ( !onDemand )
                            {
                                MT::CScopeMutex lock( m_lock );
                                pack->mounted = true;
                                pack->external = true;
                                pack->owners.insert( leaseOwner );
                                pack->lastUsedMs = NowMs();
                            }
                            leased = true;
                        }
                    }

                    if ( !leased && result.IsSuccess() && onDemand )
                    {
                        // a pack that could not be loaded is not loaded again before its file changed
                        MT::CScopeMutex lock( m_lock );
                        TFailureMap::const_iterator f = m_failures.find( filePath );
                        if ( f != m_failures.end() && (*f).second.revision == currentRevision )
                            result = (*f).second.result;
                    }

                    if ( !leased && result.IsSuccess() )
                    {
                        CORE::CString archiveType;
                        if ( !m_vfs->TryGetArchiveTypeForFile( filePath, archiveType ) )
                        {
                            result = CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_AN_ARCHIVE, "no archive type claims \"" + filePath + "\"" );
                        }
                        else
                        if ( MakeRoom( pack, counted, result ) )
                        {
                            {
                                MT::CScopeMutex lock( m_lock );
                                pack->archiveType = archiveType;
                                pack->holderName = holder.archiveName;
                                pack->revision = currentRevision;
                            }

                            result = MountPack( pack, holder );

                            {
                                MT::CScopeMutex lock( m_lock );
                                pack->opening = false;
                                if ( result.IsSuccess() )
                                {
                                    pack->mounted = true;
                                    pack->external = false;
                                    pack->owners = keptOwners;
                                    pack->demandOwners = keptDemandOwners;
                                    if ( !leaseOwner.IsNULLOrEmpty() )
                                        pack->owners.insert( leaseOwner );
                                    if ( onDemand && !onBehalfOf.IsNULLOrEmpty() )
                                        pack->demandOwners.insert( onBehalfOf );
                                    pack->lastUsedMs = NowMs();
                                    if ( GUCEF_NULL != pin )
                                        pin->Hold( pack->use );
                                    m_failures.erase( filePath );
                                }
                                else
                                if ( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == result.result || CORE::FILESYSTEMACCESS_ARCHIVE_TYPE_UNSUPPORTED == result.result )
                                {
                                    if ( m_failures.size() >= MaxRememberedFailures )
                                        m_failures.clear();
                                    CFailedOpen& failed = m_failures[ filePath ];
                                    failed.revision = currentRevision;
                                    failed.result = result;
                                }
                            }
                            if ( result.IsSuccess() )
                            {
                                m_changeSerial.FetchAdd( 1 );
                                EnsureTimer();
                            }
                        }
                    }
                }
            }

            if ( result.IsSuccess() )
                folderPath = pack->folderPath;
        }
    }
    catch ( const timeout_exception& )
    {
        result = CVfsCallResult( CORE::FILESYSTEMACCESS_REMOTE_CAPLIMIT_RETRY_LATER, "another call is busy with \"" + filePath + "\"" );
    }
    catch ( ... )
    {
        ReleasePack( pack );
        throw;
    }
    ReleasePack( pack );
    return result;
}

/*-------------------------------------------------------------------------*/

CVfsCallResult
CVfsSubArchiveHost::Close( const CORE::CString& filePath, const CORE::CString& leaseOwner )
{GUCEF_TRACE;

    TPackPtr pack = AcquirePack( filePath, false );
    if ( pack.IsNULL() )
        return CVfsCallResult();

    {
        MT::CScopeMutex lock( m_lock );
        pack->owners.erase( leaseOwner );
        pack->demandOwners.erase( leaseOwner );
        if ( pack->owners.empty() )
        {
            // the idle time of a pack starts when its last lease goes
            pack->lastUsedMs = NowMs();
            if ( pack->external )
            {
                pack->mounted = false;
                pack->external = false;
            }
        }
    }
    ReleasePack( pack );
    return CVfsCallResult();
}

/*-------------------------------------------------------------------------*/

UInt32
CVfsSubArchiveHost::ExpireIdle( void )
{GUCEF_TRACE;

    GUCEF::vector< TPackPtr > candidates;
    UInt64 idleMs = 0;
    {
        MT::CScopeMutex lock( m_lock );

        idleMs = (UInt64) m_idleSeconds * 1000;
        const UInt64 now = NowMs();
        TPackMap::iterator i = m_packs.begin();
        while ( i != m_packs.end() )
        {
            TPackPtr& pack = (*i).second;
            if ( pack->mounted && !pack->external && !pack->opening && pack->owners.empty() && now >= IdleSinceLocked( *pack.GetPointerAlways() ) + idleMs )
            {
                ++pack->users;
                candidates.push_back( pack );
            }
            ++i;
        }
    }

    // the packs inside others first: a pack with a pack open inside it stays
    for ( size_t first=0; first<candidates.size(); ++first )
        for ( size_t second=first+1; second<candidates.size(); ++second )
            if ( IsOuterFirst( candidates[ first ]->folderPath, candidates[ second ]->folderPath ) )
            {
                TPackPtr swap = candidates[ first ];
                candidates[ first ] = candidates[ second ];
                candidates[ second ] = swap;
            }

    UInt32 unmounted = 0;
    GUCEF::vector< TPackPtr >::iterator c = candidates.begin();
    while ( c != candidates.end() )
    {
        TPackPtr pack = (*c);
        {
            // a pack that is being opened or closed by another call is not idle
            MT::TLockStatus status = MT::LOCKSTATUS_UNDEFINED;
            MT::CScopeMutex gateLock( pack->gate, 0, status );
            if ( gateLock.IsLocked() )
            {
                bool stillIdle = false;
                {
                    MT::CScopeMutex lock( m_lock );
                    stillIdle = pack->mounted && !pack->opening && !IsHeldLocked( *pack.GetPointerAlways() ) && NowMs() >= IdleSinceLocked( *pack.GetPointerAlways() ) + idleMs;
                    if ( stillIdle )
                        pack->closing = true;
                }
                if ( stillIdle )
                {
                    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "VfsSubArchiveHost: Closing \"" << pack->folderPath << "\", it was idle" );
                    if ( UnmountPack( pack ) )
                        ++unmounted;
                }
            }
        }
        ReleasePack( pack );
        ++c;
    }
    return unmounted;
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::UnmountAll( void )
{GUCEF_TRACE;

    GUCEF::vector< TPackPtr > all;
    {
        MT::CScopeMutex lock( m_lock );
        TPackMap::iterator i = m_packs.begin();
        while ( i != m_packs.end() )
        {
            ++(*i).second->users;
            all.push_back( (*i).second );
            ++i;
        }
    }

    // the VFS takes the packs that were opened from inside a pack with it, so the order of this list does not matter
    GUCEF::vector< TPackPtr >::iterator c = all.begin();
    while ( c != all.end() )
    {
        TPackPtr pack = (*c);
        {
            MT::TLockStatus status = MT::LOCKSTATUS_UNDEFINED;
            MT::CScopeMutex gateLock( pack->gate, GateWaitInMs, status );
            if ( gateLock.IsLocked() )
                UnmountPack( pack );
        }
        ReleasePack( pack );
        ++c;
    }
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::UnmountHeldBy( const CORE::CString& archiveName )
{GUCEF_TRACE;

    GUCEF::vector< TPackPtr > held;
    {
        MT::CScopeMutex lock( m_lock );
        TPackMap::iterator i = m_packs.begin();
        while ( i != m_packs.end() )
        {
            TPackPtr& pack = (*i).second;
            if ( pack->mounted && !pack->external && pack->holderName == archiveName )
            {
                ++pack->users;
                held.push_back( pack );
            }
            ++i;
        }
    }

    GUCEF::vector< TPackPtr >::iterator c = held.begin();
    while ( c != held.end() )
    {
        TPackPtr pack = (*c);
        {
            MT::TLockStatus status = MT::LOCKSTATUS_UNDEFINED;
            MT::CScopeMutex gateLock( pack->gate, GateWaitInMs, status );
            if ( gateLock.IsLocked() )
                UnmountPack( pack );
        }
        ReleasePack( pack );
        ++c;
    }
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::NoteArchiveUnmounted( const CORE::CString& archiveName )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        TPackMap::iterator i = m_packs.begin();
        while ( i != m_packs.end() )
        {
            TPackPtr& pack = (*i).second;
            if ( pack->mounted && !pack->external && pack->mountName == archiveName )
            {
                pack->mounted = false;
                pack->owners.clear();
                pack->demandOwners.clear();
                m_changeSerial.FetchAdd( 1 );
            }
            ++i;
        }
    }
    UpdateTimer();
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::EnsureTimer( void )
{GUCEF_TRACE;

    UInt32 idleSeconds = 0;
    {
        MT::CScopeMutex lock( m_lock );
        idleSeconds = m_idleSeconds;
    }

    // a quarter of the idle time, so a pack goes at most a quarter late; there is no timer while no pack is open
    UInt32 intervalMs = idleSeconds * 250;
    if ( intervalMs < 100 )
        intervalMs = 100;
    if ( intervalMs > 15000 )
        intervalMs = 15000;

    MT::CScopeMutex lock( m_timerLock );
    if ( GUCEF_NULL == m_timer )
    {
        m_timer = GUCEF_NEW CORE::CTimer( intervalMs );
        TEventCallback callback( this, &CVfsSubArchiveHost::OnTimerCycle );
        SubscribeTo( m_timer, CORE::CTimer::TimerUpdateEvent, callback );
    }
    else
    {
        if ( m_timer->GetInterval() != intervalMs )
            m_timer->SetInterval( intervalMs );
    }
    if ( !m_timer->GetEnabled() )
        m_timer->SetEnabled( true );
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::UpdateTimer( void )
{GUCEF_TRACE;

    if ( GetOpenCount() > 0 )
    {
        EnsureTimer();
        return;
    }

    MT::CScopeMutex lock( m_timerLock );
    if ( GUCEF_NULL != m_timer && m_timer->GetEnabled() )
        m_timer->SetEnabled( false );
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveHost::OnTimerCycle( CORE::CNotifier* notifier    ,
                                  const CORE::CEvent& eventid  ,
                                  CORE::CICloneable* eventdata )
{GUCEF_TRACE;

    ExpireIdle();
    UpdateTimer();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
