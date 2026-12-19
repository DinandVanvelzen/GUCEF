/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CTEXTURECOOKER_H
#define GUCEF_ASSETCOOKER_OGRE_CTEXTURECOOKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETTEXTURE_H
#include "AssetConverterLib_CAssetTexture.h"
#define ASSETCONVERTERLIB_CASSETTEXTURE_H
#endif /* ASSETCONVERTERLIB_CASSETTEXTURE_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#include "AssetConverterLib_CCookProfile.h"
#define ASSETCONVERTERLIB_CCOOKPROFILE_H
#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Writes the textures of one cook profile, each once per Cook() call, however many assets use it.
 *
 *  Names (relative to the root of the resource group that loads the files; also the Ogre texture names; the files are
 *  written below 'profileDir', the output folder, which is the resource path below that root):
 *    - a file of the intermediate (baked textures, extracted images): <resource path>/<its path in the intermediate>;
 *    - a file of the source of the pack: <resource path>/<its path in the pack>;
 *    - another file: <resource path>/textures/<its file name>.
 *  The resource path is the folder of the cooked files of the pack below that root (CCookSettings::resourcePath).
 *  PNG and JPEG files are copied as they are. A file in another format, and a file larger than the largest texture
 *  size of the profile, is written as PNG (resampled to fit, in linear light for colour), with ".png" in place of its
 *  extension. Formats other than PNG are made by the compressor plugins once they exist; until then a profile that
 *  asks for one gets PNG, which is reported.
 *
 *  Derived textures, which the material mapping makes (a metal-roughness texture with the occlusion packed into red
 *  and the factors folded in, an emissive texture with its factor folded in), are baked with CTextureBaker into
 *  <resource path>/textures/derived/ (the folder textures/derived of the output folder), named after their first source and the hash of the sources and the operations, so the
 *  same derivation is written once, within a run and across runs.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CTextureCooker
{
    public:

    CTextureCooker( const CORE::CString& profileDir      ,
                    const CORE::CString& resourcePath    ,
                    const CORE::CString& intermediateDir ,
                    const CORE::CString& sourceRoot      ,
                    const ASSETCONVERTER::CCookProfile& profile );

    ~CTextureCooker();

    /** The texture as the profile needs it; its resource name in 'name'. False, reported, when it cannot be written */
    bool Cook( const ASSETCONVERTER::CAssetTexture& texture, CORE::CString& name, ASSETCONVERTER::CConversionReport& report );

    /**
     *  Writes the six faces of a cube texture (TEXTURESHAPE_CUBE) as PNG files <base>_rt.png, <base>_lf.png, <base>_up.png,
     *  <base>_dn.png, <base>_fr.png and <base>_bk.png, the suffixes Ogre appends to the name of a cube texture to find its faces
     *  (faces 0 to 5 are +X, -X, +Y, -Y, +Z, -Z of the render system, the order of faceFiles: right, left, up, down, forward,
     *  backward). The faces are written as they are: the orientation of the faces of the intermediate is that of Direct3D cube maps,
     *  which is the layout of the face files of Ogre. 'name' is <base>.png, the name of the texture of a texture unit with the
     *  type 'cubic'; the file of that name is not written. False, reported, when a face is missing, unreadable or the faces differ in size.
     */
    bool CookCube( const ASSETCONVERTER::CAssetTexture& texture, CORE::CString& name, ASSETCONVERTER::CConversionReport& report );

    /** The suffix Ogre appends to the base name of a cube texture for the face (0 to 5): "_rt", "_lf", "_up", "_dn", "_fr", "_bk" */
    static const char* GetCubeFaceSuffix( UInt32 face );

    /** The resource names of the six face files of the cube texture with the name that CookCube() gave */
    static void GetCubeFaceNames( const CORE::CString& name, CORE::CString::StringVector& faces );

    /**
     *  Writes a picture with floating point channels (EXR, HDR) as a DDS file of half floats (R16G16B16A16_FLOAT, one level,
     *  alpha 1 for a picture without alpha, a single channel picture in all three colour channels): the values are kept, not
     *  clamped to 0..1 (values beyond the range of a half float are limited to it, not a number becomes 0). The name is that of
     *  the source below the resource path with the extension ".dds"; 'width' and 'height' are the size of the picture as
     *  the file has it. A picture is written once per cook. The profile limit on the texture size does not apply: the
     *  linear light of a lightmap is not resampled. False, reported under 'label', when the file cannot be read or written.
     */
    bool CookFloatPicture( const CORE::CString& source, const CORE::CString& label, CORE::CString& name, UInt32& width, UInt32& height, ASSETCONVERTER::CConversionReport& report );

    /** Reads the picture of the VFS with its floating point channels as RGBA; false, with the reason in 'problem', when it has other channels or cannot be read */
    static bool LoadFloatPicture( const CORE::CString& vfsPath, UInt32& width, UInt32& height, GUCEF::vector< Float32 >& rgba, CORE::CString& problem );

    /** A texture made with the operations of the texture from its sources; its resource name in 'name' */
    bool CookDerived( const ASSETCONVERTER::CAssetTexture& derived, CORE::CString& name, ASSETCONVERTER::CConversionReport& report );

    /** Whether the main source of the texture has no alpha channel or an alpha of 1 everywhere (results are kept per source) */
    bool HasOpaqueAlpha( const ASSETCONVERTER::CAssetTexture& texture );

    /**
     *  Writes, once per cook, a generated round dot (white, colour and alpha falling off smoothly to the edge) and gives its
     *  resource name: what a particle draws when its material has no texture the cooker can use
     */
    bool CookSoftDot( CORE::CString& name, ASSETCONVERTER::CConversionReport& report );

    /** The VFS path of a resource name */
    CORE::CString ToVfsPath( const CORE::CString& name ) const;

    /** The resource name of a VFS path below the output folder; false for a path outside it */
    bool ToResourceName( const CORE::CString& vfsPath, CORE::CString& name ) const;

    /** The number of files written in this Cook() call */
    UInt32 GetWrittenCount( void ) const;

    private:

    CORE::CString GetOutputName( const CORE::CString& sourcePath ) const;

    bool FitToProfile( const CORE::CString& vfsPath, const ASSETCONVERTER::CAssetTexture& texture, ASSETCONVERTER::CConversionReport& report );

    CTextureCooker( const CTextureCooker& src );              /**< not implemented */
    CTextureCooker& operator=( const CTextureCooker& src );   /**< not implemented */

    private:

    typedef GUCEF::map< CORE::CString, CORE::CString > TStringMap;

    CORE::CString m_profileDir;
    CORE::CString m_resourcePath;
    CORE::CString m_intermediateDir;
    CORE::CString m_sourceRoot;
    ASSETCONVERTER::CCookProfile m_profile;
    ASSETCONVERTER::CTextureBaker m_baker;
    TStringMap m_cooked;            /**< source VFS path to the resource name written for it */
    GUCEF::map< CORE::CString, bool > m_opaqueAlpha;    /**< HasOpaqueAlpha() per source */
    typedef GUCEF::map< CORE::CString, std::pair< UInt32, UInt32 > > TSizeMap;
    TSizeMap m_floatSizes;          /**< the size of the pictures CookFloatPicture() wrote, per source and kind */
    TStringMap m_owners;            /**< lower case resource name to the source VFS path it was written for */
    UInt32 m_written;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CTEXTURECOOKER_H ? */
