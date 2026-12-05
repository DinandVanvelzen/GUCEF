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

#ifndef GUCEF_IMAGE_CTEXTURECONTAINERSOURCE_H
#define GUCEF_IMAGE_CTEXTURECONTAINERSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_ETYPES_H
#include "gucefIMAGE_ETypes.h"
#define GUCEF_IMAGE_ETYPES_H
#endif /* GUCEF_IMAGE_ETYPES_H ? */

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
 *  What a writer of a texture container with RGBA 8 bit pixels takes from its input: the mipmap levels of the
 *  first picture, one at a time as RGBA 8 bit, and what its colour and alpha mean. Used by CDdsImageCodec and
 *  CKtx2ImageCodec.
 *
 *  The input is an image, or the serialized image that CIMGCodec makes. Pictures with 8 bit unsigned channels in
 *  the formats RGBA, BGRA, RGB and BGR are taken; RGB and BGR get an alpha of 255. Level L must measure
 *  max( 1, floor( size of level 0 / 2^L ) ) in both directions.
 *
 *  The input is not copied: it has to stay as it is while the levels are asked for. Levels of a serialized image
 *  may be asked for in any order, the input is positioned for each of them.
 */
class GUCEF_IMAGE_EXPORT_CPP CTextureContainerSource
{
    public:

    static const CString ColourSpaceKey;            /**< "colourSpace": writer parameter and image meta-data key, "srgb" or "linear" */
    static const CString AlphaModeKey;              /**< "alphaMode": writer parameter and image meta-data key */
    static const CString AlphaModeStraight;         /**< "straight" */
    static const CString AlphaModePremultiplied;    /**< "premultiplied" */
    static const CString AlphaModeOpaque;           /**< "opaque": there is no alpha in use */

    /** The most bytes one level may have, the readers of the containers refuse larger ones as well */
    static const UInt32 MaxLevelSize;

    CTextureContainerSource( void );

    ~CTextureContainerSource();

    /** Takes the levels of the first frame of the image and its meta-data. False with the reason in 'problem' */
    bool Attach( const CImage& image, CString& problem );

    /** Takes the levels of the first frame of a serialized image, from the current position of 'source' */
    bool AttachSerialized( CORE::CIOAccess& source, CString& problem );

    /** The number of frames of the input, only the first one is given by this class */
    UInt32 GetFrameCount( void ) const;

    UInt32 GetLevelCount( void ) const;

    UInt32 GetWidth( UInt32 level ) const;

    UInt32 GetHeight( UInt32 level ) const;

    /** The size in bytes of a level as RGBA 8 bit */
    UInt32 GetLevelSize( UInt32 level ) const;

    /** Whether any level of the input has an alpha channel */
    bool HasAlpha( void ) const;

    /**
     *  The pixels of a level as tightly packed RGBA 8 bit, rows top to bottom, GetLevelSize() bytes. 'pixels' points
     *  into the input or into 'scratch', valid until either of them changes
     */
    bool GetLevel( UInt32 level                  ,
                   CORE::CDynamicBuffer& scratch ,
                   const UInt8*& pixels          ,
                   CString& problem              );

    /**
     *  What the colour and the alpha of the input mean: from the writer parameters ColourSpaceKey and AlphaModeKey,
     *  else from the image meta-data with these keys, else sRGB with straight alpha. An input without alpha is opaque.
     *  A parameter with a value that is not known is refused, such a meta-data value is not used
     */
    bool GetSemantics( const CORE::CValueList& params ,
                       TColourSpace& colourSpace      ,
                       CString& alphaMode             ,
                       CString& problem               ) const;

    /** max( 1, floor( side / 2^level ) ) */
    static UInt32 GetLevelSide( UInt32 side, UInt32 level );

    /** Whether 'levelCount' levels can follow from a level 0 of this size and no level is too large, false with the reason in 'problem' */
    static bool CheckChain( UInt32 width       ,
                            UInt32 height      ,
                            UInt32 levelCount  ,
                            CString& problem   );

    private:

    struct SLevel
    {
        UInt32 width;
        UInt32 height;
        TPixelStorageFormat format;
        const UInt8* pixels;        /**< the pixels of an image, NULL for a serialized image */
        UInt64 offset;              /**< where the pixels are in a serialized image */
    };
    typedef GUCEF::vector< SLevel > TLevelVector;

    bool AddLevel( UInt32 width                  ,
                   UInt32 height                 ,
                   TPixelStorageFormat format    ,
                   TBuildinDataType channelType  ,
                   const UInt8* pixels           ,
                   CString& problem              );

    void Reset( void );

    CTextureContainerSource( const CTextureContainerSource& src );              /**< not implemented */
    CTextureContainerSource& operator=( const CTextureContainerSource& src );   /**< not implemented */

    TLevelVector m_levels;
    CORE::CIOAccess* m_serialized;
    CORE::CValueList m_metaData;
    UInt32 m_frameCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CTEXTURECONTAINERSOURCE_H ? */
