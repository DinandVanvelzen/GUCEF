/*
 *  assetcookerOGRENEXT: Lightmap pages as linear light of one size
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CLINEARLIGHTMAPCOOK_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CLINEARLIGHTMAPCOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIBAKEDLIGHTINGPAGECOOK_H
#include "assetcookerOGRECOMMON_CIBakedLightingPageCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIBAKEDLIGHTINGPAGECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIBAKEDLIGHTINGPAGECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#include "AssetConverterLib_CCookProfile.h"
#define ASSETCONVERTERLIB_CCOOKPROFILE_H
#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The lightmap pages as COgreNextBakedLighting of pluginglueOGRENEXT takes them: linear light (the irradiance over pi), a dominant direction and shadow
 *  masks, all pages of a kind with one size and one format, as they become the slices of one texture array.
 *
 *  - The size of a kind is the largest width and height of its pages. A smaller page is at the start of its texture, its last texels go
 *    on to the ends, and the places of the bindings and of their instances are scaled to it.
 *  - The coefficient pages of Unreal are decoded at each texel of the rectangle of each binding with the coefficients of that binding, and the texel
 *    around the rectangle with them for the filter of the sampler. A page has half the height then: its coefficients are in two halves. The light
 *    along a normal n of the frame of the source, colour * ( dot( A, n ) + c ), is stored as the light 2 c colour with the direction A / 2c: the shader reads
 *    light * ( dot( n, direction ) + 0.5 ). Such a direction can have the length 1, so the direction scale of the page is 2.
 *  - The signed distances of an Unreal shadow map become the visibility with the penumbra of the binding.
 *  - A direction map has the size of its light: one of another size is resampled.
 *  - The sky occlusion and the ambient occlusion mask of a page of light have the size of the light too.
 *
 *  The light is written in the format of CTextureCooker::GetLightFormat(), one for all pages, all other kinds as RGBA8.
 *  For BC6H the size of the pages of light is rounded up to whole blocks.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CLinearLightmapCook : public OGRECOMMON::CIBakedLightingPageCook
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef MATERIAL::CBakedLightingDefinition TDefinition;

    /** All of them must outlive the cook */
    CLinearLightmapCook( OGRECOMMON::COutputNames& names              ,
                         const ASSETCONVERTER::CCookProfile& profile  ,
                         ASSETCONVERTER::CConversionReport& report    );

    virtual ~CLinearLightmapCook();

    virtual bool CookPages( const TPageFilesVector& files                                  ,
                            const CORE::CString& sceneStem                                 ,
                            MATERIAL::CBakedLightingDefinition& definition                 ,
                            MATERIAL::CBakedLightingData::TFloatVectorVector& instanceBiases ,
                            const TUInt32Vector& biasBlocks                                ,
                            OGRECOMMON::CFoliageCook::TFileCallback addFile                ,
                            void* context                                                  ,
                            CORE::CString::StringVector& written                           ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The light and the direction of a texel of an Unreal page.
     *  @param first the texel of the upper half of the page, 0 to 1
     *  @param second the texel of the lower half
     *  @param light the light for an even direction, in the unit of a linear page
     *  @param direction in the frame of the source, each component from -1 to 1
     */
    static void DecodeUnreal( const TDefinition::CBinding& binding, bool isHighQuality, const Float32 first[ 4 ], const Float32 second[ 4 ], Float32 light[ 3 ], Float32 direction[ 3 ] );

    private:

    /** A picture of 4 floats per texel, rows top to bottom */
    class SPicture
    {
        public:

        UInt32 width;
        UInt32 height;
        TFloatVector texels;

        SPicture( void );
    };

    enum EKind
    {
        KIND_LIGHT = 0,
        KIND_DIRECTION,
        KIND_SHADOW,
        KIND_SKYOCCLUSION,
        KIND_AOMASK,

        KIND_COUNT
    };

    /** A rectangle of texels of a binding or of one of its instances */
    class SRectangle
    {
        public:

        Int32 left, top, right, bottom;     /**< the last ones are not in it */
        const TDefinition::CBinding* binding;
    };
    typedef GUCEF::vector< SRectangle > TRectangleVector;

    bool Load( const CORE::CString& path, const CORE::CString& label, SPicture& picture );

    /** The pictures of a page in the encoding of the runtime; an empty one for what the page does not have */
    bool MakePage( size_t page, const SPageFiles& files, const TDefinition& definition, const MATERIAL::CBakedLightingData::TFloatVectorVector& instanceBiases, const TUInt32Vector& biasBlocks, SPicture pictures[ KIND_COUNT ] );

    static void GetRectangles( size_t page, bool isShadow, UInt32 width, UInt32 height, const TDefinition& definition, const MATERIAL::CBakedLightingData::TFloatVectorVector& instanceBiases, const TUInt32Vector& biasBlocks, TRectangleVector& rectangles );

    static void Decode( const SPicture& source, TDefinition::ELightmapEncoding encoding, const TRectangleVector& rectangles, SPicture& main, SPicture& direction );

    static void DecodeTexel( const SPicture& source, TDefinition::ELightmapEncoding encoding, const TDefinition::CBinding& binding, UInt32 x, UInt32 y, SPicture& main, SPicture& direction );

    /** The whole picture in another size */
    static void Resize( SPicture& picture, UInt32 width, UInt32 height );

    /** Makes the picture larger with its last column and row */
    static void Pad( SPicture& picture, UInt32 width, UInt32 height );

    bool Write( EKind kind, const CORE::CString& lightFormat, const SPicture& picture, const CORE::CString& stem, size_t page, OGRECOMMON::CFoliageCook::TFileCallback addFile, void* context, CORE::CString& name );

    CLinearLightmapCook( const CLinearLightmapCook& src );              /**< not implemented */
    CLinearLightmapCook& operator=( const CLinearLightmapCook& src );   /**< not implemented */

    private:

    OGRECOMMON::COutputNames& m_names;
    const ASSETCONVERTER::CCookProfile& m_profile;
    ASSETCONVERTER::CConversionReport& m_report;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CLINEARLIGHTMAPCOOK_H ? */
