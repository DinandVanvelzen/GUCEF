/*
 *  imgcompresspluginETCPAK: Image compressor "etcpak": ETC2 and EAC with etcpak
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

#ifndef GUCEF_IMGCOMPRESSPLUGINETCPAK_CETCPAKIMAGECOMPRESSOR_H
#define GUCEF_IMGCOMPRESSPLUGINETCPAK_CETCPAKIMAGECOMPRESSOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H
#include "gucefIMAGE_CBlockImageCompressor.h"
#define GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H
#endif /* GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H ? */

#ifndef GUCEF_IMGCOMPRESSPLUGINETCPAK_MACROS_H
#include "imgcompresspluginETCPAK_macros.h"
#define GUCEF_IMGCOMPRESSPLUGINETCPAK_MACROS_H
#endif /* GUCEF_IMGCOMPRESSPLUGINETCPAK_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMGCOMPRESSPLUGINETCPAK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  ETC2 RGB, ETC2 RGBA and the unsigned EAC R11 and EAC RG11 with etcpak.
 *
 *  EAC R11 takes the red channel, EAC RG11 red and green, both with the 8 bits of precision that the encoder reads.
 *  The encoder picks the mode of an ETC2 colour block by the contrast of the block. From a quality of 0.5 on the block is
 *  also encoded in the planar mode and the result with the smallest error is kept. A block with one colour always uses
 *  the planar mode, which is off by 2 of 255 at most.
 *  The EAC blocks are the same at every quality. The error weights of etcpak are fixed: the colour space makes no
 *  difference.
 */
class IMGCOMPRESSPLUGINETCPAK_PUBLIC_CPP CEtcpakImageCompressor : public IMAGE::CBlockImageCompressor
{
    public:

    CEtcpakImageCompressor( void );

    virtual ~CEtcpakImageCompressor();

    /** The name it registers under. Not a static string: a plugin can be unloaded after the static objects are gone */
    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual TFormatVector GetFormats( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual IMAGE::CBlockRowEncoder* CreateRowEncoder( const CORE::CString& format      ,
                                                       Float32 quality                  ,
                                                       IMAGE::TColourSpace colourSpace  ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CEtcpakImageCompressor( const CEtcpakImageCompressor& src );
    CEtcpakImageCompressor& operator=( const CEtcpakImageCompressor& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMGCOMPRESSPLUGINETCPAK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMGCOMPRESSPLUGINETCPAK_CETCPAKIMAGECOMPRESSOR_H ? */
