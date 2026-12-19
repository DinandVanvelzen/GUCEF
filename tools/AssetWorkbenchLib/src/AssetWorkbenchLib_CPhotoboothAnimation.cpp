/*
 *  AssetWorkbenchLib: the frames of an animated photo in all its sizes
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

#include <string.h>

#ifndef GUCEF_IMAGE_CCHANNELOPERATIONS_H
#include "gucefIMAGE_CChannelOperations.h"
#define GUCEF_IMAGE_CCHANNELOPERATIONS_H
#endif /* GUCEF_IMAGE_CCHANNELOPERATIONS_H ? */

#ifndef ASSETWORKBENCHLIB_CSPRITESHEETPACKER_H
#include "AssetWorkbenchLib_CSpriteSheetPacker.h"
#define ASSETWORKBENCHLIB_CSPRITESHEETPACKER_H
#endif /* ASSETWORKBENCHLIB_CSPRITESHEETPACKER_H ? */

#include "AssetWorkbenchLib_CPhotoboothAnimation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothAnimation::CPhotoboothAnimation( const CPhotoboothMotion& motion, const CPhotoboothSheetSettings& sheet, UInt32 renderWidth, UInt32 renderHeight )
    : m_motion( motion )
    , m_sheet( sheet )
    , m_renderWidth( renderWidth )
    , m_renderHeight( renderHeight )
    , m_hasAlpha( true )
    , m_sizes()
    , m_placements()
    , m_frames()
    , m_hasPivot( false )
    , m_pivotX( 0.0f )
    , m_pivotY( 0.0f )
{GUCEF_TRACE;

    m_sheet.GetSizes( renderWidth, renderHeight, m_sizes );
    m_placements.resize( m_sizes.size() );
    for ( size_t i=0; i<m_sizes.size(); ++i )
        CPhotoBackgroundCompositor::ComputePlacement( renderWidth, renderHeight, m_sizes[ i ].width, m_sizes[ i ].height, CPhotoBackgroundCompositor::IMAGEFIT_FIT, m_placements[ i ] );
    m_frames.resize( m_sizes.size() * m_motion.GetPictureCount() );
}

/*-------------------------------------------------------------------------*/

CPhotoboothAnimation::~CPhotoboothAnimation()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CPhotoboothMotion&
CPhotoboothAnimation::GetMotion( void ) const
{GUCEF_TRACE;

    return m_motion;
}

/*-------------------------------------------------------------------------*/

const CPhotoboothSheetSettings&
CPhotoboothAnimation::GetSheetSettings( void ) const
{GUCEF_TRACE;

    return m_sheet;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothAnimation::GetSizeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_sizes.size();
}

/*-------------------------------------------------------------------------*/

const CPhotoboothAnimation::TSize&
CPhotoboothAnimation::GetSize( UInt32 sizeIndex ) const
{GUCEF_TRACE;

    static const TSize none;
    return sizeIndex < (UInt32) m_sizes.size() ? m_sizes[ sizeIndex ] : none;
}

/*-------------------------------------------------------------------------*/

size_t
CPhotoboothAnimation::GetIndex( UInt32 sizeIndex, UInt32 frame, UInt32 direction ) const
{GUCEF_TRACE;

    if ( sizeIndex >= (UInt32) m_sizes.size() || frame >= m_motion.frames || direction >= m_motion.directions )
        return m_frames.size();
    return ( (size_t) sizeIndex * m_motion.directions + direction ) * m_motion.frames + frame;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothAnimation::SetHasAlpha( bool hasAlpha )
{GUCEF_TRACE;

    m_hasAlpha = hasAlpha;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothAnimation::HasAlpha( void ) const
{GUCEF_TRACE;

    return m_hasAlpha;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothAnimation::AddPicture( UInt32 frame, UInt32 direction, const IMAGE::CPixelMap& picture, CORE::CString& problem )
{GUCEF_TRACE;

    const bool trim = m_hasAlpha && m_sheet.trim;
    if ( GetIndex( 0, frame, direction ) >= m_frames.size() || picture.GetWidthInPixels() != m_renderWidth || picture.GetHeightInPixels() != m_renderHeight )
    {
        problem = "There is no place for the picture of frame " + CORE::UInt32ToString( frame ) + " of direction " + CORE::UInt32ToString( direction );
        return false;
    }
    for ( UInt32 i=0; i<(UInt32) m_sizes.size(); ++i )
    {
        // every size is filtered from the render itself, in linear light and weighted by the alpha
        IMAGE::TPixelMapPtr box( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, m_sizes[ i ].width, m_sizes[ i ].height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        memset( box->GetDataPtr(), 0, (size_t) m_sizes[ i ].width * m_sizes[ i ].height * 4 );
        SFrame kept;
        if ( !CPhotoBackgroundCompositor::DrawImage( picture, m_placements[ i ], *box ) ||
             ( trim && !CSpriteSheetPacker::Trim( *box, kept.picture, kept.trimX, kept.trimY ) ) )
        {
            problem = "The size " + CPhotoboothSheetSettings::GetSizeText( m_sizes[ i ] ) + " of frame " + CORE::UInt32ToString( frame ) + " cannot be made";
            return false;
        }
        if ( !trim )
            kept.picture = box;
        m_frames[ GetIndex( i, frame, direction ) ] = kept;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothAnimation::IsComplete( void ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_frames.size(); ++i )
        if ( m_frames[ i ].picture.IsNULL() )
            return false;
    return !m_frames.empty();
}

/*-------------------------------------------------------------------------*/

const CPhotoboothAnimation::SFrame&
CPhotoboothAnimation::GetFrame( UInt32 sizeIndex, UInt32 frame, UInt32 direction ) const
{GUCEF_TRACE;

    static const SFrame none;
    const size_t index = GetIndex( sizeIndex, frame, direction );
    return index < m_frames.size() ? m_frames[ index ] : none;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothAnimation::MakeWholeFrame( UInt32 sizeIndex, UInt32 frame, UInt32 direction, bool dilate, IMAGE::TPixelMapPtr& picture ) const
{GUCEF_TRACE;

    const SFrame& kept = GetFrame( sizeIndex, frame, direction );
    if ( kept.picture.IsNULL() )
        return false;
    const TSize& size = GetSize( sizeIndex );
    IMAGE::TPixelMapPtr whole;
    if ( !CSpriteSheetPacker::Untrim( *kept.picture, kept.trimX, kept.trimY, size.width, size.height, whole ) ||
         ( dilate && !IMAGE::CChannelOperations::DilateColour( *whole, 0 ) ) )
        return false;
    picture = whole;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothAnimation::SetPivot( Float32 x, Float32 y )
{GUCEF_TRACE;

    m_hasPivot = true;
    m_pivotX = x;
    m_pivotY = y;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothAnimation::HasPivot( void ) const
{GUCEF_TRACE;

    return m_hasPivot;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothAnimation::GetPivot( UInt32 sizeIndex, Float32& x, Float32& y ) const
{GUCEF_TRACE;

    if ( !m_hasPivot || sizeIndex >= (UInt32) m_sizes.size() )
        return false;
    const CPhotoBackgroundCompositor::SPlacement& placement = m_placements[ sizeIndex ];
    x = (Float32) placement.left + m_pivotX * (Float32) placement.width / (Float32) m_renderWidth;
    y = (Float32) placement.top + m_pivotY * (Float32) placement.height / (Float32) m_renderHeight;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothAnimation::GetCoveredBox( UInt32 sizeIndex, UInt32& x, UInt32& y, UInt32& width, UInt32& height ) const
{GUCEF_TRACE;

    UInt32 left = 0xFFFFFFFFU, top = 0xFFFFFFFFU, right = 0, bottom = 0;
    for ( UInt32 d=0; d<m_motion.directions; ++d )
    {
        for ( UInt32 f=0; f<m_motion.frames; ++f )
        {
            // the frames may have been kept with their border
            const SFrame& kept = GetFrame( sizeIndex, f, d );
            IMAGE::TPixelMapPtr covered;
            UInt32 innerX = 0, innerY = 0;
            if ( kept.picture.IsNULL() || !CSpriteSheetPacker::Trim( *kept.picture, covered, innerX, innerY ) )
                continue;
            if ( 1 == covered->GetWidthInPixels() && 1 == covered->GetHeightInPixels() && 0 == static_cast< const UInt8* >( covered->GetDataPtr() )[ 3 ] )
                continue;
            innerX += kept.trimX;
            innerY += kept.trimY;
            left = innerX < left ? innerX : left;
            top = innerY < top ? innerY : top;
            right = innerX + covered->GetWidthInPixels() > right ? innerX + covered->GetWidthInPixels() : right;
            bottom = innerY + covered->GetHeightInPixels() > bottom ? innerY + covered->GetHeightInPixels() : bottom;
        }
    }
    if ( right <= left )
        return false;
    x = left;
    y = top;
    width = right - left;
    height = bottom - top;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CPhotoboothAnimation::EstimateMemory( const CPhotoboothMotion& motion, const CPhotoboothSheetSettings& sheet, UInt32 renderWidth, UInt32 renderHeight, UInt32 rendersInFlight )
{GUCEF_TRACE;

    CPhotoboothSheetSettings::TSizeVector sizes;
    sheet.GetSizes( renderWidth, renderHeight, sizes );
    UInt64 pixels = 0, largest = 0;
    for ( size_t i=0; i<sizes.size(); ++i )
    {
        const UInt64 size = (UInt64) sizes[ i ].width * sizes[ i ].height;
        pixels += size;
        largest = size > largest ? size : largest;
    }
    UInt64 total = pixels * motion.GetPictureCount();
    if ( sheet.gupimg )
        total += largest * motion.frames;
    total += (UInt64) renderWidth * renderHeight * ( rendersInFlight + 1 );
    return total * 4;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
