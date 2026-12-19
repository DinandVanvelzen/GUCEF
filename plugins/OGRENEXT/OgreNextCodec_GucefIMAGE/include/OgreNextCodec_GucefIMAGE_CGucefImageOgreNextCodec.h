/*
 *  OgreNextCodec_GucefIMAGE: OgreNext plugin that decodes and encodes the image formats of gucefIMAGE for OgreNext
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

#ifndef GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTCODEC_H
#define GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTCODEC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreImageCodec2.h"

#ifndef GUCEF_OGRENEXTCODEC_GUCEFIMAGE_MACROS_H
#include "OgreNextCodec_GucefIMAGE_macros.h"
#define GUCEF_OGRENEXTCODEC_GUCEFIMAGE_MACROS_H
#endif /* GUCEF_OGRENEXTCODEC_GUCEFIMAGE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  OgreNext image codec for one file extension, which decodes and encodes through the image codecs of gucefIMAGE.
 *
 *  A decode returns the pixels as image data of the codec family of OgreNext (ImageData2): the pixel format of the
 *  GPU, the box with rows aligned to four bytes, the texture type and the number of mipmap levels. The decoded stream
 *  of the result stays empty, as it does for the decoders of OgreNext itself.
 */
class GUCEF_OGRENEXTCODEC_GUCEFIMAGE_EXPORT_CPP CGucefImageOgreNextCodec : public Ogre::ImageCodec2
{
    public:

    /** The extension is what OgreNext names the codec by, lower case without a dot */
    explicit CGucefImageOgreNextCodec( const Ogre::String& extension );

    virtual ~CGucefImageOgreNextCodec() GUCEF_VIRTUAL_OVERRIDE;

    virtual DecodeResult decode( Ogre::DataStreamPtr& input ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::DataStreamPtr encode( Ogre::MemoryDataStreamPtr& input, CodecDataPtr& codecData ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Files are not written by OgreNext: always refused */
    virtual void encodeToFile( Ogre::MemoryDataStreamPtr& input, const Ogre::String& outFileName, CodecDataPtr& codecData ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::String getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** gucefIMAGE has no way to tell a format from its first bytes: only the extension selects the codec */
    virtual Ogre::String magicNumberToFileExt( const char* magicNumberPtr, size_t maxbytes ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual ValidationStatus validateMagicNumber( const char* magicNumberPtr, size_t maxbytes ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGucefImageOgreNextCodec( const CGucefImageOgreNextCodec& src );              /**< not implemented */
    CGucefImageOgreNextCodec& operator=( const CGucefImageOgreNextCodec& src );   /**< not implemented */

    private:

    Ogre::String m_extension;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTCODEC_H ? */
