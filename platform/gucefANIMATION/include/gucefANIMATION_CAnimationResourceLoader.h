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

#ifndef GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H
#define GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Loads animation definitions through the VFS. The codec is selected with the module's CAnimationCodecRegistry: by
 *  the first bytes of the file, else by its extension.
 *
 *  The Load functions read on the calling thread. The LoadAsync functions queue the same work as a task of the task
 *  manager (CAnimationLoadTaskConsumer) and return its future; once the future is ready GetAsyncResult() gives the
 *  definition. Cancellation requested on the future before the read has started skips the load. Caching what was
 *  loaded is up to the caller. The loader keeps no state.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationResourceLoader
{
    public:

    /** The thread pool of the asynchronous loads when none is named */
    static const CORE::CString DefaultThreadPoolName;

    /** The workers a pool is given when a load finds it without any */
    static const UInt32 DefaultWorkerThreads = 1;

    CAnimationResourceLoader( void );

    /** False, leaving 'skeleton' unchanged and giving the reason when asked, when the file cannot be loaded */
    bool LoadSkeleton( const CORE::CString& vfsPath, TSkeletonDefinitionPtr& skeleton, CORE::CString* reason = GUCEF_NULL ) const;

    bool LoadClip( const CORE::CString& vfsPath, TAnimationClipPtr& clip, CORE::CString* reason = GUCEF_NULL ) const;

    /**
     *  Loads and finalises an animation graph and then the clips its nodes play (CAnimationGraphDefinition::LoadClips()).
     *  False, leaving 'graph' unchanged and giving the reason when asked, when the graph or one of its clips cannot be
     *  loaded.
     */
    bool LoadGraph( const CORE::CString& vfsPath, TAnimationGraphDefinitionPtr& graph, CORE::CString* reason = GUCEF_NULL ) const;

    /**
     *  @param threadPoolName    the pool to load on, DefaultThreadPoolName when empty; made when it does not exist
     *  @return the future of the task; HasNoFuture() when it could not be queued
     */
    CORE::CFutureResult LoadSkeletonAsync( const CORE::CString& vfsPath, const CORE::CString& threadPoolName = CORE::CString::Empty ) const;

    CORE::CFutureResult LoadClipAsync( const CORE::CString& vfsPath, const CORE::CString& threadPoolName = CORE::CString::Empty ) const;

    /** The definition of a LoadSkeletonAsync() whose future is ready; false when it is not ready or the load failed */
    static bool GetAsyncResult( const CORE::CFutureResult& future, TSkeletonDefinitionPtr& skeleton, CORE::CString* reason = GUCEF_NULL );

    static bool GetAsyncResult( const CORE::CFutureResult& future, TAnimationClipPtr& clip, CORE::CString* reason = GUCEF_NULL );

    private:

    CORE::CFutureResult QueueLoad( const CORE::CString& vfsPath, TAnimationDefinitionKind kind, const CORE::CString& threadPoolName ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H ? */
