/*
 *  AssetWorkbenchLib: the vertices of the grid, the axes and the boxes that a stage draws as line sets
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

#include "AssetWorkbenchLib_CStageLineBuilder.h"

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

namespace {

/** Whether a value is a number that is not infinite */
bool
IsFiniteValue( Float32 value )
{
    return value == value && value - value == 0.0f;
}

}

/*-------------------------------------------------------------------------*/

void
CStageLineBuilder::AddLine( TStageLineVertexVector& lines, Float32 x1, Float32 y1, Float32 z1, Float32 x2, Float32 y2, Float32 z2,
                            Float32 red, Float32 green, Float32 blue )
{GUCEF_TRACE;

    SStageLineVertex first = { x1, y1, z1, red, green, blue };
    SStageLineVertex second = { x2, y2, z2, red, green, blue };
    lines.push_back( first );
    lines.push_back( second );
}

/*-------------------------------------------------------------------------*/

void
CStageLineBuilder::AddBoxLines( TStageLineVertexVector& lines, const GEOMETRY::CTAxisAlignedBox3D< Float32 >& box,
                                Float32 red, Float32 green, Float32 blue )
{GUCEF_TRACE;

    if ( box.IsEmpty() )
        return;
    const Float32 x[ 2 ] = { box.min.x, box.max.x };
    const Float32 y[ 2 ] = { box.min.y, box.max.y };
    const Float32 z[ 2 ] = { box.min.z, box.max.z };
    for ( UInt32 i=0; i<2; ++i )
        if ( !IsFiniteValue( x[ i ] ) || !IsFiniteValue( y[ i ] ) || !IsFiniteValue( z[ i ] ) )
            return;
    for ( UInt32 a=0; a<2; ++a )
    {
        for ( UInt32 b=0; b<2; ++b )
        {
            AddLine( lines, x[ 0 ], y[ a ], z[ b ], x[ 1 ], y[ a ], z[ b ], red, green, blue );
            AddLine( lines, x[ a ], y[ 0 ], z[ b ], x[ a ], y[ 1 ], z[ b ], red, green, blue );
            AddLine( lines, x[ a ], y[ b ], z[ 0 ], x[ a ], y[ b ], z[ 1 ], red, green, blue );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CStageLineBuilder::AddGridLines( TStageLineVertexVector& lines, Float32 unit, UInt32 halfCells )
{GUCEF_TRACE;

    const Float32 extent = unit * (Float32) halfCells;
    for ( Int32 i=-(Int32) halfCells; i<=(Int32) halfCells; ++i )
    {
        if ( 0 == i )
            continue;   // the axes take the middle lines
        const Float32 at = unit * (Float32) i;
        const Float32 grey = 0 == ( i % 5 ) ? 0.48f : 0.30f;
        AddLine( lines, -extent, 0.0f, at, extent, 0.0f, at, grey, grey, grey );
        AddLine( lines, at, 0.0f, -extent, at, 0.0f, extent, grey, grey, grey );
    }
}

/*-------------------------------------------------------------------------*/

void
CStageLineBuilder::AddAxesLines( TStageLineVertexVector& lines, Float32 unit, UInt32 halfCells )
{GUCEF_TRACE;

    const Float32 extent = unit * (Float32) halfCells;
    AddLine( lines, -extent, 0.0f, 0.0f, extent, 0.0f, 0.0f, 0.75f, 0.2f, 0.2f );
    AddLine( lines, 0.0f, 0.0f, -extent, 0.0f, 0.0f, extent, 0.2f, 0.35f, 0.8f );
    AddLine( lines, 0.0f, 0.0f, 0.0f, 0.0f, extent * 0.5f, 0.0f, 0.25f, 0.8f, 0.25f );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
