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

#ifndef ASSETCONVERTERLIB_CPIECEWORK_H
#define ASSETCONVERTERLIB_CPIECEWORK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CICLONEABLE_H
#include "gucefMT_CICloneable.h"
#define GUCEF_MT_CICLONEABLE_H
#endif /* GUCEF_MT_CICLONEABLE_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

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

class CIPieceProcessor;

/**
 *  The pieces of a work that several threads take, in the order of their index.
 *
 *  Run() queues helpers (CPieceTaskConsumer) on the thread pool and takes pieces itself until none is left. It waits for the pieces that
 *  were taken, never for a helper, so it ends also when every thread of the pool is busy, for example with work that waits for this.
 *  A copy shares the pieces: that is what the helpers have.
 */
class ASSETCONVERTERLIB_PRIVATE_CPP CPieceWork : public MT::CICloneable
{
    public:

    /** The processor has to stay alive until Run() returns; helpers that start later do not use it */
    CPieceWork( CIPieceProcessor& processor, UInt32 pieceCount );

    CPieceWork( const CPieceWork& src );

    virtual ~CPieceWork() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Does all pieces, once.
     *  @param threadCount the threads to use at most, with the calling one; 0 for one per logical processor. The program decides how many
     *         threads the pool has
     *  @return false when a piece could not be done; the others are done all the same
     */
    bool Run( UInt32 threadCount );

    /** Does a piece that no one has taken; false when there is none */
    bool TakePiece( void );

    virtual MT::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* CloneableTypeName( void );

    private:

    class CShared;
    typedef CORE::CTSharedPtr< CShared, MT::CMutex > TSharedPtr;

    CPieceWork& operator=( const CPieceWork& src );  /**< not implemented */

    TSharedPtr m_shared;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPIECEWORK_H ? */
