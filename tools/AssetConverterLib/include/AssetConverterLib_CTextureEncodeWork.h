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

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODEWORK_H
#define ASSETCONVERTERLIB_CTEXTUREENCODEWORK_H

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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#include "gucefIMAGE_CMipChainGenerator.h"
#define GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#endif /* GUCEF_IMAGE_CMIPCHAINGENERATOR_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H
#include "AssetConverterLib_CTextureEncodeSettings.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H ? */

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

/**
 *  The block compression of the levels of a texture as pieces that several threads take: whole rows of blocks, which do not depend on each
 *  other. The blocks are the same as those of the levels compressed in one go.
 *
 *  Encode() queues helpers (CTextureEncodeTaskConsumer) and takes pieces itself until none is left, so it ends also when every thread
 *  of the pool is busy, for example with work that waits for this. A copy shares the pieces: that is what the helpers have.
 */
class ASSETCONVERTERLIB_PRIVATE_CPP CTextureEncodeWork : public MT::CICloneable
{
    public:

    typedef GUCEF::vector< CORE::CDynamicBuffer > TBufferVector;

    /** The levels have 8 bits per channel */
    CTextureEncodeWork( const IMAGE::CMipChainGenerator::TPixelMapPtrVector& levels, const CTextureEncodeSettings& settings );

    CTextureEncodeWork( const CTextureEncodeWork& src );

    virtual ~CTextureEncodeWork() GUCEF_VIRTUAL_OVERRIDE;

    /** The blocks of every level; false when the compressor cannot make one of them, whose index is in 'failedLevel' */
    bool Encode( TBufferVector& blocks, UInt32& failedLevel );

    /** Compresses a piece that no one has taken; false when there is none */
    bool TakePiece( void );

    UInt32 GetPieceCount( void ) const;

    virtual MT::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* CloneableTypeName( void );

    private:

    class CShared;
    typedef CORE::CTSharedPtr< CShared, MT::CMutex > TSharedPtr;

    CTextureEncodeWork& operator=( const CTextureEncodeWork& src );  /**< not implemented */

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

#endif /* ASSETCONVERTERLIB_CTEXTUREENCODEWORK_H ? */
