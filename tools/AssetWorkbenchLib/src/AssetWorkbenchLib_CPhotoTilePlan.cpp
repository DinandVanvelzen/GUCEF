/*
 *  AssetWorkbenchLib: the render tiles of a photo and their off-centre projections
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetWorkbenchLib_CPhotoTilePlan.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CPhotoTilePlan::DefaultGuard;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoTilePlan::STile::STile( void )
    : outputLeft( 0 ), outputTop( 0 ), outputRight( 0 ), outputBottom( 0 )
    , renderLeft( 0 ), renderTop( 0 ), renderRight( 0 ), renderBottom( 0 )
    , cropLeft( 0 ), cropTop( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoTilePlan::STile::GetOutputWidth( void ) const
{GUCEF_TRACE;

    return outputRight - outputLeft;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoTilePlan::STile::GetOutputHeight( void ) const
{GUCEF_TRACE;

    return outputBottom - outputTop;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoTilePlan::STile::GetRenderWidth( void ) const
{GUCEF_TRACE;

    return renderRight - renderLeft;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoTilePlan::STile::GetRenderHeight( void ) const
{GUCEF_TRACE;

    return renderBottom - renderTop;
}

/*-------------------------------------------------------------------------*/

CPhotoTilePlan::CPhotoTilePlan( void )
    : m_width( 0 )
    , m_height( 0 )
    , m_supersample( 1 )
    , m_renderTile( 0 )
    , m_guard( DefaultGuard )
    , m_tiles()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPhotoTilePlan::Plan( UInt32 width, UInt32 height, UInt32 supersample, UInt32 renderTile, CORE::CString& reason )
{GUCEF_TRACE;

    return Plan( width, height, supersample, renderTile, DefaultGuard, reason );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoTilePlan::Plan( UInt32 width, UInt32 height, UInt32 supersample, UInt32 renderTile, UInt32 guard, CORE::CString& reason )
{GUCEF_TRACE;

    m_tiles.clear();
    reason.Clear();
    if ( 0 == width || 0 == height )
    {
        reason = "the picture has a side of 0 pixels";
        return false;
    }
    if ( 0 == supersample )
    {
        reason = "the supersample factor is 0";
        return false;
    }
    m_width = width;
    m_height = height;
    m_supersample = supersample;
    m_renderTile = renderTile;
    m_guard = guard;

    // output pixels that one render tile holds
    const UInt32 perTile = renderTile / supersample;
    UInt32 tileSide = 0;
    bool single = false;
    if ( width <= perTile && height <= perTile )
    {
        single = true;
    }
    else
    {
        if ( perTile <= 2 * guard )
        {
            reason = "a render tile of " + CORE::UInt32ToString( renderTile ) + " pixels holds no output pixels besides the guard band of " +
                     CORE::UInt32ToString( guard ) + " at supersample " + CORE::UInt32ToString( supersample );
            return false;
        }
        tileSide = perTile - 2 * guard;
    }

    const UInt32 columns = single ? 1 : ( width + tileSide - 1 ) / tileSide;
    const UInt32 rows = single ? 1 : ( height + tileSide - 1 ) / tileSide;
    m_tiles.reserve( (size_t) columns * rows );
    for ( UInt32 row=0; row<rows; ++row )
    {
        for ( UInt32 column=0; column<columns; ++column )
        {
            STile tile;
            tile.outputLeft = single ? 0 : column * tileSide;
            tile.outputTop = single ? 0 : row * tileSide;
            tile.outputRight = single ? width : ( tile.outputLeft + tileSide < width ? tile.outputLeft + tileSide : width );
            tile.outputBottom = single ? height : ( tile.outputTop + tileSide < height ? tile.outputTop + tileSide : height );

            // the guard band on the sides that are interior to the picture
            const UInt32 grownLeft = tile.outputLeft > guard ? tile.outputLeft - guard : 0;
            const UInt32 grownTop = tile.outputTop > guard ? tile.outputTop - guard : 0;
            const UInt32 grownRight = tile.outputRight + guard < width ? tile.outputRight + guard : width;
            const UInt32 grownBottom = tile.outputBottom + guard < height ? tile.outputBottom + guard : height;
            tile.cropLeft = tile.outputLeft - grownLeft;
            tile.cropTop = tile.outputTop - grownTop;
            tile.renderLeft = grownLeft * supersample;
            tile.renderTop = grownTop * supersample;
            tile.renderRight = grownRight * supersample;
            tile.renderBottom = grownBottom * supersample;
            m_tiles.push_back( tile );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoTilePlan::GetTileCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_tiles.size();
}

/*-------------------------------------------------------------------------*/

const CPhotoTilePlan::STile&
CPhotoTilePlan::GetTile( UInt32 index ) const
{GUCEF_TRACE;

    return m_tiles[ index ];
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoTilePlan::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoTilePlan::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoTilePlan::GetSupersample( void ) const
{GUCEF_TRACE;

    return m_supersample;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoTilePlan::GetRenderTile( void ) const
{GUCEF_TRACE;

    return m_renderTile;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoTilePlan::GetGuard( void ) const
{GUCEF_TRACE;

    return m_guard;
}

/*-------------------------------------------------------------------------*/

void
CPhotoTilePlan::GetLargestRenderSize( UInt32& width, UInt32& height ) const
{GUCEF_TRACE;

    width = 0;
    height = 0;
    for ( size_t i=0; i<m_tiles.size(); ++i )
    {
        width = m_tiles[ i ].GetRenderWidth() > width ? m_tiles[ i ].GetRenderWidth() : width;
        height = m_tiles[ i ].GetRenderHeight() > height ? m_tiles[ i ].GetRenderHeight() : height;
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoTilePlan::GetFullExtents( bool orthographic, Float32 fieldOfViewYDegrees, Float32 nearDistance, Float32 orthoHeight, Float32& right, Float32& top ) const
{GUCEF_TRACE;

    if ( orthographic )
        top = 0.5f * orthoHeight;
    else
        top = (Float32) ( (Float64) nearDistance * tan( 0.5 * (Float64) fieldOfViewYDegrees * 3.14159265358979323846 / 180.0 ) );
    right = 0 == m_height ? top : (Float32) ( (Float64) top * (Float64) m_width / (Float64) m_height );
}

/*-------------------------------------------------------------------------*/

void
CPhotoTilePlan::GetTileExtents( const STile& tile, Float32 fullRight, Float32 fullTop, Float32& left, Float32& right, Float32& top, Float32& bottom ) const
{GUCEF_TRACE;

    const Float64 renderWidth = (Float64) m_width * (Float64) m_supersample;
    const Float64 renderHeight = (Float64) m_height * (Float64) m_supersample;
    const Float64 r = (Float64) fullRight;
    const Float64 t = (Float64) fullTop;
    left = (Float32) ( -r + 2.0 * r * (Float64) tile.renderLeft / renderWidth );
    right = (Float32) ( -r + 2.0 * r * (Float64) tile.renderRight / renderWidth );
    top = (Float32) ( t - 2.0 * t * (Float64) tile.renderTop / renderHeight );
    bottom = (Float32) ( t - 2.0 * t * (Float64) tile.renderBottom / renderHeight );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
