/*
 *  assetpluginUNREAL: Bakes the material graphs of particle materials into textures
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>
#include <stdio.h>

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

#ifndef GUCEF_ASSETCONVERTER_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define GUCEF_ASSETCONVERTER_CVFSPATHS_H
#endif /* GUCEF_ASSETCONVERTER_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#include "assetpluginUNREAL_CUnrealTextureConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#include "assetpluginUNREAL_CUnrealMaterialInstanceReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#include "assetpluginUNREAL_CUnrealMaterialGraphEvaluator.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H ? */

#include "assetpluginUNREAL_CUnrealParticleMaterialBaker.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "unreal";
static const UInt32 MinBakeSize = 64;
static const UInt32 MaxBakeSize = 256;
static const UInt32 MaxSheetBakeSize = 1024;   /**< a flipbook keeps more of its frames */
static const UInt32 PlainBakeSize = 128;       /**< the size of a graph that samples no texture */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/**
 *  Samples the textures of the pack: each is converted once into the texture folder and read back as 8 bit pixels.
 *  Colour textures (sRGB) answer linear values, as the sampler of a material does.
 */
class CPackTextureSampler : public CUnrealMaterialGraphEvaluator::CITextureSampler
{
    public:

    CPackTextureSampler( const CUnrealObjectPathResolver& resolver ,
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

    struct SPicture
    {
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
            if ( package.GetExports()[ i ].outerIndex.IsNull() && CUnrealTextureReader::IsTextureClass( package.GetClassName( package.GetExports()[ i ] ) ) )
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

/*-------------------------------------------------------------------------*/

/** A list for the report: the first few entries and how many more there are */
CORE::CString
ListOf( const CORE::CString::StringSet& items )
{GUCEF_TRACE;

    CORE::CString list;
    UInt32 count = 0;
    for ( CORE::CString::StringSet::const_iterator i = items.begin(); i != items.end(); ++i, ++count )
    {
        if ( count == 4 )
        {
            list += " and " + CORE::UInt32ToString( (UInt32) items.size() - 4 ) + " more";
            break;
        }
        list += ( 0 == count ? "" : ", " ) + (*i);
    }
    return list;
}

/*-------------------------------------------------------------------------*/

/** A file name made of the letters, digits, '-' and '_' of the name */
CORE::CString
FileNameOf( const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString out;
    for ( UInt32 i=0; i<name.Length(); ++i )
    {
        const char c = name[ i ];
        const bool plain = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '-' == c || '_' == c;
        out += plain ? c : '_';
    }
    return out.IsNULLOrEmpty() ? CORE::CString( "material" ) : out;
}

/*-------------------------------------------------------------------------*/

/**
 *  Compresses colour above 1 into 0..1 with the brightest value at 1: v' = (1 - e^-v) / (1 - e^-peak), applied to the
 *  brightest channel of each texel so the hue stays. The shape of a bright glow stays visible where scaling it down by the
 *  peak would leave only its core.
 */
void
CompressHighlights( Float32 rgb[ 3 ], Float32 peak )
{GUCEF_TRACE;

    const Float32 brightest = rgb[ 0 ] > rgb[ 1 ] ? ( rgb[ 0 ] > rgb[ 2 ] ? rgb[ 0 ] : rgb[ 2 ] ) : ( rgb[ 1 ] > rgb[ 2 ] ? rgb[ 1 ] : rgb[ 2 ] );
    if ( brightest <= 0.0f )
        return;
    const Float32 compressed = ( 1.0f - expf( -brightest ) ) / ( 1.0f - expf( -peak ) );
    const Float32 scale = compressed / brightest;
    for ( UInt32 i=0; i<3; ++i )
        rgb[ i ] *= scale;
}

/*-------------------------------------------------------------------------*/

/**
 *  Drops the finding of the material mapper that names the texture it chose for an effect material: the baked graph
 *  replaces that choice (CUnrealMaterialMapper reports it as "the effect material draws the texture ...").
 */
void
DropTextureChoice( ASSETCONVERTER::CConversionReport& report, const CORE::CString& materialName )
{GUCEF_TRACE;

    ASSETCONVERTER::CConversionReportEntry* entry = report.GetCurrentEntry();
    if ( GUCEF_NULL == entry )
        return;
    ASSETCONVERTER::CConversionReportEntry::TItemVector& items = entry->items;
    for ( size_t i=items.size(); i>0; --i )
    {
        const ASSETCONVERTER::CConversionReportItem& item = items[ i-1 ];
        if ( ASSETCONVERTER::REPORTITEM_APPROXIMATION == item.kind && SourceName == item.source && materialName == item.subject &&
             0 == item.message.HasSubstr( "the effect material draws the texture " ) )
            items.erase( items.begin() + (std::ptrdiff_t) ( i-1 ) );
    }
}

/*-------------------------------------------------------------------------*/

/** A brightness with one decimal */
CORE::CString
PeakText( Float32 peak )
{GUCEF_TRACE;

    return CORE::Float64ToRoundTripString( floor( (Float64) peak * 10.0 + 0.5 ) / 10.0 );
}

/*-------------------------------------------------------------------------*/

Float32
Clamp01( Float32 value )
{GUCEF_TRACE;

    return value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
}

/*-------------------------------------------------------------------------*/

/**
 *  The output that carries the opacity of the blend mode, empty when the blend mode ignores it: an additive, modulating or
 *  opaque material draws its colour only.
 */
CORE::CString
OpacityOutputOf( const CORE::CString& blendMode )
{GUCEF_TRACE;

    if ( "BLEND_Masked" == blendMode )
        return "OpacityMask";
    if ( "BLEND_Translucent" == blendMode || "BLEND_AlphaComposite" == blendMode || "BLEND_AlphaHoldout" == blendMode || "BLEND_TranslucentColoredTransmittance" == blendMode )
        return "Opacity";
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CUnrealParticleMaterialBaker::Bake( const CUnrealObjectPathResolver& resolver ,
                                    CIUnrealOodleProvider* provider           ,
                                    const CORE::CString& folder               ,
                                    ASSETCONVERTER::CAssetScene& scene        ,
                                    ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    // the materials that particles draw with
    typedef GUCEF::map< Int32, GUCEF::vector< size_t > > TSystemsOfMaterial;
    TSystemsOfMaterial materials;
    for ( size_t s=0; s<scene.m_particleSystems.size(); ++s )
    {
        const ASSETCONVERTER::CAssetParticleSystem& system = scene.m_particleSystems[ s ];
        if ( ASSETCONVERTER::PARTICLERENDER_NONE == system.renderer.mode )
            continue;
        if ( system.renderer.material >= 0 && (size_t) system.renderer.material < scene.m_materials.size() )
            materials[ system.renderer.material ].push_back( s );
    }
    if ( materials.empty() )
        return 0;
    if ( folder.IsNULLOrEmpty() )
    {
        report.AddApproximation( SourceName, "materials", "The material graphs of the particles are not baked: the manifest has no intermediate folder to write the textures to" );
        return 0;
    }

    CPackTextureSampler sampler( resolver, provider, folder, report );
    UInt32 baked = 0;
    for ( TSystemsOfMaterial::const_iterator m = materials.begin(); m != materials.end(); ++m )
    {
        ASSETCONVERTER::CAssetMaterial& material = scene.m_materials[ (size_t) (*m).first ];
        const GUCEF::vector< size_t >& systems = (*m).second;
        const CORE::CString objectPath = material.m_source.properties.GetAttributeValue( "objectPath" ).AsString();
        CORE::CString vfsPath;
        CUnrealResolvedMaterial resolved;
        if ( objectPath.IsNULLOrEmpty() )
        {
            report.AddApproximation( SourceName, material.m_name, "The material graph is not baked: the material names no object path" );
            continue;
        }
        if ( !resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindUsesMaterial, vfsPath, true ) )
        {
            report.AddApproximation( SourceName, material.m_name, "The material graph is not baked: " + objectPath + " is not in the pack" );
            continue;
        }
        if ( !CUnrealMaterialInstanceReader::Resolve( vfsPath, resolver, resolved ) )
        {
            report.AddApproximation( SourceName, material.m_name, "The material graph is not baked: " + vfsPath + " cannot be resolved" +
                                     ( resolved.problems.empty() ? CORE::CString::Empty : ( " (" + resolved.problems.back() + ")" ) ) );
            continue;
        }
        if ( resolved.graph.nodes.empty() )
        {
            report.AddApproximation( SourceName, material.m_name, "The material graph is not baked: the master material " + resolved.masterPath + " has no expressions" );
            continue;
        }

        CUnrealMaterialGraphEvaluator evaluator( resolved, sampler );
        // the flipbook the particles play (the sub image size of the first system that draws with the material)
        UInt32 tilesX = 1;
        UInt32 tilesY = 1;
        bool otherSheets = false;
        for ( size_t i=0; i<systems.size(); ++i )
        {
            const ASSETCONVERTER::CAssetParticleSystem::STextureSheet& sheet = scene.m_particleSystems[ systems[ i ] ].textureSheet;
            const UInt32 x = sheet.enabled ? sheet.tilesX : 1;
            const UInt32 y = sheet.enabled ? sheet.tilesY : 1;
            if ( 0 == i )
            {
                tilesX = x;
                tilesY = y;
            }
            else
                otherSheets = otherSheets || x != tilesX || y != tilesY;
        }
        evaluator.SetSheet( tilesX, tilesY );
        const CORE::CString colourOutput = evaluator.HasOutput( "EmissiveColor" ) ? CORE::CString( "EmissiveColor" ) :
                                           ( evaluator.HasOutput( "BaseColor" ) ? CORE::CString( "BaseColor" ) : CORE::CString::Empty );
        if ( colourOutput.IsNULLOrEmpty() )
        {
            report.AddApproximation( SourceName, material.m_name, "The material graph is not baked: the master material " + resolved.masterPath + " has no EmissiveColor or BaseColor output" );
            continue;
        }
        CORE::CString opacityOutput = OpacityOutputOf( resolved.blendMode );
        if ( !opacityOutput.IsNULLOrEmpty() && !evaluator.HasOutput( opacityOutput ) )
            opacityOutput = CORE::CString::Empty;

        // a probe: whether the graph can be evaluated, and which textures it samples
        CUnrealMaterialGraphEvaluator::SValue probe;
        if ( !evaluator.Evaluate( colourOutput, 0.5f, 0.5f, probe ) || ( !opacityOutput.IsNULLOrEmpty() && !evaluator.Evaluate( opacityOutput, 0.5f, 0.5f, probe ) ) )
        {
            report.AddApproximation( SourceName, material.m_name, "The material graph cannot be evaluated (" + ListOf( evaluator.GetUnsupported() ) +
                                     "): the particles draw the texture the material names" );
            continue;
        }
        const UInt32 maxSize = evaluator.UsesSheet() ? MaxSheetBakeSize : MaxBakeSize;
        UInt32 size = sampler.GetLargest( evaluator.GetSampledTextures() );
        size = 0 == size ? PlainBakeSize : ( size < MinBakeSize ? MinBakeSize : ( size > maxSize ? maxSize : size ) );

        // the colour (linear, possibly above 1) and the opacity per texel, at texel centres
        GUCEF::vector< Float32 > colours( (size_t) size * size * 3, 0.0f );
        GUCEF::vector< Float32 > opacities( (size_t) size * size, 1.0f );
        Float32 peak = 0.0f;
        bool evaluated = true;
        for ( UInt32 y=0; y<size && evaluated; ++y )
        {
            for ( UInt32 x=0; x<size; ++x )
            {
                const Float32 u = ( (Float32) x + 0.5f ) / (Float32) size;
                const Float32 v = ( (Float32) y + 0.5f ) / (Float32) size;
                const size_t texel = (size_t) y * size + x;
                CUnrealMaterialGraphEvaluator::SValue colour;
                if ( !evaluator.Evaluate( colourOutput, u, v, colour ) )
                {
                    evaluated = false;
                    break;
                }
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Float32 value = colour.Get( c ) > 0.0f ? colour.Get( c ) : 0.0f;
                    colours[ texel * 3 + c ] = value;
                    peak = value > peak ? value : peak;
                }
                if ( !opacityOutput.IsNULLOrEmpty() )
                {
                    CUnrealMaterialGraphEvaluator::SValue opacity;
                    if ( !evaluator.Evaluate( opacityOutput, u, v, opacity ) )
                    {
                        evaluated = false;
                        break;
                    }
                    opacities[ texel ] = Clamp01( opacity.Get( 0 ) );
                }
            }
        }
        if ( !evaluated )
        {
            report.AddApproximation( SourceName, material.m_name, "The material graph cannot be evaluated over the whole particle (" + ListOf( evaluator.GetUnsupported() ) +
                                     "): the particles draw the texture the material names" );
            continue;
        }

        // the texture: sRGB colour, linear opacity
        GUCEF::vector< UInt8 > bytes( (size_t) size * size * 4, 0 );
        bool opaque = true;
        for ( size_t texel=0; texel<(size_t) size * size; ++texel )
        {
            Float32 rgb[ 3 ] = { colours[ texel * 3 ], colours[ texel * 3 + 1 ], colours[ texel * 3 + 2 ] };
            if ( peak > 1.0f )
                CompressHighlights( rgb, peak );
            for ( UInt32 c=0; c<3; ++c )
                bytes[ texel * 4 + c ] = MATH::ColourQuantize( MATH::LinearToSrgb( Clamp01( rgb[ c ] ) ), 255 );
            bytes[ texel * 4 + 3 ] = MATH::ColourQuantize( opacities[ texel ], 255 );
            opaque = opaque && 255 == bytes[ texel * 4 + 3 ];
        }
        if ( opaque && !opacityOutput.IsNULLOrEmpty() )
        {
            // the cooker reads a blended texture without transparency as a grey mask; this one is a picture, opacity 1 everywhere
            for ( size_t texel=0; texel<(size_t) size * size; ++texel )
                bytes[ texel * 4 + 3 ] = 254;
        }
        const IMAGE::CPixelMap picture( &bytes[ 0 ], size, size, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
        const CORE::CString file = ASSETCONVERTER::CVfsPaths::Join( folder, FileNameOf( material.m_name ) + "_graph.png" );
        if ( !ASSETCONVERTER::CTextureBaker::SavePng( file, picture ) )
        {
            report.AddWarning( SourceName, material.m_name, "The baked material graph cannot be written to " + file );
            continue;
        }
        report.AddOutputFile( file, CORE::CString::StringVector() );

        ASSETCONVERTER::CAssetTexture texture;
        texture.m_name = material.m_name + " graph";
        texture.m_sources.push_back( file );
        texture.m_usage = ASSETCONVERTER::TEXTUREUSAGE_COLOUR;
        // the picture of a sprite covers its quad once; a mesh has the UV set of its own, which can run outside 0..1
        bool meshes = false;
        for ( size_t i=0; i<systems.size(); ++i )
            meshes = meshes || ASSETCONVERTER::PARTICLERENDER_MESH == scene.m_particleSystems[ systems[ i ] ].renderer.mode;
        texture.m_wrapS = meshes ? IMAGE::WRAPMODE_REPEAT : IMAGE::WRAPMODE_CLAMP;
        texture.m_wrapT = meshes ? IMAGE::WRAPMODE_REPEAT : IMAGE::WRAPMODE_CLAMP;
        scene.m_textures.push_back( texture );
        material.m_baseColorTexture = ASSETCONVERTER::CAssetTextureReference( (Int32) scene.m_textures.size() - 1 );
        for ( UInt32 c=0; c<4; ++c )
            material.m_baseColorFactor[ c ] = 1.0f;
        material.m_source.properties.SetAttribute( "graphBaked", colourOutput + ( opacityOutput.IsNULLOrEmpty() ? CORE::CString::Empty : "+" + opacityOutput ) );
        ++baked;
        DropTextureChoice( report, material.m_name );

        // a sub image size only plays a flipbook in a graph that samples one: without, the particles show the whole picture
        if ( !evaluator.UsesSheet() )
        {
            for ( size_t i=0; i<systems.size(); ++i )
                scene.m_particleSystems[ systems[ i ] ].textureSheet.enabled = false;
        }
        else
        if ( otherSheets )
            report.AddApproximation( SourceName, material.m_name, "Particle systems play the flipbook of the material with different frame counts; the baked sheet has " +
                                     CORE::UInt32ToString( tilesX ) + " x " + CORE::UInt32ToString( tilesY ) + " frames" );

        CORE::CString info = "The material graph is baked into a " + CORE::UInt32ToString( size ) + " x " + CORE::UInt32ToString( size ) + " texture: " + colourOutput +
                             ( opacityOutput.IsNULLOrEmpty() ? CORE::CString( " (the blend mode ignores opacity)" ) : " and " + opacityOutput ) +
                             ( evaluator.UsesSheet() && tilesX * tilesY > 1 ? ", a flipbook of " + CORE::UInt32ToString( tilesX ) + " x " + CORE::UInt32ToString( tilesY ) + " frames" : CORE::CString::Empty );
        report.AddInfo( SourceName, material.m_name, info );
        if ( peak > 1.0f )
            report.AddApproximation( SourceName, material.m_name, "The colour of the material graph reaches " + PeakText( peak ) +
                                     "; the baked texture compresses it into 0..1 with its brightest value at 1" );
        if ( !evaluator.GetApproximations().empty() )
            report.AddApproximation( SourceName, material.m_name, "The baked material graph is a still picture: " + ListOf( evaluator.GetApproximations() ) );
        if ( meshes )
            report.AddApproximation( SourceName, material.m_name, "The material graph is baked over the unit square of the first UV set: mesh particles whose UVs run outside the unit square show the picture repeated there, which is the graph only where the graph repeats itself" );
    }

    // the textures the graphs sample that could not be read
    const CORE::CString::StringMap& problems = sampler.GetProblems();
    for ( CORE::CString::StringMap::const_iterator p = problems.begin(); p != problems.end(); ++p )
        report.AddWarning( SourceName, ASSETCONVERTER::CVfsPaths::NameOf( (*p).first ), "A texture of a material graph cannot be read: " + (*p).second );
    return baked;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
