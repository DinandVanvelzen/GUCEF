/*
 *  AssetWorkbenchLib: the texture view: a picture of any format Ogre or gucefIMAGE reads, as an image for the image view and the facts for the inspector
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

#ifndef ASSETWORKBENCHLIB_CTEXTUREVIEW_H
#define ASSETWORKBENCHLIB_CTEXTUREVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEDECODEDIMAGE_H
#include "AssetWorkbenchLib_CStageDecodedImage.h"
#define ASSETWORKBENCHLIB_CSTAGEDECODEDIMAGE_H
#endif /* ASSETWORKBENCHLIB_CSTAGEDECODEDIMAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#include "AssetWorkbenchLib_CIStageImageDecoder.h"
#define ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#endif /* ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A picture from the VFS for the image view. The file is read by the image decoder of a stage backend (CIStageImageDecoder);
 *  Load() without a decoder uses the decoder of the Ogre 1.x stage (the image codecs of Ogre, or the gucefIMAGE codecs when Ogre
 *  has none for the file). The result is an IMAGE::CImage with every mip level of every face the file has (cube faces, and the
 *  slices of a 3D texture as frames), and the facts of the file: format, size, mip levels, faces and the memory it takes.
 *
 *  Block compressed data that the decoder hands over as blocks (the formats of EStageBlockFormat) is decoded with CBlockDecoder; other
 *  compressed formats (BC6H, BC7, ETC, ASTC, PVRTC) give the facts but no picture (Displayable() is false and Note() says why).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CTextureView
{
    public:

    class ASSETWORKBENCHLIB_PUBLIC_CPP SInfo
    {
        public:

        CORE::CString path;
        CORE::CString formatName;       /**< the pixel format as the codec has it ("PF_R8G8B8A8", "PF_DXT1") */
        UInt32 width;
        UInt32 height;
        UInt32 depth;
        UInt32 mipLevels;
        UInt32 faces;                   /**< 6 for a cube map */
        UInt64 memoryBytes;             /**< what the data of the file takes, all levels and faces */
        bool isCompressed;
        bool hasAlpha;
        bool isCube;
        bool displayable;
        CORE::CString note;
        SInfo( void );
    };

    CTextureView( void );

    ~CTextureView();

    /** Reads and decodes a picture of the VFS; false with a reason in Note() when that is not possible */
    bool Load( const CORE::CString& vfsPath );

    /** Load() with the decoder of a stage backend */
    bool Load( CIStageImageDecoder& decoder, const CORE::CString& vfsPath );

    /** Takes over what another view loaded (the pictures are shared, not copied): a picture that was decoded on a thread of a pool */
    void Adopt( const CTextureView& loaded );

    /**
     *  Takes what a decoder made of a file (the same conversion as Load() makes); 'problem' is the reason the decoder gave for a
     *  picture that it could not make
     */
    bool SetDecoded( const CStageDecodedImage& decoded, const CORE::CString& problem, const CORE::CString& name );

    void Unload( void );

    bool IsLoaded( void ) const;

    /** The picture for CImageViewForm, which does not own it; NULL when nothing is displayable */
    IMAGE::CImage* GetImage( void );

    const SInfo& GetInfo( void ) const;

    /** The facts as the tree of the property inspector, group Texture */
    void WriteInspectorData( CORE::CDataNode& root ) const;

    /** The first level of the first face as a pixel map, NULL when there is none */
    IMAGE::TPixelMapPtr GetFirstPixelMap( void ) const;

    private:

    CTextureView( const CTextureView& src );
    CTextureView& operator=( const CTextureView& src );

    bool Convert( const CStageDecodedImage& decoded, const CORE::CString& problem );

    private:

    SInfo m_info;
    IMAGE::CImage m_image;
    bool m_loaded;
    bool m_hasImage;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CTEXTUREVIEW_H ? */
