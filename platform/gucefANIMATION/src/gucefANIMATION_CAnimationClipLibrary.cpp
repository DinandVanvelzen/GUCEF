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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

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

#ifndef GUCEF_ANIMATION_CANIMATIONTAGBUILTINDATA_H
#include "gucefANIMATION_CAnimationTagBuiltInData.h"
#define GUCEF_ANIMATION_CANIMATIONTAGBUILTINDATA_H
#endif /* GUCEF_ANIMATION_CANIMATIONTAGBUILTINDATA_H ? */

#ifndef GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H
#include "gucefANIMATION_CGucAnimBinaryCodec.h"
#define GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H
#endif /* GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H ? */

#include "gucefANIMATION_CAnimationClipLibrary.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CAnimationClipLibrary::TStringVector TStrings;

/** A VFS path as the library keeps it: '/' separated, without a leading or trailing '/' */
CORE::CString
NormalizePath( const CORE::CString& vfsPath )
{
    CORE::CString path = vfsPath.ReplaceChar( '\\', '/' );
    while ( path.Length() > 0 && '/' == path[ 0 ] )
        path = path.CutChars( 1, true );
    while ( path.Length() > 0 && '/' == path[ path.Length()-1 ] )
        path = path.SubstrToIndex( path.Length()-1, true );
    return path;
}

bool
HasClipExtension( const CORE::CString& path )
{
    return path.Lowercase().EndsWith( CORE::CString( "." ) + CGucAnimBinaryCodec::FileExtension );
}

/** Reads the entry of a file whose path, root, size and time are set */
bool
ReadEntry( CAnimationClipLibraryEntry& entry, CORE::CString& reason )
{
    VFS::TBasicVfsResourcePtr file = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( entry.path, "rb", false );
    if ( file.IsNULL() || file->GetAccess().IsNULL() )
    {
        reason = "the file cannot be opened";
        return false;
    }
    CORE::IOAccessPtr access = file->GetAccess();
    if ( !CGucAnimBinaryCodec().ReadClipInfo( *access.GetPointerAlways(), entry.info, entry.fileFlags, entry.rootMotionFlags, reason ) )
        return false;
    entry.tagPaths.clear();
    for ( size_t t=0; t<entry.info.tags.size(); ++t )
    {
        const CORE::CString tag = CAnimationTagVocabulary::NormalizeTagPath( entry.info.tags[ t ] );
        if ( !tag.IsNULLOrEmpty() && entry.tagPaths.end() == std::find( entry.tagPaths.begin(), entry.tagPaths.end(), tag ) )
            entry.tagPaths.push_back( tag );
    }
    return true;
}

bool
HasTagAtOrBelow( const CAnimationClipLibraryEntry& entry, const CORE::CString& prefix )
{
    const CORE::CString below = prefix + "/";
    for ( size_t t=0; t<entry.tagPaths.size(); ++t )
        if ( entry.tagPaths[ t ] == prefix || 0 == entry.tagPaths[ t ].HasSubstr( below, true ) )
            return true;
    return false;
}

/** Whether a clip passes the flags: of two that exclude each other both may be asked, then nothing passes */
bool
PassesFlags( const CAnimationClipLibraryEntry& entry, UInt32 flags )
{
    if ( 0 != ( flags & CAnimationClipLibrary::QUERYFLAG_LOOPING ) && !entry.info.loop )
        return false;
    if ( 0 != ( flags & CAnimationClipLibrary::QUERYFLAG_NOT_LOOPING ) && entry.info.loop )
        return false;
    if ( 0 != ( flags & CAnimationClipLibrary::QUERYFLAG_ROOT_MOTION ) && !entry.HasRootMotion() )
        return false;
    if ( 0 != ( flags & CAnimationClipLibrary::QUERYFLAG_NO_ROOT_MOTION ) && entry.HasRootMotion() )
        return false;
    if ( 0 != ( flags & CAnimationClipLibrary::QUERYFLAG_ADDITIVE ) && !entry.IsAdditive() )
        return false;
    if ( 0 != ( flags & CAnimationClipLibrary::QUERYFLAG_NOT_ADDITIVE ) && entry.IsAdditive() )
        return false;
    if ( 0 != ( flags & CAnimationClipLibrary::QUERYFLAG_ROLE_SPACE ) && !entry.IsRoleSpace() )
        return false;
    if ( 0 != ( flags & CAnimationClipLibrary::QUERYFLAG_SKELETON_SPACE ) && entry.IsRoleSpace() )
        return false;
    return true;
}

bool
HasWords( const CAnimationClipLibraryEntry& entry, const TStrings& words )
{
    if ( words.empty() )
        return true;
    CORE::CString subject = entry.info.name + "\n" + entry.info.source;
    subject += "\n" + ( entry.path.Length() > entry.root.Length() ? entry.path.CutChars( entry.root.Length(), true ) : entry.path );
    for ( size_t t=0; t<entry.tagPaths.size(); ++t )
        subject += "\n" + entry.tagPaths[ t ];
    subject = subject.Lowercase();
    for ( size_t w=0; w<words.size(); ++w )
        if ( subject.HasSubstr( words[ w ], true ) < 0 )
            return false;
    return true;
}

typedef GUCEF::map< CORE::CString, CAnimationClipTagNode > TNodeMap;

CAnimationClipTagNode&
GetNode( TNodeMap& nodes, const TStrings& segments, size_t count )
{
    CORE::CString path = segments[ 0 ];
    for ( size_t s=1; s<count; ++s )
        path += "/" + segments[ s ];
    CAnimationClipTagNode& node = nodes[ path ];
    node.path = path;
    node.name = segments[ count-1 ];
    node.depth = static_cast< UInt32 >( count - 1 );
    return node;
}

/** A node ahead of those below it: the paths compared segment by segment */
struct SNodeOrder
{
    bool operator()( const CAnimationClipTagNode& a, const CAnimationClipTagNode& b ) const
    {
        const TStrings x = a.path.ParseElements( '/', false );
        const TStrings y = b.path.ParseElements( '/', false );
        return std::lexicographical_compare( x.begin(), x.end(), y.begin(), y.end() );
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationClipLibrary::CAnimationClipLibrary( bool useBuiltInVocabularies )
    : m_lock()
    , m_scanLock()
    , m_roots()
    , m_entries()
    , m_vocabularies()
{GUCEF_TRACE;

    if ( !useBuiltInVocabularies )
        return;
    TStringVector profiles;
    CAnimationTagBuiltInData::ObtainProfileIds( profiles );
    for ( size_t i=0; i<profiles.size(); ++i )
    {
        CAnimationTagVocabulary vocabulary;
        if ( CAnimationTagBuiltInData::CreateVocabulary( profiles[ i ], vocabulary ) )
            SetTagVocabulary( vocabulary );
    }
}

/*-------------------------------------------------------------------------*/

CAnimationClipLibrary::~CAnimationClipLibrary()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipLibrary::AddRoot( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CORE::CString root = NormalizePath( vfsPath );
    if ( root.IsNULLOrEmpty() )
        return false;
    MT::CScopeMutex lock( m_lock );
    if ( m_roots.end() != std::find( m_roots.begin(), m_roots.end(), root ) )
        return false;
    m_roots.push_back( root );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipLibrary::RemoveRoot( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CORE::CString root = NormalizePath( vfsPath );
    MT::CScopeMutex lock( m_lock );
    TStringVector::iterator found = std::find( m_roots.begin(), m_roots.end(), root );
    if ( found == m_roots.end() )
        return false;
    m_roots.erase( found );
    TEntryMap::iterator i = m_entries.begin();
    while ( i != m_entries.end() )
    {
        if ( (*i).second->root == root )
            m_entries.erase( i++ );
        else
            ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipLibrary::ObtainRoots( TStringVector& vfsPaths ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    vfsPaths = m_roots;
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipLibrary::Clear( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_roots.clear();
    m_entries.clear();
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipLibrary::Rescan( TStringVector* problems, UInt32* filesRead, bool readAll )
{GUCEF_TRACE;

    MT::CScopeMutex scan( m_scanLock );
    TStringVector roots;
    TEntryMap earlier;
    {
        MT::CScopeMutex lock( m_lock );
        roots = m_roots;
        earlier = m_entries;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    TEntryMap found;
    TStringVector failures;
    UInt32 read = 0;
    for ( size_t r=0; r<roots.size(); ++r )
    {
        VFS::CVFS::TStringVector files;
        if ( !vfs.DirExists( roots[ r ] ) || !vfs.GetFileList( files, roots[ r ], true, true, CORE::CString::Empty ) )
        {
            failures.push_back( roots[ r ] + ": the folder cannot be listed" );
            for ( TEntryMap::const_iterator i=earlier.begin(); i!=earlier.end(); ++i )
                if ( (*i).second->root == roots[ r ] )
                    found.insert( *i );
            continue;
        }
        for ( size_t f=0; f<files.size(); ++f )
        {
            const CORE::CString path = NormalizePath( files[ f ] );
            if ( !HasClipExtension( path ) || found.end() != found.find( path ) )
                continue;
            const UInt64 size = vfs.GetFileSize( path );
            const UInt64 modified = vfs.GetFileModificationTime( path ).ToUnixEpochBasedTicksInMillisecs();
            TEntryMap::const_iterator known = earlier.find( path );
            if ( !readAll && known != earlier.end() && (*known).second->fileSize == size && (*known).second->modificationTimeMs == modified &&
                 (*known).second->root == roots[ r ] )
            {
                found.insert( *known );
                continue;
            }
            CORE::CTSharedPtr< CAnimationClipLibraryEntry, MT::CMutex > entry( GUCEF_NEW CAnimationClipLibraryEntry() );
            entry->path = path;
            entry->root = roots[ r ];
            entry->fileSize = size;
            entry->modificationTimeMs = modified;
            ++read;
            CORE::CString reason;
            if ( !ReadEntry( *entry.GetPointerAlways(), reason ) )
            {
                failures.push_back( path + ": " + reason );
                continue;
            }
            found[ path ] = TAnimationClipLibraryEntryPtr( entry );
        }
    }

    for ( size_t i=0; i<failures.size(); ++i )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClipLibrary: " << failures[ i ] );
    {
        MT::CScopeMutex lock( m_lock );
        // a root that was removed while its files were read leaves nothing behind
        TEntryMap::iterator i = found.begin();
        while ( i != found.end() )
        {
            if ( m_roots.end() == std::find( m_roots.begin(), m_roots.end(), (*i).second->root ) )
                found.erase( i++ );
            else
                ++i;
        }
        m_entries.swap( found );
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClipLibrary: " << static_cast< UInt32 >( m_entries.size() ) << " clips, " << read << " files read" );
    }
    if ( GUCEF_NULL != problems )
        problems->insert( problems->end(), failures.begin(), failures.end() );
    if ( GUCEF_NULL != filesRead )
        *filesRead = read;
    return failures.empty();
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationClipLibrary::GetClipCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return static_cast< UInt32 >( m_entries.size() );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipLibrary::TryGetClip( const CORE::CString& vfsPath, TAnimationClipLibraryEntryPtr& entry ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TEntryMap::const_iterator i = m_entries.find( NormalizePath( vfsPath ) );
    if ( i == m_entries.end() )
        return false;
    entry = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipLibrary::Query( const CORE::CString& profileId, const CORE::CString& tagPrefix, UInt32 flags, const CORE::CString& text, TEntryVector& out ) const
{GUCEF_TRACE;

    out.clear();
    const CORE::CString prefix = CAnimationTagVocabulary::NormalizeTagPath( tagPrefix );
    const CORE::CString inProfile = profileId.IsNULLOrEmpty() ? CORE::CString::Empty : CAnimationTagVocabulary::NormalizeTagPath( profileId ) + "/" + prefix;
    const TStringVector words = text.Lowercase().ReplaceChar( '\t', ' ' ).ParseElements( ' ', false );
    MT::CScopeMutex lock( m_lock );
    for ( TEntryMap::const_iterator i=m_entries.begin(); i!=m_entries.end(); ++i )
    {
        const CAnimationClipLibraryEntry& entry = *(*i).second;
        if ( !profileId.IsNULLOrEmpty() && entry.info.profileId != profileId )
            continue;
        if ( !prefix.IsNULLOrEmpty() && !HasTagAtOrBelow( entry, prefix ) && ( inProfile.IsNULLOrEmpty() || !HasTagAtOrBelow( entry, inProfile ) ) )
            continue;
        if ( PassesFlags( entry, flags ) && HasWords( entry, words ) )
            out.push_back( (*i).second );
    }
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipLibrary::ObtainProfileIds( TStringVector& profileIds ) const
{GUCEF_TRACE;

    CORE::CString::StringSet found;
    {
        MT::CScopeMutex lock( m_lock );
        for ( TEntryMap::const_iterator i=m_entries.begin(); i!=m_entries.end(); ++i )
            if ( !(*i).second->info.profileId.IsNULLOrEmpty() )
                found.insert( (*i).second->info.profileId );
    }
    profileIds.assign( found.begin(), found.end() );
}

/*-------------------------------------------------------------------------*/

void
CAnimationClipLibrary::GetTagTree( const CORE::CString& profileId, TTagNodeVector& nodes ) const
{GUCEF_TRACE;

    TNodeMap tree;
    {
        MT::CScopeMutex lock( m_lock );
        for ( TVocabularyMap::const_iterator v=m_vocabularies.begin(); v!=m_vocabularies.end(); ++v )
        {
            if ( !profileId.IsNULLOrEmpty() && (*v).first != profileId )
                continue;
            TStringVector tags;
            (*v).second.ObtainTags( tags );
            tags.push_back( (*v).first );
            for ( size_t t=0; t<tags.size(); ++t )
            {
                const TStringVector segments = tags[ t ].ParseElements( '/', false );
                GetNode( tree, segments, segments.size() ).canonical = true;
            }
        }
        for ( TEntryMap::const_iterator i=m_entries.begin(); i!=m_entries.end(); ++i )
        {
            const CAnimationClipLibraryEntry& entry = *(*i).second;
            if ( !profileId.IsNULLOrEmpty() && entry.info.profileId != profileId )
                continue;
            CORE::CString::StringSet counted;
            for ( size_t t=0; t<entry.tagPaths.size(); ++t )
            {
                const TStringVector segments = entry.tagPaths[ t ].ParseElements( '/', false );
                for ( size_t s=1; s<=segments.size(); ++s )
                {
                    CAnimationClipTagNode& node = GetNode( tree, segments, s );
                    if ( counted.insert( node.path ).second )
                        ++node.totalCount;
                }
                ++GetNode( tree, segments, segments.size() ).clipCount;
            }
        }
    }
    nodes.clear();
    nodes.reserve( tree.size() );
    for ( TNodeMap::const_iterator n=tree.begin(); n!=tree.end(); ++n )
        nodes.push_back( (*n).second );
    std::sort( nodes.begin(), nodes.end(), SNodeOrder() );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipLibrary::SetTagVocabulary( const CAnimationTagVocabulary& vocabulary )
{GUCEF_TRACE;

    if ( vocabulary.GetProfileId().IsNULLOrEmpty() )
        return false;
    MT::CScopeMutex lock( m_lock );
    m_vocabularies[ vocabulary.GetProfileId() ] = vocabulary;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipLibrary::TryGetTagVocabulary( const CORE::CString& profileId, CAnimationTagVocabulary& vocabulary ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TVocabularyMap::const_iterator i = m_vocabularies.find( profileId );
    if ( i == m_vocabularies.end() )
        return false;
    vocabulary = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationClipLibrary::LoadTagVocabulariesFromVfsPath( const CORE::CString& vfsPath, TStringVector* problems )
{GUCEF_TRACE;

    TStringVector failures;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TStringVector files;
    if ( !vfs.DirExists( vfsPath ) || !vfs.GetFileList( files, vfsPath, true, true, CORE::CString::Empty ) )
        failures.push_back( vfsPath + ": the folder cannot be listed" );
    std::sort( files.begin(), files.end() );
    const CORE::CString extension = CORE::CString( "." ) + CAnimationJsonCodec::TagVocabularyFileExtension;
    for ( size_t f=0; f<files.size(); ++f )
    {
        if ( !files[ f ].Lowercase().EndsWith( extension ) )
            continue;
        VFS::TBasicVfsResourcePtr file = vfs.GetFile( files[ f ], "rb", false );
        CAnimationTagVocabulary vocabulary;
        if ( file.IsNULL() || file->GetAccess().IsNULL() || !CAnimationJsonCodec().ReadTagVocabulary( *file->GetAccess().GetPointerAlways(), vocabulary ) )
            failures.push_back( files[ f ] + ": the vocabulary cannot be read" );
        else
            SetTagVocabulary( vocabulary );
    }
    for ( size_t i=0; i<failures.size(); ++i )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationClipLibrary: " << failures[ i ] );
    if ( GUCEF_NULL != problems )
        problems->insert( problems->end(), failures.begin(), failures.end() );
    return failures.empty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
