/*
 *  gucefANIMATION_TestApp: GUCEF test application for the Animation module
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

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

#include "TestResourceLoader.h"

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

static const char* const MountName = "animtest";

/*-------------------------------------------------------------------------*/

/** A fresh directory of the test application mounted as "animtest" */
static bool
MountWorkDirectory( void )
{
    CORE::CString directory = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( directory, "gucefANIMATION_TestApp_Work" );
    CORE::CreateDirs( directory );
    return VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( directory, MountName, true, false, MountName );
}

/*-------------------------------------------------------------------------*/

static bool
Store( const char* path, const CORE::CDynamicBuffer& data )
{
    return VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( CORE::CString( path ), data, 0, true );
}

/*-------------------------------------------------------------------------*/

static bool
StoreClip( const char* path, const char* codecType, const CAnimationClip& clip )
{
    CAnimationCodecRegistry::TCodecPtr codec = CAnimationGlobal::Instance()->GetCodecRegistry().CreateCodec( codecType );
    CORE::CDynamicBuffer data;
    if ( codec.IsNULL() )
        return false;
    {
        CORE::CDynamicBufferAccess access( &data, false );
        if ( !codec->WriteClip( clip, access ) )
            return false;
    }
    return Store( path, data );
}

/*-------------------------------------------------------------------------*/

static bool
StoreSkeleton( const char* path, const CSkeletonDefinition& skeleton )
{
    CORE::CDynamicBuffer data;
    {
        CORE::CDynamicBufferAccess access( &data, false );
        if ( !CAnimationJsonCodec().WriteSkeleton( skeleton, access ) )
            return false;
    }
    return Store( path, data );
}

/*-------------------------------------------------------------------------*/

static bool
BuildTestSkeleton( CSkeletonDefinition& skeleton )
{
    CSkeletonDefinitionBuilder builder;
    builder.SetId( "test/hero" );
    MATH::TFloat32Transform3D local;
    builder.AddBone( "root", -1, local );
    builder.AddBone( "spine", 0, local );
    builder.AddBone( "head", 1, local );
    return builder.Build( skeleton );
}

/*-------------------------------------------------------------------------*/

static bool
Await( const CORE::CFutureResult& future )
{
    if ( future.HasNoFuture() && !future.IsReady() )
        return false;
    future.Await( 30000 );
    return future.IsReady();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformResourceLoaderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ResourceLoader: Synchronous loads through the VFS select the codec by content, then by extension" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        ASSERT_TRUE( MountWorkDirectory() );
        CAnimationClip clip;
        ASSERT_TRUE( BuildFullClip( clip ) );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildTestSkeleton( skeleton ) );
        ASSERT_TRUE( StoreClip( "animtest/run.gucanim", "gucanim", clip ) );
        ASSERT_TRUE( StoreClip( "animtest/run.gucanim.json", "gucanim-json", clip ) );
        ASSERT_TRUE( StoreClip( "animtest/binary_named_wrong.gucanim.json", "gucanim", clip ) );
        ASSERT_TRUE( StoreClip( "animtest/json_without_extension.dat", "gucanim-json", clip ) );
        ASSERT_TRUE( StoreSkeleton( "animtest/hero.gucskel.json", skeleton ) );

        CAnimationResourceLoader loader;
        CORE::CString reason;
        CORE::CString difference;
        const char* const paths[] = { "animtest/run.gucanim", "animtest/run.gucanim.json", "animtest/binary_named_wrong.gucanim.json", "animtest/json_without_extension.dat" };
        for ( UInt32 i=0; i<4; ++i )
        {
            TAnimationClipPtr loaded;
            ASSERT_TRUE( loader.LoadClip( paths[ i ], loaded, &reason ) );
            ASSERT_TRUE( !loaded.IsNULL() && SameClips( clip, *loaded, 2.0e-4f, 0.0f, difference ) );
        }
        TSkeletonDefinitionPtr loadedSkeleton;
        ASSERT_TRUE( loader.LoadSkeleton( "animtest/hero.gucskel.json", loadedSkeleton ) );
        ASSERT_TRUE( !loadedSkeleton.IsNULL() && 3 == loadedSkeleton->GetBoneCount() && loadedSkeleton->GetContentHash() == skeleton.GetContentHash() );

        // failures give a reason and leave the pointer as it was
        CORE::CDynamicBuffer garbage;
        garbage.CopyFrom( 12, "not a clip.." );
        ASSERT_TRUE( Store( "animtest/garbage.dat", garbage ) && Store( "animtest/garbage.gucanim", garbage ) );
        TAnimationClipPtr untouched;
        reason.Clear();
        ASSERT_FALSE( loader.LoadClip( "animtest/missing.gucanim", untouched, &reason ) );
        ASSERT_FALSE( reason.IsNULLOrEmpty() );
        ASSERT_FALSE( loader.LoadClip( "animtest/garbage.dat", untouched, &reason ) );
        ASSERT_FALSE( loader.LoadClip( "animtest/garbage.gucanim", untouched, &reason ) );
        ASSERT_FALSE( loader.LoadClip( "animtest/hero.gucskel.json", untouched, &reason ) );
        ASSERT_TRUE( untouched.IsNULL() );
        TSkeletonDefinitionPtr noSkeleton;
        ASSERT_FALSE( loader.LoadSkeleton( "animtest/run.gucanim", noSkeleton ) );
        ASSERT_TRUE( noSkeleton.IsNULL() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ResourceLoader: Asynchronous loads run as tasks of the task manager and deliver through their future" )
    try
    {
        // uses the files of the synchronous test
        CAnimationClip clip;
        ASSERT_TRUE( BuildFullClip( clip ) );
        CAnimationResourceLoader loader;
        CORE::CString difference;
        CORE::CString reason;

        GUCEF::vector< CORE::CFutureResult > futures;
        for ( UInt32 i=0; i<24; ++i )
            futures.push_back( loader.LoadClipAsync( 0 == i % 2 ? "animtest/run.gucanim" : "animtest/run.gucanim.json", "AnimationLoadTest" ) );
        CORE::CFutureResult skeletonFuture = loader.LoadSkeletonAsync( "animtest/hero.gucskel.json" );
        CORE::CFutureResult failing = loader.LoadClipAsync( "animtest/missing.gucanim", "AnimationLoadTest" );

        for ( size_t i=0; i<futures.size(); ++i )
        {
            ASSERT_TRUE( Await( futures[ i ] ) );
            TAnimationClipPtr loaded;
            ASSERT_TRUE( CAnimationResourceLoader::GetAsyncResult( futures[ i ], loaded ) );
            ASSERT_TRUE( !loaded.IsNULL() && SameClips( clip, *loaded, 2.0e-4f, 0.0f, difference ) );
            ASSERT_TRUE( futures[ i ].GetResult()->GetTaskType() == CAnimationLoadTaskConsumer::TaskType );
        }

        ASSERT_TRUE( Await( skeletonFuture ) );
        TSkeletonDefinitionPtr skeleton;
        ASSERT_TRUE( CAnimationResourceLoader::GetAsyncResult( skeletonFuture, skeleton ) );
        ASSERT_TRUE( !skeleton.IsNULL() && 3 == skeleton->GetBoneCount() );
        TAnimationClipPtr wrongKind;
        ASSERT_FALSE( CAnimationResourceLoader::GetAsyncResult( skeletonFuture, wrongKind ) );

        ASSERT_TRUE( Await( failing ) );
        TAnimationClipPtr none;
        ASSERT_FALSE( CAnimationResourceLoader::GetAsyncResult( failing, none, &reason ) );
        ASSERT_TRUE( none.IsNULL() && !reason.IsNULLOrEmpty() );
        ASSERT_FALSE( CAnimationResourceLoader::GetAsyncResult( CORE::CFutureResult( CORE::TASKSTATUS_QUEUEING_FAILED ), none ) );

        CORE::CCoreGlobal::Instance()->GetTaskManager().GetThreadPool( "AnimationLoadTest" )->RequestAllThreadsToStop( true, false, 10000 );
        CORE::CCoreGlobal::Instance()->GetTaskManager().GetThreadPool( CAnimationResourceLoader::DefaultThreadPoolName )->RequestAllThreadsToStop( true, false, 10000 );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( MountName ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
