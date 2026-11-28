/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKWORKERS_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKWORKERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTJOBWORKERPOOL_H
#include "gucefCORE_CTJobWorkerPool.h"
#define GUCEF_CORE_CTJOBWORKERPOOL_H
#endif /* GUCEF_CORE_CTJOBWORKERPOOL_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDTASK_H
#include "vfspluginGUPPACK_CGupPackBuildTask.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDTASK_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDTASK_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKREADER_H
#include "vfspluginGUPPACK_CGupPackReader.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A job of the workers: a block that a reader wants made ready (the reader is kept alive by the job until it is
 *  done), or a block that a builder wants made (the task is kept alive by the job).
 */
struct SGupPackPrefetchJob
{
    SGupPackPrefetchJob( void ) : reader(), block( 0 ), task() {}
    SGupPackPrefetchJob( const TGupPackReaderPtr& r, UInt32 b ) : reader( r ), block( b ), task() {}
    explicit SGupPackPrefetchJob( const TGupPackBuildTaskRef& t ) : reader(), block( 0 ), task( t ) {}

    TGupPackReaderPtr reader;
    UInt32 block;
    TGupPackBuildTaskRef task;
};

/**
 *  The workers that verify, decrypt and decompress blocks ahead of the reader that is going to need them.
 *  A block of a protected pack costs a hash and a decryption, and a sequential read of a large entry would do those
 *  one block after the other on the thread that reads; with the workers the blocks that follow are made ready
 *  while the caller uses the current one. A job is never waited for: the one that needs the result of a job that has
 *  not started yet does the job itself.
 *
 *  The threads are tasks of a thread pool of the task manager (CORE::CTJobWorkerPool), they are made when the
 *  first job is submitted and stopped when the plugin unloads.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackWorkers : public CORE::CTJobWorkerPool< SGupPackPrefetchJob >::IJobHandler
{
    public:

    static CGupPackWorkers& Instance( void );

    /** stops the workers; the jobs that were not started are dropped */
    static void Deinstance( void );

    /** half of the logical CPUs and at most eight: the rest is for the application, which is reading on its own threads */
    static UInt32 GetDefaultWorkerCount( void );

    /** limits the number of workers that are made, for tests and tools; takes effect before the workers are made */
    static void SetWorkerCount( UInt32 count );

    /** queues the block, false if the queue is full or there are no workers */
    bool Submit( const TGupPackReaderPtr& reader, UInt32 block );

    /** queues a block that a builder wants made, false if the queue is full or there are no workers */
    bool SubmitBuild( const TGupPackBuildTaskRef& task );

    UInt32 GetWorkerCount( void ) const;

    virtual void HandleJob( SGupPackPrefetchJob& job ) GUCEF_VIRTUAL_OVERRIDE;

    private:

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
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKWORKERS_H ? */
