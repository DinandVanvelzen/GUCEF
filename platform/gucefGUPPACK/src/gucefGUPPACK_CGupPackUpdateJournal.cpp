/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#include <string.h>
#include <algorithm>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#include "gucefGUPPACK_CGupPackNativeFileAccess.h"
#define GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H ? */

#include "gucefGUPPACK_CGupPackUpdateJournal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* JournalMagic = "GUPJRNL1";
static const UInt32 JournalVersion = 1;
static const UInt32 MaxJournalSize = 256 * 1024 * 1024;

/** a path without a separator at its end */
CORE::CString
StripTrailingSeparators( const CORE::CString& path )
{GUCEF_TRACE;

    UInt32 length = CGupPackFormat::ByteLength( path );
    while ( length > 1 && ( path.C_String()[ length - 1 ] == '/' || path.C_String()[ length - 1 ] == '\\' ) )
        --length;
    return CORE::CString( path.C_String(), length );
}

/*-------------------------------------------------------------------------*/

void
PutString( CORE::CDynamicBuffer& buffer, const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 length = CGupPackFormat::ByteLength( text );
    CGupPackFormat::PutU32( buffer, length );
    if ( length > 0 )
        CGupPackFormat::PutBytes( buffer, text.C_String(), length );
}

/*-------------------------------------------------------------------------*/

void
PutVersion( CORE::CDynamicBuffer& buffer, const CGupPackVersionId& id )
{GUCEF_TRACE;

    CGupPackFormat::PutBytes( buffer, id.GetPackId(), 16 );
    CGupPackFormat::PutBytes( buffer, id.GetTitleId(), 16 );
    CGupPackFormat::PutU64( buffer, id.GetGeneration() );
    CGupPackFormat::PutU32( buffer, (UInt32) id.GetKind() );
    CGupPackFormat::PutBytes( buffer, id.GetDigest(), 32 );
}

/*-------------------------------------------------------------------------*/

/** reads what PutString() and the other writers put, without ever reading beyond the bytes it is given */
class CCursor
{
    public:

    CCursor( const UInt8* data, UInt32 size ) : m_data( data ), m_size( size ), m_pos( 0 ), m_ok( true ) {GUCEF_TRACE;}

    bool Ok( void ) const {GUCEF_TRACE; return m_ok;}
    UInt32 Pos( void ) const {GUCEF_TRACE; return m_pos;}

    UInt32 U32( void )
    {GUCEF_TRACE;

        if ( !m_ok || m_size - m_pos < 4 )
        {
            m_ok = false;
            return 0;
        }
        const UInt32 value = CGupPackFormat::ReadU32( m_data + m_pos );
        m_pos += 4;
        return value;
    }

    UInt64 U64( void )
    {GUCEF_TRACE;

        if ( !m_ok || m_size - m_pos < 8 )
        {
            m_ok = false;
            return 0;
        }
        const UInt64 value = CGupPackFormat::ReadU64( m_data + m_pos );
        m_pos += 8;
        return value;
    }

    bool Bytes( void* dest, UInt32 count )
    {GUCEF_TRACE;

        if ( !m_ok || m_size - m_pos < count )
        {
            m_ok = false;
            return false;
        }
        memcpy( dest, m_data + m_pos, count );
        m_pos += count;
        return true;
    }

    CORE::CString Str( void )
    {GUCEF_TRACE;

        const UInt32 length = U32();
        if ( !m_ok || length > 65536 || m_size - m_pos < length )
        {
            m_ok = false;
            return CORE::CString();
        }
        CORE::CString text( reinterpret_cast< const char* >( m_data + m_pos ), length );
        m_pos += length;
        return text;
    }

    CGupPackVersionId Version( void )
    {GUCEF_TRACE;

        CGupPackVersionId id;
        UInt8 packId[ 16 ], titleId[ 16 ], digest[ 32 ];
        Bytes( packId, 16 );
        Bytes( titleId, 16 );
        const UInt64 generation = U64();
        const UInt32 kind = U32();
        Bytes( digest, 32 );
        if ( m_ok )
        {
            id.SetPackId( packId );
            id.SetTitleId( titleId );
            id.SetGeneration( generation );
            id.SetKind( (EGupPackVersionKind) kind );
            id.SetDigest( digest );
        }
        return id;
    }

    private:

    const UInt8* m_data;
    UInt32 m_size;
    UInt32 m_pos;
    bool m_ok;
};

/*-------------------------------------------------------------------------*/

/** no step upwards, no drive or root: a path of a journal never leaves the places that it is made for */
bool
IsPlainPath( const CORE::CString& path )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return false;
    const CORE::CString normalized = path.ReplaceChar( '\\', '/' );
    if ( normalized == ".." || 0 == normalized.HasSubstr( "../", true ) || 0 <= normalized.HasSubstr( "/../", true ) )
        return false;
    const UInt32 length = CGupPackFormat::ByteLength( normalized );
    return !( length >= 3 && 0 == memcmp( normalized.C_String() + length - 3, "/..", 3 ) );
}

/*-------------------------------------------------------------------------*/

bool
IsBelow( const CORE::CString& path, const CORE::CString& directory )
{GUCEF_TRACE;

    const CORE::CString normalized = path.ReplaceChar( '\\', '/' );
    const CORE::CString prefix = directory.ReplaceChar( '\\', '/' ) + "/";
    const UInt32 length = CGupPackFormat::ByteLength( prefix );
    return CGupPackFormat::ByteLength( normalized ) > length && 0 == memcmp( normalized.C_String(), prefix.C_String(), length );
}

}   // anonymous namespace

/*-------------------------------------------------------------------------*/

CGupPackUpdateJournal::CGupPackUpdateJournal( const TGupPackFileAccessPtr& fileAccess, IGupPackUpdateObserver* observer )
    : m_fileAccess( fileAccess.IsNULL() ? CGupPackNativeFileAccess::Make() : fileAccess )
    , m_observer( observer )
    , m_state( STATE_BEGUN )
    , m_target( TARGET_PACK )
    , m_finalPath()
    , m_stagePath()
    , m_backupPath()
    , m_journalPath()
    , m_base()
    , m_result()
    , m_items()
    , m_createDirectories()
    , m_removeDirectories()
    , m_steps( 0 )
    , m_stopped( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackUpdateJournal::~CGupPackUpdateJournal()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackUpdateJournal::MakeJournalPath( const CORE::CString& finalPath )
{GUCEF_TRACE;

    return StripTrailingSeparators( finalPath ) + ".guppackjournal";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackUpdateJournal::MakeStagePath( const CORE::CString& finalPath )
{GUCEF_TRACE;

    return StripTrailingSeparators( finalPath ) + ".guppackstage";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackUpdateJournal::MakeBackupPath( const CORE::CString& finalPath )
{GUCEF_TRACE;

    return StripTrailingSeparators( finalPath ) + ".guppackbackup";
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::Exists( const CORE::CString& finalPath ) const
{GUCEF_TRACE;

    return m_fileAccess->FileExists( MakeJournalPath( finalPath ) );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::Step( const CORE::CString& description )
{GUCEF_TRACE;

    if ( m_stopped )
        return false;
    ++m_steps;
    if ( GUCEF_NULL != m_observer && !m_observer->OnJournalStep( m_steps, description ) )
    {
        m_stopped = true;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::WasStopped( void ) const
{GUCEF_TRACE;

    return m_stopped;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackUpdateJournal::GetStepCount( void ) const
{GUCEF_TRACE;

    return m_steps;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::Write( CORE::CString& error )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer( true );
    CGupPackFormat::PutBytes( buffer, JournalMagic, 8 );
    CGupPackFormat::PutU32( buffer, JournalVersion );
    CGupPackFormat::PutU32( buffer, (UInt32) m_state );
    CGupPackFormat::PutU32( buffer, (UInt32) m_target );
    PutVersion( buffer, m_base );
    PutVersion( buffer, m_result );
    PutString( buffer, m_finalPath );
    PutString( buffer, m_stagePath );
    PutString( buffer, m_backupPath );
    CGupPackFormat::PutU32( buffer, (UInt32) m_items.size() );
    for ( size_t i = 0; i < m_items.size(); ++i )
    {
        CGupPackFormat::PutU32( buffer, (UInt32) m_items[ i ].GetKind() );
        PutString( buffer, m_items[ i ].GetFinalPath() );
        PutString( buffer, m_items[ i ].GetStagePath() );
        PutString( buffer, m_items[ i ].GetBackupPath() );
        CGupPackFormat::PutU64( buffer, m_items[ i ].GetSize() );
    }
    CGupPackFormat::PutU32( buffer, (UInt32) m_createDirectories.size() );
    for ( size_t i = 0; i < m_createDirectories.size(); ++i )
        PutString( buffer, m_createDirectories[ i ] );
    CGupPackFormat::PutU32( buffer, (UInt32) m_removeDirectories.size() );
    for ( size_t i = 0; i < m_removeDirectories.size(); ++i )
        PutString( buffer, m_removeDirectories[ i ] );
    CGupPackFormat::PutU32( buffer, CGupPackFormat::Crc32( buffer.GetConstBufferPtr(), buffer.GetDataSize() ) );

    if ( !m_fileAccess->WriteAtomically( m_journalPath, buffer.GetConstBufferPtr(), buffer.GetDataSize() ) )
    {
        error = "The journal of the update cannot be written: " + m_journalPath;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::Load( const CORE::CString& finalPath, CORE::CString& error )
{GUCEF_TRACE;

    m_items.clear();
    m_createDirectories.clear();
    m_removeDirectories.clear();
    m_finalPath = StripTrailingSeparators( finalPath );
    m_stagePath = MakeStagePath( finalPath );
    m_backupPath = MakeBackupPath( finalPath );
    m_journalPath = MakeJournalPath( finalPath );

    CORE::IOAccessPtr file = m_fileAccess->OpenForRead( m_journalPath );
    if ( file.IsNULL() )
    {
        error = "There is no journal: " + m_journalPath;
        return false;
    }
    const UInt64 size = file->GetSize();
    if ( size < 16 || size > MaxJournalSize )
    {
        error = "The journal has an impossible size: " + m_journalPath;
        return false;
    }
    CORE::CDynamicBuffer buffer( (UInt32) size, true );
    buffer.SetDataSize( (UInt32) size );
    if ( (UInt32) size != file->Read( buffer.GetBufferPtr(), 1, (UInt32) size ) )
    {
        error = "The journal cannot be read: " + m_journalPath;
        return false;
    }
    const UInt8* data = static_cast< const UInt8* >( buffer.GetConstBufferPtr() );
    const UInt32 payload = (UInt32) size - 4;
    if ( CGupPackFormat::ReadU32( data + payload ) != CGupPackFormat::Crc32( data, payload ) || 0 != memcmp( data, JournalMagic, 8 ) )
    {
        error = "The journal is damaged: " + m_journalPath;
        return false;
    }

    CCursor cursor( data, payload );
    UInt8 magic[ 8 ];
    cursor.Bytes( magic, 8 );
    const UInt32 version = cursor.U32();
    const UInt32 state = cursor.U32();
    const UInt32 target = cursor.U32();
    m_base = cursor.Version();
    m_result = cursor.Version();
    const CORE::CString finalInJournal = cursor.Str();
    const CORE::CString stageInJournal = cursor.Str();
    const CORE::CString backupInJournal = cursor.Str();
    if ( !cursor.Ok() || version != JournalVersion || state < STATE_BEGUN || state > STATE_COMMITTED || ( target != TARGET_PACK && target != TARGET_TREE ) )
    {
        error = "The journal is not one that this code writes: " + m_journalPath;
        return false;
    }
    // the places that the journal names are those that its own path gives: a journal cannot send the recovery elsewhere
    if ( finalInJournal != m_finalPath || stageInJournal != m_stagePath || backupInJournal != m_backupPath )
    {
        error = "The journal names other places than those that belong to its path: " + m_journalPath;
        return false;
    }
    m_state = (EState) state;
    m_target = (ETarget) target;

    const UInt32 itemCount = cursor.U32();
    if ( itemCount > 16777216 )
    {
        error = "The journal lists too many files";
        return false;
    }
    const CORE::CString finalDirectory = CORE::StripFilename( m_finalPath );
    for ( UInt32 i = 0; i < itemCount && cursor.Ok(); ++i )
    {
        CGupPackUpdateItem item;
        const UInt32 kind = cursor.U32();
        item.SetFinalPath( cursor.Str() );
        item.SetStagePath( cursor.Str() );
        item.SetBackupPath( cursor.Str() );
        item.SetSize( cursor.U64() );
        if ( !cursor.Ok() || kind > (UInt32) GUPPACK_ITEM_REMOVE )
        {
            error = "The journal lists a file that is not valid";
            return false;
        }
        item.SetKind( (EGupPackUpdateItemKind) kind );
        const bool needsStage = item.GetKind() != GUPPACK_ITEM_REMOVE;
        const bool needsBackup = item.GetKind() == GUPPACK_ITEM_REPLACE || item.GetKind() == GUPPACK_ITEM_REMOVE;
        bool safe = IsPlainPath( item.GetFinalPath() ) &&
                    ( !needsStage || ( IsPlainPath( item.GetStagePath() ) && IsBelow( item.GetStagePath(), m_stagePath ) ) ) &&
                    ( !needsBackup || ( IsPlainPath( item.GetBackupPath() ) && IsBelow( item.GetBackupPath(), m_backupPath ) ) );
        if ( m_target == TARGET_TREE )
            safe = safe && IsBelow( item.GetFinalPath(), m_finalPath );
        else
            safe = safe && ( item.GetFinalPath() == m_finalPath || CORE::StripFilename( item.GetFinalPath() ).ReplaceChar( '\\', '/' ) == finalDirectory.ReplaceChar( '\\', '/' ) );
        if ( !safe )
        {
            error = "The journal lists a file outside of the places that belong to it: " + item.GetFinalPath();
            return false;
        }
        m_items.push_back( item );
    }
    const UInt32 createCount = cursor.U32();
    for ( UInt32 i = 0; i < createCount && i < 16777216 && cursor.Ok(); ++i )
    {
        const CORE::CString path = cursor.Str();
        if ( !cursor.Ok() || !IsPlainPath( path ) || !IsBelow( path, m_finalPath ) )
        {
            error = "The journal lists a directory outside of the places that belong to it";
            return false;
        }
        m_createDirectories.push_back( path );
    }
    const UInt32 removeCount = cursor.U32();
    for ( UInt32 i = 0; i < removeCount && i < 16777216 && cursor.Ok(); ++i )
    {
        const CORE::CString path = cursor.Str();
        if ( !cursor.Ok() || !IsPlainPath( path ) || !IsBelow( path, m_finalPath ) )
        {
            error = "The journal lists a directory outside of the places that belong to it";
            return false;
        }
        m_removeDirectories.push_back( path );
    }
    if ( !cursor.Ok() || cursor.Pos() != payload )
    {
        error = "The journal is cut short or holds more than it says: " + m_journalPath;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::Begin( ETarget target, const CORE::CString& finalPath, const CGupPackVersionId& base, const CGupPackVersionId& result, CORE::CString& error )
{GUCEF_TRACE;

    m_items.clear();
    m_createDirectories.clear();
    m_removeDirectories.clear();
    m_state = STATE_BEGUN;
    m_target = target;
    m_finalPath = StripTrailingSeparators( finalPath );
    m_stagePath = MakeStagePath( finalPath );
    m_backupPath = MakeBackupPath( finalPath );
    m_journalPath = MakeJournalPath( finalPath );
    m_base = base;
    m_result = result;
    if ( !Step( "the journal of the update is written (begun)" ) )
        return false;
    return Write( error );
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateJournal::AddItem( const CGupPackUpdateItem& item )
{GUCEF_TRACE;

    m_items.push_back( item );
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateJournal::AddDirectoryToCreate( const CORE::CString& path )
{GUCEF_TRACE;

    m_createDirectories.push_back( path );
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateJournal::AddDirectoryToRemove( const CORE::CString& path )
{GUCEF_TRACE;

    m_removeDirectories.push_back( path );
}

/*-------------------------------------------------------------------------*/

static bool
LongerFirst( const CORE::CString& a, const CORE::CString& b )
{GUCEF_TRACE;

    return CGupPackFormat::ByteLength( a ) > CGupPackFormat::ByteLength( b );
}

/*-------------------------------------------------------------------------*/

static bool
ShorterFirst( const CORE::CString& a, const CORE::CString& b )
{GUCEF_TRACE;

    return CGupPackFormat::ByteLength( a ) < CGupPackFormat::ByteLength( b );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::Prepare( CORE::CString& error )
{GUCEF_TRACE;

    // the directories that are made from the top, the directories that are removed from the bottom
    std::sort( m_createDirectories.begin(), m_createDirectories.end(), ShorterFirst );
    std::sort( m_removeDirectories.begin(), m_removeDirectories.end(), LongerFirst );
    m_state = STATE_PREPARED;
    if ( !Step( "the journal of the update is written (prepared)" ) )
        return false;
    return Write( error );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::FileHasSize( const CORE::CString& path, UInt64 size ) const
{GUCEF_TRACE;

    CORE::IOAccessPtr file = m_fileAccess->OpenForRead( path );
    return !file.IsNULL() && file->GetSize() == size;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::MoveStep( const CORE::CString& from, const CORE::CString& to, const CORE::CString& what, CORE::CString& error )
{GUCEF_TRACE;

    if ( !Step( what + ": " + to ) )
        return false;
    if ( !m_fileAccess->Rename( from, to ) )
    {
        error = "A file cannot be moved (" + what + "): " + from + " to " + to;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::HasAtomicReplacementBeenMade( void ) const
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_items.size(); ++i )
        if ( m_items[ i ].GetKind() == GUPPACK_ITEM_REPLACE_ATOMIC && !m_fileAccess->FileExists( m_items[ i ].GetStagePath() ) && m_fileAccess->FileExists( m_items[ i ].GetFinalPath() ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::CanRollForward( void ) const
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_items.size(); ++i )
    {
        const CGupPackUpdateItem& item = m_items[ i ];
        if ( item.GetKind() == GUPPACK_ITEM_REMOVE )
            continue;
        if ( m_fileAccess->FileExists( item.GetStagePath() ) )
        {
            if ( !FileHasSize( item.GetStagePath(), item.GetSize() ) )
                return false;
            continue;
        }
        // not in the stage: it has to be in place already
        if ( !FileHasSize( item.GetFinalPath(), item.GetSize() ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::SwitchItem( const CGupPackUpdateItem& item, CORE::CString& error )
{GUCEF_TRACE;

    switch ( item.GetKind() )
    {
        case GUPPACK_ITEM_ADD:
        case GUPPACK_ITEM_REPLACE_ATOMIC:
            if ( m_fileAccess->FileExists( item.GetStagePath() ) )
                return MoveStep( item.GetStagePath(), item.GetFinalPath(), item.GetKind() == GUPPACK_ITEM_ADD ? "a new file is moved into place" : "the file is replaced", error );
            return true;

        case GUPPACK_ITEM_REPLACE:
            if ( m_fileAccess->FileExists( item.GetStagePath() ) )
            {
                if ( m_fileAccess->FileExists( item.GetFinalPath() ) && !m_fileAccess->FileExists( item.GetBackupPath() ) &&
                     !MoveStep( item.GetFinalPath(), item.GetBackupPath(), "the old file is kept in the backup", error ) )
                    return false;
                return MoveStep( item.GetStagePath(), item.GetFinalPath(), "the new file is moved into place", error );
            }
            return true;

        case GUPPACK_ITEM_REMOVE:
            if ( m_fileAccess->FileExists( item.GetFinalPath() ) && !m_fileAccess->FileExists( item.GetBackupPath() ) )
                return MoveStep( item.GetFinalPath(), item.GetBackupPath(), "the file is removed (kept in the backup)", error );
            return true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::RestoreItem( const CGupPackUpdateItem& item, CORE::CString& error )
{GUCEF_TRACE;

    switch ( item.GetKind() )
    {
        case GUPPACK_ITEM_ADD:
            // a file that was moved in is new: it goes, a file that is still in the stage is left to the clean up
            if ( !m_fileAccess->FileExists( item.GetStagePath() ) && m_fileAccess->FileExists( item.GetFinalPath() ) )
            {
                if ( !Step( "a new file is taken out again: " + item.GetFinalPath() ) )
                    return false;
                if ( !m_fileAccess->Delete( item.GetFinalPath() ) )
                {
                    error = "A new file cannot be removed again: " + item.GetFinalPath();
                    return false;
                }
            }
            return true;

        case GUPPACK_ITEM_REPLACE_ATOMIC:
            return true;

        case GUPPACK_ITEM_REPLACE:
        case GUPPACK_ITEM_REMOVE:
            if ( m_fileAccess->FileExists( item.GetBackupPath() ) )
            {
                // the file in place, if any, is the new one that came after the backup
                if ( m_fileAccess->FileExists( item.GetFinalPath() ) && item.GetKind() == GUPPACK_ITEM_REPLACE )
                {
                    if ( !Step( "the new file is taken out again: " + item.GetFinalPath() ) )
                        return false;
                    if ( !m_fileAccess->Delete( item.GetFinalPath() ) )
                    {
                        error = "A new file cannot be removed again: " + item.GetFinalPath();
                        return false;
                    }
                }
                return MoveStep( item.GetBackupPath(), item.GetFinalPath(), "the old file is put back", error );
            }
            return true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::RemoveWorkFiles( CORE::CString& error )
{GUCEF_TRACE;

    if ( !Step( "the backup of the old files is removed" ) )
        return false;
    if ( !m_fileAccess->DeleteDirectory( m_backupPath, true ) )
    {
        error = "The backup cannot be removed: " + m_backupPath;
        return false;
    }
    if ( !Step( "the stage is removed" ) )
        return false;
    if ( !m_fileAccess->DeleteDirectory( m_stagePath, true ) )
    {
        error = "The stage cannot be removed: " + m_stagePath;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::Finish( CORE::CString& error )
{GUCEF_TRACE;

    if ( !RemoveWorkFiles( error ) )
        return false;
    if ( !Step( "the journal is removed" ) )
        return false;
    if ( !m_fileAccess->Delete( m_journalPath ) )
    {
        error = "The journal cannot be removed: " + m_journalPath;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::Discard( CORE::CString& error )
{GUCEF_TRACE;

    return Finish( error );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::RollForward( CORE::CString& error )
{GUCEF_TRACE;

    if ( m_state == STATE_BEGUN )
        return Discard( error );

    if ( m_state == STATE_PREPARED )
    {
        for ( size_t i = 0; i < m_items.size(); ++i )
            if ( !SwitchItem( m_items[ i ], error ) )
                return false;
        for ( size_t i = 0; i < m_createDirectories.size(); ++i )
        {
            if ( !Step( "a directory is made: " + m_createDirectories[ i ] ) )
                return false;
            if ( !m_fileAccess->MakeDirectory( m_createDirectories[ i ] ) )
            {
                error = "A directory cannot be made: " + m_createDirectories[ i ];
                return false;
            }
        }
        for ( size_t i = 0; i < m_removeDirectories.size(); ++i )
        {
            if ( !Step( "an emptied directory is removed: " + m_removeDirectories[ i ] ) )
                return false;
            // only a directory that is empty goes: what is not empty was not emptied by this update
            m_fileAccess->DeleteDirectory( m_removeDirectories[ i ], false );
        }
        m_state = STATE_COMMITTED;
        if ( !Step( "the journal of the update is written (committed)" ) )
            return false;
        if ( !Write( error ) )
            return false;
    }
    return Finish( error );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateJournal::RollBack( CORE::CString& error )
{GUCEF_TRACE;

    if ( m_state == STATE_COMMITTED )
        return Finish( error );
    if ( m_state == STATE_PREPARED )
    {
        if ( HasAtomicReplacementBeenMade() )
        {
            error = "The file was already replaced: the update can only be completed";
            return false;
        }
        for ( size_t i = m_items.size(); i > 0; --i )
            if ( !RestoreItem( m_items[ i - 1 ], error ) )
                return false;
        for ( size_t i = 0; i < m_createDirectories.size(); ++i )
        {
            // the directories that the update made go again, when nothing is in them
            if ( !Step( "a directory that the update made is removed: " + m_createDirectories[ m_createDirectories.size() - 1 - i ] ) )
                return false;
            m_fileAccess->DeleteDirectory( m_createDirectories[ m_createDirectories.size() - 1 - i ], false );
        }
        for ( size_t i = 0; i < m_removeDirectories.size(); ++i )
        {
            if ( !Step( "a directory that the update removed is made again: " + m_removeDirectories[ m_removeDirectories.size() - 1 - i ] ) )
                return false;
            m_fileAccess->MakeDirectory( m_removeDirectories[ m_removeDirectories.size() - 1 - i ] );
        }
    }
    return Discard( error );
}

/*-------------------------------------------------------------------------*/

CGupPackUpdateJournal::EState
CGupPackUpdateJournal::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

CGupPackUpdateJournal::ETarget
CGupPackUpdateJournal::GetTarget( void ) const
{GUCEF_TRACE;

    return m_target;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackUpdateJournal::GetFinalPath( void ) const
{GUCEF_TRACE;

    return m_finalPath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackUpdateJournal::GetStagePath( void ) const
{GUCEF_TRACE;

    return m_stagePath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackUpdateJournal::GetBackupPath( void ) const
{GUCEF_TRACE;

    return m_backupPath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackUpdateJournal::GetJournalPath( void ) const
{GUCEF_TRACE;

    return m_journalPath;
}

/*-------------------------------------------------------------------------*/

const CGupPackVersionId&
CGupPackUpdateJournal::GetBaseVersion( void ) const
{GUCEF_TRACE;

    return m_base;
}

/*-------------------------------------------------------------------------*/

const CGupPackVersionId&
CGupPackUpdateJournal::GetResultVersion( void ) const
{GUCEF_TRACE;

    return m_result;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackUpdateJournal::GetItemCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_items.size();
}

/*-------------------------------------------------------------------------*/

const CGupPackUpdateItem&
CGupPackUpdateJournal::GetItem( UInt32 index ) const
{GUCEF_TRACE;

    return m_items[ index ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
