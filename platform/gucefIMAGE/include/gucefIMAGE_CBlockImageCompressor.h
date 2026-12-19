/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#ifndef GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H
#define GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CIMAGECOMPRESSOR_H
#include "gucefIMAGE_CImageCompressor.h"
#define GUCEF_IMAGE_CIMAGECOMPRESSOR_H
#endif /* GUCEF_IMAGE_CIMAGECOMPRESSOR_H ? */

#ifndef GUCEF_IMAGE_CBLOCKROWENCODER_H
#include "gucefIMAGE_CBlockRowEncoder.h"
#define GUCEF_IMAGE_CBLOCKROWENCODER_H
#endif /* GUCEF_IMAGE_CBLOCKROWENCODER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An image compressor that works one row of blocks at a time. This class does what does not depend on the block format:
 *  it brings the picture to RGBA with 8 bits per channel, repeats the last column and row of pixels where the size is not
 *  a multiple of the block size, and reports the progress after every row of blocks. The encoder library is behind the
 *  CBlockRowEncoder that the derived class makes.
 *
 *  Compress() works on the thread of the caller and can be called from several threads at the same time.
 *
 *  The pixels are encoded as they are stored. The colour space only tells an encoder how to weigh errors and which
 *  colour profile the blocks are for. Floating point pixels are clamped to 0 .. 1.
 */
class GUCEF_IMAGE_EXPORT_CPP CBlockImageCompressor : public CImageCompressor
{
    public:

    CBlockImageCompressor( void );

    virtual ~CBlockImageCompressor();

    /** See CImageCompressor. A quality outside of 0 .. 1 is clamped. 'blocks' is empty when the result is false. */
    virtual bool Compress( const CPixelMap& level           ,
                           const CORE::CString& format      ,
                           Float32 quality                  ,
                           TColourSpace colourSpace         ,
                           CORE::CDynamicBuffer& blocks     ,
                           CIUpscaleProgress* progress      ) GUCEF_VIRTUAL_OVERRIDE;

    protected:

    /**
     *  Makes the encoder for a level, which the caller deletes with GUCEF_DELETE. Called from the threads that call Compress().
     *
     *  @param format one of GetFormats()
     *  @param quality 0 .. 1
     *  @return NULL when there is no encoder for the format
     */
    virtual CBlockRowEncoder* CreateRowEncoder( const CORE::CString& format ,
                                                Float32 quality             ,
                                                TColourSpace colourSpace    ) const = 0;

    private:

    CBlockImageCompressor( const CBlockImageCompressor& src );
    CBlockImageCompressor& operator=( const CBlockImageCompressor& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H ? */
