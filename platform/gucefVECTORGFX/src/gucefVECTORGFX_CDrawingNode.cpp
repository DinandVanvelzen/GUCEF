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

#include "gucefVECTORGFX_CDrawingNode.h"
#include "gucefVECTORGFX_DrawingIo.h"
#include "gucefVECTORGFX_PathBuilders.h"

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
        // what is in brackets belongs to the word: a calculated value may have commas and spaces in a function call
        UInt32 depth = 0;
        while ( i < length && ( depth > 0 || ( ' ' != t[ i ] && ',' != t[ i ] && '\t' != t[ i ] && '\n' != t[ i ] ) ) )
        {
            if ( '(' == t[ i ] )
                ++depth;
            else
            if ( ')' == t[ i ] && depth > 0 )
                --depth;
            ++i;
        }
        if ( i > start )
        {
            GUCEF::vector< char > word( t + start, t + i );
            word.push_back( '\0' );
            words.push_back( CORE::CString( &word[ 0 ] ) );
        }
    }
}

CORE::CString
JoinValues( const CDrawingValue* values, UInt32 count )
{
    CORE::CString text;
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( i > 0 )
            text += " ";
        text += values[ i ].IsEmpty() ? CORE::CString( "0" ) : values[ i ].ToString();
    }
    return text;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDrawingNode::CDrawingNode( void )
    : kind( DRAWINGNODE_SHAPE )    ,
      id()                         ,
      styleName()                  ,
      style()                      ,
      when()                       ,
      hasTransform( false )        ,
      transform()                  ,
      geometry( DRAWINGGEOMETRY_NONE ) ,
      pathData()                   ,
      clipData()                   ,
      children()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDrawingNode::CDrawingNode( const CDrawingNode& src )
    : children()
{GUCEF_TRACE;

    CopyFrom( src );
}

/*-------------------------------------------------------------------------*/

CDrawingNode::~CDrawingNode()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

CDrawingNode&
CDrawingNode::operator=( const CDrawingNode& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        Clear();
        CopyFrom( src );
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CDrawingNode::Clear( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<children.size(); ++i )
        delete children[ i ];
    children.clear();
}

/*-------------------------------------------------------------------------*/

void
CDrawingNode::CopyFrom( const CDrawingNode& src )
{GUCEF_TRACE;

    kind = src.kind;
    id = src.id;
    styleName = src.styleName;
    style = src.style;
    when = src.when;
    hasTransform = src.hasTransform;
    transform = src.transform;
    geometry = src.geometry;
    pathData = src.pathData;
    for ( UInt32 i=0; i<6; ++i )
        rect[ i ] = src.rect[ i ];
    text = src.text;
    clipData = src.clipData;
    for ( size_t i=0; i<src.children.size(); ++i )
        children.push_back( GUCEF_NEW CDrawingNode( *src.children[ i ] ) );
}

/*-------------------------------------------------------------------------*/

void
CDrawingNode::SetPath( const CShapePath& path )
{GUCEF_TRACE;

    geometry = DRAWINGGEOMETRY_PATH;
    pathData = CSvgPathData::Write( path, 6 );
}

/*-------------------------------------------------------------------------*/

CDrawingNode*
CDrawingNode::AddChild( CDrawingNode* child )
{GUCEF_TRACE;

    if ( GUCEF_NULL != child )
        children.push_back( child );
    return child;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingNode::BuildClipPath( const CDrawingParameters& parameters, CShapePath& path ) const
{GUCEF_TRACE;

    path.Clear();
    if ( clipData.HasSubstr( "{" ) < 0 )
        return CSvgPathData::Parse( clipData, path );
    CORE::CString expanded;
    return CDrawingValue::Expand( clipData, parameters, expanded ) && CSvgPathData::Parse( expanded, path );
}

/*-------------------------------------------------------------------------*/

bool
CDrawingNode::BuildPath( const CDrawingParameters& parameters, CShapePath& path ) const
{GUCEF_TRACE;

    path.Clear();
    switch ( geometry )
    {
        case DRAWINGGEOMETRY_PATH:
        {
            if ( pathData.HasSubstr( "{" ) < 0 )
                return CSvgPathData::Parse( pathData, path );
            // path data that depends on parameters: every {expression} becomes its number
            CORE::CString expanded;
            return CDrawingValue::Expand( pathData, parameters, expanded ) && CSvgPathData::Parse( expanded, path );
        }
        case DRAWINGGEOMETRY_RECT:
        {
            const Float64 x = rect[ 0 ].ResolveNumber( parameters, 0.0 ), y = rect[ 1 ].ResolveNumber( parameters, 0.0 );
            const Float64 w = rect[ 2 ].ResolveNumber( parameters, 0.0 ), h = rect[ 3 ].ResolveNumber( parameters, 0.0 );
            const Float64 rx = rect[ 4 ].ResolveNumber( parameters, 0.0 );
            const Float64 ry = rect[ 5 ].IsEmpty() ? rx : rect[ 5 ].ResolveNumber( parameters, rx );
            if ( rx > 0.0 || ry > 0.0 )
                AddRoundedRectangle( path, x, y, w, h, rx, ry );
            else
                AddRectangle( path, x, y, w, h );
            return true;
        }
        case DRAWINGGEOMETRY_TEXT:
            return text.BuildPath( parameters, path );
        case DRAWINGGEOMETRY_ELLIPSE:
            AddEllipse( path, rect[ 0 ].ResolveNumber( parameters, 0.0 ), rect[ 1 ].ResolveNumber( parameters, 0.0 ), rect[ 2 ].ResolveNumber( parameters, 0.0 ), rect[ 3 ].ResolveNumber( parameters, 0.0 ) );
            return true;
        default:
            return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDrawingNode::operator==( const CDrawingNode& other ) const
{GUCEF_TRACE;

    if ( kind != other.kind || id != other.id || styleName != other.styleName || !( style == other.style ) || !( when == other.when ) ||
         hasTransform != other.hasTransform || ( hasTransform && !( transform.a == other.transform.a && transform.b == other.transform.b && transform.c == other.transform.c &&
         transform.d == other.transform.d && transform.e == other.transform.e && transform.f == other.transform.f ) ) ||
         geometry != other.geometry || pathData != other.pathData || !( text == other.text ) || clipData != other.clipData || children.size() != other.children.size() )
        return false;
    for ( UInt32 i=0; i<6; ++i )
    {
        if ( !( rect[ i ] == other.rect[ i ] ) )
            return false;
    }
    for ( size_t i=0; i<children.size(); ++i )
    {
        if ( !( *children[ i ] == *other.children[ i ] ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingNode::Write( CORE::CDataNode& parent ) const
{GUCEF_TRACE;

    CORE::CDataNode* node = parent.AddChild( "node" );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "type", CORE::CVariant( CORE::CString( DRAWINGNODE_GROUP == kind ? "group" : "shape" ) ) );
    DrawingWriteText( *node, "id", id );
    DrawingWriteText( *node, "style", styleName );
    if ( hasTransform )
    {
        const Float64 m[ 6 ] = { transform.a, transform.b, transform.c, transform.d, transform.e, transform.f };
        CORE::CString text;
        for ( UInt32 i=0; i<6; ++i )
            text += ( i > 0 ? " " : "" ) + DrawingNumberText( m[ i ] );
        node->SetAttribute( "transform", CORE::CVariant( text ) );
    }
    switch ( geometry )
    {
        case DRAWINGGEOMETRY_PATH:
            node->SetAttribute( "path", CORE::CVariant( pathData ) );
            break;
        case DRAWINGGEOMETRY_RECT:
            node->SetAttribute( "rect", CORE::CVariant( JoinValues( rect, 4 ) ) );
            if ( !rect[ 4 ].IsEmpty() )
                node->SetAttribute( "radius", CORE::CVariant( rect[ 5 ].IsEmpty() ? rect[ 4 ].ToString() : JoinValues( rect + 4, 2 ) ) );
            break;
        case DRAWINGGEOMETRY_ELLIPSE:
            node->SetAttribute( "ellipse", CORE::CVariant( JoinValues( rect, 4 ) ) );
            break;
        case DRAWINGGEOMETRY_TEXT:
            if ( !text.Write( *node ) )
                return false;
            break;
        default:
            break;
    }
    DrawingWriteText( *node, "clip", clipData );
    if ( !when.IsEmpty() )
    {
        CORE::CDataNode* condition = node->AddChild( "when" );
        if ( GUCEF_NULL == condition || !when.Write( *condition ) )
            return false;
    }
    if ( !style.Write( *node ) )
        return false;
    if ( !children.empty() )
    {
        CORE::CDataNode* list = node->AddChild( "nodes" );
        if ( GUCEF_NULL == list )
            return false;
        for ( size_t i=0; i<children.size(); ++i )
        {
            if ( !children[ i ]->Write( *list ) )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingNode::Read( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CDrawingNode read;
    const CORE::CString type = DrawingReadText( node, "type", "shape" );
    if ( type != "shape" && type != "group" )
        return false;
    read.kind = type == "group" ? DRAWINGNODE_GROUP : DRAWINGNODE_SHAPE;
    read.id = DrawingReadText( node, "id" );
    read.styleName = DrawingReadText( node, "style" );
    read.clipData = DrawingReadText( node, "clip" );
    if ( node.IsAttribute( "transform" ) )
    {
        GUCEF::vector< Float64 > m;
        if ( !DrawingReadNumbers( node, "transform", m ) || 6 != m.size() )
            return false;
        read.hasTransform = true;
        read.transform = SAffine2D( m[ 0 ], m[ 1 ], m[ 2 ], m[ 3 ], m[ 4 ], m[ 5 ] );
    }

    GUCEF::vector< CORE::CString > words;
    if ( node.IsAttribute( "path" ) )
    {
        read.geometry = DRAWINGGEOMETRY_PATH;
        read.pathData = node.GetAttributeValue( "path" ).AsString();
        const bool calculated = read.pathData.HasSubstr( "{" ) >= 0;
        CShapePath check;
        if ( !calculated && !CSvgPathData::Parse( read.pathData, check ) )
            return false;
    }
    else
    if ( node.IsAttribute( "rect" ) )
    {
        read.geometry = DRAWINGGEOMETRY_RECT;
        SplitWords( node.GetAttributeValue( "rect" ).AsString(), words );
        if ( 4 != words.size() )
            return false;
        for ( UInt32 i=0; i<4; ++i )
            read.rect[ i ] = CDrawingValue( words[ i ] );
        words.clear();
        SplitWords( DrawingReadText( node, "radius" ), words );
        if ( words.size() > 2 )
            return false;
        if ( words.size() > 0 )
            read.rect[ 4 ] = CDrawingValue( words[ 0 ] );
        if ( 2 == words.size() )
            read.rect[ 5 ] = CDrawingValue( words[ 1 ] );
    }
    else
    if ( node.IsAttribute( "text" ) )
    {
        read.geometry = DRAWINGGEOMETRY_TEXT;
        if ( !read.text.Read( node ) )
            return false;
    }
    else
    if ( node.IsAttribute( "ellipse" ) )
    {
        read.geometry = DRAWINGGEOMETRY_ELLIPSE;
        SplitWords( node.GetAttributeValue( "ellipse" ).AsString(), words );
        if ( 4 != words.size() )
            return false;
        for ( UInt32 i=0; i<4; ++i )
            read.rect[ i ] = CDrawingValue( words[ i ] );
    }
    if ( read.clipData.Length() > 0 && read.clipData.HasSubstr( "{" ) < 0 )
    {
        CShapePath check;
        if ( !CSvgPathData::Parse( read.clipData, check ) )
            return false;
    }

    const CORE::CDataNode* condition = node.FindChild( "when" );
    if ( GUCEF_NULL != condition && !read.when.Read( *condition ) )
        return false;
    if ( !read.style.Read( node ) )
        return false;
    const CORE::CDataNode* list = node.FindChild( "nodes" );
    for ( const CORE::CDataNode* child = GUCEF_NULL != list ? list->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != child; child = child->GetNext() )
    {
        CDrawingNode* added = GUCEF_NEW CDrawingNode();
        read.children.push_back( added );
        if ( !added->Read( *child ) )
            return false;
    }
    if ( DRAWINGNODE_SHAPE == read.kind && !read.children.empty() )
        return false;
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
