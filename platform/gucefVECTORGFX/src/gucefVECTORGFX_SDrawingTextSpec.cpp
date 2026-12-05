/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#include "gucefVECTORGFX_CGlyphOutlineRegistry.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H ? */

#include "gucefVECTORGFX_SDrawingTextSpec.h"
#include "gucefVECTORGFX_DrawingIo.h"
#include "gucefVECTORGFX_CTextLayout.h"
#include "gucefVECTORGFX_CGfxGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SDrawingTextSpec::SDrawingTextSpec( void )
    : text()                       ,
      font()                       ,
      size()                       ,
      letterSpacing()              ,
      align( TEXTALIGN_LEFT )      ,
      verticalAlign( DRAWINGVALIGN_BASELINE ) ,
      shrink( false )              ,
      minSize()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
SDrawingTextSpec::operator==( const SDrawingTextSpec& other ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
    {
        if ( !( box[ i ] == other.box[ i ] ) )
            return false;
    }
    return text == other.text && font == other.font && size == other.size && letterSpacing == other.letterSpacing && align == other.align &&
           verticalAlign == other.verticalAlign && shrink == other.shrink && minSize == other.minSize;
}

/*-------------------------------------------------------------------------*/

bool
SDrawingTextSpec::BuildPath( const CDrawingParameters& parameters, CShapePath& path ) const
{GUCEF_TRACE;

    path.Clear();
    CORE::CString value;
    if ( !text.ResolveText( parameters, value ) )
        return true;                    // a caption that is not given is no text
    TGlyphOutlineFontPtr fontPtr = CGfxGlobal::Instance()->GetGlyphOutlineRegistry().FindFont( font );
    if ( fontPtr.IsNULL() )
        return false;

    STextLayoutOptions options;
    options.size = size.ResolveNumber( parameters, 16.0 );
    options.letterSpacing = letterSpacing.ResolveNumber( parameters, 0.0 );
    options.align = (TTextAlign) align;
    const Float64 boxX = box[ 0 ].ResolveNumber( parameters, 0.0 ), boxY = box[ 1 ].ResolveNumber( parameters, 0.0 );
    const Float64 boxWidth = box[ 2 ].ResolveNumber( parameters, 0.0 ), boxHeight = box[ 3 ].ResolveNumber( parameters, 0.0 );
    if ( !shrink )
        options.boxWidth = boxWidth;
    if ( shrink && boxWidth > 0.0 )
    {
        // everything scales with the size, so the size that fits follows from the width at the size asked for
        const Float64 wide = CTextLayout::MeasureWidth( *fontPtr, value, options.size, options.letterSpacing );
        if ( wide > boxWidth )
        {
            const Float64 smallest = minSize.ResolveNumber( parameters, 1.0 );
            const Float64 fitted = options.size * boxWidth / wide;
            options.size = fitted < smallest ? smallest : fitted;
        }
    }
    STextLayoutResult laid;
    if ( !CTextLayout::Layout( *fontPtr, value, options, laid ) )
        return true;

    Float64 offsetX = 0.0;
    if ( options.boxWidth <= 0.0 )
    {
        if ( boxWidth > 0.0 )
            offsetX = TEXTALIGN_CENTER == align ? ( boxWidth - laid.width ) / 2.0 : ( TEXTALIGN_RIGHT == align ? boxWidth - laid.width : 0.0 );
        else
            offsetX = TEXTALIGN_CENTER == align ? -laid.width / 2.0 : ( TEXTALIGN_RIGHT == align ? -laid.width : 0.0 );
    }
    const Float64 lastLines = (Float64) ( laid.lineCount > 0 ? laid.lineCount - 1 : 0 ) * laid.lineAdvance;
    Float64 baseline = boxY;
    switch ( verticalAlign )
    {
        case DRAWINGVALIGN_TOP:    baseline = boxY + laid.capHeight; break;
        case DRAWINGVALIGN_MIDDLE: baseline = boxY + boxHeight / 2.0 - ( laid.capHeight + lastLines ) / 2.0 + laid.capHeight; break;
        case DRAWINGVALIGN_BOTTOM: baseline = boxY + boxHeight - lastLines; break;
        default: break;
    }
    laid.outline.Transform( CAffine2D::Translation( boxX + offsetX, baseline - laid.firstBaseline ) );
    path = laid.outline;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
SDrawingTextSpec::Write( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "text", CORE::CVariant( text.ToString() ) );
    DrawingWriteText( node, "font", font );
    DrawingWriteText( node, "font-size", size.ToString() );
    DrawingWriteText( node, "letter-spacing", letterSpacing.ToString() );
    if ( !box[ 0 ].IsEmpty() || !box[ 1 ].IsEmpty() || !box[ 2 ].IsEmpty() || !box[ 3 ].IsEmpty() )
    {
        CORE::CString boxText;
        for ( UInt32 i=0; i<4; ++i )
            boxText += ( i > 0 ? " " : "" ) + ( box[ i ].IsEmpty() ? CORE::CString( "0" ) : box[ i ].ToString() );
        node.SetAttribute( "text-box", CORE::CVariant( boxText ) );
    }
    if ( TEXTALIGN_LEFT != align )
        node.SetAttribute( "text-align", CORE::CVariant( CORE::CString( TEXTALIGN_CENTER == align ? "center" : "right" ) ) );
    if ( DRAWINGVALIGN_BASELINE != verticalAlign )
        node.SetAttribute( "text-valign", CORE::CVariant( CORE::CString( DRAWINGVALIGN_TOP == verticalAlign ? "top" : ( DRAWINGVALIGN_MIDDLE == verticalAlign ? "middle" : "bottom" ) ) ) );
    if ( shrink )
        node.SetAttribute( "text-fit", CORE::CVariant( CORE::CString( "shrink" ) ) );
    DrawingWriteText( node, "text-min-size", minSize.ToString() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
SDrawingTextSpec::Read( const CORE::CDataNode& node )
{GUCEF_TRACE;

    SDrawingTextSpec read;
    read.text = CDrawingValue( DrawingReadText( node, "text" ) );
    read.font = DrawingReadText( node, "font" );
    read.size = CDrawingValue( DrawingReadText( node, "font-size" ) );
    read.letterSpacing = CDrawingValue( DrawingReadText( node, "letter-spacing" ) );
    if ( node.IsAttribute( "text-box" ) )
    {
        // the four values, each a number or a "$parameter": split at the spaces
        const CORE::CString boxText = node.GetAttributeValue( "text-box" ).AsString();
        const char* t = boxText.C_String();
        const size_t length = boxText.ByteSize() > 0 ? boxText.ByteSize() - 1 : 0;
        UInt32 found = 0;
        size_t i = 0;
        while ( i < length )
        {
            while ( i < length && ( ' ' == t[ i ] || ',' == t[ i ] ) )
                ++i;
            const size_t start = i;
            while ( i < length && ' ' != t[ i ] && ',' != t[ i ] )
                ++i;
            if ( i > start )
            {
                if ( found >= 4 )
                    return false;
                GUCEF::vector< char > word( t + start, t + i );
                word.push_back( '\0' );
                read.box[ found++ ] = CDrawingValue( CORE::CString( &word[ 0 ] ) );
            }
        }
        if ( 4 != found )
            return false;
    }
    const CORE::CString alignText = DrawingReadText( node, "text-align", "left" );
    if ( alignText == "left" ) read.align = TEXTALIGN_LEFT;
    else if ( alignText == "center" ) read.align = TEXTALIGN_CENTER;
    else if ( alignText == "right" ) read.align = TEXTALIGN_RIGHT;
    else return false;
    const CORE::CString valignText = DrawingReadText( node, "text-valign", "baseline" );
    if ( valignText == "top" ) read.verticalAlign = DRAWINGVALIGN_TOP;
    else if ( valignText == "middle" ) read.verticalAlign = DRAWINGVALIGN_MIDDLE;
    else if ( valignText == "bottom" ) read.verticalAlign = DRAWINGVALIGN_BOTTOM;
    else if ( valignText == "baseline" ) read.verticalAlign = DRAWINGVALIGN_BASELINE;
    else return false;
    const CORE::CString fitText = DrawingReadText( node, "text-fit", "none" );
    if ( fitText != "none" && fitText != "shrink" )
        return false;
    read.shrink = fitText == "shrink";
    read.minSize = CDrawingValue( DrawingReadText( node, "text-min-size" ) );
    *this = read;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
