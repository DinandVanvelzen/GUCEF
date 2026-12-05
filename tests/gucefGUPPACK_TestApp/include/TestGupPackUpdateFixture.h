/*
 *  gucefGUPPACK_TestApp: tests of the guppack library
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


#ifndef GUCEF_GUPPACK_TESTAPP_TESTGUPPACKUPDATEFIXTURE_H
#define GUCEF_GUPPACK_TESTAPP_TESTGUPPACKUPDATEFIXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_GUPPACK_H
#include "gucefGUPPACK.h"
#define GUCEF_GUPPACK_H
#endif /* GUCEF_GUPPACK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H
#include "gucefGUPPACK_CGupPackDeltaGenerator.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEROOTSOURCE_H
#include "gucefGUPPACK_CGupPackNativeRootSource.h"
#define GUCEF_GUPPACK_CGUPPACKNATIVEROOTSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#include "gucefGUPPACK_CGupPackPackRootSource.h"
#define GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H
#include "gucefGUPPACK_CGupPackSingleFileSink.h"
#define GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H
#endif /* GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H
#include "gucefGUPPACK_CGupPackContentDigester.h"
#define GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H
#endif /* GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H
#include "gucefGUPPACK_CGupPackFileVolumeSink.h"
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H
#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      THE FIXTURE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The data that the tests of the updater, the layers and the compaction share: four versions of the content of a pack,
 *  as directories and as signed packs, and the delta packs between consecutive versions, made from the directories and
 *  from the packs. Every kind of change is in it: files that change in the middle, grow, are added, deleted and added
 *  again in a later version, empty directories that come and go, and a file that stays as it is.
 */
namespace GUPPACKFIXTURE {

using namespace GUCEF;
using namespace GUCEF::GUPPACK;

struct SKeys
{
    UInt8 seed[ 32 ];
    UInt8 publicKey[ 32 ];
    UInt8 otherSeed[ 32 ];
    UInt8 otherPublicKey[ 32 ];
    UInt8 titleId[ 16 ];
    UInt8 packId[ 16 ];
    UInt8 otherPackId[ 16 ];
    bool ready;

    SKeys( void ) : ready( false )
    {
        for ( int i = 0; i < 32; ++i )
        {
            seed[ i ] = (UInt8) ( 31 + i );
            otherSeed[ i ] = (UInt8) ( 97 + 3 * i );
        }
        for ( int i = 0; i < 16; ++i )
        {
            titleId[ i ] = (UInt8) ( 110 + i );
            packId[ i ] = (UInt8) ( 200 + i );
            otherPackId[ i ] = (UInt8) ( 20 + i );
        }
        ready = CGupPackCrypto::SignaturePublicKey( seed, publicKey ) && CGupPackCrypto::SignaturePublicKey( otherSeed, otherPublicKey );
    }
};

struct SFile
{
    CORE::CString path;
    CORE::CDynamicBuffer data;
    UInt64 modified;
};

typedef GUCEF::vector< SFile > TFiles;
typedef GUCEF::vector< CORE::CString > TNames;

/*-------------------------------------------------------------------------*/

inline CORE::CDynamicBuffer
MakeText( UInt32 size, UInt32 salt )
{
    CORE::CDynamicBuffer buffer;
    UInt32 line = 0;
    while ( buffer.GetDataSize() < size )
    {
        const CORE::CString text = "line " + CORE::UInt32ToString( line ) + " of the update test text, salt " + CORE::UInt32ToString( salt ) + "\n";
        buffer.Append( text.C_String(), text.Length() );
        ++line;
    }
    buffer.SetDataSize( size );
    return buffer;
}

/*-------------------------------------------------------------------------*/

inline CORE::CDynamicBuffer
MakeRandom( UInt32 size, UInt32 seed )
{
    CORE::CDynamicBuffer buffer( size, true );
    UInt32 x = seed * 2654435761u + 12345u;
    for ( UInt32 i = 0; i < size; ++i )
    {
        x = x * 1664525u + 1013904223u;
        const UInt8 byte = (UInt8) ( x >> 24 );
        buffer.Append( &byte, 1 );
    }
    return buffer;
}

/*-------------------------------------------------------------------------*/

inline CORE::CDynamicBuffer
Splice( const CORE::CDynamicBuffer& content, UInt32 at, const CORE::CDynamicBuffer& insert, UInt32 remove )
{
    CORE::CDynamicBuffer result( content.GetDataSize() + insert.GetDataSize(), true );
    const UInt8* bytes = static_cast< const UInt8* >( content.GetConstBufferPtr() );
    result.Append( bytes, at );
    if ( insert.GetDataSize() > 0 )
        result.Append( insert.GetConstBufferPtr(), insert.GetDataSize() );
    result.Append( bytes + at + remove, content.GetDataSize() - at - remove );
    return result;
}

/*-------------------------------------------------------------------------*/

inline void
AddFile( TFiles& files, const CORE::CString& path, const CORE::CDynamicBuffer& data, UInt64 modified = 0 )
{
    SFile file;
    file.path = path;
    file.data = data;
    file.modified = modified;
    files.push_back( file );
}

/*-------------------------------------------------------------------------*/

inline bool
ReadFileBytes( const CORE::CString& path, CORE::CDynamicBuffer& bytes )
{
    CORE::CFileAccess file( path, "rb" );
    if ( !file.Opened() )
        return false;
    bytes.Clear();
    return bytes.Append( file ) == file.GetSize();
}

/*-------------------------------------------------------------------------*/

inline bool
WriteFileBytes( const CORE::CString& path, const CORE::CDynamicBuffer& bytes )
{
    CORE::CreateDirs( CORE::StripFilename( path ) );
    CORE::CFileAccess file( path, "wb" );
    if ( !file.Opened() )
        return false;
    return bytes.GetDataSize() == file.Write( bytes.GetConstBufferPtr(), 1, bytes.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

inline CORE::CString
HexText( const UInt8* bytes, UInt32 count )
{
    static const char digits[] = "0123456789abcdef";
    CORE::CString text;
    for ( UInt32 i = 0; i < count; ++i )
    {
        text += CORE::CString( digits + ( bytes[ i ] >> 4 ), 1 );
        text += CORE::CString( digits + ( bytes[ i ] & 15 ), 1 );
    }
    return text;
}

/*-------------------------------------------------------------------------*/

inline CGupPackBuilderSettings
PackSettings( const SKeys& keys, UInt64 generation, UInt32 blockSizeLog2 )
{
    CGupPackBuilderSettings settings;
    settings.SetPackName( "updatetest" );
    settings.SetPackId( keys.packId );
    settings.SetTitleId( keys.titleId );
    settings.SetGeneration( generation );
    settings.SetBlockSizeLog2( blockSizeLog2 );
    settings.GetSecurity().SetSign( true );
    settings.GetSecurity().SetSigningSeed( keys.seed );
    settings.GetSecurity().SetChannel( 1 );
    settings.GetSecurity().SetClaimedProfile( 1 );
    return settings;
}

/*-------------------------------------------------------------------------*/

/** builds a pack; with a volume limit the pack has the split layout, with its volumes next to the index file */
inline bool
BuildPackFiles( const CORE::CString& path, CGupPackBuilderSettings settings, const TFiles& files, const TNames& emptyDirs, UInt64 volumeLimit = 0 )
{
    CGupPackFileVolumeSink sink( path );
    if ( volumeLimit != 0 )
    {
        settings.SetVolumeSink( &sink );
        settings.SetMaxVolumeSize( volumeLimit );
    }
    CORE::CFileAccess output( path, "wb" );
    if ( !output.Opened() )
        return false;
    CGupPackBuilder builder( output, settings );
    for ( size_t i = 0; i < files.size(); ++i )
    {
        CGupPackEntrySettings entry;
        entry.SetScope( GUPPACK_SCOPE_NONE );
        entry.SetModificationTimeMs( files[ i ].modified );
        if ( !builder.AddEntry( files[ i ].path, files[ i ].data.GetConstBufferPtr(), files[ i ].data.GetDataSize(), entry ) )
            return false;
    }
    for ( size_t i = 0; i < emptyDirs.size(); ++i )
        if ( !builder.AddDirectory( emptyDirs[ i ] ) )
            return false;
    return builder.Finish();
}

/*-------------------------------------------------------------------------*/

inline bool
WriteDirectory( const CORE::CString& root, const TFiles& files, const TNames& emptyDirs )
{
    CORE::DeleteDir( root, true );
    CORE::CreateDirs( root );
    for ( size_t i = 0; i < files.size(); ++i )
        if ( !WriteFileBytes( CORE::CombinePath( root, files[ i ].path ), files[ i ].data ) )
            return false;
    for ( size_t i = 0; i < emptyDirs.size(); ++i )
        CORE::CreateDirs( CORE::CombinePath( root, emptyDirs[ i ] ) );
    return true;
}

/*-------------------------------------------------------------------------*/

inline CGupPackTrustPolicy
Policy( const SKeys& keys )
{
    CGupPackTrustPolicy policy;
    policy.SetRequiredProfile( 1 );
    policy.AddTrustAnchor( keys.publicKey, 1 );
    return policy;
}

/*-------------------------------------------------------------------------*/

inline TGupPackReaderPtr
OpenPack( const CORE::CString& path, const CGupPackTrustPolicy* policy )
{
    CORE::IOAccessPtr file = CGupPackNativeFileAccess::Make()->OpenForRead( path );
    if ( file.IsNULL() )
        return TGupPackReaderPtr();
    TGupPackReaderPtr reader( GUCEF_NEW CGupPackReader() );
    if ( !reader->Load( file, SGupPackLimits(), policy, TGupPackVolumeOpenerPtr( GUCEF_NEW CGupPackFileVolumeOpener( path ) ) ) )
        return TGupPackReaderPtr();
    return reader;
}

/*-------------------------------------------------------------------------*/

inline CGupPackDeltaSettings
DeltaSettings( const SKeys& keys, UInt64 baseGeneration )
{
    CGupPackDeltaSettings settings;
    settings.GetBuilder().SetPackId( keys.packId );
    settings.GetBuilder().SetTitleId( keys.titleId );
    settings.GetBuilder().SetBlockSizeLog2( 14 );
    settings.GetBuilder().GetSecurity().SetSign( true );
    settings.GetBuilder().GetSecurity().SetSigningSeed( keys.seed );
    settings.GetBuilder().GetSecurity().SetChannel( 1 );
    settings.SetBaseGeneration( baseGeneration );
    settings.SetResultGeneration( baseGeneration + 1 );
    return settings;
}

/*-------------------------------------------------------------------------*/

inline bool
MakeDelta( IGupPackRootSource& base, IGupPackRootSource& result, const CGupPackDeltaSettings& settings, const CORE::CString& path )
{
    CGupPackSingleFileSink sink( path );
    CGupPackDeltaGenerator generator;
    CGupPackDeltaStatistics stats;
    const bool ok = generator.Generate( base, result, settings, sink, stats );
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MakeDelta: " << generator.GetErrorMessage() );
    return ok;
}

/*-------------------------------------------------------------------------*/

/** one text for the content of a root: the files with their size and digest, and the directories that hold nothing */
inline CORE::CString
SnapshotOfRoot( IGupPackRootSource& root )
{
    IGupPackRootSource::TEntryVector entries;
    if ( !root.Enumerate( entries ) )
        return "ENUMERATE FAILED";
    CGupPackContentDigester digester( root, false );
    GUCEF::vector< CORE::CString > files;
    GUCEF::set< CORE::CString > parents;
    for ( size_t i = 0; i < entries.size(); ++i )
    {
        if ( !entries[ i ].GetDirectory() )
            files.push_back( entries[ i ].GetPath() );
        for ( UInt32 c = 0; c < entries[ i ].GetPath().Length(); ++c )
            if ( entries[ i ].GetPath().C_String()[ c ] == '/' )
                parents.insert( CORE::CString( entries[ i ].GetPath().C_String(), c ) );
    }
    if ( !digester.Compute( files ) )
        return "DIGEST FAILED";
    GUCEF::map< CORE::CString, CORE::CString > lines;
    for ( size_t i = 0; i < entries.size(); ++i )
    {
        const CORE::CString& path = entries[ i ].GetPath();
        if ( entries[ i ].GetDirectory() )
        {
            if ( parents.find( path ) == parents.end() )
                lines[ path ] = "directory";
            continue;
        }
        UInt8 digest[ 32 ];
        digester.Get( path, digest );
        lines[ path ] = CORE::UInt64ToString( entries[ i ].GetSize() ) + " " + HexText( digest, 32 );
    }
    CORE::CString text;
    for ( GUCEF::map< CORE::CString, CORE::CString >::const_iterator l = lines.begin(); l != lines.end(); ++l )
        text += (*l).first + " " + (*l).second + "\n";
    return text;
}

/*-------------------------------------------------------------------------*/

inline CORE::CString
SnapshotOfDirectory( const CORE::CString& path )
{
    CGupPackNativeRootSource root( path );
    return SnapshotOfRoot( root );
}

/*-------------------------------------------------------------------------*/

inline CORE::CString
SnapshotOfPack( const CORE::CString& path, const CGupPackTrustPolicy* policy )
{
    TGupPackReaderPtr reader = OpenPack( path, policy );
    if ( reader.IsNULL() )
        return "PACK NOT LOADED";
    CGupPackPackRootSource root( reader, "pack" );
    return SnapshotOfRoot( root );
}

/*-------------------------------------------------------------------------*/

/** every file below a directory, with its size, as a text; what lies around a pack or a tree after an update */
inline CORE::CString
ListFiles( const CORE::CString& directory )
{
    GUCEF::map< CORE::CString, CORE::CString > lines;
    CORE::CFileSystemIterator iterator;
    if ( iterator.FindFirst( directory ) )
    {
        do
        {
            lines[ iterator.GetResourceName() ] = iterator.IsADirectory() ? CORE::CString( "dir" ) : CORE::CString( "file" );
        }
        while ( iterator.FindNext() );
        iterator.FindClose();
    }
    CORE::CString text;
    for ( GUCEF::map< CORE::CString, CORE::CString >::const_iterator l = lines.begin(); l != lines.end(); ++l )
        text += (*l).first + " " + (*l).second + "\n";
    return text;
}

/*-------------------------------------------------------------------------*/

/** the bytes of all the files of a directory (no sub directories), for comparing what an update left with what it started from */
inline CORE::CString
FileBytesDigest( const CORE::CString& path )
{
    CORE::CDynamicBuffer bytes;
    if ( !ReadFileBytes( path, bytes ) )
        return "MISSING";
    UInt8 digest[ 32 ];
    CORE::CSha256::Hash( bytes.GetConstBufferPtr(), bytes.GetDataSize(), digest );
    return HexText( digest, 32 );
}

/*-------------------------------------------------------------------------*/

/** the four versions: files, empty directories, directories, packs and deltas */
struct SVersions
{
    SKeys keys;
    CORE::CString root;
    TFiles files[ 4 ];
    TNames empty[ 4 ];
    CORE::CString dirs[ 4 ];            /**< the directories of the versions */
    CORE::CString packs[ 4 ];           /**< the signed packs of the versions, generation 1 to 4 */
    CORE::CString packDeltas[ 3 ];      /**< the deltas between the packs: 1 to 2, 2 to 3, 3 to 4 */
    CORE::CString dirDeltas[ 3 ];       /**< the deltas between the directories */
    CGupPackTrustPolicy policy;

    SVersions( void ) : keys(), root(), policy() {}
};

/*-------------------------------------------------------------------------*/

inline bool
BuildVersions( SVersions& v, const CORE::CString& root, UInt64 volumeLimit = 0 )
{
    v.root = root;
    v.policy = Policy( v.keys );
    CORE::DeleteDir( root, true );
    CORE::CreateDirs( root );

    const CORE::CDynamicBuffer readme = MakeText( 30000, 1 );
    const CORE::CDynamicBuffer big = MakeRandom( 300000, 2 );
    const CORE::CDynamicBuffer keep = MakeRandom( 70000, 3 );
    const CORE::CDynamicBuffer added = MakeRandom( 90000, 4 );
    const CORE::CDynamicBuffer deepX = MakeText( 2000, 5 );

    AddFile( v.files[ 0 ], "docs/readme.txt", readme, 1000 );
    AddFile( v.files[ 0 ], "data/big.bin", big );
    AddFile( v.files[ 0 ], "data/keep.bin", keep, 2000 );
    AddFile( v.files[ 0 ], "old/gone.txt", MakeText( 5000, 6 ) );
    AddFile( v.files[ 0 ], "sub/deep/x.txt", deepX );
    v.empty[ 0 ].push_back( "emptyA" );

    const CORE::CDynamicBuffer readme2 = Splice( readme, 15000, MakeText( 300, 7 ), 0 );
    AddFile( v.files[ 1 ], "docs/readme.txt", readme2, 1000 );
    AddFile( v.files[ 1 ], "data/big.bin", Splice( big, 300000, MakeRandom( 20000, 8 ), 0 ) );
    AddFile( v.files[ 1 ], "data/keep.bin", keep, 2000 );
    AddFile( v.files[ 1 ], "new/added.bin", added );
    AddFile( v.files[ 1 ], "sub/deep/x.txt", deepX );
    v.empty[ 1 ].push_back( "emptyA" );
    v.empty[ 1 ].push_back( "emptyB" );

    const CORE::CDynamicBuffer readme3 = Splice( readme2, 100, MakeText( 200, 9 ), 50 );
    AddFile( v.files[ 2 ], "docs/readme.txt", readme3, 1000 );
    AddFile( v.files[ 2 ], "data/big.bin", Splice( big, 300000, MakeRandom( 20000, 8 ), 0 ) );
    AddFile( v.files[ 2 ], "new/added.bin", added );
    AddFile( v.files[ 2 ], "old/gone.txt", MakeText( 5000, 10 ) );
    AddFile( v.files[ 2 ], "sub/deep/x.txt", deepX );
    v.empty[ 2 ].push_back( "emptyB" );

    AddFile( v.files[ 3 ], "docs/readme.txt", readme3, 1000 );
    AddFile( v.files[ 3 ], "data/big.bin", Splice( big, 300000, MakeRandom( 20000, 8 ), 0 ) );
    AddFile( v.files[ 3 ], "old/gone.txt", MakeText( 5000, 10 ) );
    AddFile( v.files[ 3 ], "sub/deep/x.txt", MakeText( 2500, 11 ) );
    AddFile( v.files[ 3 ], "tail.txt", MakeText( 700, 12 ) );
    v.empty[ 3 ].push_back( "emptyB" );

    for ( UInt32 i = 0; i < 4; ++i )
    {
        const CORE::CString name = "v" + CORE::UInt32ToString( i + 1 );
        v.dirs[ i ] = CORE::CombinePath( root, name );
        v.packs[ i ] = CORE::CombinePath( root, name + ".guppack" );
        if ( !WriteDirectory( v.dirs[ i ], v.files[ i ], v.empty[ i ] ) )
            return false;
        if ( !BuildPackFiles( v.packs[ i ], PackSettings( v.keys, i + 1, 14 ), v.files[ i ], v.empty[ i ], volumeLimit ) )
            return false;
    }
    for ( UInt32 i = 0; i < 3; ++i )
    {
        const CORE::CString name = CORE::UInt32ToString( i + 1 ) + CORE::UInt32ToString( i + 2 );
        v.packDeltas[ i ] = CORE::CombinePath( root, "p" + name + ".guppackdelta" );
        v.dirDeltas[ i ] = CORE::CombinePath( root, "d" + name + ".guppackdelta" );
        TGupPackReaderPtr base = OpenPack( v.packs[ i ], &v.policy );
        TGupPackReaderPtr result = OpenPack( v.packs[ i + 1 ], &v.policy );
        if ( base.IsNULL() || result.IsNULL() )
            return false;
        CGupPackPackRootSource baseRoot( base, "base" ), resultRoot( result, "result" );
        if ( !MakeDelta( baseRoot, resultRoot, DeltaSettings( v.keys, i + 1 ), v.packDeltas[ i ] ) )
            return false;
        CGupPackNativeRootSource baseDir( v.dirs[ i ] ), resultDir( v.dirs[ i + 1 ] );
        if ( !MakeDelta( baseDir, resultDir, DeltaSettings( v.keys, i + 1 ), v.dirDeltas[ i ] ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

inline TGupPackDeltaReaderPtr
LoadDelta( const CORE::CString& path, const CGupPackTrustPolicy& policy )
{
    TGupPackDeltaReaderPtr delta( GUCEF_NEW CGupPackDeltaReader() );
    if ( !delta->LoadFromFile( TGupPackFileAccessPtr(), path, &policy ) )
        return TGupPackDeltaReaderPtr();
    return delta;
}

/*-------------------------------------------------------------------------*/

/** copies a directory tree, the files and the empty directories */
inline bool
CopyTree( const CORE::CString& from, const CORE::CString& to )
{
    CORE::DeleteDir( to, true );
    CORE::CreateDirs( to );
    CGupPackNativeRootSource root( from );
    IGupPackRootSource::TEntryVector entries;
    if ( !root.Enumerate( entries ) )
        return false;
    for ( size_t i = 0; i < entries.size(); ++i )
    {
        const CORE::CString target = CORE::CombinePath( to, entries[ i ].GetPath() );
        if ( entries[ i ].GetDirectory() )
        {
            CORE::CreateDirs( target );
            continue;
        }
        CORE::IOAccessPtr input = root.OpenFile( entries[ i ].GetPath() );
        if ( input.IsNULL() )
            return false;
        CORE::CDynamicBuffer bytes;
        bytes.Append( *input );
        if ( !WriteFileBytes( target, bytes ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** copies the files that make a pack: the index file and the volumes next to it */
inline void
CopyPackFiles( const CORE::CString& from, const CORE::CString& to )
{
    CORE::CDynamicBuffer bytes;
    if ( ReadFileBytes( from, bytes ) )
        WriteFileBytes( to, bytes );
    CGupPackFileVolumeOpener source( from ), target( to );
    for ( UInt32 v = 0; v < 64; ++v )
    {
        CORE::CDynamicBuffer volume;
        if ( !ReadFileBytes( source.GetVolumePath( v ), volume ) )
            break;
        WriteFileBytes( target.GetVolumePath( v ), volume );
    }
}

/*-------------------------------------------------------------------------*/

/** removes the files that make a pack, and the work files of an update */
inline void
RemovePackFiles( const CORE::CString& path )
{
    CORE::DeleteFile( path );
    CGupPackFileVolumeOpener opener( path );
    for ( UInt32 v = 0; v < 64; ++v )
        CORE::DeleteFile( opener.GetVolumePath( v ) );
    CORE::DeleteFile( CGupPackUpdateJournal::MakeJournalPath( path ) );
    CORE::DeleteDir( CGupPackUpdateJournal::MakeStagePath( path ), true );
    CORE::DeleteDir( CGupPackUpdateJournal::MakeBackupPath( path ), true );
}

/*-------------------------------------------------------------------------*/

inline bool
NoWorkFiles( const CORE::CString& path )
{
    return !CORE::FileExists( CGupPackUpdateJournal::MakeJournalPath( path ) ) &&
           !CORE::DirExists( CGupPackUpdateJournal::MakeStagePath( path ) ) &&
           !CORE::DirExists( CGupPackUpdateJournal::MakeBackupPath( path ) );
}

}   // namespace GUPPACKFIXTURE

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_TESTAPP_TESTGUPPACKUPDATEFIXTURE_H ? */
