/*
 *  inputdriverEVDEV_TestApp: GUCEF test application for the evdev input driver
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

#include <errno.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "FakeEvdevSystem.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CFakeEvdevSystem::DirectoryPath = "/fake/input";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFakeEvdevSystem::CFakeEvdevSystem( void )
    : INPUT::EVDEV::CIEvdevSystem()
    , m_nodes()
    , m_listedNodes()
    , m_otherEntries()
    , m_files()
    , m_openCounts()
    , m_nextFd( 3 )
    , m_madeOrChanged()
    , m_removed()
    , m_watchFails( false )
    , m_isWatching( false )
    , m_environment()
    , m_time( 1000000 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFakeEvdevSystem::~CFakeEvdevSystem()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_nodes.size(); ++i )
        delete m_nodes[ i ];
    m_nodes.clear();
}

/*-------------------------------------------------------------------------*/

CFakeEvdevNode*
CFakeEvdevSystem::AddNode( CFakeEvdevNode* node )
{GUCEF_TRACE;

    m_nodes.push_back( node );
    m_listedNodes.push_back( node );
    return node;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevSystem::AddOtherEntry( const CORE::CString& name )
{GUCEF_TRACE;

    m_otherEntries.push_back( name );
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevSystem::RemoveNode( const CORE::CString& name )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_listedNodes.size(); ++i )
    {
        if ( m_listedNodes[ i ]->GetName() == name )
        {
            m_listedNodes[ i ]->SetGone( true );
            m_listedNodes.erase( m_listedNodes.begin() + i );
            m_removed.push_back( name );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevSystem::QueueMadeOrChanged( const CORE::CString& name )
{GUCEF_TRACE;

    m_madeOrChanged.push_back( name );
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevSystem::QueueRemoved( const CORE::CString& name )
{GUCEF_TRACE;

    m_removed.push_back( name );
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevSystem::SetWatchFails( bool watchFails )
{GUCEF_TRACE;

    m_watchFails = watchFails;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevSystem::SetEnvironmentValue( const CORE::CString& name, const CORE::CString& value )
{GUCEF_TRACE;

    m_environment[ name ] = value;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevSystem::SetTime( UInt64 timeInMicroseconds )
{GUCEF_TRACE;

    m_time = timeInMicroseconds;
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeEvdevSystem::GetOpenFileCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_files.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeEvdevSystem::GetOpenCountOf( const CORE::CString& name ) const
{GUCEF_TRACE;

    TCountMap::const_iterator i = m_openCounts.find( name );
    return i != m_openCounts.end() ? (*i).second : 0;
}

/*-------------------------------------------------------------------------*/

bool
CFakeEvdevSystem::IsOpen( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( TFileMap::const_iterator i=m_files.begin(); i!=m_files.end(); ++i )
        if ( (*i).second->GetName() == name )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CFakeEvdevSystem::IsWatching( void ) const
{GUCEF_TRACE;

    return m_isWatching;
}

/*-------------------------------------------------------------------------*/

CFakeEvdevNode*
CFakeEvdevSystem::FindListedNode( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_listedNodes.size(); ++i )
        if ( m_listedNodes[ i ]->GetName() == name )
            return m_listedNodes[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CFakeEvdevNode*
CFakeEvdevSystem::FindFile( const Int32 fd ) const
{GUCEF_TRACE;

    TFileMap::const_iterator i = m_files.find( fd );
    return i != m_files.end() ? (*i).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Int32
CFakeEvdevSystem::Open( const CORE::CString& path, const bool readWrite )
{GUCEF_TRACE;

    const CORE::CString prefix = CORE::CString( DirectoryPath ) + "/";
    if ( !path.StartsWith( prefix ) )
        return -ENOENT;
    const CORE::CString name = path.CutChars( prefix.Length(), true );
    CFakeEvdevNode* node = FindListedNode( name );
    if ( GUCEF_NULL == node )
        return -ENOENT;
    if ( 0 != node->GetOpenError() )
        return -node->GetOpenError();
    if ( readWrite && node->IsWriteDenied() )
        return -EACCES;

    const Int32 fd = m_nextFd;
    ++m_nextFd;
    m_files[ fd ] = node;
    ++m_openCounts[ name ];
    return fd;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevSystem::Close( const Int32 fd )
{GUCEF_TRACE;

    m_files.erase( fd );
}

/*-------------------------------------------------------------------------*/

Int32
CFakeEvdevSystem::Read( const Int32 fd, void* buffer, const UInt32 size )
{GUCEF_TRACE;

    CFakeEvdevNode* node = FindFile( fd );
    return GUCEF_NULL != node ? node->Read( buffer, size ) : -EBADF;
}

/*-------------------------------------------------------------------------*/

Int32
CFakeEvdevSystem::Write( const Int32 fd, const void* buffer, const UInt32 size )
{GUCEF_TRACE;

    CFakeEvdevNode* node = FindFile( fd );
    return GUCEF_NULL != node ? node->Write( buffer, size ) : -EBADF;
}

/*-------------------------------------------------------------------------*/

Int32
CFakeEvdevSystem::Ioctl( const Int32 fd, const UInt64 request, void* argument )
{GUCEF_TRACE;

    CFakeEvdevNode* node = FindFile( fd );
    return GUCEF_NULL != node ? node->Ioctl( request, argument ) : -EBADF;
}

/*-------------------------------------------------------------------------*/

bool
CFakeEvdevSystem::ListDirectory( const CORE::CString& path, TStringVector& names )
{GUCEF_TRACE;

    if ( path != DirectoryPath )
        return false;
    // the entries in an order of their own, as a directory gives them
    for ( UInt32 i=(UInt32)m_listedNodes.size(); i>0; --i )
        names.push_back( m_listedNodes[ i-1 ]->GetName() );
    for ( UInt32 i=0; i<(UInt32)m_otherEntries.size(); ++i )
        names.push_back( m_otherEntries[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CFakeEvdevSystem::WatchDirectory( const CORE::CString& path )
{GUCEF_TRACE;

    if ( m_watchFails )
        return -ENOSPC;
    if ( path != DirectoryPath )
        return -ENOENT;
    m_isWatching = true;
    return 42;
}

/*-------------------------------------------------------------------------*/

bool
CFakeEvdevSystem::ReadDirectoryChanges( const Int32 watch, TStringVector& madeOrChanged, TStringVector& removed )
{GUCEF_TRACE;

    if ( 42 != watch || !m_isWatching )
        return false;
    madeOrChanged.insert( madeOrChanged.end(), m_madeOrChanged.begin(), m_madeOrChanged.end() );
    removed.insert( removed.end(), m_removed.begin(), m_removed.end() );
    m_madeOrChanged.clear();
    m_removed.clear();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevSystem::StopWatching( const Int32 watch )
{GUCEF_TRACE;

    if ( 42 == watch )
        m_isWatching = false;
}

/*-------------------------------------------------------------------------*/

UInt64
CFakeEvdevSystem::GetMonotonicTimeInMicroseconds( void )
{GUCEF_TRACE;

    return m_time;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFakeEvdevSystem::GetEnvironmentVariable( const CORE::CString& name )
{GUCEF_TRACE;

    TEnvironmentMap::const_iterator i = m_environment.find( name );
    return i != m_environment.end() ? (*i).second : CORE::CString();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFakeEvdevSystem::DescribeError( const Int32 errorNumber )
{GUCEF_TRACE;

    return "error " + CORE::ToString( errorNumber < 0 ? -errorNumber : errorNumber );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
