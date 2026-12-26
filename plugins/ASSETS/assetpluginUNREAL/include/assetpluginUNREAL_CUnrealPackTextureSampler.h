/*
 *  assetpluginUNREAL: Samples the textures of a pack for the evaluation of a material graph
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKTEXTURESAMPLER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKTEXTURESAMPLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#include "assetpluginUNREAL_CUnrealTextureConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#include "assetpluginUNREAL_CUnrealMaterialGraphEvaluator.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Samples the textures of the pack: each is converted once into the texture folder and read back as 8 bit pixels.
 *  Colour textures (sRGB) answer linear values, as the sampler of a material does.
 */
class CUnrealPackTextureSampler : public CUnrealMaterialGraphEvaluator::CITextureSampler
{
    public:

    CUnrealPackTextureSampler( const CUnrealObjectPathResolver& resolver ,
                         CIUnrealOodleProvider* provider           ,
                         const CORE::CString& folder               ,
                         ASSETCONVERTER::CConversionReport& report )
        : m_resolver( resolver )
        , m_provider( provider )
        , m_folder( folder )
        , m_report( report )
    {GUCEF_TRACE;
    }

    virtual bool Sample( const CORE::CString& objectPath, Float32 u, Float32 v, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const SPicture& picture = Load( objectPath );
        if ( picture.pixels.IsNULL() )
            return false;

        // bilinear, wrapped, texel centres at half texels
        const UInt32 width = picture.width;
        const UInt32 height = picture.height;
        const Float32 x = ( u - floorf( u ) ) * (Float32) width - 0.5f;
        const Float32 y = ( v - floorf( v ) ) * (Float32) height - 0.5f;
        const Float32 fx = floorf( x );
        const Float32 fy = floorf( y );
        const Float32 tx = x - fx;
        const Float32 ty = y - fy;
        const Int32 x0 = (Int32) fx;
        const Int32 y0 = (Int32) fy;
        Float32 corners[ 4 ][ 4 ];
        for ( UInt32 c=0; c<4; ++c )
            Texel( picture, x0 + (Int32) ( c & 1 ), y0 + (Int32) ( c >> 1 ), corners[ c ] );
        for ( UInt32 i=0; i<4; ++i )
        {
            const Float32 top = corners[ 0 ][ i ] + ( corners[ 1 ][ i ] - corners[ 0 ][ i ] ) * tx;
            const Float32 bottom = corners[ 2 ][ i ] + ( corners[ 3 ][ i ] - corners[ 2 ][ i ] ) * tx;
            rgba[ i ] = top + ( bottom - top ) * ty;
        }
        return true;
    }

    /** The width or height of the largest of the textures that were read, 0 when none was */
    UInt32 GetLargest( const CORE::CString::StringSet& objectPaths ) const
    {GUCEF_TRACE;

        UInt32 largest = 0;
        for ( CORE::CString::StringSet::const_iterator i = objectPaths.begin(); i != objectPaths.end(); ++i )
        {
            TPictureMap::const_iterator picture = m_pictures.find( *i );
            if ( picture == m_pictures.end() || (*picture).second.pixels.IsNULL() )
                continue;
            largest = (*picture).second.width > largest ? (*picture).second.width : largest;
            largest = (*picture).second.height > largest ? (*picture).second.height : largest;
        }
        return largest;
    }

    /** Why textures could not be read, by object path */
    const CORE::CString::StringMap& GetProblems( void ) const
    {GUCEF_TRACE;

        return m_problems;
    }

    private:

    class SPicture
    {
        public:

        IMAGE::TPixelMapPtr pixels;
        UInt32 width;
        UInt32 height;
        UInt32 channels;
        bool srgb;
        Float32 linear[ 256 ];      /**< sRGB byte to linear */

        SPicture( void )
            : pixels()
            , width( 0 )
            , height( 0 )
            , channels( 0 )
            , srgb( false )
        {GUCEF_TRACE;

            for ( UInt32 i=0; i<256; ++i )
                linear[ i ] = (Float32) i / 255.0f;
        }
    };
    typedef GUCEF::map< CORE::CString, SPicture > TPictureMap;

    void Texel( const SPicture& picture, Int32 x, Int32 y, Float32 rgba[ 4 ] ) const
    {GUCEF_TRACE;

        x %= (Int32) picture.width;
        y %= (Int32) picture.height;
        if ( x < 0 )
            x += (Int32) picture.width;
        if ( y < 0 )
            y += (Int32) picture.height;
        const UInt8* texel = static_cast< const UInt8* >( picture.pixels->GetDataPtr() ) + ( (size_t) y * picture.width + (size_t) x ) * picture.channels;
        if ( picture.channels < 3 )
        {
            // a grey texture samples as (g, g, g, 1), as the G8 and R8 forms do
            rgba[ 0 ] = rgba[ 1 ] = rgba[ 2 ] = picture.srgb ? picture.linear[ texel[ 0 ] ] : (Float32) texel[ 0 ] / 255.0f;
            rgba[ 3 ] = 1.0f;
            return;
        }
        for ( UInt32 i=0; i<3; ++i )
            rgba[ i ] = picture.srgb ? picture.linear[ texel[ i ] ] : (Float32) texel[ i ] / 255.0f;
        rgba[ 3 ] = picture.channels > 3 ? (Float32) texel[ 3 ] / 255.0f : 1.0f;
    }

    const SPicture& Load( const CORE::CString& objectPath )
    {GUCEF_TRACE;

        TPictureMap::iterator known = m_pictures.find( objectPath );
        if ( known != m_pictures.end() )
            return (*known).second;
        SPicture& picture = m_pictures[ objectPath ];

        CORE::CString vfsPath;
        if ( !m_resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindUsesTexture, vfsPath, true ) ||
             !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( vfsPath ) )
        {
            m_problems[ objectPath ] = "not in the pack";
            return picture;
        }
        CUnrealPackage package;
        if ( !package.Open( vfsPath ) )
        {
            m_problems[ objectPath ] = "the package cannot be read: " + package.GetError();
            return picture;
        }
        Int32 exportIndex = -1;
        for ( size_t i=0; i<package.GetExports().size(); ++i )
            if ( package.GetExports()[ i ].outerIndex.IsNull() && "Texture2D" == package.GetClassName( package.GetExports()[ i ] ) )
            {
                exportIndex = (Int32) i;
                break;
            }
        if ( exportIndex < 0 )
        {
            m_problems[ objectPath ] = "the package holds no Texture2D";
            return picture;
        }
        CUnrealTextureConverter::SResult result;
        if ( !CUnrealTextureConverter::Convert( package, (UInt32) exportIndex, m_provider, &m_report, m_folder, result ) )
        {
            m_problems[ objectPath ] = result.error;
            return picture;
        }
        m_report.AddOutputFile( result.file, CORE::CString::StringVector() );
        CORE::CString problem;
        IMAGE::TPixelMapPtr pixels;
        if ( !ASSETCONVERTER::CTextureBaker::LoadPicture( result.file, pixels, problem ) || pixels.IsNULL() )
        {
            m_problems[ objectPath ] = problem.IsNULLOrEmpty() ? CORE::CString( "the image file cannot be read" ) : problem;
            return picture;
        }
        // 16 bit sources are sampled at 8 bits, as precise as the baked texture is
        if ( GUCEF::DATATYPE_UINT8 != pixels->GetPixelComponentDataType() && !pixels->ConvertFormatTo( GUCEF::DATATYPE_UINT8 ) )
        {
            m_problems[ objectPath ] = "the image has channels of a type that cannot be reduced to 8 bits";
            return picture;
        }
        const UInt32 channels = pixels->GetNumberOfChannelsPerPixel();
        if ( 1 != channels && 3 != channels && 4 != channels )
        {
            m_problems[ objectPath ] = "the image has " + CORE::UInt32ToString( channels ) + " channels";
            return picture;
        }
        CUnrealTextureReader reader;
        CUnrealTextureReader::STextureSource source;
        reader.Read( package, (UInt32) exportIndex, source );

        picture.pixels = pixels;
        picture.width = pixels->GetWidthInPixels();
        picture.height = pixels->GetHeightInPixels();
        picture.channels = channels;
        picture.srgb = source.srgb && !source.IsNormalMap();
        if ( picture.srgb )
            for ( UInt32 i=0; i<256; ++i )
                picture.linear[ i ] = MATH::SrgbToLinear( (Float32) i / 255.0f );
        if ( 0 == picture.width || 0 == picture.height )
        {
            picture.pixels = IMAGE::TPixelMapPtr();
            m_problems[ objectPath ] = "the image is empty";
            return picture;
        }
        return picture;
    }

    const CUnrealObjectPathResolver& m_resolver;
    CIUnrealOodleProvider* m_provider;
    CORE::CString m_folder;
    ASSETCONVERTER::CConversionReport& m_report;
    TPictureMap m_pictures;
    CORE::CString::StringMap m_problems;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKTEXTURESAMPLER_H ? */
