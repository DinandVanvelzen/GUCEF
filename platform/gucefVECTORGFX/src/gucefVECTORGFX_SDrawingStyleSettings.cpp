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

#include <string.h>

#include "gucefVECTORGFX_SDrawingStyleSettings.h"
#include "gucefVECTORGFX_DrawingIo.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The words of a text, split at the spaces and commas */
void
SplitWords( const CORE::CString& text, GUCEF::vector< CORE::CString >& words )
{
    const char* t = text.C_String();
    const size_t length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    size_t i = 0;
    while ( i < length )
    {
        while ( i < length && ( ' ' == t[ i ] || ',' == t[ i ] || '\t' == t[ i ] || '\n' == t[ i ] ) )
            ++i;
        const size_t start = i;
        while ( i < length && ' ' != t[ i ] && ',' != t[ i ] && '\t' != t[ i ] && '\n' != t[ i ] )
            ++i;
        if ( i > start )
        {
            GUCEF::vector< char > word( t + start, t + i );
            word.push_back( '\0' );
            words.push_back( CORE::CString( &word[ 0 ] ) );
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SDrawingStyleSettings::SDrawingStyleSettings( void )
    : fill()          ,
      stroke()        ,
      strokeWidth()   ,
      miterLimit()    ,
      dashOffset()    ,
      opacity()       ,
      join( -1 )      ,
      cap( -1 )       ,
      fillRule( -1 )  ,
      hasDashes( false ) ,
      dashes()        ,
      hasEffects( false ) ,
      effects()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
SDrawingStyleSettings::Apply( const SDrawingStyleSettings& other )
{GUCEF_TRACE;

    if ( DRAWINGPAINT_UNSET != other.fill.GetKind() )
        fill = other.fill;
    if ( DRAWINGPAINT_UNSET != other.stroke.GetKind() )
        stroke = other.stroke;
    if ( !other.strokeWidth.IsEmpty() )
        strokeWidth = other.strokeWidth;
    if ( !other.miterLimit.IsEmpty() )
        miterLimit = other.miterLimit;
    if ( !other.dashOffset.IsEmpty() )
        dashOffset = other.dashOffset;
    if ( !other.opacity.IsEmpty() )
        opacity = other.opacity;
    if ( other.join >= 0 )
        join = other.join;
    if ( other.cap >= 0 )
        cap = other.cap;
    if ( other.fillRule >= 0 )
        fillRule = other.fillRule;
    if ( other.hasDashes )
    {
        hasDashes = true;
        dashes = other.dashes;
    }
    if ( other.hasEffects )
    {
        hasEffects = true;
        effects = other.effects;
    }
}

/*-------------------------------------------------------------------------*/

bool
SDrawingStyleSettings::operator==( const SDrawingStyleSettings& other ) const
{GUCEF_TRACE;

    return fill == other.fill && stroke == other.stroke && strokeWidth == other.strokeWidth && miterLimit == other.miterLimit &&
           dashOffset == other.dashOffset && opacity == other.opacity && join == other.join && cap == other.cap && fillRule == other.fillRule &&
           hasDashes == other.hasDashes && dashes == other.dashes && hasEffects == other.hasEffects && effects == other.effects;
}

/*-------------------------------------------------------------------------*/

bool
SDrawingStyleSettings::Write( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    if ( !fill.Write( node, "fill" ) || !stroke.Write( node, "stroke" ) )
        return false;
    DrawingWriteText( node, "stroke-width", strokeWidth.ToString() );
    if ( join >= 0 )
        node.SetAttribute( "join", CORE::CVariant( CORE::CString( JOIN_ROUND == join ? "round" : ( JOIN_BEVEL == join ? "bevel" : "miter" ) ) ) );
    if ( cap >= 0 )
        node.SetAttribute( "cap", CORE::CVariant( CORE::CString( CAP_ROUND == cap ? "round" : ( CAP_SQUARE == cap ? "square" : "butt" ) ) ) );
    DrawingWriteText( node, "miter-limit", miterLimit.ToString() );
    if ( hasDashes )
    {
        CORE::CString text;
        for ( size_t i=0; i<dashes.size(); ++i )
        {
            if ( i > 0 )
                text += " ";
            text += dashes[ i ].ToString();
        }
        node.SetAttribute( "dashes", CORE::CVariant( dashes.empty() ? CORE::CString( "none" ) : text ) );
    }
    DrawingWriteText( node, "dash-offset", dashOffset.ToString() );
    DrawingWriteText( node, "opacity", opacity.ToString() );
    if ( fillRule >= 0 )
        node.SetAttribute( "fill-rule", CORE::CVariant( CORE::CString( FILLRULE_EVEN_ODD == fillRule ? "evenodd" : "nonzero" ) ) );
    if ( hasEffects )
    {
        CORE::CDataNode* list = node.AddChild( "effects" );
        if ( GUCEF_NULL == list )
            return false;
        for ( size_t i=0; i<effects.size(); ++i )
        {
            if ( !effects[ i ].Write( *list ) )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
SDrawingStyleSettings::Read( const CORE::CDataNode& node )
{GUCEF_TRACE;

    SDrawingStyleSettings read;
    read.fill.Read( node, "fill" );
    read.stroke.Read( node, "stroke" );
    read.strokeWidth = CDrawingValue( DrawingReadText( node, "stroke-width" ) );
    read.miterLimit = CDrawingValue( DrawingReadText( node, "miter-limit" ) );
    read.dashOffset = CDrawingValue( DrawingReadText( node, "dash-offset" ) );
    read.opacity = CDrawingValue( DrawingReadText( node, "opacity" ) );
    const CORE::CString joinText = DrawingReadText( node, "join" );
    if ( joinText.Length() > 0 )
    {
        if ( joinText == "miter" ) read.join = JOIN_MITER;
        else if ( joinText == "round" ) read.join = JOIN_ROUND;
        else if ( joinText == "bevel" ) read.join = JOIN_BEVEL;
        else return false;
    }
    const CORE::CString capText = DrawingReadText( node, "cap" );
    if ( capText.Length() > 0 )
    {
        if ( capText == "butt" ) read.cap = CAP_BUTT;
        else if ( capText == "round" ) read.cap = CAP_ROUND;
        else if ( capText == "square" ) read.cap = CAP_SQUARE;
        else return false;
    }
    const CORE::CString ruleText = DrawingReadText( node, "fill-rule" );
    if ( ruleText.Length() > 0 )
    {
        if ( ruleText == "nonzero" ) read.fillRule = FILLRULE_NON_ZERO;
        else if ( ruleText == "evenodd" ) read.fillRule = FILLRULE_EVEN_ODD;
        else return false;
    }
    if ( node.IsAttribute( "dashes" ) )
    {
        read.hasDashes = true;
        const CORE::CString text = node.GetAttributeValue( "dashes" ).AsString();
        if ( text != "none" )
        {
            GUCEF::vector< CORE::CString > words;
            SplitWords( text, words );
            for ( size_t i=0; i<words.size(); ++i )
                read.dashes.push_back( CDrawingValue( words[ i ] ) );
        }
    }
    const CORE::CDataNode* list = node.FindChild( "effects" );
    if ( GUCEF_NULL != list )
    {
        read.hasEffects = true;
        for ( const CORE::CDataNode* child = list->GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        {
            CDrawingEffect effect;
            if ( !effect.Read( *child ) )
                return false;
            read.effects.push_back( effect );
        }
    }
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
