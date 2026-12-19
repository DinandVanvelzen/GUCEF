/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

#include "gucefGUI_CImageFill.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::CTNumericTraits< Float32 > TTraits;

Int32
RoundToInt( Float32 value )
{
    return (Int32) ( value < 0.0f ? value - 0.5f : value + 0.5f );
}

void
AddImage( CDrawSurface::TCommandVector& commands, const CString& image, const CRect& target, const CRect& source, const CColour& tint )
{
    if ( target.IsEmpty() )
        return;
    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_IMAGE;
    command.image = image;
    command.rect = target;
    command.source = source;
    command.colour = tint;
    commands.push_back( command );
}

/** The part of a full turn, 0 to just under 1 */
Float32
WrapTurn( Float32 turns )
{
    return turns - (Float32) floor( (double) turns );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CImageFill::EMethod
CImageFill::ParseMethod( const CString& method )
{GUCEF_TRACE;

    if ( method == "Horizontal" )
        return METHOD_HORIZONTAL;
    if ( method == "Vertical" )
        return METHOD_VERTICAL;
    if ( method == "Radial90" )
        return METHOD_RADIAL90;
    if ( method == "Radial180" )
        return METHOD_RADIAL180;
    if ( method == "Radial360" )
        return METHOD_RADIAL360;
    return METHOD_NONE;
}

/*-------------------------------------------------------------------------*/

void
CImageFill::ComputeRowSpans( Float32 width, Float32 y, Float32 centreX, Float32 centreY, Float32 startTurn, Float32 sweepTurn, GUCEF::vector< Float32 >& spans )
{GUCEF_TRACE;

    spans.clear();
    if ( width <= 0.0f || sweepTurn <= 0.0f )
        return;

    const Float32 twoPi = MATH::CTMathConstants< Float32 >::TwoPi();
    const Float32 rowOffset = y - centreY;

    // the places where the row crosses the two edges of the pie, and the centre: the row is whole or empty between two of them
    GUCEF::vector< Float32 > cuts;
    cuts.push_back( 0.0f );
    cuts.push_back( width );
    if ( centreX > 0.0f && centreX < width )
        cuts.push_back( centreX );
    for ( UInt32 edge=0; edge<2; ++edge )
    {
        const Float32 turn = startTurn + ( 0 == edge ? 0.0f : sweepTurn );
        const Float32 directionX = TTraits::Sin( turn * twoPi );
        const Float32 directionY = -TTraits::Cos( turn * twoPi );
        if ( directionY > 0.00001f || directionY < -0.00001f )
        {
            const Float32 distance = rowOffset / directionY;
            const Float32 x = centreX + distance * directionX;
            if ( distance > 0.0f && x > 0.0f && x < width )
                cuts.push_back( x );
        }
    }
    for ( UInt32 i=1; i<(UInt32)cuts.size(); ++i )
    {
        Float32 value = cuts[ i ];
        UInt32 j = i;
        while ( j > 0 && cuts[ j - 1 ] > value )
        {
            cuts[ j ] = cuts[ j - 1 ];
            --j;
        }
        cuts[ j ] = value;
    }

    for ( UInt32 i=1; i<(UInt32)cuts.size(); ++i )
    {
        const Float32 from = cuts[ i - 1 ];
        const Float32 to = cuts[ i ];
        if ( !( to > from ) )
            continue;
        const Float32 offsetX = ( from + to ) * 0.5f - centreX;
        bool inside = false;
        if ( sweepTurn >= 1.0f )
        {
            inside = true;
        }
        else
        if ( offsetX > 0.00001f || offsetX < -0.00001f || rowOffset > 0.00001f || rowOffset < -0.00001f )
        {
            // the angle of the middle of the part, clockwise from straight up, measured from the start of the pie
            const Float32 turn = TTraits::Atan2( offsetX, -rowOffset ) / twoPi;
            inside = WrapTurn( turn - startTurn ) <= sweepTurn;
        }
        if ( !inside )
            continue;
        if ( !spans.empty() && spans.back() >= from )
            spans.back() = to;
        else
        {
            spans.push_back( from );
            spans.push_back( to );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CImageFill::AddFilled( CDrawSurface::TCommandVector& commands, const CString& image, Int32 imageWidth, Int32 imageHeight, const CRect& target, const CRect& source,
                       EMethod method, Float32 amount, const CString& origin, bool clockwise, const CColour& tint )
{GUCEF_TRACE;

    if ( image.IsNULLOrEmpty() || target.IsEmpty() )
        return;
    const CRect part = source.IsEmpty() ? CRect( 0, 0, imageWidth, imageHeight ) : source;
    amount = MATH::Clamp01( amount );
    if ( METHOD_NONE == method || amount >= 1.0f )
    {
        AddImage( commands, image, target, source, tint );
        return;
    }
    if ( amount <= 0.0f || part.IsEmpty() )
        return;

    if ( METHOD_HORIZONTAL == method )
    {
        const Int32 targetWidth = RoundToInt( amount * (Float32) target.width );
        const Int32 sourceWidth = RoundToInt( amount * (Float32) part.width );
        if ( origin == "Right" )
            AddImage( commands, image, CRect( target.left + target.width - targetWidth, target.top, targetWidth, target.height ),
                      CRect( part.left + part.width - sourceWidth, part.top, sourceWidth, part.height ), tint );
        else
            AddImage( commands, image, CRect( target.left, target.top, targetWidth, target.height ), CRect( part.left, part.top, sourceWidth, part.height ), tint );
        return;
    }
    if ( METHOD_VERTICAL == method )
    {
        const Int32 targetHeight = RoundToInt( amount * (Float32) target.height );
        const Int32 sourceHeight = RoundToInt( amount * (Float32) part.height );
        if ( origin == "Top" )
            AddImage( commands, image, CRect( target.left, target.top, target.width, targetHeight ), CRect( part.left, part.top, part.width, sourceHeight ), tint );
        else
            AddImage( commands, image, CRect( target.left, target.top + target.height - targetHeight, target.width, targetHeight ),
                      CRect( part.left, part.top + part.height - sourceHeight, part.width, sourceHeight ), tint );
        return;
    }

    // a pie: the point it is around, the turn it starts at (clockwise from straight up) and the part of a turn it can cover
    Float32 centreX = 0.5f, centreY = 0.5f, startTurn = 0.5f, total = 1.0f;
    if ( METHOD_RADIAL90 == method )
    {
        total = 0.25f;
        if ( origin == "TopLeft" )          { centreX = 0.0f; centreY = 0.0f; startTurn = 0.25f; }
        else if ( origin == "TopRight" )    { centreX = 1.0f; centreY = 0.0f; startTurn = 0.5f; }
        else if ( origin == "BottomRight" ) { centreX = 1.0f; centreY = 1.0f; startTurn = 0.75f; }
        else                                { centreX = 0.0f; centreY = 1.0f; startTurn = 0.0f; }
    }
    else
    if ( METHOD_RADIAL180 == method )
    {
        total = 0.5f;
        if ( origin == "Left" )             { centreX = 0.0f; centreY = 0.5f; startTurn = 0.0f; }
        else if ( origin == "Top" )         { centreX = 0.5f; centreY = 0.0f; startTurn = 0.25f; }
        else if ( origin == "Right" )       { centreX = 1.0f; centreY = 0.5f; startTurn = 0.5f; }
        else                                { centreX = 0.5f; centreY = 1.0f; startTurn = 0.75f; }
    }
    else
    {
        if ( origin == "Right" )            startTurn = 0.25f;
        else if ( origin == "Top" )         startTurn = 0.0f;
        else if ( origin == "Left" )        startTurn = 0.75f;
        else                                startTurn = 0.5f;
    }
    const Float32 sweep = amount * total;
    if ( !clockwise )
        startTurn = METHOD_RADIAL360 == method ? startTurn - sweep : startTurn + total - sweep;

    const Int32 rows = target.height < (Int32) RADIALROWS ? target.height : (Int32) RADIALROWS;
    GUCEF::vector< Float32 > spans;
    for ( Int32 row=0; row<rows; ++row )
    {
        const Int32 top = (Int32) ( (Int64) row * target.height / rows );
        const Int32 bottom = (Int32) ( (Int64) ( row + 1 ) * target.height / rows );
        if ( bottom <= top )
            continue;
        ComputeRowSpans( (Float32) target.width, ( (Float32) top + (Float32) bottom ) * 0.5f, centreX * (Float32) target.width, centreY * (Float32) target.height, WrapTurn( startTurn ), sweep, spans );
        for ( UInt32 s=0; s+1<(UInt32)spans.size(); s+=2 )
        {
            const Int32 x0 = RoundToInt( spans[ s ] );
            const Int32 x1 = RoundToInt( spans[ s + 1 ] );
            if ( x1 <= x0 )
                continue;
            const CRect partTarget( target.left + x0, target.top + top, x1 - x0, bottom - top );
            const Int32 sourceLeft = part.left + (Int32) ( (Int64) x0 * part.width / target.width );
            const Int32 sourceRight = part.left + (Int32) ( (Int64) x1 * part.width / target.width );
            const Int32 sourceTop = part.top + (Int32) ( (Int64) top * part.height / target.height );
            const Int32 sourceBottom = part.top + (Int32) ( (Int64) bottom * part.height / target.height );
            AddImage( commands, image, partTarget, CRect( sourceLeft, sourceTop, sourceRight - sourceLeft, sourceBottom - sourceTop ), tint );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CImageFill::AddTiled( CDrawSurface::TCommandVector& commands, const CString& image, Int32 imageWidth, Int32 imageHeight, const CRect& target, const CRect& source, const CColour& tint )
{GUCEF_TRACE;

    if ( image.IsNULLOrEmpty() || target.IsEmpty() )
        return;
    const CRect part = source.IsEmpty() ? CRect( 0, 0, imageWidth, imageHeight ) : source;
    if ( part.width <= 0 || part.height <= 0 )
        return;

    const Int32 columns = ( target.width + part.width - 1 ) / part.width;
    const Int32 rows = ( target.height + part.height - 1 ) / part.height;
    if ( (Int64) columns * rows > (Int64) MAXTILES )
    {
        AddImage( commands, image, target, source, tint );
        return;
    }
    for ( Int32 row=0; row<rows; ++row )
    {
        const Int32 y = row * part.height;
        const Int32 height = target.height - y < part.height ? target.height - y : part.height;
        for ( Int32 column=0; column<columns; ++column )
        {
            const Int32 x = column * part.width;
            const Int32 width = target.width - x < part.width ? target.width - x : part.width;
            AddImage( commands, image, CRect( target.left + x, target.top + y, width, height ), CRect( part.left, part.top, width, height ), tint );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
