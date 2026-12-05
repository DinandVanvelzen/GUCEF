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

#ifndef GUCEF_GUPPACK_SGUPPACKPREFETCHJOB_H
#define GUCEF_GUPPACK_SGUPPACKPREFETCHJOB_H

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

#ifndef GUCEF_GUPPACK_CGUPPACKWORKGROUP_H
#include "gucefGUPPACK_CGupPackWorkGroup.h"
#define GUCEF_GUPPACK_CGUPPACKWORKGROUP_H
#endif /* GUCEF_GUPPACK_CGUPPACKWORKGROUP_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A job of the workers: a block that a reader wants made ready (the reader is kept alive by the job until it is
 *  done), or a block that a builder wants made (the task is kept alive by the job).
 */
struct SGupPackPrefetchJob
{
    SGupPackPrefetchJob( void ) : reader(), block( 0 ), task(), item( GUCEF_NULL ), group( GUCEF_NULL ) {}
    SGupPackPrefetchJob( const TGupPackReaderPtr& r, UInt32 b ) : reader( r ), block( b ), task(), item( GUCEF_NULL ), group( GUCEF_NULL ) {}
    explicit SGupPackPrefetchJob( const TGupPackBuildTaskRef& t ) : reader(), block( 0 ), task( t ), item( GUCEF_NULL ), group( GUCEF_NULL ) {}
    SGupPackPrefetchJob( IGupPackWorkItem* i, CGupPackWorkGroup* g ) : reader(), block( 0 ), task(), item( i ), group( g ) {}

    TGupPackReaderPtr reader;
    UInt32 block;
    TGupPackBuildTaskRef task;
    IGupPackWorkItem* item;         /**< a work item of a group, not owned */
    CGupPackWorkGroup* group;       /**< the group that waits for the item, not owned */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_SGUPPACKPREFETCHJOB_H ? */
