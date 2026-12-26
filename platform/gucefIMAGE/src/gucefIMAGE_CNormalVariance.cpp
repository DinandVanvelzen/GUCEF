/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#include "gucefIMAGE_CMipChainGenerator.h"
#define GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#endif /* GUCEF_IMAGE_CMIPCHAINGENERATOR_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#include "gucefIMAGE_CPixelMapChannelAccess.h"
#define GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#endif /* GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#include "gucefIMAGE_CNormalVariance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The square of the width of the lobe that has the variance of the lobe 'variance', the same square, and that of the normals added */
inline Float64
AddNormalVariance( Float64 variance, Float64 averageLength )
{
    if ( averageLength > CNormalVariance::FlatLength )
        return variance < 1.0 ? variance : 1.0;
    // normals that cancel each other out have no direction: as rough as it gets
    if ( averageLength < 1e-4 )
        return 1.0;
    const Float64 squared = averageLength * averageLength;
    const Float64 kappa = averageLength * ( 3.0 - squared ) / ( 1.0 - squared );
    const Float64 sum = variance + 2.0 / kappa;
    return sum < 1.0 ? sum : 1.0;
}

/*-------------------------------------------------------------------------*/

inline Float64
FourthRoot( Float64 value )
{
    return value > 0.0 ? sqrt( sqrt( value ) ) : 0.0;
}

/*-------------------------------------------------------------------------*/

/** Values per texel that are averaged with equal weights to smaller and smaller sizes */
class CAveragedValues
{
    public:

    typedef CPixelMapChannelAccess::TFloatVector TFloatVector;

    CAveragedValues( void )
        : m_width( 0 )
        , m_height( 0 )
        , m_channelCount( 0 )
        , m_wrapMode( WRAPMODE_REPEAT )
        , m_largest()
        , m_current()
        , m_currentWidth( 0 )
        , m_currentHeight( 0 )
        , m_isWhole( false )
    {GUCEF_TRACE;

    }

    /** Takes the values over: 'values' is empty afterwards */
    void Take( TFloatVector& values, UInt32 width, UInt32 height, UInt32 channelCount, TWrapMode wrapMode )
    {GUCEF_TRACE;

        m_largest.swap( values );
        TFloatVector().swap( values );
        m_current.clear();
        m_isWhole = false;
        m_width = width;
        m_height = height;
        m_channelCount = channelCount;
        m_wrapMode = wrapMode;
    }

    /**
     *  The averages of the size, valid until the next call. The previous averages serve when every one of them lies in one of the new
     *  ones: the average of averages of equal weight is that of the values. Else they are made of the largest size
     */
    const TFloatVector* Get( UInt32 width, UInt32 height )
    {GUCEF_TRACE;

        if ( width == m_width && height == m_height )
            return &m_largest;
        const bool fits = m_isWhole && !m_current.empty() && 0 == m_currentWidth % width && 0 == m_currentHeight % height;
        const TFloatVector& source = fits ? m_current : m_largest;
        TFloatVector averages;
        if ( !CPixelMapResampler::ResampleChannels( &source[ 0 ], fits ? m_currentWidth : m_width, fits ? m_currentHeight : m_height, m_channelCount, width, height, RESAMPLEFILTER_BOX, m_wrapMode, averages ) )
            return GUCEF_NULL;
        m_current.swap( averages );
        m_currentWidth = width;
        m_currentHeight = height;
        // an average that shares a value with the one beside it cannot serve for the next size
        m_isWhole = fits ? m_isWhole : ( 0 == m_width % width && 0 == m_height % height );
        return &m_current;
    }

    private:

    CAveragedValues( const CAveragedValues& src );              /**< not implemented */
    CAveragedValues& operator=( const CAveragedValues& src );   /**< not implemented */

    UInt32 m_width;
    UInt32 m_height;
    UInt32 m_channelCount;
    TWrapMode m_wrapMode;
    TFloatVector m_largest;
    TFloatVector m_current;
    UInt32 m_currentWidth;
    UInt32 m_currentHeight;
    bool m_isWhole;             /**< every value is in one average only */
};

/*-------------------------------------------------------------------------*/

/** The normals of the picture as unit vectors of three values, x and y scaled before */
bool
ReadNormals( const CPixelMap& normals, bool isSigned, Float32 normalScale, CPixelMapChannelAccess::TFloatVector& vectors )
{GUCEF_TRACE;

    const TPixelStorageFormat format = normals.GetPixelStorageFormat();
    CPixelMapChannelAccess::TFloatVector values;
    if ( CPixelMapChannelAccess::GetColourChannelCount( format ) < 3 || CPixelMapChannelAccess::IsHueBased( format ) || !CPixelMapChannelAccess::Read( normals, values ) )
        return false;
    const bool isReversed = PSF_BGR == format || PSF_BGRA == format;
    const UInt32 xIndex = isReversed ? 2 : 0;
    const UInt32 zIndex = isReversed ? 0 : 2;
    const UInt32 channelCount = CPixelMap::GetChannelCountForFormat( format );
    const size_t count = (size_t) normals.GetPixelCount();
    const Float32 scale = isSigned ? 1.0f : 2.0f;
    const Float32 bias = isSigned ? 0.0f : -1.0f;

    // no surface has a normal that points away from it everywhere: such a map has two channels
    bool hasDepth = false;
    for ( size_t t=0; t<count && !hasDepth; ++t )
        hasDepth = values[ t * channelCount + zIndex ] * scale + bias > -0.999f;

    vectors.resize( count * 3 );
    for ( size_t t=0; t<count; ++t )
    {
        const Float32* texel = &values[ t * channelCount ];
        Float64 x = texel[ xIndex ] * scale + bias;
        Float64 y = texel[ 1 ] * scale + bias;
        Float64 z = texel[ zIndex ] * scale + bias;
        if ( !hasDepth )
        {
            const Float64 rest = 1.0 - x * x - y * y;
            z = rest > 0.0 ? sqrt( rest ) : 0.0;
        }
        x *= normalScale;
        y *= normalScale;
        const Float64 length = sqrt( x * x + y * y + z * z );
        const bool isVector = length > 1e-6;
        vectors[ t * 3 ] = isVector ? (Float32) ( x / length ) : 0.0f;
        vectors[ t * 3 + 1 ] = isVector ? (Float32) ( y / length ) : 0.0f;
        vectors[ t * 3 + 2 ] = isVector ? (Float32) ( z / length ) : 1.0f;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The fourth power of one channel times the factor */
bool
ReadRoughness( const CPixelMap& roughness, UInt32 channel, Float32 factor, CPixelMapChannelAccess::TFloatVector& variances )
{GUCEF_TRACE;

    CPixelMapChannelAccess::TFloatVector values;
    const UInt32 channelCount = CPixelMap::GetChannelCountForFormat( roughness.GetPixelStorageFormat() );
    if ( channel >= channelCount || !CPixelMapChannelAccess::Read( roughness, values ) )
        return false;
    const size_t count = (size_t) roughness.GetPixelCount();
    variances.resize( count );
    for ( size_t t=0; t<count; ++t )
    {
        const Float32 value = values[ t * channelCount + channel ] * factor;
        variances[ t ] = value * value * value * value;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CNormalVariance::FlatLength = 0.9999f;

/*-------------------------------------------------------------------------*/

Float32
CNormalVariance::GetRoughness( Float32 roughness, Float32 averageLength )
{GUCEF_TRACE;

    if ( averageLength > FlatLength )
        return roughness;
    const Float64 squared = (Float64) roughness * roughness;
    return (Float32) FourthRoot( AddNormalVariance( squared * squared, averageLength ) );
}

/*-------------------------------------------------------------------------*/

bool
CNormalVariance::MakeRoughness( const CPixelMap& normals    ,
                                bool normalsSigned          ,
                                Float32 normalScale         ,
                                const CPixelMap* roughness  ,
                                UInt32 roughnessChannel     ,
                                Float32 roughnessFactor     ,
                                TWrapMode wrapMode          ,
                                UInt32 targetWidth          ,
                                UInt32 targetHeight         ,
                                TPixelMapPtr& result        ,
                                Float32& largestGain        )
{GUCEF_TRACE;

    TPixelMapPtrVector levels;
    if ( !MakeRoughnessLevels( normals, normalsSigned, normalScale, roughness, roughnessChannel, roughnessFactor, wrapMode, targetWidth, targetHeight, 1, levels, largestGain ) )
        return false;
    result = levels[ 0 ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CNormalVariance::MakeRoughnessLevels( const CPixelMap& normals    ,
                                      bool normalsSigned          ,
                                      Float32 normalScale         ,
                                      const CPixelMap* roughness  ,
                                      UInt32 roughnessChannel     ,
                                      Float32 roughnessFactor     ,
                                      TWrapMode wrapMode          ,
                                      UInt32 targetWidth          ,
                                      UInt32 targetHeight         ,
                                      UInt32 levelCount           ,
                                      TPixelMapPtrVector& levels  ,
                                      Float32& largestGain        )
{GUCEF_TRACE;

    CPixelMapChannelAccess::TFloatVector vectors;
    CPixelMapChannelAccess::TFloatVector variances;
    if ( 0 == targetWidth || 0 == targetHeight || 0 == levelCount || 0 == normals.GetPixelCount() || !CPixelMapChannelAccess::IsSupported( normals ) ||
         !ReadNormals( normals, normalsSigned, normalScale, vectors ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "NormalVariance: The normal map has no red, green and blue channel of a supported type, or there is no target size" );
        return false;
    }
    if ( GUCEF_NULL != roughness && ( 0 == roughness->GetPixelCount() || !CPixelMapChannelAccess::IsSupported( *roughness ) ||
                                      !ReadRoughness( *roughness, roughnessChannel, roughnessFactor, variances ) ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "NormalVariance: The picture of the roughness has no channel " << roughnessChannel << " of a supported type" );
        return false;
    }
    CAveragedValues averageNormals;
    CAveragedValues averageVariances;
    averageNormals.Take( vectors, normals.GetWidthInPixels(), normals.GetHeightInPixels(), 3, wrapMode );
    if ( GUCEF_NULL != roughness )
        averageVariances.Take( variances, roughness->GetWidthInPixels(), roughness->GetHeightInPixels(), 1, wrapMode );
    const Float64 factorSquared = (Float64) roughnessFactor * roughnessFactor;

    const UInt32 possibleCount = CMipChainGenerator::GetLevelCount( targetWidth, targetHeight, 1 );
    const UInt32 madeCount = levelCount < possibleCount ? levelCount : possibleCount;
    TPixelMapPtrVector made;
    Float64 gain = 0.0;
    for ( UInt32 level=0; level<madeCount; ++level )
    {
        const UInt32 width = ( targetWidth >> level ) > 0 ? targetWidth >> level : 1;
        const UInt32 height = ( targetHeight >> level ) > 0 ? targetHeight >> level : 1;
        const CPixelMapChannelAccess::TFloatVector* means = averageNormals.Get( width, height );
        const CPixelMapChannelAccess::TFloatVector* widths = GUCEF_NULL != roughness ? averageVariances.Get( width, height ) : GUCEF_NULL;
        if ( GUCEF_NULL == means || ( GUCEF_NULL != roughness && GUCEF_NULL == widths ) )
            return false;
        TPixelMapPtr picture( GUCEF_NEW CPixelMap( GUCEF_NULL, width, height, PSF_SINGLE_CHANNEL_GRAYSCALE, DATATYPE_UINT8 ) );
        UInt8* texels = static_cast< UInt8* >( picture->GetDataPtr() );
        if ( GUCEF_NULL == texels )
            return false;
        const size_t count = (size_t) width * height;
        for ( size_t t=0; t<count; ++t )
        {
            const Float32* mean = &(*means)[ t * 3 ];
            const Float64 length = sqrt( (Float64) mean[ 0 ] * mean[ 0 ] + (Float64) mean[ 1 ] * mean[ 1 ] + (Float64) mean[ 2 ] * mean[ 2 ] );
            const Float64 variance = GUCEF_NULL != widths ? (Float64) (*widths)[ t ] : factorSquared * factorSquared;
            const Float64 plain = FourthRoot( variance < 1.0 ? variance : 1.0 );
            const Float64 widened = length > FlatLength ? plain : FourthRoot( AddNormalVariance( variance, length ) );
            gain = widened - plain > gain ? widened - plain : gain;
            texels[ t ] = (UInt8) ( widened * 255.0 + 0.5 );
        }
        made.push_back( picture );
    }
    levels.swap( made );
    largestGain = (Float32) gain;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
