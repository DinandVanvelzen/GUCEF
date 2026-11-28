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

#ifndef GUCEF_GUPPACK_CGUPPACKWORKERS_H
#define GUCEF_GUPPACK_CGUPPACKWORKERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTJOBWORKERPOOL_H
#include "gucefCORE_CTJobWorkerPool.h"
#define GUCEF_CORE_CTJOBWORKERPOOL_H
#endif /* GUCEF_CORE_CTJOBWORKERPOOL_H ? */

#ifndef GUCEF_GUPPACK_SGUPPACKBUILDTASK_H
#include "gucefGUPPACK_SGupPackBuildTask.h"
#define GUCEF_GUPPACK_SGUPPACKBUILDTASK_H
#endif /* GUCEF_GUPPACK_SGUPPACKBUILDTASK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

#ifndef GUCEF_GUPPACK_SGUPPACKPREFETCHJOB_H
#include "gucefGUPPACK_SGupPackPrefetchJob.h"
#define GUCEF_GUPPACK_SGUPPACKPREFETCHJOB_H
#endif /* GUCEF_GUPPACK_SGUPPACKPREFETCHJOB_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The workers that verify, decrypt and decompress blocks ahead of the reader that is going to need them.
 *  A block of a protected pack costs a hash and a decryption, and a sequential read of a large entry would do those
 *  one block after the other on the thread that reads; with the workers the blocks that follow are made ready
 *  while the caller uses the current one. A job is never waited for: the one that needs the result of a job that has
 *  not started yet does the job itself.
 *
 *  The threads are tasks of a thread pool of the task manager (CORE::CTJobWorkerPool), they are made when the
 *  first job is submitted and stopped by Deinstance(), which a host that unloads a plugin on top of the library
 *  calls, or when the global of the library ends.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackWorkers : public CORE::CTJobWorkerPool< SGupPackPrefetchJob >::IJobHandler
{
    public:

    /** the workers of the library global */
    static CGupPackWorkers& Instance( void );

    /** stops the workers; the jobs that were not started are dropped. They are made again by the next Instance() */
    static void Deinstance( void );

    /** half of the logical CPUs and at most eight: the rest is for the application, which is reading on its own threads */
    static UInt32 GetDefaultWorkerCount( void );

    /** limits the number of workers that are made, for tests and tools; takes effect before the workers are made */
    static void SetWorkerCount( UInt32 count );

    /** the number of workers that a new set of workers gets: the limit that was set, else the default */
    static UInt32 GetConfiguredWorkerCount( void );

    /** queues the block, false if the queue is full or there are no workers */
    bool Submit( const TGupPackReaderPtr& reader, UInt32 block );

    /** queues a block that a builder wants made, false if the queue is full or there are no workers */
    bool SubmitBuild( const TGupPackBuildTaskRef& task );

    /** queues a work item of a group, false if the queue is full or there are no workers */
    bool SubmitItem( IGupPackWorkItem* item, CGupPackWorkGroup* group );

    UInt32 GetWorkerCount( void ) const;

    virtual void HandleJob( SGupPackPrefetchJob& job ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    friend class CGupPackGlobal;

    explicit CGupPackWorkers( UInt32 workerCount );
    virtual ~CGupPackWorkers() GUCEF_VIRTUAL_OVERRIDE;
    CGupPackWorkers( const CGupPackWorkers& src );
    CGupPackWorkers& operator=( const CGupPackWorkers& src );

    CORE::CTJobWorkerPool< SGupPackPrefetchJob > m_pool;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKWORKERS_H ? */
