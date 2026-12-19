/*
 *  assetpluginBLEND: Sampling an image texture of Blender at a texture coordinate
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDTEXTURESAMPLER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDTEXTURESAMPLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERENVIRONMENT_H
#include "assetpluginBLEND_CBlendModifierEnvironment.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERENVIRONMENT_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERENVIRONMENT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A Tex of the file of the kind image, read into memory as 8 bit pixels: the same value that Blender gives a texture lookup
 *  of a modifier (the intensity is the mean of red, green and blue, with an sRGB image taken to linear). The extension of
 *  the texture (extend, clip, repeat), the interpolation flag and the vertical orientation of Blender (the first row is the
 *  bottom) are applied. Not applied, and named by Notes(): crop, repeat counts, brightness, contrast, saturation, colour factors and a
 *  colour ramp of the texture, and the extension modes clip cube and checker.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendTextureSampler
{
    public:

    CBlendTextureSampler( void );

    /** The name of a texture type of Blender ("clouds", "wood", "image"...) */
    static CORE::CString GetTypeName( Int64 type );

    /** Whether the texture is an image texture */
    static bool IsImageTexture( const CBlendStructView& texture );

    /** Reads the pixels of the image of the texture; false (with the reason in 'problem') when it has none */
    bool Load( CBlendModifierEnvironment& environment, const CBlendStructView& texture, CORE::CString& problem );

    /** The texture coordinate 'x', 'y' in -1 to 1 gives the colour (linear, 0 to 1) and the intensity */
    void Sample( Float32 x, Float32 y, Float32* rgb, Float32& intensity ) const;

    /** What of the texture is not applied, as words for the report; empty when all of it is */
    const CORE::CString& GetNotes( void ) const;

    private:

    void Fetch( Int32 x, Int32 y, Float32* rgb ) const;

    private:

    UInt32 m_width;
    UInt32 m_height;
    UInt32 m_channels;
    GUCEF::vector< UInt8 > m_bytes;
    bool m_isSrgb;
    bool m_isInterpolated;
    Int64 m_extend;
    CORE::CString m_notes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDTEXTURESAMPLER_H ? */
