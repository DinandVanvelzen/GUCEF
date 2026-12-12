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

#include "gucefCORE_Logging.h"

#include "gucefVECTORGFX_CDrawing.h"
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
      children()                   ,
      useDrawingPath()             ,
      useResolvedPath()            ,
      useDrawing()                 ,
      useParameters()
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
    useDrawingPath = src.useDrawingPath;
    useResolvedPath = src.useResolvedPath;
    useDrawing = src.useDrawing;
    useParameters = src.useParameters;
    for ( UInt32 i=0; i<8; ++i )
        scatter[ i ] = src.scatter[ i ];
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
    if ( ( clipData.HasSubstr( "{" ) < 0 && clipData.HasSubstr( "$" ) < 0 ) )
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
            if ( ( pathData.HasSubstr( "{" ) < 0 && pathData.HasSubstr( "$" ) < 0 ) )
                return CSvgPathData::Parse( pathData, path );
            // path data that depends on parameters: every {expression} becomes its number and every $name outside of braces the text of the parameter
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
CDrawingNode::ResolveUse( const CDrawingParameters& parentParameters, CDrawingParameters& childParameters, CAffine2D& placement ) const
{GUCEF_TRACE;

    if ( useDrawing.IsNULL() )
        return false;
    const CDrawing& child = *useDrawing;
    const Float64 x = rect[ 0 ].ResolveNumber( parentParameters, 0.0 ), y = rect[ 1 ].ResolveNumber( parentParameters, 0.0 );
    const Float64 w = rect[ 2 ].ResolveNumber( parentParameters, 0.0 ), h = rect[ 3 ].ResolveNumber( parentParameters, 0.0 );
    if ( !( w > 0.0 ) || !( h > 0.0 ) )
        return false;

    // what is given: the size where the drawing takes its size from parameters, then the values of the node
    CDrawingParameters given;
    const bool sizedByParameters = child.GetParameters().Has( "width" ) && child.GetParameters().Has( "height" );
    if ( sizedByParameters )
    {
        given.SetNumber( "width", w );
        given.SetNumber( "height", h );
    }
    for ( size_t i=0; i<useParameters.size(); ++i )
    {
        CORE::CString text;
        if ( useParameters[ i ].GetValue().ResolveText( parentParameters, text ) )
            given.Set( useParameters[ i ].GetName(), text );
    }
    child.ResolveParameters( given, childParameters );

    placement = CAffine2D::Translation( x, y );
    if ( !sizedByParameters && child.GetWidth() > 0.0 && child.GetHeight() > 0.0 )
        placement = placement.Multiply( CAffine2D::Scaling( w / child.GetWidth(), h / child.GetHeight() ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDrawingNode::BuildScatter( const CDrawingParameters& parameters, GUCEF::vector< CDrawingScatterInstance >& instances ) const
{GUCEF_TRACE;

    instances.clear();
    Float64 asked = scatter[ 1 ].ResolveNumber( parameters, 0.0 );
    if ( !( asked >= 1.0 ) )
        return;
    if ( asked > (Float64) GUCEF_VECTORGFX_MAXSCATTERCOUNT )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:DrawingNode: A scatter of " << (UInt32) asked << " instances is made with " << (UInt32) GUCEF_VECTORGFX_MAXSCATTERCOUNT << " instead" );
        asked = (Float64) GUCEF_VECTORGFX_MAXSCATTERCOUNT;
    }
    const UInt32 count = (UInt32) asked;
    const Float64 x = rect[ 0 ].ResolveNumber( parameters, 0.0 ), y = rect[ 1 ].ResolveNumber( parameters, 0.0 );
    const Float64 w = rect[ 2 ].ResolveNumber( parameters, 0.0 ), h = rect[ 3 ].ResolveNumber( parameters, 0.0 );
    const Float64 sizeMin = scatter[ 2 ].ResolveNumber( parameters, 1.0 ), sizeMax = scatter[ 3 ].ResolveNumber( parameters, 1.0 );
    const Float64 alphaMin = scatter[ 4 ].ResolveNumber( parameters, 1.0 ), alphaMax = scatter[ 5 ].ResolveNumber( parameters, 1.0 );
    const Float64 rotationMin = scatter[ 6 ].ResolveNumber( parameters, 0.0 ), rotationMax = scatter[ 7 ].ResolveNumber( parameters, 0.0 );

    // xorshift32, started from the seed mixed by a finaliser (so the seeds 1 and 2 do not start alike) with the first numbers left out
    UInt32 state = (UInt32) (Int64) scatter[ 0 ].ResolveNumber( parameters, 1.0 );
    state ^= state >> 16;
    state *= 0x7feb352du;
    state ^= state >> 15;
    state *= 0x846ca68bu;
    state ^= state >> 16;
    if ( 0 == state )
        state = 1;
    for ( UInt32 warm=0; warm<4; ++warm )
    {
        state ^= state << 13; state ^= state >> 17; state ^= state << 5;
    }
    instances.reserve( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        Float64 r[ 5 ];
        for ( UInt32 k=0; k<5; ++k )
        {
            state ^= state << 13; state ^= state >> 17; state ^= state << 5;
            r[ k ] = (Float64) ( state >> 8 ) / 16777216.0;
        }
        const Float64 alpha = alphaMin + ( alphaMax - alphaMin ) * r[ 3 ];
        instances.push_back( CDrawingScatterInstance( x + r[ 0 ] * w, y + r[ 1 ] * h, sizeMin + ( sizeMax - sizeMin ) * r[ 2 ],
                                                      alpha < 0.0 ? 0.0 : ( alpha > 1.0 ? 1.0 : alpha ),
                                                      ( rotationMin + ( rotationMax - rotationMin ) * r[ 4 ] ) * 3.14159265358979323846 / 180.0 ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDrawingNode::operator==( const CDrawingNode& other ) const
{GUCEF_TRACE;

    if ( kind != other.kind || id != other.id || styleName != other.styleName || !( style == other.style ) || !( when == other.when ) ||
         hasTransform != other.hasTransform || ( hasTransform && !( transform.a == other.transform.a && transform.b == other.transform.b && transform.c == other.transform.c &&
         transform.d == other.transform.d && transform.e == other.transform.e && transform.f == other.transform.f ) ) ||
         geometry != other.geometry || pathData != other.pathData || !( text == other.text ) || clipData != other.clipData || children.size() != other.children.size() ||
         useDrawingPath != other.useDrawingPath || !( useParameters == other.useParameters ) )
        return false;
    for ( UInt32 i=0; i<8; ++i )
    {
        if ( !( scatter[ i ] == other.scatter[ i ] ) )
            return false;
    }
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
    const char* typeName = "shape";
    if ( DRAWINGNODE_GROUP == kind ) typeName = "group";
    else if ( DRAWINGNODE_USE == kind ) typeName = "use";
    else if ( DRAWINGNODE_SCATTER == kind ) typeName = "scatter";
    node->SetAttribute( "type", CORE::CVariant( CORE::CString( typeName ) ) );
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
    if ( DRAWINGNODE_USE == kind || DRAWINGNODE_SCATTER == kind )
    {
        node->SetAttribute( "rect", CORE::CVariant( JoinValues( rect, 4 ) ) );
        if ( DRAWINGNODE_USE == kind )
        {
            DrawingWriteText( *node, "drawing", useDrawingPath );
            if ( !useParameters.empty() )
            {
                CORE::CDataNode* list = node->AddChild( "params" );
                if ( GUCEF_NULL == list )
                    return false;
                for ( size_t i=0; i<useParameters.size(); ++i )
                    list->SetAttribute( useParameters[ i ].GetName(), CORE::CVariant( useParameters[ i ].GetValue().ToString() ) );
            }
        }
        else
        {
            DrawingWriteText( *node, "seed", scatter[ 0 ].ToString() );
            DrawingWriteText( *node, "count", scatter[ 1 ].ToString() );
            DrawingWriteText( *node, "size", JoinValues( scatter + 2, 2 ) );
            DrawingWriteText( *node, "alpha", JoinValues( scatter + 4, 2 ) );
            DrawingWriteText( *node, "rotation", JoinValues( scatter + 6, 2 ) );
        }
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
    if ( type != "shape" && type != "group" && type != "use" && type != "scatter" )
        return false;
    read.kind = DRAWINGNODE_SHAPE;
    if ( type == "group" ) read.kind = DRAWINGNODE_GROUP;
    else if ( type == "use" ) read.kind = DRAWINGNODE_USE;
    else if ( type == "scatter" ) read.kind = DRAWINGNODE_SCATTER;
    read.id = DrawingReadText( node, "id" );
    read.styleName = DrawingReadText( node, "style" );
    read.clipData = DrawingReadText( node, "clip" );
    if ( node.IsAttribute( "transform" ) )
    {
        GUCEF::vector< Float64 > m;
        if ( !DrawingReadNumbers( node, "transform", m ) || 6 != m.size() )
            return false;
        read.hasTransform = true;
        read.transform = CAffine2D( m[ 0 ], m[ 1 ], m[ 2 ], m[ 3 ], m[ 4 ], m[ 5 ] );
    }

    GUCEF::vector< CORE::CString > words;
    if ( DRAWINGNODE_USE == read.kind || DRAWINGNODE_SCATTER == read.kind )
    {
        // the place: four values
        SplitWords( DrawingReadText( node, "rect" ), words );
        if ( 4 != words.size() )
            return false;
        for ( UInt32 i=0; i<4; ++i )
            read.rect[ i ] = CDrawingValue( words[ i ] );
        if ( DRAWINGNODE_USE == read.kind )
        {
            read.useDrawingPath = DrawingReadText( node, "drawing" );
            if ( 0 == read.useDrawingPath.Length() )
                return false;
            const CORE::CDataNode* list = node.FindChild( "params" );
            for ( UInt32 i=0; GUCEF_NULL != list && i<list->GetAttCount(); ++i )
            {
                const CORE::CDataNode::TKeyValuePair* attribute = list->GetAttribute( i );
                if ( GUCEF_NULL == attribute )
                    continue;
                read.useParameters.push_back( CDrawingUseParameter( attribute->first, CDrawingValue( attribute->second.AsString() ) ) );
            }
        }
        else
        {
            read.scatter[ 0 ] = CDrawingValue( DrawingReadText( node, "seed", "1" ) );
            read.scatter[ 1 ] = CDrawingValue( DrawingReadText( node, "count", "0" ) );
            // the ranges: "min max", one number is both
            static const char* const rangeNames[ 3 ] = { "size", "alpha", "rotation" };
            static const char* const rangeDefaults[ 3 ] = { "1", "1", "0" };
            for ( UInt32 r=0; r<3; ++r )
            {
                words.clear();
                SplitWords( DrawingReadText( node, rangeNames[ r ], rangeDefaults[ r ] ), words );
                if ( 0 == words.size() || words.size() > 2 )
                    return false;
                read.scatter[ 2 + r * 2 ] = CDrawingValue( words[ 0 ] );
                read.scatter[ 3 + r * 2 ] = CDrawingValue( words[ words.size() - 1 ] );
            }
        }
        words.clear();
    }
    else
    if ( node.IsAttribute( "path" ) )
    {
        read.geometry = DRAWINGGEOMETRY_PATH;
        read.pathData = node.GetAttributeValue( "path" ).AsString();
        const bool calculated = read.pathData.HasSubstr( "{" ) >= 0 || read.pathData.HasSubstr( "$" ) >= 0;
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
    if ( read.clipData.Length() > 0 && read.clipData.HasSubstr( "{" ) < 0 && read.clipData.HasSubstr( "$" ) < 0 )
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
    if ( ( DRAWINGNODE_SHAPE == read.kind || DRAWINGNODE_USE == read.kind ) && !read.children.empty() )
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
