/*
 *  AssetConverterLib: the textures of a folder that is packed as a whole, in the sizes and the formats of the pack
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDFOLDERTEXTURES_H
#define ASSETCONVERTERLIB_CPACKBUILDFOLDERTEXTURES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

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
 *  Makes the block compressed textures of a folder again in the size and the format that the pack asks for. The files keep their names, as other
 *  files of the folder name them; so only DDS files are made again, and into DDS files. The format of a file tells what it is for:
 *
 *      normal    BC5
 *      mask      BC4: one channel of data
 *      data      BC1, BC3 or BC7 without the mark of sRGB: channels of data
 *      colour    BC1, BC3 or BC7 with the mark of sRGB and an alpha of 1 everywhere
 *      alpha     the same with another alpha
 *
 *  Settings:
 *
 *      { "maxSize": 1024, "formats": { "colour": "dds:bc1" }, "quality": 0.5, "shrinkFlat": true,
 *        "rules": [ { "match": [ "sign_*" ], "maxSize": 256 }, { "match": [ "map.dds" ], "keep": true } ] }
 *
 *  - maxSize: the largest side; absent or 0 for no limit.
 *  - formats: the block format per use; a use that is not listed keeps the format of the file.
 *  - quality: 0 (fast) to 1 (best), for the encoder.
 *  - shrinkFlat (true): a texture whose texels are all alike to the eye becomes one of 4 x 4 texels.
 *  - rules: other values for the files whose name or path below the folder matches, "*" and "?" free. A later rule goes before an earlier one. "keep" leaves
 *    the files as they are.
 *
 *  Blocks that fit are taken over from the mipmaps of the file and not encoded again. Cube maps, volumes, arrays and light (BC6H) stay as they are.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildFolderTextures
{
    public:

    enum EUse
    {
        USE_NONE = 0 ,      /**< not a texture that is made again */
        USE_COLOUR   ,
        USE_ALPHA    ,
        USE_NORMAL   ,
        USE_MASK     ,
        USE_DATA
    };
    typedef enum EUse TUse;

    static const Int32 FlatRange = 4;       /**< a channel is flat when its values differ by this much of 255 at most */

    /** False, with the reason, for settings that have an unknown member, use or format */
    static bool Check( const CORE::CDataNode& settings, CORE::CString& problem );

    /** The block formats that the settings name, in upper case, each once */
    static void GetFormats( const CORE::CDataNode& settings, CORE::CString::StringSet& formats );

    /** The settings that hold for a file: those of the folder with the rules that match */
    static void GetSettingsOfFile( const CORE::CDataNode& settings, const CORE::CString& file, CORE::CDataNode& result );

    /** What a texture is for by its format. Colour is USE_COLOUR: whether it has an alpha is known when it is decoded */
    static TUse GetUse( const IMAGE::CDdsFile& texture );

    /**
     *  Makes one texture. True with an empty 'file' when the source can stay as it is
     *  @param settings those of GetSettingsOfFile()
     *  @param path the VFS path of the DDS file, for messages and for decoding
     */
    static bool Make( const CORE::CDataNode& settings, const CORE::CString& path, const IMAGE::CDdsFile& source, CORE::CDynamicBuffer& file, CORE::CString& problem );

    private:

    static bool ReadFormat( const CORE::CDataNode& settings, const char* use, CORE::CString& encoding, CORE::CString& problem );

    static bool CheckMembers( const CORE::CDataNode& settings, bool isRule, CORE::CString& problem );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDFOLDERTEXTURES_H ? */
