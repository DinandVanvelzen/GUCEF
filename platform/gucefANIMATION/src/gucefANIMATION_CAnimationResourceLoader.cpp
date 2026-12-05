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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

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

#ifndef GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H
#include "gucefANIMATION_CAnimationCodecRegistry.h"
#define GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H
#endif /* GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONLOADTASKDATA_H
#include "gucefANIMATION_CAnimationLoadTaskData.h"
#define GUCEF_ANIMATION_CANIMATIONLOADTASKDATA_H
#endif /* GUCEF_ANIMATION_CANIMATIONLOADTASKDATA_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONLOADTASKCONSUMER_H
#include "gucefANIMATION_CAnimationLoadTaskConsumer.h"
#define GUCEF_ANIMATION_CANIMATIONLOADTASKCONSUMER_H
#endif /* GUCEF_ANIMATION_CANIMATIONLOADTASKCONSUMER_H ? */

#include "gucefANIMATION_CAnimationResourceLoader.h"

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

const CORE::CString CAnimationResourceLoader::DefaultThreadPoolName = "AnimationLoad";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
Fail( const CORE::CString& vfsPath, const char* why, CORE::CString* reason )
{GUCEF_TRACE;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationResourceLoader: Failed to load \"" << vfsPath << "\": " << why );
    if ( GUCEF_NULL != reason )
        *reason = why;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The bytes of the file and the codec that reads them */
static bool
ReadFile( const CORE::CString& vfsPath                ,
          TAnimationDefinitionKind kind               ,
          CORE::CDynamicBuffer& data                  ,
          CAnimationCodecRegistry::TCodecPtr& codec   ,
          CORE::CString* reason                       )
{GUCEF_TRACE;

    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( data, vfsPath ) )
        return Fail( vfsPath, "the file cannot be read through the VFS", reason );
    if ( 0 == data.GetDataSize() )
        return Fail( vfsPath, "the file is empty", reason );

    const UInt32 headerSize = data.GetDataSize() < CAnimationCodecRegistry::HeaderProbeSize ? data.GetDataSize() : CAnimationCodecRegistry::HeaderProbeSize;
    codec = CAnimationGlobal::Instance()->GetCodecRegistry().CreateCodecForReading( data.GetConstBufferPtr(), headerSize, vfsPath, kind );
    if ( codec.IsNULL() )
        return Fail( vfsPath, "no codec recognises the content or the extension", reason );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The data of the load task of a ready future; 'task' keeps it alive while it is used */
static const CAnimationLoadTaskData*
GetTaskData( const CORE::CFutureResult& future, CORE::CTaskPtr& task )
{GUCEF_TRACE;

    if ( !future.IsReady() )
        return GUCEF_NULL;
    task = future.GetResult();
    if ( task.IsNULL() || task->GetTaskType() != CAnimationLoadTaskConsumer::TaskType )
        return GUCEF_NULL;
    return static_cast< const CAnimationLoadTaskData* >( task->GetTaskData() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationResourceLoader::CAnimationResourceLoader( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAnimationResourceLoader::LoadSkeleton( const CORE::CString& vfsPath, TSkeletonDefinitionPtr& skeleton, CORE::CString* reason ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer data;
    CAnimationCodecRegistry::TCodecPtr codec;
    if ( !ReadFile( vfsPath, ANIMATIONDEFINITIONKIND_SKELETON, data, codec, reason ) )
        return false;
    // filled through a pointer to the mutable object, shared as immutable
    CORE::CTSharedPtr< CSkeletonDefinition, MT::CMutex > definition( GUCEF_NEW CSkeletonDefinition() );
    CORE::CDynamicBufferAccess access( data );
    if ( !codec->ReadSkeleton( access, *definition.GetPointerAlways() ) )
        return Fail( vfsPath, "the codec refused the data", reason );
    skeleton = TSkeletonDefinitionPtr( definition );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationResourceLoader::LoadClip( const CORE::CString& vfsPath, TAnimationClipPtr& clip, CORE::CString* reason ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer data;
    CAnimationCodecRegistry::TCodecPtr codec;
    if ( !ReadFile( vfsPath, ANIMATIONDEFINITIONKIND_CLIP, data, codec, reason ) )
        return false;
    // filled through a pointer to the mutable object, shared as immutable
    CORE::CTSharedPtr< CAnimationClip, MT::CMutex > definition( GUCEF_NEW CAnimationClip() );
    CORE::CDynamicBufferAccess access( data );
    if ( !codec->ReadClip( access, *definition.GetPointerAlways() ) )
        return Fail( vfsPath, "the codec refused the data", reason );
    clip = TAnimationClipPtr( definition );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationResourceLoader::LoadGraph( const CORE::CString& vfsPath, TAnimationGraphDefinitionPtr& graph, CORE::CString* reason ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer data;
    CAnimationCodecRegistry::TCodecPtr codec;
    if ( !ReadFile( vfsPath, ANIMATIONDEFINITIONKIND_GRAPH, data, codec, reason ) )
        return false;
    // filled through a pointer to the mutable object, shared as immutable
    CORE::CTSharedPtr< CAnimationGraphDefinition, MT::CMutex > definition( GUCEF_NEW CAnimationGraphDefinition() );
    CORE::CDynamicBufferAccess access( data );
    if ( !codec->ReadGraph( access, *definition.GetPointerAlways() ) )
        return Fail( vfsPath, "the codec refused the data", reason );
    CORE::CString why;
    if ( !definition->LoadClips( &why ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationResourceLoader: Failed to load the clips of \"" << vfsPath << "\": " << why );
        if ( GUCEF_NULL != reason )
            *reason = "\"" + vfsPath + "\": " + why;
        return false;
    }
    graph = TAnimationGraphDefinitionPtr( definition );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CAnimationResourceLoader::QueueLoad( const CORE::CString& vfsPath, TAnimationDefinitionKind kind, const CORE::CString& threadPoolName ) const
{GUCEF_TRACE;

    const CORE::CString poolName = threadPoolName.IsNULLOrEmpty() ? DefaultThreadPoolName : threadPoolName;
    try
    {
        // the module global registers the factory of the task consumer
        CAnimationGlobal::Instance();
        CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( poolName );
        if ( !pool.IsNULL() )
        {
            if ( 0 == pool->GetDesiredMinNrOfWorkerThreads() )
                pool->SetDesiredMinNrOfWorkerThreads( DefaultWorkerThreads );
            CAnimationLoadTaskData taskData( vfsPath, kind );
            return pool->QueueTask( CAnimationLoadTaskConsumer::TaskType, &taskData );
        }
    }
    catch ( const std::exception& e )
    {
        GUCEF_EXCEPTION_LOG( CORE::LOGLEVEL_NORMAL, "AnimationResourceLoader: Failed to queue the load of \"" << vfsPath << "\" on pool \"" << poolName << "\": " << e.what() );
    }
    return CORE::CFutureResult( CORE::TASKSTATUS_QUEUEING_FAILED );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CAnimationResourceLoader::LoadSkeletonAsync( const CORE::CString& vfsPath, const CORE::CString& threadPoolName ) const
{GUCEF_TRACE;

    return QueueLoad( vfsPath, ANIMATIONDEFINITIONKIND_SKELETON, threadPoolName );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CAnimationResourceLoader::LoadClipAsync( const CORE::CString& vfsPath, const CORE::CString& threadPoolName ) const
{GUCEF_TRACE;

    return QueueLoad( vfsPath, ANIMATIONDEFINITIONKIND_CLIP, threadPoolName );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationResourceLoader::GetAsyncResult( const CORE::CFutureResult& future, TSkeletonDefinitionPtr& skeleton, CORE::CString* reason )
{GUCEF_TRACE;

    CORE::CTaskPtr task;
    const CAnimationLoadTaskData* data = GetTaskData( future, task );
    if ( GUCEF_NULL == data )
        return false;
    if ( GUCEF_NULL != reason )
        *reason = data->reason;
    if ( !data->success || data->skeleton.IsNULL() )
        return false;
    skeleton = data->skeleton;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationResourceLoader::GetAsyncResult( const CORE::CFutureResult& future, TAnimationClipPtr& clip, CORE::CString* reason )
{GUCEF_TRACE;

    CORE::CTaskPtr task;
    const CAnimationLoadTaskData* data = GetTaskData( future, task );
    if ( GUCEF_NULL == data )
        return false;
    if ( GUCEF_NULL != reason )
        *reason = data->reason;
    if ( !data->success || data->clip.IsNULL() )
        return false;
    clip = data->clip;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
