/*
 *  gucefANIMATION_TestApp: tests of the gucefANIMATION module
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#include "TestAnimationSupport.h"
#include "TestClipCodecs.h"

#include "TestClipLibrary.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const LibraryMount = "animlib";

/*-------------------------------------------------------------------------*/

static CORE::CString
LibraryDirectory( void )
{
    CORE::CString directory = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( directory, "gucefANIMATION_TestApp_Library" );
    return directory;
}

/*-------------------------------------------------------------------------*/

static bool
MountLibraryDirectory( void )
{
    const CORE::CString directory = LibraryDirectory();
    CORE::CreateDirs( directory );
    return VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( directory, LibraryMount, true, false, LibraryMount );
}

/*-------------------------------------------------------------------------*/

static bool
StoreBytes( const CORE::CString& path, const CORE::CDynamicBuffer& data )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const Int32 slash = path.HasChar( '/', false );
    if ( slash > 0 )
        vfs.CreateDir( path.SubstrToIndex( static_cast< UInt32 >( slash ), true ) );
    return vfs.StoreAsFile( path, data, 0, true );
}

/*-------------------------------------------------------------------------*/

static bool
StoreText( const CORE::CString& path, const CORE::CString& text )
{
    CORE::CDynamicBuffer data;
    data.CopyFrom( text.ByteSize() - 1, text.C_String() );
    return StoreBytes( path, data );
}

/*-------------------------------------------------------------------------*/

/** A small clip: a turn of the hips over the duration. With a profile in role space, else in skeleton space */
static bool
StoreClip( const CORE::CString& path, const char* name, const char* profile, const char* tag, Float32 duration, bool loop, bool rootMotion, bool additive )
{
    CAnimationClip clip;
    CAnimationClipInfo& info = clip.GetInfo();
    info.name = name;
    info.duration = duration;
    info.frameRate = 30.0f;
    info.loop = loop;
    info.space = '\0' == profile[ 0 ] ? ANIMATIONCLIPSPACE_SKELETON : ANIMATIONCLIPSPACE_ROLE;
    info.profileId = profile;
    if ( additive )
        info.additiveKind = ANIMATIONADDITIVEKIND_REFERENCE_FRAME;
    if ( '\0' != tag[ 0 ] )
        info.tags.push_back( tag );
    info.licence = "store:test/1";
    info.source = CORE::CString( "packs/test/" ) + name + ".fbx#Take 001";

    const Float32 times[ 2 ] = { 0.0f, duration };
    const MATH::TFloat32Quaternion keys[ 2 ] = { MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.0f, 0.0f, 1.0f ), MATH::TFloat32Quaternion::FromXYZW( 0.0f, 1.0f, 0.0f, 0.0f ) };
    CRotationTrack rotation;
    if ( !rotation.SetKeyedLinear( times, keys, 2 ) || !clip.AddRotationTrack( "Hips", rotation ) )
        return false;
    if ( rootMotion )
    {
        const Float32 xz[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.5f };
        const Float32 yaw[ 2 ] = { 0.0f, 0.5f };
        if ( !clip.GetRootMotion().Set( 1.0f / duration, 2, xz, GUCEF_NULL, yaw, CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ | CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW ) )
            return false;
    }
    CORE::CDynamicBuffer data;
    CORE::CString reason;
    return CGucAnimBinaryCodec().WriteClipToBuffer( clip, data, reason ) && StoreBytes( path, data );
}

/*-------------------------------------------------------------------------*/

static bool
ReadInfo( const CORE::CDynamicBuffer& file, CAnimationClipInfo& info, UInt32& fileFlags, UInt32& rootFlags, CORE::CString& reason )
{
    CORE::CDynamicBuffer copy;
    copy.CopyFrom( file.GetDataSize(), file.GetConstBufferPtr() );
    CORE::CDynamicBufferAccess access( copy );
    return CGucAnimBinaryCodec().ReadClipInfo( access, info, fileFlags, rootFlags, reason );
}

/*-------------------------------------------------------------------------*/

/** The position in the file of the chunk with the code, from the chunk table; 0 without */
static UInt32
FindChunkData( const CORE::CDynamicBuffer& file, const char* fourCC )
{
    CAnimationChunkReader::TEntryVector entries;
    UInt16 minor = 0;
    UInt32 flags = 0;
    CORE::CString reason;
    if ( !CAnimationChunkReader::ReadTable( file.GetConstBufferPtr(), file.GetDataSize(), file.GetDataSize(), CGucAnimBinaryCodec::Magic, CGucAnimBinaryCodec::VersionMajor, entries, minor, flags, reason ) )
        return 0;
    for ( size_t i=0; i<entries.size(); ++i )
        if ( CAnimationChunkWriter::MakeFourCC( fourCC ) == entries[ i ].fourCC )
            return static_cast< UInt32 >( entries[ i ].offset );
    return 0;
}

/*-------------------------------------------------------------------------*/

static bool
HasClip( const CAnimationClipLibrary::TEntryVector& clips, const char* name )
{
    for ( size_t i=0; i<clips.size(); ++i )
        if ( clips[ i ]->info.name == CORE::CString( name ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

static UInt32
QueryCount( const CAnimationClipLibrary& library, const char* profile, const char* prefix, UInt32 flags = 0, const char* text = "" )
{
    CAnimationClipLibrary::TEntryVector clips;
    library.Query( profile, prefix, flags, text, clips );
    return static_cast< UInt32 >( clips.size() );
}

/*-------------------------------------------------------------------------*/

static const CAnimationClipTagNode*
FindNode( const CAnimationClipLibrary::TTagNodeVector& nodes, const char* path )
{
    for ( size_t i=0; i<nodes.size(); ++i )
        if ( nodes[ i ].path == CORE::CString( path ) )
            return &nodes[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

static bool
SameVocabularies( const CAnimationTagVocabulary& a, const CAnimationTagVocabulary& b )
{
    CAnimationTagVocabulary::TStringVector tags;
    CAnimationTagVocabulary::TStringVector others;
    a.ObtainTags( tags );
    b.ObtainTags( others );
    if ( a.GetProfileId() != b.GetProfileId() || tags != others )
        return false;
    for ( size_t i=0; i<tags.size(); ++i )
    {
        CAnimationTagVocabulary::TStringVector x;
        CAnimationTagVocabulary::TStringVector y;
        if ( !a.TryGetAliases( tags[ i ], x ) || !b.TryGetAliases( tags[ i ], y ) || x != y )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The suggestions for a name as one text, the tags separated by ' ' */
static CORE::CString
Suggest( const CAnimationTagVocabulary& vocabulary, const char* name )
{
    CAnimationTagVocabulary::TStringVector tags;
    vocabulary.SuggestTags( name, tags );
    CORE::CString text;
    for ( size_t i=0; i<tags.size(); ++i )
        text += ( i > 0 ? " " : "" ) + tags[ i ];
    return text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
PerformClipInfoTests( void )
{
    GUCEF_TESTFW_TESTCASE( "ClipLibrary: What a clip is is read without its keys; damage in what is read refuses the file, damage in the keys is not seen" )
    try
    {
        LoadJsonCodecForTests();
        CAnimationClip clip;
        ASSERT_TRUE( BuildFullClip( clip ) );
        CORE::CDynamicBuffer file;
        CORE::CString reason;
        ASSERT_TRUE( CGucAnimBinaryCodec().WriteClipToBuffer( clip, file, reason ) );

        CAnimationClipInfo info;
        UInt32 fileFlags = 0;
        UInt32 rootFlags = 0;
        ASSERT_TRUE( ReadInfo( file, info, fileFlags, rootFlags, reason ) );
        const CAnimationClipInfo& wanted = clip.GetInfo();
        ASSERT_TRUE( info.name == wanted.name && info.duration == wanted.duration && info.frameRate == wanted.frameRate && info.loop );
        ASSERT_TRUE( info.additiveKind == wanted.additiveKind && info.additiveReferenceTime == wanted.additiveReferenceTime && info.additiveReferenceClip == wanted.additiveReferenceClip );
        ASSERT_TRUE( info.space == wanted.space && info.profileId == wanted.profileId && info.skeletonId == wanted.skeletonId && info.skeletonHash == wanted.skeletonHash );
        ASSERT_TRUE( info.tags == wanted.tags && info.licence == wanted.licence && info.source == wanted.source );
        ASSERT_TRUE( 0 != ( fileFlags & CGucAnimBinaryCodec::FILEFLAG_ROOT_MOTION ) && 0 != ( fileFlags & CGucAnimBinaryCodec::FILEFLAG_ROLE_SPACE ) );
        ASSERT_TRUE( CRootMotionTrack::ROOTMOTIONFLAG_ALL == rootFlags );

        // the keys are not read: a damaged key refuses the whole read only
        const UInt32 data = FindChunkData( file, "DATA" );
        const UInt32 provenance = FindChunkData( file, "PROV" );
        const UInt32 tags = FindChunkData( file, "TAGS" );
        ASSERT_TRUE( data > 0 && provenance > 0 && tags > 0 );
        CORE::CDynamicBuffer damaged;
        damaged.CopyFrom( file.GetDataSize(), file.GetConstBufferPtr() );
        static_cast< UInt8* >( damaged.GetBufferPtr() )[ data + 5 ] ^= 0x5A;
        CAnimationClip whole;
        ASSERT_FALSE( CGucAnimBinaryCodec().ReadClipFromMemory( damaged.GetConstBufferPtr(), damaged.GetDataSize(), whole, reason ) );
        ASSERT_TRUE( ReadInfo( damaged, info, fileFlags, rootFlags, reason ) && info.name == wanted.name );

        // what is read is checked, and a refused file leaves the info as it was
        const UInt32 positions[ 2 ] = { provenance, tags };
        for ( UInt32 p=0; p<2; ++p )
        {
            damaged.CopyFrom( file.GetDataSize(), file.GetConstBufferPtr() );
            static_cast< UInt8* >( damaged.GetBufferPtr() )[ positions[ p ] ] ^= 0x5A;
            CAnimationClipInfo untouched;
            untouched.name = "untouched";
            ASSERT_FALSE( ReadInfo( damaged, untouched, fileFlags, rootFlags, reason ) );
            ASSERT_TRUE( "untouched" == untouched.name && !reason.IsNULLOrEmpty() );
        }
        damaged.CopyFrom( file.GetDataSize(), file.GetConstBufferPtr() );
        static_cast< UInt8* >( damaged.GetBufferPtr() )[ 9 ] ^= 0x01;      // the major version
        ASSERT_FALSE( ReadInfo( damaged, info, fileFlags, rootFlags, reason ) );

        // every cut is refused
        for ( UInt32 size=0; size<file.GetDataSize(); size += 7 )
        {
            CORE::CDynamicBuffer cut;
            cut.CopyFrom( size > 0 ? size : 1, file.GetConstBufferPtr() );
            cut.SetDataSize( size );
            ASSERT_FALSE( ReadInfo( cut, info, fileFlags, rootFlags, reason ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformLibraryIndexTests( void )
{
    const CORE::CString root = CORE::CString( LibraryMount ) + "/clips";
    CAnimationClipLibrary library;

    GUCEF_TESTFW_TESTCASE( "ClipLibrary: The clips at and below a VFS folder are indexed and found by profile, tag prefix, flags and text" )
    try
    {
        CORE::DeleteDir( LibraryDirectory(), true );
        ASSERT_TRUE( MountLibraryDirectory() );
        ASSERT_TRUE( StoreClip( root + "/humanoid/locomotion/run/run_forward.gucanim", "run_forward", "humanoid", "humanoid/locomotion/run", 0.8f, true, true, false ) );
        ASSERT_TRUE( StoreClip( root + "/humanoid/locomotion/walk/walk.gucanim", "walk", "humanoid", "Humanoid/Locomotion/Walk", 1.2f, true, true, false ) );
        ASSERT_TRUE( StoreClip( root + "/humanoid/combat/dodge-roll/Dodge Roll.gucanim", "Dodge Roll", "humanoid", "humanoid/combat/dodge-roll", 1.4f, false, false, false ) );
        ASSERT_TRUE( StoreClip( root + "/humanoid/boss/intro.gucanim", "intro", "humanoid", "humanoid/boss/intro", 3.0f, false, false, true ) );
        ASSERT_TRUE( StoreClip( root + "/quadruped/gait/trot/trot.gucanim", "trot", "quadruped", "quadruped/gait/trot", 0.6f, true, false, false ) );
        ASSERT_TRUE( StoreClip( root + "/unsorted/wobble.gucanim", "wobble", "", "", 2.0f, false, false, false ) );
        ASSERT_TRUE( StoreText( root + "/unsorted/broken.gucanim", "this is no clip" ) );
        ASSERT_TRUE( StoreText( root + "/unsorted/readme.txt", "neither is this" ) );

        ASSERT_TRUE( library.AddRoot( root + "/" ) );
        ASSERT_FALSE( library.AddRoot( root ) );
        ASSERT_FALSE( library.AddRoot( CORE::CString::Empty ) );
        ASSERT_TRUE( 0 == library.GetClipCount() );
        CAnimationClipLibrary::TStringVector problems;
        UInt32 filesRead = 0;
        ASSERT_FALSE( library.Rescan( &problems, &filesRead ) );
        ASSERT_TRUE( 1 == problems.size() && problems[ 0 ].HasSubstr( "broken.gucanim", true ) >= 0 );
        ASSERT_TRUE( 6 == library.GetClipCount() && 7 == filesRead );

        ASSERT_TRUE( 6 == QueryCount( library, "", "" ) );
        ASSERT_TRUE( 4 == QueryCount( library, "humanoid", "" ) && 1 == QueryCount( library, "quadruped", "" ) && 0 == QueryCount( library, "bird", "" ) );
        ASSERT_TRUE( 2 == QueryCount( library, "humanoid", "locomotion" ) && 2 == QueryCount( library, "", "humanoid/locomotion" ) );
        ASSERT_TRUE( 2 == QueryCount( library, "humanoid", "Humanoid/Locomotion/" ) );
        ASSERT_TRUE( 0 == QueryCount( library, "", "locomotion" ) && 0 == QueryCount( library, "humanoid", "loco" ) );
        ASSERT_TRUE( 1 == QueryCount( library, "humanoid", "combat/dodge-roll" ) && 1 == QueryCount( library, "quadruped", "gait" ) );

        ASSERT_TRUE( 3 == QueryCount( library, "", "", CAnimationClipLibrary::QUERYFLAG_LOOPING ) && 3 == QueryCount( library, "", "", CAnimationClipLibrary::QUERYFLAG_NOT_LOOPING ) );
        ASSERT_TRUE( 2 == QueryCount( library, "", "", CAnimationClipLibrary::QUERYFLAG_ROOT_MOTION ) && 4 == QueryCount( library, "", "", CAnimationClipLibrary::QUERYFLAG_NO_ROOT_MOTION ) );
        ASSERT_TRUE( 1 == QueryCount( library, "", "", CAnimationClipLibrary::QUERYFLAG_ADDITIVE ) && 5 == QueryCount( library, "", "", CAnimationClipLibrary::QUERYFLAG_NOT_ADDITIVE ) );
        ASSERT_TRUE( 5 == QueryCount( library, "", "", CAnimationClipLibrary::QUERYFLAG_ROLE_SPACE ) && 1 == QueryCount( library, "", "", CAnimationClipLibrary::QUERYFLAG_SKELETON_SPACE ) );
        ASSERT_TRUE( 1 == QueryCount( library, "humanoid", "locomotion", CAnimationClipLibrary::QUERYFLAG_LOOPING | CAnimationClipLibrary::QUERYFLAG_ROOT_MOTION, "WALK" ) );
        ASSERT_TRUE( 1 == QueryCount( library, "", "", 0, "roll dodge" ) && 1 == QueryCount( library, "", "", 0, "unsorted" ) && 0 == QueryCount( library, "", "", 0, "roll walk" ) );
        ASSERT_TRUE( 0 == QueryCount( library, "", "", 0, "animlib" ) );      // the root is not part of the text of a clip

        CAnimationClipLibrary::TEntryVector clips;
        library.Query( "humanoid", "locomotion/run", 0, "", clips );
        ASSERT_TRUE( 1 == clips.size() && HasClip( clips, "run_forward" ) );
        if ( 1 == clips.size() )
        {
            const CAnimationClipLibraryEntry& run = *clips[ 0 ];
            ASSERT_TRUE( run.root == root && run.path == root + "/humanoid/locomotion/run/run_forward.gucanim" && run.fileSize > 0 );
            ASSERT_TRUE( run.info.loop && run.IsRoleSpace() && !run.IsAdditive() && run.HasRootMotion() && "store:test/1" == run.info.licence );
            ASSERT_TRUE( ( CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ | CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW ) == run.rootMotionFlags );
            TAnimationClipLibraryEntryPtr same;
            ASSERT_TRUE( library.TryGetClip( run.path, same ) && same->info.name == run.info.name );
            // what the index gives loads whole
            CORE::CDynamicBuffer data;
            CAnimationClip whole;
            CORE::CString reason;
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( data, run.path ) && CGucAnimBinaryCodec().ReadClipFromMemory( data.GetConstBufferPtr(), data.GetDataSize(), whole, reason ) );
        }

        CAnimationClipLibrary::TStringVector profiles;
        library.ObtainProfileIds( profiles );
        ASSERT_TRUE( 2 == profiles.size() && "humanoid" == profiles[ 0 ] && "quadruped" == profiles[ 1 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipLibrary: The tag tree of a profile holds the tags of its clips with their counts and those of its vocabulary" )
    try
    {
        CAnimationClipLibrary::TTagNodeVector nodes;
        library.GetTagTree( "humanoid", nodes );
        const CAnimationClipTagNode* profile = FindNode( nodes, "humanoid" );
        const CAnimationClipTagNode* locomotion = FindNode( nodes, "humanoid/locomotion" );
        const CAnimationClipTagNode* walk = FindNode( nodes, "humanoid/locomotion/walk" );
        const CAnimationClipTagNode* sprint = FindNode( nodes, "humanoid/locomotion/sprint" );
        const CAnimationClipTagNode* intro = FindNode( nodes, "humanoid/boss/intro" );
        ASSERT_TRUE( GUCEF_NULL != profile && GUCEF_NULL != locomotion && GUCEF_NULL != walk && GUCEF_NULL != sprint && GUCEF_NULL != intro );
        if ( GUCEF_NULL != profile && GUCEF_NULL != locomotion && GUCEF_NULL != walk && GUCEF_NULL != sprint && GUCEF_NULL != intro )
        {
            ASSERT_TRUE( 0 == profile->depth && 4 == profile->totalCount && 0 == profile->clipCount && profile->canonical );
            ASSERT_TRUE( 1 == locomotion->depth && 2 == locomotion->totalCount && 0 == locomotion->clipCount && "locomotion" == locomotion->name );
            ASSERT_TRUE( 1 == walk->clipCount && 1 == walk->totalCount && walk->canonical );
            ASSERT_TRUE( 0 == sprint->totalCount && sprint->canonical );
            ASSERT_TRUE( 1 == intro->clipCount && !intro->canonical && 2 == intro->depth );
        }
        ASSERT_TRUE( GUCEF_NULL == FindNode( nodes, "quadruped/gait/trot" ) );
        // a node is ahead of those below it, and those follow it
        for ( size_t i=0; i<nodes.size(); ++i )
            ASSERT_TRUE( 0 == i ? 0 == nodes[ i ].depth : nodes[ i ].depth <= nodes[ i-1 ].depth + 1 );

        library.GetTagTree( "", nodes );
        ASSERT_TRUE( GUCEF_NULL != FindNode( nodes, "quadruped/gait/trot" ) && GUCEF_NULL != FindNode( nodes, "serpent/locomotion/slither" ) );
        CAnimationClipLibrary bare( false );
        bare.GetTagTree( "humanoid", nodes );
        ASSERT_TRUE( nodes.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipLibrary: A rescan reads what is new or changed and drops what is gone; a root that cannot be listed keeps its clips" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        UInt32 filesRead = 99;
        CAnimationClipLibrary::TStringVector problems;
        ASSERT_FALSE( library.Rescan( &problems, &filesRead ) );
        ASSERT_TRUE( 1 == filesRead && 1 == problems.size() && 6 == library.GetClipCount() );      // the broken file is tried again
        ASSERT_TRUE( vfs.DeleteFile( root + "/unsorted/broken.gucanim", false ) );
        ASSERT_TRUE( library.Rescan( GUCEF_NULL, &filesRead ) && 0 == filesRead );

        const CORE::CString walkPath = root + "/humanoid/locomotion/walk/walk.gucanim";
        TAnimationClipLibraryEntryPtr before;
        ASSERT_TRUE( library.TryGetClip( walkPath, before ) );
        ASSERT_TRUE( StoreClip( walkPath, "walk slowly", "humanoid", "humanoid/locomotion/walk", 2.4f, true, false, false ) );
        ASSERT_TRUE( StoreClip( root + "/humanoid/emote/wave.gucanim", "wave", "humanoid", "humanoid/emote/wave", 1.0f, false, false, false ) );
        ASSERT_TRUE( vfs.DeleteFile( root + "/quadruped/gait/trot/trot.gucanim", false ) );
        ASSERT_TRUE( library.Rescan( GUCEF_NULL, &filesRead ) );
        ASSERT_TRUE( 2 == filesRead && 6 == library.GetClipCount() );
        TAnimationClipLibraryEntryPtr after;
        ASSERT_TRUE( library.TryGetClip( walkPath, after ) && "walk slowly" == after->info.name && !after->HasRootMotion() );
        ASSERT_TRUE( !before.IsNULL() && "walk" == before->info.name );                              // what was handed out stays
        ASSERT_TRUE( 0 == QueryCount( library, "quadruped", "" ) && 1 == QueryCount( library, "humanoid", "emote" ) );
        ASSERT_TRUE( library.Rescan( GUCEF_NULL, &filesRead, true ) && 6 == filesRead );

        // a second root, one that is not there, and a mount that goes away
        ASSERT_TRUE( StoreClip( CORE::CString( LibraryMount ) + "/more/jump.gucanim", "jump", "humanoid", "humanoid/locomotion/jump", 1.0f, false, false, false ) );
        ASSERT_TRUE( library.AddRoot( CORE::CString( LibraryMount ) + "/more" ) );
        ASSERT_TRUE( library.AddRoot( CORE::CString( LibraryMount ) + "/nothere" ) );
        problems.clear();
        ASSERT_FALSE( library.Rescan( &problems, &filesRead ) );
        ASSERT_TRUE( 1 == problems.size() && 1 == filesRead && 7 == library.GetClipCount() );
        ASSERT_TRUE( library.RemoveRoot( CORE::CString( LibraryMount ) + "/nothere" ) );
        ASSERT_TRUE( vfs.UnmountArchiveByName( LibraryMount ) );
        problems.clear();
        ASSERT_FALSE( library.Rescan( &problems ) );
        ASSERT_TRUE( 2 == problems.size() && 7 == library.GetClipCount() );
        ASSERT_TRUE( MountLibraryDirectory() );
        ASSERT_TRUE( library.Rescan( GUCEF_NULL, &filesRead ) && 0 == filesRead && 7 == library.GetClipCount() );

        ASSERT_TRUE( library.RemoveRoot( root ) );
        ASSERT_TRUE( 1 == library.GetClipCount() );
        ASSERT_FALSE( library.RemoveRoot( root ) );
        library.Clear();
        CAnimationClipLibrary::TStringVector roots;
        library.ObtainRoots( roots );
        ASSERT_TRUE( 0 == library.GetClipCount() && roots.empty() && library.Rescan() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( LibraryMount );
}

/*-------------------------------------------------------------------------*/

static void
PerformTagVocabularyTests( void )
{
    GUCEF_TESTFW_TESTCASE( "ClipLibrary: The delivered tag vocabularies, and what they make of tags and of the names of files and takes" )
    try
    {
        CORE::CString::StringVector profiles;
        CAnimationTagBuiltInData::ObtainProfileIds( profiles );
        ASSERT_TRUE( 4 == profiles.size() );
        CAnimationTagVocabulary humanoid;
        CAnimationTagVocabulary quadruped;
        CAnimationTagVocabulary none;
        ASSERT_TRUE( CAnimationTagBuiltInData::CreateVocabulary( "humanoid", humanoid ) && CAnimationTagBuiltInData::CreateVocabulary( "quadruped", quadruped ) );
        ASSERT_FALSE( CAnimationTagBuiltInData::CreateVocabulary( "custom", none ) );
        ASSERT_TRUE( humanoid.Contains( "humanoid/locomotion/run" ) && humanoid.Contains( "combat/dodge-roll" ) && quadruped.Contains( "quadruped/gait/trot" ) );
        ASSERT_FALSE( humanoid.Contains( "humanoid/gait/trot" ) );

        CORE::CString canonical;
        ASSERT_TRUE( humanoid.Canonicalize( "Humanoid/Locomotion/Jog", canonical ) && "humanoid/locomotion/run" == canonical );
        ASSERT_TRUE( humanoid.Canonicalize( "loco\\Running", canonical ) && "humanoid/locomotion/run" == canonical );
        ASSERT_TRUE( humanoid.Canonicalize( "fight/Dodge_Roll", canonical ) && "humanoid/combat/dodge-roll" == canonical );
        ASSERT_FALSE( humanoid.Canonicalize( "Boss/Big Intro", canonical ) );
        ASSERT_TRUE( "boss/big-intro" == canonical );
        ASSERT_TRUE( "a-b/c" == CAnimationTagVocabulary::NormalizeTagPath( "//A  B/./C_/" ) );

        CORE::CString::StringVector words;
        CAnimationTagVocabulary::SplitWords( "Armature|NPCRunForward_01", words );
        ASSERT_TRUE( 5 == words.size() && "armature" == words[ 0 ] && "npc" == words[ 1 ] && "run" == words[ 2 ] && "forward" == words[ 3 ] && "01" == words[ 4 ] );

        ASSERT_TRUE( "humanoid/combat/dodge-roll" == Suggest( humanoid, "Armature|Dodge_Roll_Back" ) );
        ASSERT_TRUE( "humanoid/combat/dodge-roll" == Suggest( humanoid, "dodgeroll" ) );
        ASSERT_TRUE( "humanoid/combat/dodge" == Suggest( humanoid, "DodgeLeft" ) );
        ASSERT_TRUE( "humanoid/locomotion/run" == Suggest( humanoid, "RunForward" ) );
        ASSERT_TRUE( "humanoid/locomotion/walk" == Suggest( humanoid, "walk01" ) );
        ASSERT_TRUE( "humanoid/locomotion/jump humanoid/locomotion/land" == Suggest( humanoid, "jump_land" ) );
        ASSERT_TRUE( "humanoid/interaction/stand-up" == Suggest( humanoid, "Get Up" ) );
        ASSERT_TRUE( "humanoid/idle/look-around" == Suggest( humanoid, "Idle_LookAround" ) );
        ASSERT_TRUE( "quadruped/gait/trot" == Suggest( quadruped, "Horse|Trot" ) );
        ASSERT_TRUE( Suggest( humanoid, "Take 001" ).IsNULLOrEmpty() && Suggest( humanoid, "" ).IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClipLibrary: Tag vocabularies are JSON documents; the data files of the module hold the compiled-in ones" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.MountModuleData( "gucefANIMATION" ) );
        CAnimationClipLibrary library( false );
        CAnimationClipLibrary::TStringVector problems;
        ASSERT_TRUE( library.LoadTagVocabulariesFromVfsPath( "gucefANIMATION/tagvocabularies", &problems ) && problems.empty() );
        CORE::CString::StringVector profiles;
        CAnimationTagBuiltInData::ObtainProfileIds( profiles );
        for ( size_t i=0; i<profiles.size(); ++i )
        {
            CAnimationTagVocabulary builtIn;
            CAnimationTagVocabulary file;
            ASSERT_TRUE( CAnimationTagBuiltInData::CreateVocabulary( profiles[ i ], builtIn ) && library.TryGetTagVocabulary( profiles[ i ], file ) );
            ASSERT_TRUE( SameVocabularies( builtIn, file ) );

            CORE::CDynamicBuffer text;
            {
                CORE::CDynamicBufferAccess access( &text, false );
                ASSERT_TRUE( CAnimationJsonCodec().WriteTagVocabulary( builtIn, access ) );
            }
            CORE::CDynamicBufferAccess access( text );
            CAnimationTagVocabulary back;
            ASSERT_TRUE( CAnimationJsonCodec().ReadTagVocabulary( access, back ) && SameVocabularies( builtIn, back ) );
        }

        ASSERT_TRUE( MountLibraryDirectory() );
        const CORE::CString folder = CORE::CString( LibraryMount ) + "/vocabularies";
        ASSERT_TRUE( StoreText( folder + "/boss.tags.json", "{ \"format\": \"tagvocabulary\", \"version\": 1, \"profile\": \"Boss\", \"tags\": { \"intro\": [ \"entrance\" ] } }" ) );
        ASSERT_TRUE( StoreText( folder + "/bad.tags.json", "{ \"format\": \"tagvocabulary\", \"version\": 1, \"tags\": {} }" ) );
        problems.clear();
        ASSERT_FALSE( library.LoadTagVocabulariesFromVfsPath( folder, &problems ) );
        CAnimationTagVocabulary boss;
        ASSERT_TRUE( 1 == problems.size() && library.TryGetTagVocabulary( "boss", boss ) && 1 == boss.GetTagCount() && "boss/intro" == Suggest( boss, "TheEntrance" ) );
        ASSERT_FALSE( library.LoadTagVocabulariesFromVfsPath( folder + "/nothere" ) );
        vfs.UnmountArchiveByName( LibraryMount );
        CORE::DeleteDir( LibraryDirectory(), true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformClipLibraryTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ClipLibrary" );

    PerformClipInfoTests();
    PerformLibraryIndexTests();
    PerformTagVocabularyTests();
}

/*-------------------------------------------------------------------------*/
