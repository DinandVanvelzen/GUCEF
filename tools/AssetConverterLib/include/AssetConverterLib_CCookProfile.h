/*
 *  AssetConverterLib: a named set of output settings of the cooking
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

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#define ASSETCONVERTERLIB_CCOOKPROFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */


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
 *  A cook profile: a named set of output settings, such as "desktop", "mobile" or "web", for the hardware the output is
 *  drawn on. Each profile cooks into its own folder: <out>/<profile>.
 *
 *  Presets: a profile starts with the settings of the preset that has its name, in any letter case, and with those of
 *  "desktop" when no preset has it:
 *
 *      desktop          BC7, BC5 normals, BC4 masks and BC6H light in DDS, no size limit, 16 influences, full materials
 *      desktop-legacy   BC1 and BC3, BC5 normals in DDS up to 2048 pixels, 4 influences: hardware without BC7
 *      mobile           ASTC in KTX up to 2048 pixels, 4 influences: OpenGL ES 3 hardware with ASTC, Vulkan
 *      mobile-es3       ETC2 in KTX up to 1024 pixels, 60 bones: every OpenGL ES 3.0 hardware
 *      mobile-es2       PNG up to 1024 pixels, basic materials, skinned by the CPU: OpenGL ES 2.0 hardware
 *      web              BC1 and BC3 in DDS up to 1024 pixels, 60 bones: browsers on desktop graphics
 *      web-etc2         ETC2 in KTX up to 1024 pixels, 60 bones: browsers on phone graphics
 *
 *  Its document can name another preset to start from ("preset") and replaces the settings it has:
 *
 *      { "name": "console", "preset": "desktop", "textureFormats": { "normal": "png" }, "maxTextureSize": 4096 }
 *
 *  The format for "hdr" is that of light: "BC6H", one byte per texel, "R11G11B10F" with four or "RGBA16F" with eight. Light with
 *  an alpha or with values below 0 is always written as "RGBA16F", and for "BC6H" also a texture whose size is no multiple of 4 and
 *  every texture when the plugin with the compressor is not loaded.
 *  A texture format is "png" for uncompressed pictures, which serves to look at the output and turns compression off, or a
 *  block format of gucefIMAGE ("BC7", "BC1", "ASTC_6x6", "ETC2_RGB", ...). The compressors are plugins (imgcompressplugin...):
 *  a format without its plugin gives PNG with a remark in the report. A material that reads more channels than the format
 *  has (a mask with occlusion, roughness and metalness of "BC4") gets the format of colour, with alpha when there is any.
 *
 *  A cooker reads the settings it has a use for and says nothing about the others.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CCookProfile
{
    public:

    static const UInt32 MaxBonesPerSubMesh = 256;   /**< the bones that the 8 bit indices of a vertex address */
    static const UInt32 MaxInfluences = 16;         /**< the influences of a vertex that a cooked mesh can hold */

    CORE::CString m_name;
    CORE::CString m_textureFormats[ TEXTUREUSAGE_COUNT ];
    CORE::CString m_alphaTextureFormat;   /**< the format of colour with alpha when it is another one than that of opaque colour; empty: the same */
    CORE::CString m_container;            /**< the file format of block compressed textures where the format allows both: "dds" or "ktx"; ASTC and ETC2 are always "ktx" */
    Float32 m_textureQuality;             /**< 0 (fast) to 1 (best), for the encoder */
    UInt32 m_maxTextureSize;              /**< the largest side in pixels, 0 for no limit */
    Float32 m_textureScale;               /**< above 0 to 1: the part of the size of its textures that the output gets, for a screen with fewer pixels; also of a texture below maxTextureSize, see CTextureSizeRule */
    Float32 m_pixelSizeAtNearest;         /**< the size of a pixel in metres on a surface that faces the camera at its nearest: textures get the size that this needs (CTextureSizeRule); 0: not known */
    Float32 m_texelsPerPixel;             /**< the texels for each pixel of that view: above 1 for what is looked at closely, below for what repeats */
    bool m_generateMips;
    Float32 m_lodBias;
    UInt32 m_minLod;                      /**< the first level that is kept of an asset whose LOD settings do not say it */
    bool m_packVertices;                  /**< smaller types for the elements of a vertex */
    bool m_optimiseIndices;               /**< triangles and vertices in the order that the hardware caches like, equal vertices once */
    bool m_hardwareSkinning;              /**< the materials of skinned meshes ask for skinning by the GPU; false: the CPU skins */
    UInt32 m_maxBonesPerSubMesh;          /**< 1 to MaxBonesPerSubMesh: a sub mesh that uses more is split */
    UInt32 m_maxInfluences;               /**< 1 to MaxInfluences: the strongest influences of a vertex that are kept */
    TMaterialTier m_materialTier;         /**< what the materials may cost: basic is the base colour with lighting per vertex; reduced has the materials of full */
    bool m_alphaToCoverage;               /**< soft edges for cut out materials on targets with multisampling */
    Float32 m_particleScale;              /**< the part of the particles that is kept, 0 to 1 */
    Float32 m_animationTolerance;         /**< how far the reduction of skeleton keys can move the end of a chain of bones, as a part of the size of the skeleton; 0 keeps every key */
    CORE::CString m_platform;     /**< the platform name that platform specific settings of an asset apply to (the MinLod of Unreal LOD settings by platform: "Android", "Mobile"); empty selects by the name of the profile */

    /** The default profile: "desktop" */
    CCookProfile( void );

    /** A profile with the settings of the preset of this name, those of "desktop" when there is none */
    explicit CCookProfile( const CORE::CString& profileName );

    /** Takes the settings of a preset and keeps the name of the profile. False, with nothing changed, when no preset has the name */
    bool ApplyPreset( const CORE::CString& presetName );

    static CORE::CString::StringVector GetPresetNames( void );

    const CORE::CString& GetTextureFormat( TTextureUsage usage ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    /** False, with nothing changed, for a document without a name or with a "preset" that is not there */
    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */
