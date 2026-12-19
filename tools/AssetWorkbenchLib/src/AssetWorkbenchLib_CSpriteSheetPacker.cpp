/*
 *  AssetWorkbenchLib: packs the frames of an animation on sheets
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

#include <algorithm>
#include <string.h>

#ifndef GUCEF_IMAGE_CCHANNELOPERATIONS_H
#include "gucefIMAGE_CChannelOperations.h"
#define GUCEF_IMAGE_CCHANNELOPERATIONS_H
#endif /* GUCEF_IMAGE_CCHANNELOPERATIONS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetWorkbenchLib_CSpriteSheetPacker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The number of widths of rows that are tried beside the powers of two */
const UInt32 MaxColumnsTried = 256;

bool
IsRgba8( const IMAGE::CPixelMap& picture )
{
    return IMAGE::PSF_RGBA == picture.GetPixelStorageFormat() && GUCEF::DATATYPE_UINT8 == picture.GetPixelComponentDataType() &&
           picture.GetWidthInPixels() > 0 && picture.GetHeightInPixels() > 0 && GUCEF_NULL != picture.GetDataPtr();
}

UInt32
NextPowerOfTwo( UInt32 value )
{
    UInt32 power = 1;
    while ( power < value && power < 0x80000000U )
        power <<= 1;
    return power;
}

/** A number that equal pictures share (FNV-1a); it only saves comparing those that differ */
UInt32
Checksum( const IMAGE::CPixelMap& picture )
{
    const UInt8* bytes = static_cast< const UInt8* >( picture.GetDataPtr() );
    const size_t count = (size_t) picture.GetWidthInPixels() * picture.GetHeightInPixels() * 4;
    UInt32 sum = 2166136261U;
    for ( size_t i=0; i<count; ++i )
        sum = ( sum ^ bytes[ i ] ) * 16777619U;
    return sum;
}

bool
HaveSamePixels( const IMAGE::CPixelMap& a, const IMAGE::CPixelMap& b )
{
    return a.GetWidthInPixels() == b.GetWidthInPixels() && a.GetHeightInPixels() == b.GetHeightInPixels() &&
           0 == memcmp( a.GetDataPtr(), b.GetDataPtr(), (size_t) a.GetWidthInPixels() * a.GetHeightInPixels() * 4 );
}

/** The highest first, then the widest, then in the order they were added: no two frames compare as equal */
class CHigherFirst
{
    public:

    explicit CHigherFirst( const GUCEF::vector< IMAGE::TPixelMapPtr >& pictures ) : m_pictures( &pictures ) {}

    bool operator()( UInt32 a, UInt32 b ) const
    {
        const IMAGE::CPixelMap& first = *(*m_pictures)[ a ];
        const IMAGE::CPixelMap& second = *(*m_pictures)[ b ];
        if ( first.GetHeightInPixels() != second.GetHeightInPixels() )
            return first.GetHeightInPixels() > second.GetHeightInPixels();
        if ( first.GetWidthInPixels() != second.GetWidthInPixels() )
            return first.GetWidthInPixels() > second.GetWidthInPixels();
        return a < b;
    }

    private:

    const GUCEF::vector< IMAGE::TPixelMapPtr >* m_pictures;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpriteSheetPacker::CSpriteSheetPacker( UInt32 gutter, bool powerOfTwo, UInt32 maxSide )
    : m_gutter( gutter )
    , m_powerOfTwo( powerOfTwo )
    , m_maxSide( maxSide )
    , m_pictures()
    , m_placements()
    , m_sheets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpriteSheetPacker::~CSpriteSheetPacker()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetPacker::Trim( const IMAGE::CPixelMap& picture, IMAGE::TPixelMapPtr& trimmed, UInt32& trimX, UInt32& trimY )
{GUCEF_TRACE;

    if ( !IsRgba8( picture ) )
        return false;
    const UInt32 width = picture.GetWidthInPixels();
    const UInt32 height = picture.GetHeightInPixels();
    const UInt8* pixels = static_cast< const UInt8* >( picture.GetDataPtr() );
    UInt32 left = width, top = height, right = 0, bottom = 0;
    for ( UInt32 y=0; y<height; ++y )
    {
        const UInt8* alpha = pixels + (size_t) y * width * 4 + 3;
        for ( UInt32 x=0; x<width; ++x, alpha += 4 )
        {
            if ( 0 == *alpha )
                continue;
            left = x < left ? x : left;
            right = x + 1 > right ? x + 1 : right;
            top = y < top ? y : top;
            bottom = y + 1;
        }
    }
    if ( right <= left )
    {
        left = top = 0;
        right = bottom = 1;
    }
    const UInt32 trimmedWidth = right - left;
    const UInt32 trimmedHeight = bottom - top;
    IMAGE::TPixelMapPtr result( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, trimmedWidth, trimmedHeight, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* out = static_cast< UInt8* >( result->GetDataPtr() );
    for ( UInt32 y=0; y<trimmedHeight; ++y )
        memcpy( out + (size_t) y * trimmedWidth * 4, pixels + ( (size_t) ( top + y ) * width + left ) * 4, (size_t) trimmedWidth * 4 );
    trimmed = result;
    trimX = left;
    trimY = top;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetPacker::Untrim( const IMAGE::CPixelMap& trimmed, UInt32 trimX, UInt32 trimY, UInt32 sourceWidth, UInt32 sourceHeight, IMAGE::TPixelMapPtr& picture )
{GUCEF_TRACE;

    if ( !IsRgba8( trimmed ) )
        return false;
    const UInt32 width = trimmed.GetWidthInPixels();
    const UInt32 height = trimmed.GetHeightInPixels();
    if ( (UInt64) trimX + width > sourceWidth || (UInt64) trimY + height > sourceHeight )
        return false;
    IMAGE::TPixelMapPtr result( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, sourceWidth, sourceHeight, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* out = static_cast< UInt8* >( result->GetDataPtr() );
    memset( out, 0, (size_t) sourceWidth * sourceHeight * 4 );
    const UInt8* pixels = static_cast< const UInt8* >( trimmed.GetDataPtr() );
    for ( UInt32 y=0; y<height; ++y )
        memcpy( out + ( (size_t) ( trimY + y ) * sourceWidth + trimX ) * 4, pixels + (size_t) y * width * 4, (size_t) width * 4 );
    picture = result;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetPacker::AddFrame( const IMAGE::TPixelMapPtr& picture )
{GUCEF_TRACE;

    if ( picture.IsNULL() )
        return false;
    return AddFrame( picture, 0, 0, picture->GetWidthInPixels(), picture->GetHeightInPixels() );
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetPacker::AddFrame( const IMAGE::TPixelMapPtr& trimmed, UInt32 trimX, UInt32 trimY, UInt32 sourceWidth, UInt32 sourceHeight )
{GUCEF_TRACE;

    if ( trimmed.IsNULL() || !IsRgba8( *trimmed ) )
        return false;
    SPlacement placement;
    placement.width = trimmed->GetWidthInPixels();
    placement.height = trimmed->GetHeightInPixels();
    if ( (UInt64) trimX + placement.width > sourceWidth || (UInt64) trimY + placement.height > sourceHeight )
        return false;
    placement.trimX = trimX;
    placement.trimY = trimY;
    placement.sourceWidth = sourceWidth;
    placement.sourceHeight = sourceHeight;
    placement.sharedWith = (UInt32) m_placements.size();
    m_pictures.push_back( trimmed );
    m_placements.push_back( placement );
    m_sheets.clear();
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpriteSheetPacker::GetFrameCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_pictures.size();
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetPacker::FindShared( void )
{GUCEF_TRACE;

    TIndexVector sums;
    sums.reserve( m_pictures.size() );
    for ( size_t i=0; i<m_pictures.size(); ++i )
        sums.push_back( Checksum( *m_pictures[ i ] ) );
    for ( size_t i=0; i<m_pictures.size(); ++i )
    {
        m_placements[ i ].sharedWith = (UInt32) i;
        for ( size_t j=0; j<i; ++j )
        {
            if ( m_placements[ j ].sharedWith == (UInt32) j && sums[ j ] == sums[ i ] && HaveSamePixels( *m_pictures[ j ], *m_pictures[ i ] ) )
            {
                m_placements[ i ].sharedWith = (UInt32) j;
                break;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetPacker::GetCandidateWidths( const TIndexVector& order, TIndexVector& widths ) const
{GUCEF_TRACE;

    widths.clear();
    UInt32 widest = 0;
    for ( size_t i=0; i<order.size(); ++i )
        if ( m_placements[ order[ i ] ].width > widest )
            widest = m_placements[ order[ i ] ].width;
    const UInt32 narrowest = widest + 2 * m_gutter;

    for ( UInt32 side = NextPowerOfTwo( narrowest ); side <= m_maxSide; side <<= 1 )
    {
        widths.push_back( side );
        if ( side >= 0x80000000U )
            break;
    }
    if ( m_powerOfTwo )
        return;
    // rows of 1, 2, 3 ... of the widest frame, and the largest sheet
    const UInt32 step = widest + m_gutter;
    for ( UInt32 columns=1; columns<=MaxColumnsTried && columns<=(UInt32) order.size(); ++columns )
    {
        const UInt64 width = (UInt64) columns * step + m_gutter;
        if ( width > m_maxSide )
            break;
        widths.push_back( (UInt32) width );
    }
    widths.push_back( m_maxSide );
}

/*-------------------------------------------------------------------------*/

void
CSpriteSheetPacker::PlaceRows( const TIndexVector& order, UInt32 sheetWidth, TPlacementVector& placements, TSheetVector& sheets ) const
{GUCEF_TRACE;

    placements = m_placements;
    sheets.clear();
    sheets.push_back( SSheet() );
    UInt32 x = m_gutter;
    UInt32 y = m_gutter;
    UInt32 rowHeight = 0;
    for ( size_t i=0; i<order.size(); ++i )
    {
        SPlacement& placement = placements[ order[ i ] ];
        if ( x > m_gutter && x + placement.width + m_gutter > sheetWidth )
        {
            x = m_gutter;
            y += rowHeight + m_gutter;
            rowHeight = 0;
        }
        if ( y > m_gutter && y + placement.height + m_gutter > m_maxSide )
        {
            sheets.push_back( SSheet() );
            x = m_gutter;
            y = m_gutter;
            rowHeight = 0;
        }
        placement.sheet = (UInt32) sheets.size() - 1;
        placement.x = x;
        placement.y = y;
        x += placement.width + m_gutter;
        rowHeight = placement.height > rowHeight ? placement.height : rowHeight;
        SSheet& sheet = sheets.back();
        sheet.width = x > sheet.width ? x : sheet.width;
        sheet.height = y + rowHeight + m_gutter > sheet.height ? y + rowHeight + m_gutter : sheet.height;
    }
    if ( m_powerOfTwo )
    {
        for ( size_t i=0; i<sheets.size(); ++i )
        {
            sheets[ i ].width = NextPowerOfTwo( sheets[ i ].width );
            sheets[ i ].height = NextPowerOfTwo( sheets[ i ].height );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetPacker::Pack( CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    m_sheets.clear();
    if ( m_pictures.empty() )
    {
        problem = "There are no frames to pack";
        return false;
    }
    if ( m_powerOfTwo && 0 != ( m_maxSide & ( m_maxSide - 1 ) ) )
    {
        problem = "The largest side of the sheets, " + CORE::UInt32ToString( m_maxSide ) + ", is not a power of two";
        return false;
    }
    for ( size_t i=0; i<m_placements.size(); ++i )
    {
        if ( (UInt64) m_placements[ i ].width + 2 * (UInt64) m_gutter > m_maxSide || (UInt64) m_placements[ i ].height + 2 * (UInt64) m_gutter > m_maxSide )
        {
            problem = "Frame " + CORE::UInt32ToString( (UInt32) i ) + " of " + CORE::UInt32ToString( m_placements[ i ].width ) + " x " + CORE::UInt32ToString( m_placements[ i ].height ) +
                      " pixels does not fit on a sheet of at most " + CORE::UInt32ToString( m_maxSide ) + " pixels with a gutter of " + CORE::UInt32ToString( m_gutter );
            return false;
        }
    }

    FindShared();
    TIndexVector order;
    for ( size_t i=0; i<m_placements.size(); ++i )
        if ( m_placements[ i ].sharedWith == (UInt32) i )
            order.push_back( (UInt32) i );
    std::sort( order.begin(), order.end(), CHigherFirst( m_pictures ) );

    TIndexVector widths;
    GetCandidateWidths( order, widths );
    TPlacementVector best, tried;
    TSheetVector sheets;
    UInt64 bestArea = 0;
    UInt32 bestSide = 0;
    for ( size_t w=0; w<widths.size(); ++w )
    {
        PlaceRows( order, widths[ w ], tried, sheets );
        UInt64 area = 0;
        UInt32 side = 0;
        for ( size_t i=0; i<sheets.size(); ++i )
        {
            area += (UInt64) sheets[ i ].width * sheets[ i ].height;
            side = sheets[ i ].width > side ? sheets[ i ].width : side;
            side = sheets[ i ].height > side ? sheets[ i ].height : side;
        }
        // the fewest sheets, the fewest pixels, the squarest; the first of equal ones stays
        const bool better = m_sheets.empty() || sheets.size() < m_sheets.size() ||
                            ( sheets.size() == m_sheets.size() && ( area < bestArea || ( area == bestArea && side < bestSide ) ) );
        if ( !better )
            continue;
        best = tried;
        m_sheets = sheets;
        bestArea = area;
        bestSide = side;
    }
    m_placements = best;

    // a frame that is shared has the rectangle of the first one, and keeps where it was cut from
    for ( size_t i=0; i<m_placements.size(); ++i )
    {
        const SPlacement& first = m_placements[ m_placements[ i ].sharedWith ];
        m_placements[ i ].sheet = first.sheet;
        m_placements[ i ].x = first.x;
        m_placements[ i ].y = first.y;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpriteSheetPacker::GetSheetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_sheets.size();
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetPacker::GetSheetSize( UInt32 sheet, UInt32& width, UInt32& height ) const
{GUCEF_TRACE;

    if ( sheet >= (UInt32) m_sheets.size() )
        return false;
    width = m_sheets[ sheet ].width;
    height = m_sheets[ sheet ].height;
    return true;
}

/*-------------------------------------------------------------------------*/

const CSpriteSheetPacker::SPlacement&
CSpriteSheetPacker::GetPlacement( UInt32 frame ) const
{GUCEF_TRACE;

    static const SPlacement nowhere;
    return frame < (UInt32) m_placements.size() ? m_placements[ frame ] : nowhere;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetPacker::MakeSheet( UInt32 sheet, bool dilate, IMAGE::TPixelMapPtr& picture ) const
{GUCEF_TRACE;

    if ( sheet >= (UInt32) m_sheets.size() )
        return false;
    const UInt32 width = m_sheets[ sheet ].width;
    const UInt32 height = m_sheets[ sheet ].height;
    IMAGE::TPixelMapPtr result( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* out = static_cast< UInt8* >( result->GetDataPtr() );
    memset( out, 0, (size_t) width * height * 4 );
    for ( size_t i=0; i<m_placements.size(); ++i )
    {
        const SPlacement& placement = m_placements[ i ];
        if ( placement.sheet != sheet || placement.sharedWith != (UInt32) i )
            continue;
        const UInt8* pixels = static_cast< const UInt8* >( m_pictures[ i ]->GetDataPtr() );
        for ( UInt32 y=0; y<placement.height; ++y )
            memcpy( out + ( (size_t) ( placement.y + y ) * width + placement.x ) * 4, pixels + (size_t) y * placement.width * 4, (size_t) placement.width * 4 );
    }
    if ( dilate && !IMAGE::CChannelOperations::DilateColour( *result, 0 ) )
        return false;
    picture = result;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
