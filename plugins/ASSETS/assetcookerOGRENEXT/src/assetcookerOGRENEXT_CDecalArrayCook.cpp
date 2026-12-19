/*
 *  assetcookerOGRENEXT: the array textures and the values of the decals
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
#include <algorithm>
#include <iterator>

#include "OgreDataStream.h"
#include "OgreException.h"
#include "OgreImage2.h"
#include "OgreTextureBox.h"

#ifndef GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#include "gucefIMAGE_CPixelMapChannelAccess.h"
#define GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#endif /* GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H
#include "assetcookerOGRENEXT_CMaterialPlan.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#include "assetcookerOGRENEXT_CDecalArrayCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/** The names of the files and the pixel formats */
static const char* const ArrayNames[ CDecalArrayCook::ARRAY_COUNT ] = { "decalcolours", "decalnormals", "decalemission" };

/** The samples along a side of a texel of a slice: a larger picture is read with gaps */
static const UInt32 MaxSamples = 16;

/** The roughness and metalness of decals are read at this many points along a side of the texture */
static const UInt32 SurfaceSamples = 32;

/*-------------------------------------------------------------------------*/

static UInt32
WrapTexel( Int32 texel, UInt32 size, IMAGE::TWrapMode mode )
{GUCEF_TRACE;

    const Int32 count = (Int32) size;
    if ( IMAGE::WRAPMODE_CLAMP == mode )
        return (UInt32) std::min( std::max( texel, (Int32) 0 ), count - 1 );
    const Int32 period = IMAGE::WRAPMODE_MIRROR == mode ? count * 2 : count;
    Int32 wrapped = texel % period;
    if ( wrapped < 0 )
        wrapped += period;
    return (UInt32) ( wrapped < count ? wrapped : period - 1 - wrapped );
}

/*-------------------------------------------------------------------------*/

static Float32
Limit( Float32 value, Float32 lowest, Float32 highest )
{GUCEF_TRACE;

    return value > lowest ? std::min( value, highest ) : lowest;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDecalArrayCook::CPlacement::CPlacement( void )
    : m_isPlaced( false )
    , m_order( 0 )
    , m_roughness( 1.0f )
    , m_metalness( 0.0f )
    , m_ignoresAlphaDiffuse( false )
    , m_changes( 0 )
    , m_multiplies( false )
{GUCEF_TRACE;

    for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
        m_slices[ k ] = 0;
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::CPlacement::IsPlaced( void ) const
{GUCEF_TRACE;

    return m_isPlaced;
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalArrayCook::CPlacement::GetSlice( EArray kind ) const
{GUCEF_TRACE;

    return m_slices[ kind ];
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalArrayCook::CPlacement::GetOrder( void ) const
{GUCEF_TRACE;

    return m_order;
}

/*-------------------------------------------------------------------------*/

Float32
CDecalArrayCook::CPlacement::GetRoughness( void ) const
{GUCEF_TRACE;

    return m_roughness;
}

/*-------------------------------------------------------------------------*/

Float32
CDecalArrayCook::CPlacement::GetMetalness( void ) const
{GUCEF_TRACE;

    return m_metalness;
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::CPlacement::IgnoresAlphaDiffuse( void ) const
{GUCEF_TRACE;

    return m_ignoresAlphaDiffuse;
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalArrayCook::CPlacement::GetChanges( void ) const
{GUCEF_TRACE;

    return m_changes;
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::CPlacement::Multiplies( void ) const
{GUCEF_TRACE;

    return m_multiplies;
}

/*-------------------------------------------------------------------------*/

CDecalArrayCook::SPicture::SPicture( void )
    : width( 0 )
    , height( 0 )
    , texels()
{GUCEF_TRACE;

    wrap[ 0 ] = wrap[ 1 ] = IMAGE::WRAPMODE_REPEAT;
}

/*-------------------------------------------------------------------------*/

CDecalArrayCook::SSlice::SSlice( void )
    : material( -1 )
    , isWeighted( false )
    , opacity( 1.0f )
{GUCEF_TRACE;

    uvScale[ 0 ] = uvScale[ 1 ] = 1.0f;
    uvOffset[ 0 ] = uvOffset[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::SSlice::operator==( const SSlice& other ) const
{GUCEF_TRACE;

    return material == other.material && isWeighted == other.isWeighted && opacity == other.opacity &&
           uvScale[ 0 ] == other.uvScale[ 0 ] && uvScale[ 1 ] == other.uvScale[ 1 ] &&
           uvOffset[ 0 ] == other.uvOffset[ 0 ] && uvOffset[ 1 ] == other.uvOffset[ 1 ];
}

/*-------------------------------------------------------------------------*/

CDecalArrayCook::SSource::SSource( void )
    : picture( GUCEF_NULL )
    , transform()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::SSource::Sample( Float32 u, Float32 v, Float32 rgba[ 4 ] ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == picture )
    {
        rgba[ 0 ] = rgba[ 1 ] = rgba[ 2 ] = rgba[ 3 ] = 1.0f;
        return;
    }
    const MATH::TFloat32Point2D place = transform.TransformPoint2D( MATH::TFloat32Point2D( u, v ) );
    const Float32 x = place.x * picture->width - 0.5f;
    const Float32 y = place.y * picture->height - 0.5f;
    const Int32 left = (Int32) floorf( x );
    const Int32 top = (Int32) floorf( y );
    const Float32 along = x - left;
    const Float32 down = y - top;
    const size_t columns[ 2 ] = { WrapTexel( left, picture->width, picture->wrap[ 0 ] ), WrapTexel( left + 1, picture->width, picture->wrap[ 0 ] ) };
    const size_t rows[ 2 ] = { WrapTexel( top, picture->height, picture->wrap[ 1 ] ), WrapTexel( top + 1, picture->height, picture->wrap[ 1 ] ) };
    for ( UInt32 c=0; c<4; ++c )
    {
        const Float32 upper = picture->texels[ ( rows[ 0 ] * picture->width + columns[ 0 ] ) * 4 + c ] * ( 1.0f - along ) + picture->texels[ ( rows[ 0 ] * picture->width + columns[ 1 ] ) * 4 + c ] * along;
        const Float32 lower = picture->texels[ ( rows[ 1 ] * picture->width + columns[ 0 ] ) * 4 + c ] * ( 1.0f - along ) + picture->texels[ ( rows[ 1 ] * picture->width + columns[ 1 ] ) * 4 + c ] * along;
        rgba[ c ] = upper * ( 1.0f - down ) + lower * down;
    }
}

/*-------------------------------------------------------------------------*/

CDecalArrayCook::CDecalArrayCook( const ASSETCONVERTER::CAssetScene& scene    ,
                                  OGRECOMMON::COutputNames& names             ,
                                  const ASSETCONVERTER::CCookProfile& profile ,
                                  ASSETCONVERTER::CConversionReport& report   )
    : m_scene( scene )
    , m_names( names )
    , m_profile( profile )
    , m_report( report )
    , m_placements()
    , m_pictures()
{GUCEF_TRACE;

    for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
        m_isUsed[ k ] = false;
}

/*-------------------------------------------------------------------------*/

CDecalArrayCook::~CDecalArrayCook()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CDecalArrayCook::CPlacement*
CDecalArrayCook::GetPlacement( size_t decal ) const
{GUCEF_TRACE;

    return decal < m_placements.size() && m_placements[ decal ].m_isPlaced ? &m_placements[ decal ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDecalArrayCook::GetFile( EArray kind ) const
{GUCEF_TRACE;

    return m_files[ kind ];
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::GetFiles( CORE::CString::StringVector& files ) const
{GUCEF_TRACE;

    files.clear();
    for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
        if ( !m_files[ k ].IsNULLOrEmpty() )
            files.push_back( m_files[ k ] );
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalArrayCook::GetAffects( const ASSETCONVERTER::CAssetDecal& decal, const ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    return ASSETCONVERTER::CAssetMaterial::DECALBLEND_EMISSIVE == material.decalBlend ? (UInt32) ASSETCONVERTER::CAssetDecal::AFFECTS_EMISSIVE : decal.affects;
}

/*-------------------------------------------------------------------------*/

const CDecalArrayCook::SPicture*
CDecalArrayCook::GetPicture( const ASSETCONVERTER::CAssetTextureReference& reference, bool isColour )
{GUCEF_TRACE;

    if ( !CMaterialPlan::IsPicture( m_scene, reference ) )
        return GUCEF_NULL;
    const CORE::CString key = ( isColour ? "colour" : "data" ) + CORE::Int32ToString( reference.textureIndex );
    TPictureMap::const_iterator known = m_pictures.find( key );
    if ( known != m_pictures.end() )
        return (*known).second.width > 0 ? &(*known).second : GUCEF_NULL;

    SPicture& picture = m_pictures[ key ];
    const ASSETCONVERTER::CAssetTexture& texture = m_scene.textures[ reference.textureIndex ];
    IMAGE::TPixelMapPtr pixels;
    CORE::CString name, problem;
    if ( !ASSETCONVERTER::CTextureBaker::BakePicture( texture, pixels, name, problem ) || pixels.IsNULL() )
    {
        m_report.AddError( COgreNextCooker::TargetName, texture.name, "the texture of a decal cannot be read: " + problem );
        return GUCEF_NULL;
    }
    if ( sizeof( UInt8 ) != pixels->GetPixelChannelSize() || 0 == pixels->GetWidthInPixels() || 0 == pixels->GetHeightInPixels() )
    {
        m_report.AddError( COgreNextCooker::TargetName, texture.name, "the texture of a decal does not have channels of 8 bits" );
        return GUCEF_NULL;
    }
    Float32 linear[ 256 ];
    for ( UInt32 value=0; value<256; ++value )
        linear[ value ] = isColour ? IMAGE::CPixelMapChannelAccess::SrgbToLinear( value / 255.0f ) : value / 255.0f;
    const UInt32 channels = pixels->GetNumberOfChannelsPerPixel();
    const UInt8* source = static_cast< const UInt8* >( pixels->GetDataPtr() );
    const size_t count = (size_t) pixels->GetWidthInPixels() * pixels->GetHeightInPixels();
    picture.texels.resize( count * 4 );
    for ( size_t t=0; t<count; ++t )
    {
        const UInt8* in = source + t * channels;
        for ( UInt32 c=0; c<3; ++c )
            picture.texels[ t * 4 + c ] = linear[ in[ channels >= 3 ? c : 0 ] ];
        picture.texels[ t * 4 + 3 ] = 4 == channels ? in[ 3 ] / 255.0f : 1.0f;
    }
    picture.width = pixels->GetWidthInPixels();
    picture.height = pixels->GetHeightInPixels();
    picture.wrap[ 0 ] = texture.wrapS;
    picture.wrap[ 1 ] = texture.wrapT;
    return &picture;
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::GetSource( const ASSETCONVERTER::CAssetTextureReference& reference, bool isColour, const SSlice& slice, SSource& source )
{GUCEF_TRACE;

    source.picture = GetPicture( reference, isColour );
    source.transform = CMaterialPlan::GetUvTransform( reference ) *
                       MATH::TFloat32Matrix3D::Translation2D( MATH::TFloat32Vector2D( slice.uvOffset[ 0 ], slice.uvOffset[ 1 ] ) ) *
                       MATH::TFloat32Matrix3D::Scale2D( MATH::TFloat32Vector2D( slice.uvScale[ 0 ], slice.uvScale[ 1 ] ) );
    return GUCEF_NULL != source.picture;
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetTextureReference&
CDecalArrayCook::GetReference( const ASSETCONVERTER::CAssetMaterial& material, EArray kind )
{GUCEF_TRACE;

    return ARRAY_COLOUR == kind ? material.baseColorTexture : ( ARRAY_NORMAL == kind ? material.normalTexture : material.emissiveTexture );
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalArrayCook::AddSlice( EArray kind, const SSlice& slice )
{GUCEF_TRACE;

    TSliceVector& slices = m_slices[ kind ];
    TSliceVector::const_iterator found = std::find( slices.begin(), slices.end(), slice );
    if ( found != slices.end() )
        return (UInt32) ( found - slices.begin() );
    slices.push_back( slice );
    return (UInt32) slices.size() - 1;
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::GetSurface( const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& subject, CPlacement& placement )
{GUCEF_TRACE;

    placement.m_roughness = material.roughnessFactor;
    placement.m_metalness = material.metallicFactor;
    const SPicture* picture = GetPicture( material.metallicRoughnessTexture, false );
    if ( GUCEF_NULL == picture )
        return;
    Float64 sums[ 2 ] = { 0.0, 0.0 };
    const UInt32 columns = std::min( picture->width, SurfaceSamples );
    const UInt32 rows = std::min( picture->height, SurfaceSamples );
    for ( UInt32 y=0; y<rows; ++y )
        for ( UInt32 x=0; x<columns; ++x )
        {
            const size_t texel = (size_t) ( y * picture->height / rows ) * picture->width + x * picture->width / columns;
            sums[ 0 ] += picture->texels[ texel * 4 + 1 ];
            sums[ 1 ] += picture->texels[ texel * 4 + 2 ];
        }
    placement.m_roughness *= (Float32) ( sums[ 0 ] / ( rows * columns ) );
    placement.m_metalness *= (Float32) ( sums[ 1 ] / ( rows * columns ) );
    m_report.AddApproximation( COgreNextCooker::TargetName, subject, "a decal of OgreNext has one roughness and one metalness: it gets the mean of its metal roughness texture" );
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::ReportApproximations( const ASSETCONVERTER::CAssetDecal& decal, const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& subject )
{GUCEF_TRACE;

    const UInt32 affects = GetAffects( decal, material );
    CORE::CString::StringVector missing;
    if ( 0xFFFFFFFFu != decal.layerMask )
        missing.push_back( "the layer mask, because the objects of the scene do not tell their layers" );
    if ( 0 != ( affects & ASSETCONVERTER::CAssetDecal::AFFECTS_OCCLUSION ) )
        missing.push_back( "the occlusion" );
    if ( !missing.empty() )
        m_report.AddApproximation( COgreNextCooker::TargetName, subject, "a decal on OgreNext does not have: " + CORE::StringVectorToString( missing ) + ". The values are in the scene extras" );
    if ( GUCEF_NULL != material.extensions.FindChild( "GUCEF_material_graph" ) )
        m_report.AddApproximation( COgreNextCooker::TargetName, subject, "the graph of the material is not run for a decal: the plain values of the material are used" );
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::Place( const ASSETCONVERTER::CAssetDecal& decal, const CORE::CString& subject, CPlacement& placement )
{GUCEF_TRACE;

    const CORE::CString& sourceName = COgreNextCooker::TargetName;
    if ( decal.material < 0 || (size_t) decal.material >= m_scene.materials.size() )
    {
        m_report.AddWarning( sourceName, subject, "the decal has no material: it is not placed" );
        return;
    }
    const ASSETCONVERTER::CAssetMaterial& material = m_scene.materials[ decal.material ];
    const bool multiplies = ASSETCONVERTER::CAssetMaterial::DECALBLEND_STAIN == material.decalBlend;
    const UInt32 affects = multiplies ? (UInt32) ASSETCONVERTER::CAssetDecal::AFFECTS_BASECOLOUR : GetAffects( decal, material );
    const UInt32 surface = affects & ( ASSETCONVERTER::CAssetDecal::AFFECTS_ROUGHNESS | ASSETCONVERTER::CAssetDecal::AFFECTS_METALLIC );
    const bool hasKinds[ ARRAY_COUNT ] =
    {
        0 != ( affects & ASSETCONVERTER::CAssetDecal::AFFECTS_BASECOLOUR ) || 0 != surface ,
        0 != ( affects & ASSETCONVERTER::CAssetDecal::AFFECTS_NORMAL ) && CMaterialPlan::IsPicture( m_scene, material.normalTexture ) ,
        0 != ( affects & ASSETCONVERTER::CAssetDecal::AFFECTS_EMISSIVE ) && ( material.emissiveFactor[ 0 ] > 0.0f || material.emissiveFactor[ 1 ] > 0.0f || material.emissiveFactor[ 2 ] > 0.0f )
    };
    if ( !hasKinds[ ARRAY_COLOUR ] && !hasKinds[ ARRAY_NORMAL ] && !hasKinds[ ARRAY_EMISSION ] )
    {
        m_report.AddSkipped( sourceName, subject, "the decal changes nothing that a decal of OgreNext can change: it is in the scene extras only" );
        return;
    }

    placement.m_isPlaced = true;
    placement.m_ignoresAlphaDiffuse = !hasKinds[ ARRAY_COLOUR ];
    placement.m_multiplies = multiplies;
    placement.m_changes = ( affects & ASSETCONVERTER::CAssetDecal::AFFECTS_BASECOLOUR ) | surface | ( hasKinds[ ARRAY_NORMAL ] ? (UInt32) ASSETCONVERTER::CAssetDecal::AFFECTS_NORMAL : 0 ) |
                          ( hasKinds[ ARRAY_EMISSION ] ? (UInt32) ASSETCONVERTER::CAssetDecal::AFFECTS_EMISSIVE : 0 );
    for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
    {
        SSlice slice;
        if ( hasKinds[ k ] )
        {
            slice.material = decal.material;
            slice.isWeighted = ARRAY_COLOUR != k && !hasKinds[ ARRAY_COLOUR ];
            slice.opacity = ARRAY_COLOUR == k || slice.isWeighted ? decal.opacity : 1.0f;
            for ( UInt32 c=0; c<2; ++c )
            {
                slice.uvScale[ c ] = decal.uvScale[ c ];
                slice.uvOffset[ c ] = decal.uvOffset[ c ];
            }
            m_isUsed[ k ] = true;
        }
        placement.m_slices[ k ] = AddSlice( (EArray) k, slice );
    }
    GetSurface( material, subject, placement );
    ReportApproximations( decal, material, subject );
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalArrayCook::GetSliceSize( EArray kind )
{GUCEF_TRACE;

    Float32 largest = 1.0f;
    for ( size_t s=0; s<m_slices[ kind ].size(); ++s )
    {
        const SSlice& slice = m_slices[ kind ][ s ];
        if ( slice.material < 0 )
            continue;
        const ASSETCONVERTER::CAssetMaterial& material = m_scene.materials[ slice.material ];
        SSource sources[ 2 ];
        GetSource( GetReference( material, kind ), ARRAY_NORMAL != kind, slice, sources[ 0 ] );
        if ( slice.isWeighted )
            GetSource( material.baseColorTexture, true, slice, sources[ 1 ] );
        for ( UInt32 i=0; i<2; ++i )
        {
            if ( GUCEF_NULL == sources[ i ].picture )
                continue;
            const MATH::TFloat32Point2D origin = sources[ i ].transform.TransformPoint2D( MATH::TFloat32Point2D( 0.0f, 0.0f ) );
            const MATH::TFloat32Vector2D along = sources[ i ].transform.TransformPoint2D( MATH::TFloat32Point2D( 1.0f, 0.0f ) ) - origin;
            const MATH::TFloat32Vector2D down = sources[ i ].transform.TransformPoint2D( MATH::TFloat32Point2D( 0.0f, 1.0f ) ) - origin;
            largest = std::max( largest, std::max( fabsf( along.x ), fabsf( down.x ) ) * sources[ i ].picture->width );
            largest = std::max( largest, std::max( fabsf( along.y ), fabsf( down.y ) ) * sources[ i ].picture->height );
        }
    }
    const UInt32 limit = 0 == m_profile.maxTextureSize ? (UInt32) MaxSliceSize : std::min( (UInt32) MaxSliceSize, m_profile.maxTextureSize );
    UInt32 size = 4;
    while ( size < limit && size + 0.5f < largest )
        size *= 2;
    return size > limit ? std::max( size / 2, (UInt32) 1 ) : size;
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::Evaluate( EArray kind, const SSlice& slice, const SSource& main, const SSource& opacity, Float32 u, Float32 v, Float32 rgba[ 4 ] ) const
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetMaterial& material = m_scene.materials[ slice.material ];
    Float32 alpha = 1.0f;
    if ( ARRAY_COLOUR == kind || slice.isWeighted )
    {
        Float32 base[ 4 ];
        opacity.Sample( u, v, base );
        alpha = base[ 3 ] * material.baseColorFactor[ 3 ];
        if ( ASSETCONVERTER::ALPHAMODE_MASK == material.alphaMode )
            alpha = alpha >= material.alphaCutoff ? 1.0f : 0.0f;
        if ( ARRAY_COLOUR == kind )
        {
            const bool isPremultiplied = ASSETCONVERTER::CAssetMaterial::DECALBLEND_ALPHACOMPOSITE == material.decalBlend;
            for ( UInt32 c=0; c<3; ++c )
                rgba[ c ] = Limit( isPremultiplied && alpha > 0.0f ? base[ c ] * material.baseColorFactor[ c ] / alpha : base[ c ] * material.baseColorFactor[ c ], 0.0f, 1.0f );
            rgba[ 3 ] = Limit( alpha * slice.opacity, 0.0f, 1.0f );
            return;
        }
        alpha = Limit( alpha * slice.opacity, 0.0f, 1.0f );
    }

    main.Sample( u, v, rgba );
    for ( UInt32 c=0; c<3; ++c )
        rgba[ c ] = ARRAY_NORMAL == kind ? ( rgba[ c ] * 2.0f - 1.0f ) * material.normalTexture.scale * alpha : rgba[ c ] * material.emissiveFactor[ c ] * material.emissiveStrength * alpha;
    rgba[ 3 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::AddWeighted( EArray kind, const Float32 rgba[ 4 ], Float32 sum[ 4 ], Float32 plain[ 3 ] )
{GUCEF_TRACE;

    const Float32 weight = ARRAY_COLOUR == kind ? rgba[ 3 ] : 1.0f;
    for ( UInt32 c=0; c<3; ++c )
    {
        sum[ c ] += rgba[ c ] * weight;
        plain[ c ] += rgba[ c ];
    }
    sum[ 3 ] += rgba[ 3 ];
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::FinishWeighted( EArray kind, Float32 count, const Float32 sum[ 4 ], const Float32 plain[ 3 ], Float32 rgba[ 4 ] )
{GUCEF_TRACE;

    const bool isWeighted = ARRAY_COLOUR == kind && sum[ 3 ] > 0.0f;
    for ( UInt32 c=0; c<3; ++c )
        rgba[ c ] = isWeighted ? sum[ c ] / sum[ 3 ] : plain[ c ] / count;
    rgba[ 3 ] = sum[ 3 ] / count;
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::MakeSlice( EArray kind, const SSlice& slice, UInt32 size, TFloatVector& texels )
{GUCEF_TRACE;

    texels.assign( (size_t) size * size * 4, 0.0f );
    if ( slice.material < 0 )
    {
        for ( size_t t=3; ARRAY_EMISSION == kind && t<texels.size(); t+=4 )
            texels[ t ] = 1.0f;
        return;
    }
    const ASSETCONVERTER::CAssetMaterial& material = m_scene.materials[ slice.material ];
    SSource main, opacity;
    if ( ARRAY_COLOUR != kind )
        GetSource( GetReference( material, kind ), ARRAY_NORMAL != kind, slice, main );
    if ( ARRAY_COLOUR == kind || slice.isWeighted )
        GetSource( material.baseColorTexture, true, slice, opacity );

    // as many samples as the texel covers texels of the picture
    UInt32 samples = 1;
    const SSource* const sources[ 2 ] = { &main, &opacity };
    for ( UInt32 i=0; i<2; ++i )
    {
        if ( GUCEF_NULL == sources[ i ]->picture )
            continue;
        const MATH::TFloat32Point2D origin = sources[ i ]->transform.TransformPoint2D( MATH::TFloat32Point2D( 0.0f, 0.0f ) );
        const MATH::TFloat32Vector2D along = sources[ i ]->transform.TransformPoint2D( MATH::TFloat32Point2D( 1.0f, 0.0f ) ) - origin;
        const MATH::TFloat32Vector2D down = sources[ i ]->transform.TransformPoint2D( MATH::TFloat32Point2D( 0.0f, 1.0f ) ) - origin;
        const Float32 covered = std::max( std::max( fabsf( along.x ), fabsf( down.x ) ) * sources[ i ]->picture->width, std::max( fabsf( along.y ), fabsf( down.y ) ) * sources[ i ]->picture->height ) / size;
        samples = std::max( samples, (UInt32) Limit( ceilf( covered - 0.01f ), 1.0f, (Float32) MaxSamples ) );
    }

    const Float32 step = 1.0f / ( (Float32) size * samples );
    for ( UInt32 y=0; y<size; ++y )
        for ( UInt32 x=0; x<size; ++x )
        {
            Float32 sum[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            Float32 plain[ 3 ] = { 0.0f, 0.0f, 0.0f };
            for ( UInt32 j=0; j<samples; ++j )
                for ( UInt32 i=0; i<samples; ++i )
                {
                    Float32 rgba[ 4 ];
                    Evaluate( kind, slice, main, opacity, ( x * samples + i + 0.5f ) * step, ( y * samples + j + 0.5f ) * step, rgba );
                    AddWeighted( kind, rgba, sum, plain );
                }
            FinishWeighted( kind, (Float32) ( samples * samples ), sum, plain, &texels[ ( (size_t) y * size + x ) * 4 ] );
        }
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::MakeLevel( EArray kind, const TFloatVector& texels, UInt32 size, TFloatVector& level )
{GUCEF_TRACE;

    const UInt32 half = size / 2;
    level.resize( (size_t) half * half * 4 );
    for ( UInt32 y=0; y<half; ++y )
        for ( UInt32 x=0; x<half; ++x )
        {
            Float32 sum[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            Float32 plain[ 3 ] = { 0.0f, 0.0f, 0.0f };
            for ( UInt32 j=0; j<2; ++j )
                for ( UInt32 i=0; i<2; ++i )
                    AddWeighted( kind, &texels[ ( (size_t) ( y * 2 + j ) * size + x * 2 + i ) * 4 ], sum, plain );
            FinishWeighted( kind, 4.0f, sum, plain, &level[ ( (size_t) y * half + x ) * 4 ] );
        }
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::WriteArray( EArray kind, const CORE::CString& stem, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    const CORE::CString name = m_names.MakeFileName( stem + "." + ArrayNames[ kind ], "oitd", CORE::CString( "asset." ) + ArrayNames[ kind ] );
    const TSliceVector& slices = m_slices[ kind ];
    const UInt32 size = GetSliceSize( kind );
    UInt32 levels = 1;
    while ( ( size >> levels ) > 0 )
        ++levels;

    TFloatVector texels, level;
    bool isPacked = ARRAY_EMISSION == kind;
    for ( size_t s=0; s<slices.size() && isPacked; ++s )
    {
        MakeSlice( kind, slices[ s ], size, texels );
        isPacked = ASSETCONVERTER::CTextureCooker::CanPackLight( m_profile, texels );
    }

    UInt32 limited = 0;
    CORE::CDynamicBuffer bytes;
    try
    {
        const Ogre::PixelFormatGpu format = ARRAY_COLOUR == kind ? Ogre::PFG_RGBA8_UNORM_SRGB : ( ARRAY_NORMAL == kind ? Ogre::PFG_RG8_SNORM : ( isPacked ? Ogre::PFG_R11G11B10_FLOAT : Ogre::PFG_RGBA16_FLOAT ) );
        Ogre::Image2 image;
        image.createEmptyImage( size, size, (UInt32) slices.size(), Ogre::TextureTypes::Type2DArray, format, (UInt8) levels );
        for ( size_t s=0; s<slices.size(); ++s )
        {
            MakeSlice( kind, slices[ s ], size, texels );
            for ( UInt32 l=0; l<levels; ++l )
            {
                const UInt32 side = size >> l;
                if ( l > 0 )
                {
                    MakeLevel( kind, texels, side * 2, level );
                    texels.swap( level );
                }
                Ogre::TextureBox box = image.getData( (UInt8) l );
                if ( ARRAY_EMISSION == kind )
                {
                    ASSETCONVERTER::CTextureCooker::StoreFloatTexels( texels, isPacked, box.at( 0, 0, s ), limited );
                    continue;
                }
                for ( UInt32 y=0; y<side; ++y )
                {
                    void* row = box.at( 0, y, s );
                    const Float32* in = &texels[ (size_t) y * side * 4 ];
                    for ( UInt32 x=0; x<side; ++x, in+=4 )
                    {
                        if ( ARRAY_NORMAL == kind )
                        {
                            Int8* out = static_cast< Int8* >( row ) + x * 2;
                            for ( UInt32 c=0; c<2; ++c )
                                out[ c ] = (Int8) floorf( Limit( in[ c ], -1.0f, 1.0f ) * 127.0f + 0.5f );
                            continue;
                        }
                        UInt8* out = static_cast< UInt8* >( row ) + x * 4;
                        for ( UInt32 c=0; c<4; ++c )
                            out[ c ] = (UInt8) ( Limit( c < 3 ? IMAGE::CPixelMapChannelAccess::LinearToSrgb( in[ c ] ) : in[ c ], 0.0f, 1.0f ) * 255.0f + 0.5f );
                    }
                }
            }
        }
        const Ogre::DataStreamPtr stream = image.encode( "oitd", 0, (UInt8) levels );
        bytes.SetBufferSize( (UInt32) stream->size(), true, false );
        stream->read( bytes.GetBufferPtr(), stream->size() );
        bytes.SetDataSize( (UInt32) stream->size() );
    }
    catch ( const Ogre::Exception& e )
    {
        m_report.AddError( COgreNextCooker::TargetName, name, "the array texture of the decals cannot be made: " + CORE::CString( e.getDescription() ) );
        return false;
    }
    if ( limited > 0 )
        m_report.AddApproximation( COgreNextCooker::TargetName, name, CORE::UInt32ToString( limited ) + " value(s) are beyond the range of the format and are limited to it" );
    if ( !addFile( context, name, bytes, CORE::CString::StringVector() ) )
        return false;
    m_files[ kind ] = name;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::Cook( const ASSETCONVERTER::CAssetDecal::TDecalVector& decals, const CORE::CString& stem, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    const CORE::CString& sourceName = COgreNextCooker::TargetName;
    m_placements.assign( decals.size(), CPlacement() );
    m_pictures.clear();
    for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
    {
        m_slices[ k ].clear();
        m_isUsed[ k ] = false;
        m_files[ k ].Clear();
    }

    GUCEF::set< UInt32 > shown;
    for ( size_t n=0; n<m_scene.nodes.size(); ++n )
        if ( m_scene.nodes[ n ].decal >= 0 && (size_t) m_scene.nodes[ n ].decal < decals.size() )
            shown.insert( (UInt32) m_scene.nodes[ n ].decal );

    GUCEF::set< Int32 > orders;
    for ( GUCEF::set< UInt32 >::const_iterator d = shown.begin(); d != shown.end(); ++d )
    {
        const ASSETCONVERTER::CAssetDecal& decal = decals[ *d ];
        const CORE::CString subject = decal.name.IsNULLOrEmpty() ? "decal " + CORE::UInt32ToString( *d ) : decal.name;
        if ( m_slices[ ARRAY_COLOUR ].size() >= MaxSliceCount || m_slices[ ARRAY_NORMAL ].size() >= MaxSliceCount || m_slices[ ARRAY_EMISSION ].size() >= MaxSliceCount )
        {
            m_report.AddWarning( sourceName, subject, "the asset has more than " + CORE::UInt32ToString( MaxSliceCount ) + " different decals: the decal is in the scene extras only" );
            continue;
        }
        Place( decal, subject, m_placements[ *d ] );
        if ( m_placements[ *d ].m_isPlaced )
            orders.insert( decal.sortOrder );
    }
    if ( orders.empty() )
        return true;

    // the orders share the render queues of decals when there are more of them; the scene extras have the order of each decal
    for ( size_t d=0; d<decals.size(); ++d )
        if ( m_placements[ d ].m_isPlaced )
        {
            const size_t rank = (size_t) std::distance( orders.begin(), orders.find( decals[ d ].sortOrder ) );
            m_placements[ d ].m_order = (UInt32) ( orders.size() > OrderCount ? rank * OrderCount / orders.size() : rank );
        }

    bool ok = true;
    for ( UInt32 k=0; k<ARRAY_COUNT && ok; ++k )
        ok = !m_isUsed[ k ] || WriteArray( (EArray) k, stem, addFile, context );
    m_pictures.clear();
    if ( !ok )
        m_placements.clear();
    return ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
