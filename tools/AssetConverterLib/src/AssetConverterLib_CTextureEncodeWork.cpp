/*
 *  AssetConverterLib: conversion of asset packs into an engine-neutral intermediate and its cooking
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

#include <string.h>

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

#ifndef GUCEF_IMAGE_CIMAGEGLOBAL_H
#include "gucefIMAGE_CImageGlobal.h"
#define GUCEF_IMAGE_CIMAGEGLOBAL_H
#endif /* GUCEF_IMAGE_CIMAGEGLOBAL_H ? */

#ifndef GUCEF_IMAGE_CIMAGECOMPRESSOR_H
#include "gucefIMAGE_CImageCompressor.h"
#define GUCEF_IMAGE_CIMAGECOMPRESSOR_H
#endif /* GUCEF_IMAGE_CIMAGECOMPRESSOR_H ? */

#ifndef GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H
#include "gucefIMAGE_CImageCompressorRegistry.h"
#define GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H
#endif /* GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODETASKCONSUMER_H
#include "AssetConverterLib_CTextureEncodeTaskConsumer.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODETASKCONSUMER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODETASKCONSUMER_H ? */

#include "AssetConverterLib_CTextureEncodeWork.h"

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
class ASSETCONVERTERLIB_PRIVATE_CPP CTextureEncodeWork::CShared
{
    public:

    class CPiece
    {
        public:

        UInt32 level;
        UInt32 firstRow;
        UInt32 rowCount;
        bool isMade;
        CORE::CDynamicBuffer blocks;

        CPiece( UInt32 theLevel, UInt32 theFirstRow, UInt32 theRowCount )
            : level( theLevel ), firstRow( theFirstRow ), rowCount( theRowCount ), isMade( false ), blocks()
        {GUCEF_TRACE;
        }
    };
    typedef GUCEF::vector< CPiece > TPieceVector;

    CShared( const IMAGE::CMipChainGenerator::TPixelMapPtrVector& theLevels, const CTextureEncodeSettings& theSettings )
        : levels( theLevels )
        , settings( theSettings )
        , pieces()
        , lock()
        , taken( 0 )
        , ended( 0 )
        , allEnded( 0 )
    {GUCEF_TRACE;
    }

    const IMAGE::CMipChainGenerator::TPixelMapPtrVector levels;
    const CTextureEncodeSettings settings;
    TPieceVector pieces;            /**< a piece belongs to the thread that has taken it */
    MT::CMutex lock;                /**< of 'taken' and 'ended' */
    UInt32 taken;
    UInt32 ended;
    MT::CSemaphore allEnded;        /**< posted once, with the last piece */

    private:

    CShared( const CShared& src );              /**< not implemented */
    CShared& operator=( const CShared& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Whole blocks of every format: the least common multiple of the block heights 4, 5, 6, 8, 10 and 12 */
const UInt32 RowStep = 120;

/** The pixels of a piece at least: below this a thread costs more than it gives */
const UInt32 MinPiecePixels = 64 * 1024;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTextureEncodeWork::CTextureEncodeWork( const IMAGE::CMipChainGenerator::TPixelMapPtrVector& levels, const CTextureEncodeSettings& settings )
    : MT::CICloneable()
    , m_shared( GUCEF_NEW CShared( levels, settings ) )
{GUCEF_TRACE;

    for ( UInt32 l=0; l<(UInt32) levels.size(); ++l )
    {
        const UInt32 width = levels[ l ]->GetWidthInPixels();
        const UInt32 height = levels[ l ]->GetHeightInPixels();
        UInt32 rows = RowStep;
        while ( (UInt64) rows * width < MinPiecePixels && rows < height )
            rows += RowStep;
        for ( UInt32 y=0; y<height; y+=rows )
            m_shared->pieces.push_back( CShared::CPiece( l, y, rows < height - y ? rows : height - y ) );
    }
}

/*-------------------------------------------------------------------------*/

CTextureEncodeWork::CTextureEncodeWork( const CTextureEncodeWork& src )
    : MT::CICloneable( src )
    , m_shared( src.m_shared )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTextureEncodeWork::~CTextureEncodeWork()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CTextureEncodeWork::TakePiece( void )
{GUCEF_TRACE;

    CShared& shared = *m_shared;
    UInt32 index = 0;
    {
        MT::CScopeMutex lock( shared.lock );
        if ( shared.taken >= shared.pieces.size() )
            return false;
        index = shared.taken++;
    }

    CShared::CPiece& piece = shared.pieces[ index ];
    try
    {
        const IMAGE::CPixelMap& level = *shared.levels[ piece.level ];
        IMAGE::CImageCompressor* compressor = IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( shared.settings.m_format );
        if ( GUCEF_NULL != compressor )
        {
            if ( piece.rowCount == level.GetHeightInPixels() )
                piece.isMade = compressor->Compress( level, shared.settings.m_format, shared.settings.m_quality, shared.settings.m_colourSpace, piece.blocks, GUCEF_NULL );
            else
            {
                const UInt64 rowSize = level.GetTotalSizeInBytes() / level.GetHeightInPixels();
                const IMAGE::CPixelMap rows( static_cast< const UInt8* >( level.GetDataPtr() ) + piece.firstRow * rowSize, level.GetWidthInPixels(), piece.rowCount,
                                             level.GetPixelStorageFormat(), level.GetPixelComponentDataType() );
                piece.isMade = compressor->Compress( rows, shared.settings.m_format, shared.settings.m_quality, shared.settings.m_colourSpace, piece.blocks, GUCEF_NULL );
            }
        }
    }
    catch ( ... )
    {
        // the thread that waits must hear of it: the piece is not made
        piece.isMade = false;
    }

    bool isLast = false;
    {
        MT::CScopeMutex lock( shared.lock );
        isLast = ++shared.ended == shared.pieces.size();
    }
    if ( isLast )
        shared.allEnded.Post();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureEncodeWork::Encode( TBufferVector& blocks, UInt32& failedLevel )
{GUCEF_TRACE;

    CShared& shared = *m_shared;
    blocks.assign( shared.levels.size(), CORE::CDynamicBuffer() );
    failedLevel = 0;
    if ( shared.pieces.empty() )
        return shared.levels.empty();

    const UInt32 cpuCount = CORE::GetLogicalCPUCount();
    const UInt32 pieceCount = (UInt32) shared.pieces.size();
    const UInt32 threadCount = pieceCount < cpuCount ? pieceCount : cpuCount;
    if ( threadCount > 1 )
    {
        CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( CORE::CTaskManager::DefaultThreadPoolName );
        for ( UInt32 t=1; t<threadCount && !pool.IsNULL(); ++t )
            pool->QueueTask( CTextureEncodeTaskConsumer::TaskType, this );
    }
    while ( TakePiece() );
    shared.allEnded.Wait();

    // the pieces of a level follow each other
    for ( UInt32 p=0; p<pieceCount; ++p )
    {
        CShared::CPiece& piece = shared.pieces[ p ];
        if ( !piece.isMade )
        {
            failedLevel = piece.level;
            blocks.clear();
            return false;
        }
        CORE::CDynamicBuffer& level = blocks[ piece.level ];
        level.Append( piece.blocks );
        piece.blocks.Clear();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextureEncodeWork::GetPieceCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_shared->pieces.size();
}

/*-------------------------------------------------------------------------*/

MT::CICloneable*
CTextureEncodeWork::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CTextureEncodeWork( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CTextureEncodeWork::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CTextureEncodeWork::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::ASSETCONVERTER::CTextureEncodeWork";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
