/*
 *  AssetConverterLib: hands the pieces of a work to the threads of the pool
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_CSEMAPHORE_H
#include "gucefMT_CSemaphore.h"
#define GUCEF_MT_CSEMAPHORE_H
#endif /* GUCEF_MT_CSEMAPHORE_H ? */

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

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#ifndef ASSETCONVERTERLIB_CIPIECEPROCESSOR_H
#include "AssetConverterLib_CIPieceProcessor.h"
#define ASSETCONVERTERLIB_CIPIECEPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CIPIECEPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CPIECETASKCONSUMER_H
#include "AssetConverterLib_CPieceTaskConsumer.h"
#define ASSETCONVERTERLIB_CPIECETASKCONSUMER_H
#endif /* ASSETCONVERTERLIB_CPIECETASKCONSUMER_H ? */

#include "AssetConverterLib_CPieceWork.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What the thread that waits and its helpers have in common */
class ASSETCONVERTERLIB_PRIVATE_CPP CPieceWork::CShared
{
    public:

    CShared( CIPieceProcessor& theProcessor, UInt32 thePieceCount )
        : processor( theProcessor )
        , pieceCount( thePieceCount )
        , lock()
        , taken( 0 )
        , ended( 0 )
        , hasFailed( false )
        , allEnded( 0 )
    {GUCEF_TRACE;
    }

    CIPieceProcessor& processor;    /**< only valid while a taken piece has not ended */
    const UInt32 pieceCount;
    MT::CMutex lock;                /**< of 'taken', 'ended' and 'hasFailed' */
    UInt32 taken;
    UInt32 ended;
    bool hasFailed;
    MT::CSemaphore allEnded;        /**< posted once, with the last piece */

    private:

    CShared( const CShared& src );              /**< not implemented */
    CShared& operator=( const CShared& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPieceWork::CPieceWork( CIPieceProcessor& processor, UInt32 pieceCount )
    : MT::CICloneable()
    , m_shared( GUCEF_NEW CShared( processor, pieceCount ) )
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
CPieceWork::CPieceWork( const CPieceWork& src )
    : MT::CICloneable( src )
    , m_shared( src.m_shared )
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
CPieceWork::~CPieceWork()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
bool
CPieceWork::TakePiece( void )
{GUCEF_TRACE;

    CShared& shared = *m_shared;
    UInt32 index = 0;
    {
        MT::CScopeMutex lock( shared.lock );
        if ( shared.taken >= shared.pieceCount )
            return false;
        index = shared.taken++;
    }

    bool isDone = false;
    try
    {
        isDone = shared.processor.ProcessPiece( index );
    }
    catch ( ... )
    {
        // the thread that waits must hear of it: the piece is not done
        isDone = false;
    }

    bool isLast = false;
    {
        MT::CScopeMutex lock( shared.lock );
        shared.hasFailed = shared.hasFailed || !isDone;
        isLast = ++shared.ended == shared.pieceCount;
    }
    if ( isLast )
        shared.allEnded.Post();
    return true;
}
/*-------------------------------------------------------------------------*/
bool
CPieceWork::Run( UInt32 threadCount )
{GUCEF_TRACE;

    CShared& shared = *m_shared;
    if ( 0 == shared.pieceCount )
        return true;
    if ( 0 == threadCount )
        threadCount = CORE::GetLogicalCPUCount();
    if ( threadCount > shared.pieceCount )
        threadCount = shared.pieceCount;
    if ( threadCount > 1 )
    {
        CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( CORE::CTaskManager::DefaultThreadPoolName );
        for ( UInt32 t=1; t<threadCount && !pool.IsNULL(); ++t )
            pool->QueueTask( CPieceTaskConsumer::TaskType, this );
    }
    while ( TakePiece() );
    shared.allEnded.Wait();

    MT::CScopeMutex lock( shared.lock );
    return !shared.hasFailed;
}
/*-------------------------------------------------------------------------*/
MT::CICloneable*
CPieceWork::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPieceWork( *this );
}
/*-------------------------------------------------------------------------*/
const char*
CPieceWork::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}
/*-------------------------------------------------------------------------*/
const char*
CPieceWork::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::ASSETCONVERTER::CPieceWork";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
