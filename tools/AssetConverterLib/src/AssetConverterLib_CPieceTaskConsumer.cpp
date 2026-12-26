/*
 *  AssetConverterLib: the task that helps with the pieces of a work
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

#ifndef GUCEF_CORE_CTASK_H
#include "gucefCORE_CTask.h"
#define GUCEF_CORE_CTASK_H
#endif /* GUCEF_CORE_CTASK_H ? */

#ifndef ASSETCONVERTERLIB_CPIECEWORK_H
#include "AssetConverterLib_CPieceWork.h"
#define ASSETCONVERTERLIB_CPIECEWORK_H
#endif /* ASSETCONVERTERLIB_CPIECEWORK_H ? */

#include "AssetConverterLib_CPieceTaskConsumer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPieceTaskConsumer::TaskType = "AssetPieceWork";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPieceTaskConsumer::CPieceTaskConsumer( void )
    : CORE::CTaskConsumer()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
CPieceTaskConsumer::~CPieceTaskConsumer()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
CORE::CString
CPieceTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}
/*-------------------------------------------------------------------------*/
bool
CPieceTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    CPieceWork* work = task.IsNULL() ? GUCEF_NULL : MT::CICloneable::CloneableAs< CPieceWork >( task->GetTaskData() );
    // the thread that waits for the work takes what is left when this one is asked to stop
    return GUCEF_NULL == work || task->IsCancellationRequested() || !work->TakePiece();
}
/*-------------------------------------------------------------------------*/
void
CPieceTaskConsumer::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
