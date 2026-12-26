/*
 *  gucefVECTORGFX: makes the drawings of the elements of a board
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#include "gucefVECTORGFX_CBoardConnectorRoute.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H
#include "gucefVECTORGFX_CBoardDrawingOptions.h"
#define GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H
#endif /* GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDMEASURE_H
#include "gucefVECTORGFX_CBoardMeasure.h"
#define GUCEF_VECTORGFX_CBOARDMEASURE_H
#endif /* GUCEF_VECTORGFX_CBOARDMEASURE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#include "gucefVECTORGFX_CBoardConnector.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOR_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTORROUTER_H
#include "gucefVECTORGFX_CBoardConnectorRouter.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTORROUTER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTORROUTER_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGNODE_H
#include "gucefVECTORGFX_CDrawingNode.h"
#define GUCEF_VECTORGFX_CDRAWINGNODE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGNODE_H ? */

#ifndef GUCEF_VECTORGFX_CSHAPEPATH_H
#include "gucefVECTORGFX_CShapePath.h"
#define GUCEF_VECTORGFX_CSHAPEPATH_H
#endif /* GUCEF_VECTORGFX_CSHAPEPATH_H ? */

#ifndef GUCEF_VECTORGFX_PATHBUILDERS_H
#include "gucefVECTORGFX_PathBuilders.h"
#define GUCEF_VECTORGFX_PATHBUILDERS_H
#endif /* GUCEF_VECTORGFX_PATHBUILDERS_H ? */

#ifndef GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H
#include "gucefVECTORGFX_STextLayoutResult.h"
#define GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H
#endif /* GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H ? */

#ifndef GUCEF_VECTORGFX_CTEXTLAYOUT_H
#include "gucefVECTORGFX_CTextLayout.h"
#define GUCEF_VECTORGFX_CTEXTLAYOUT_H
#endif /* GUCEF_VECTORGFX_CTEXTLAYOUT_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include <math.h>

#ifndef GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#include "gucefVECTORGFX_CBoardController.h"
#define GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTROLLER_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEHITTESTER_H
#include "gucefVECTORGFX_CSceneHitTester.h"
#define GUCEF_VECTORGFX_CSCENEHITTESTER_H
#endif /* GUCEF_VECTORGFX_CSCENEHITTESTER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDOVERLAYSTATE_H
#include "gucefVECTORGFX_CBoardOverlayState.h"
#define GUCEF_VECTORGFX_CBOARDOVERLAYSTATE_H
#endif /* GUCEF_VECTORGFX_CBOARDOVERLAYSTATE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#include "gucefVECTORGFX_CBoardConnectorEnd.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOREND_H ? */


#include "gucefVECTORGFX_CBoardDrawingBuilder.h"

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

const Float64 CBoardDrawingBuilder::MinLetterSize = 9.0;

/*-------------------------------------------------------------------------*/

namespace {

const Float64 PortRadius = 5.0;
const Float64 ArrowLength = 10.0;
const Float64 ArrowWidth = 5.0;
const Float64 SymbolSize = 20.0;

/*-------------------------------------------------------------------------*/

CDrawingNode*
AddShape( CDrawing& drawing, const CShapePath& path )
{
    CDrawingNode* node = GUCEF_NEW CDrawingNode();
    node->SetPath( path );
    return drawing.AddNode( node );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

void
SetFill( CDrawingNode& node, const SRgba8& colour )
{
    node.style.base.fill.SetSolid( CDrawingValue::FromColour( colour ) );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

void
SetStroke( CDrawingNode& node, const SRgba8& colour, Float64 width, bool dashed )
{
    node.style.base.stroke.SetSolid( CDrawingValue::FromColour( colour ) );
    node.style.base.strokeWidth = CDrawingValue::FromNumber( width );
    node.style.base.join = JOIN_ROUND;
    if ( dashed )
    {
        node.style.base.hasDashes = true;
        node.style.base.dashes.push_back( CDrawingValue::FromNumber( 6.0 ) );
        node.style.base.dashes.push_back( CDrawingValue::FromNumber( 4.0 ) );
    }
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** The text with its left top corner at the place; gives the height it takes. 'centredIn' is a width to centre it in, 0 for none */
Float64
AddText( CDrawing& drawing, const CBoardContext& context, const CORE::CString& text, Float64 size, Float64 x, Float64 y, Float64 width, Float64 centredIn, const SRgba8& colour )
{
    STextLayoutResult layout;
    if ( !CBoardMeasure::LayoutText( context, text, size, width, layout ) || layout.outline.IsEmpty() )
        return layout.height;
    CAffine2D place = CAffine2D::Translation( x + ( centredIn > layout.width ? ( centredIn - layout.width ) * 0.5 : 0.0 ), y );
    layout.outline.Transform( place );
    SetFill( *AddShape( drawing, layout.outline ), colour );
    return layout.height;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** As many letters of the text as fit the width */
CORE::CString
CutText( const CBoardContext& context, const CORE::CString& text, Float64 size, Float64 width )
{
    if ( context.GetFont().IsNULL() || CTextLayout::MeasureWidth( *context.GetFont(), text, size, 0.0 ) <= width )
        return text;
    UInt32 low = 0;
    UInt32 high = text.Length();
    while ( low + 1 < high )
    {
        const UInt32 middle = ( low + high ) / 2;
        if ( CTextLayout::MeasureWidth( *context.GetFont(), text.SubstrToIndex( middle, true ) + "..", size, 0.0 ) <= width )
            low = middle;
        else
            high = middle;
    }
    return low > 0 ? text.SubstrToIndex( low, true ) + ".." : CORE::CString();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

void
AddPort( CDrawing& drawing, const CBoardContext& context, const CSceneDocument& document, const CBoardMeasuredPart& part, const CBoardDrawingOptions& options, const SRgba8& line )
{
    CBoardPort port;
    CORE::CString shape( "circle" );
    SRgba8 colour = options.GetColour( "port" );
    if ( context.FindPort( document, part.GetElementId(), part.GetPortId(), port ) )
    {
        const CBoardPortType* type = context.GetPortTypes().Find( port.GetTypeId() );
        if ( GUCEF_NULL != type )
        {
            shape = type->GetShape();
            if ( !type->GetColour().IsNULLOrEmpty() )
                colour = options.GetColour( type->GetColour() );
        }
    }
    CShapePath path;
    const Float64 x = part.GetRect().GetX();
    const Float64 y = part.GetRect().GetY();
    if ( shape == "square" )
        AddRectangle( path, x - PortRadius, y - PortRadius, PortRadius * 2.0, PortRadius * 2.0 );
    else
    if ( shape == "diamond" )
        AddRegularPolygon( path, x, y, PortRadius * 1.2, 4 );
    else
    if ( shape == "triangle" )
        AddRegularPolygon( path, x, y, PortRadius * 1.3, 3 );
    else
        AddCircle( path, x, y, PortRadius );
    CDrawingNode* node = AddShape( drawing, path );
    SetFill( *node, colour );
    SetStroke( *node, line, 1.0, false );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CORE::CString
GetText( const CSceneElement& element, const CORE::CString& property )
{
    const CSceneValue* value = element.FindProperty( property );
    return GUCEF_NULL != value ? value->GetText() : CORE::CString();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** The outline of the element, for one of the built in types or a node */
void
AddOutline( const CBoardElementType& type, Float64 width, Float64 height, CShapePath& path )
{
    if ( type.GetId() == CBoardElementType::ShapeEllipse )
    {
        AddEllipse( path, width * 0.5, height * 0.5, width * 0.5, height * 0.5 );
    }
    else
    if ( type.GetId() == CBoardElementType::ShapeDiamond )
    {
        const Float64 points[ 8 ] = { width * 0.5, 0.0, width, height * 0.5, width * 0.5, height, 0.0, height * 0.5 };
        AddPolygon( path, points, 4 );
    }
    else
    if ( type.GetId() == CBoardElementType::ShapeRectangle || type.GetId() == CBoardElementType::Note || type.GetId() == CBoardElementType::Frame )
    {
        AddRectangle( path, 0.0, 0.0, width, height );
    }
    else
    {
        const Float64 radius = type.GetId() == CBoardElementType::ShapeRounded ? 12.0 : 6.0;
        AddRoundedRectangle( path, 0.0, 0.0, width, height, radius, radius );
    }
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
CBoardDrawingBuilder::IsSimplifiedAt( const CBoardContext& context, UInt64 elementId, Float64 zoom )
{GUCEF_TRACE;

    const CSceneElement* element = GUCEF_NULL != context.GetDocument() ? context.GetDocument()->FindElement( elementId ) : GUCEF_NULL;
    if ( GUCEF_NULL == element )
        return false;
    const CBoardElementType* type = context.FindType( *element );
    return ( GUCEF_NULL != type ? type->GetSizeRule().GetTitleSize() : CBoardSizeRule().GetTitleSize() ) * zoom < MinLetterSize;
}

/*-------------------------------------------------------------------------*/

TDrawingNoLockPtr
CBoardDrawingBuilder::BuildElement( const CBoardContext& context, const CBoardMeasure& measure, UInt64 elementId, const CBoardDrawingOptions& options )
{GUCEF_TRACE;

    const CSceneElement* element = GUCEF_NULL != context.GetDocument() ? context.GetDocument()->FindElement( elementId ) : GUCEF_NULL;
    CBoardMeasuredElement measured;
    if ( GUCEF_NULL == element || element->GetTypeId() == CBoardElementType::Group || context.IsAttachment( *element ) || !measure.Measure( context, elementId, measured ) )
        return TDrawingNoLockPtr();
    const CBoardElementType type = context.GetType( *element );
    const CBoardSizeRule& rule = type.GetSizeRule();
    const bool isFrame = type.GetId() == CBoardElementType::Frame;
    const bool isNote = type.GetId() == CBoardElementType::Note;
    const bool isText = type.GetId() == CBoardElementType::Text;
    const bool isShape = !type.IsNode() && !isFrame && !isNote;

    TDrawingNoLockPtr drawing( GUCEF_NEW CDrawing() );
    drawing->SetSize( measured.GetWidth(), measured.GetHeight() );

    const char* prefix = isFrame ? "frame" : ( isNote ? "note" : ( isShape ? "shape" : "node" ) );
    const CORE::CString fillName = GetText( *element, CSceneProperties::Fill );
    const CORE::CString lineName = GetText( *element, CSceneProperties::Stroke );
    const CORE::CString outline = GetText( *element, CSceneProperties::Outline );
    const SRgba8 fill = options.GetColour( fillName.IsNULLOrEmpty() ? CORE::CString( prefix ) : fillName );
    const SRgba8 line = options.GetColour( lineName.IsNULLOrEmpty() ? CORE::CString( prefix ) + "Line" : lineName );
    const SRgba8 titleColour = options.GetColour( isFrame ? "frameText" : ( isNote ? "noteText" : ( isShape ? "shapeText" : "title" ) ) );

    GUCEF::map< CORE::CString, TDrawingNoLockPtr >::const_iterator own = context.GetDrawings().find( type.GetDrawing() );
    if ( !type.GetDrawing().IsNULLOrEmpty() && own != context.GetDrawings().end() && !(*own).second.IsNULL() )
    {
        CDrawingNode* use = GUCEF_NEW CDrawingNode();
        use->kind = DRAWINGNODE_USE;
        use->useDrawing = (*own).second;
        use->rect[ 0 ] = CDrawingValue::FromNumber( 0.0 );
        use->rect[ 1 ] = CDrawingValue::FromNumber( 0.0 );
        use->rect[ 2 ] = CDrawingValue::FromNumber( measured.GetWidth() );
        use->rect[ 3 ] = CDrawingValue::FromNumber( measured.GetHeight() );
        use->useParameters.push_back( CDrawingUseParameter( "title", CDrawingValue( CBoardMeasure::GetTitle( context, *element ) ) ) );
        use->useParameters.push_back( CDrawingUseParameter( "fill", CDrawingValue::FromColour( fill ) ) );
        drawing->AddNode( use );
    }
    else
    if ( !isText || !fillName.IsNULLOrEmpty() )
    {
        CShapePath path;
        AddOutline( type, measured.GetWidth(), measured.GetHeight(), path );
        CDrawingNode* plate = AddShape( *drawing, path );
        SetFill( *plate, fill );
        SetStroke( *plate, line, outline == "thick" ? 3.0 : 1.5, outline == "dashed" );
        if ( !type.IsNode() )
            plate = GUCEF_NULL;
        if ( GUCEF_NULL != plate && !type.GetColour().IsNULLOrEmpty() )
        {
            CShapePath bar;
            AddRoundedRectangle( bar, 0.0, 0.0, 4.0, measured.GetHeight(), 2.0, 2.0 );
            SetFill( *AddShape( *drawing, bar ), options.GetColour( type.GetColour() ) );
        }
    }

    const CORE::CString title = CBoardMeasure::GetTitle( context, *element );
    if ( options.IsSimplified() )
    {
        // the title alone, as large as it has to be, or as the element allows
        Float64 size = options.GetZoom() > 0.0 ? ( MinLetterSize + 2.0 ) / options.GetZoom() : rule.GetTitleSize();
        const Float64 room = ( isFrame ? measured.GetWidth() : measured.GetWidth() - 8.0 );
        if ( size * 1.3 <= measured.GetHeight() && size * 2.0 <= room )
            AddText( *drawing, context, CutText( context, title, size, room ), size, 4.0, isFrame ? 0.0 : ( measured.GetHeight() - size * 1.2 ) * 0.5, 0.0, 0.0, titleColour );
        return drawing;
    }

    if ( isFrame )
    {
        AddText( *drawing, context, CutText( context, title, rule.GetTitleSize(), measured.GetWidth() - 2.0 * rule.GetPadding() ), rule.GetTitleSize(), rule.GetPadding(), rule.GetPadding() * 0.5, 0.0, 0.0, titleColour );
        return drawing;
    }
    if ( isNote || ( isShape && !isText ) )
    {
        STextLayoutResult layout;
        const Float64 room = measured.GetTitleRect().GetWidth();
        CBoardMeasure::LayoutText( context, title, rule.GetTitleSize(), room, layout );
        const Float64 y = isNote ? measured.GetTitleRect().GetY() : measured.GetTitleRect().GetY() + ( measured.GetTitleRect().GetHeight() - layout.height ) * 0.5;
        AddText( *drawing, context, title, rule.GetTitleSize(), measured.GetTitleRect().GetX(), y, room, isNote ? 0.0 : room, titleColour );
    }
    else
    {
        if ( !type.GetIcon().IsNULLOrEmpty() )
            AddText( *drawing, context, type.GetIcon(), rule.GetTitleSize(), measured.GetTitleRect().GetX() - CBoardMeasure::GetIconWidth( type ), measured.GetTitleRect().GetY(), 0.0, 0.0, titleColour );
        AddText( *drawing, context, title, rule.GetTitleSize(), measured.GetTitleRect().GetX(), measured.GetTitleRect().GetY(), measured.GetTitleRect().GetWidth(), 0.0, titleColour );
        CORE::CString::StringVector lines;
        CBoardMeasure::GetTextLines( context, *element, lines );
        Float64 y = measured.GetTextRect().GetY();
        for ( size_t i=0; i<lines.size(); ++i )
            y += AddText( *drawing, context, lines[ i ], rule.GetTextSize(), measured.GetTextRect().GetX(), y, measured.GetTextRect().GetWidth(), 0.0, options.GetColour( "text" ) );
    }

    for ( size_t i=0; i<measured.GetAttachments().size(); ++i )
    {
        const CSceneRect& rect = measured.GetAttachments()[ i ].GetRect();
        const CSceneElement& row = *context.GetDocument()->FindElement( measured.GetAttachments()[ i ].GetElementId() );
        const CBoardElementType rowType = context.GetType( row );
        CShapePath path;
        AddRoundedRectangle( path, rect.GetX(), rect.GetY() + 1.0, rect.GetWidth(), rect.GetHeight() - 2.0, 3.0, 3.0 );
        const CORE::CString rowFill = GetText( row, CSceneProperties::Fill );
        CDrawingNode* plate = AddShape( *drawing, path );
        SetFill( *plate, options.GetColour( rowFill.IsNULLOrEmpty() ? CORE::CString( "row" ) : rowFill ) );
        const CORE::CString rowOutline = GetText( row, CSceneProperties::Outline );
        if ( !rowOutline.IsNULLOrEmpty() )
            SetStroke( *plate, line, rowOutline == "thick" ? 2.0 : 1.0, rowOutline == "dashed" );
        const Float64 size = rowType.GetSizeRule().GetTextSize();
        const Float64 iconWidth = CBoardMeasure::GetIconWidth( rowType );
        const Float64 textY = rect.GetY() + ( rect.GetHeight() - size * 1.2 ) * 0.5;
        const Float64 textX = rect.GetX() + rule.GetPadding() * 0.5;
        const SRgba8 letters = options.GetColour( "rowText" );
        if ( iconWidth > 0.0 )
            AddText( *drawing, context, rowType.GetIcon(), size, textX, textY, 0.0, 0.0, letters );
        AddText( *drawing, context, CutText( context, CBoardMeasure::GetRowText( context, row ), size, rect.GetWidth() - rule.GetPadding() - iconWidth ), size, textX + iconWidth, textY, 0.0, 0.0, letters );
    }
    for ( size_t i=0; i<measured.GetPorts().size(); ++i )
        AddPort( *drawing, context, *context.GetDocument(), measured.GetPorts()[ i ], options, line );
    return drawing;
}

/*-------------------------------------------------------------------------*/

TDrawingNoLockPtr
CBoardDrawingBuilder::BuildConnector( const CBoardContext& context, UInt64 connectorId, const CBoardConnectorRoute& route, const CBoardDrawingOptions& options )
{GUCEF_TRACE;

    CShapePath path;
    if ( !CBoardConnectorRouter::MakePath( route, path ) )
        return TDrawingNoLockPtr();
    const CSceneElement* element = GUCEF_NULL != context.GetDocument() ? context.GetDocument()->FindElement( connectorId ) : GUCEF_NULL;
    const CORE::CString lineName = GUCEF_NULL != element ? GetText( *element, CSceneProperties::Stroke ) : CORE::CString();
    const bool dashed = GUCEF_NULL != element && GetText( *element, CSceneProperties::Outline ) == "dashed";
    SRgba8 colour = options.GetColour( lineName.IsNULLOrEmpty() ? CORE::CString( "connector" ) : lineName );
    if ( options.IsHighlighted() )
        colour = options.GetColour( "highlight" );
    if ( options.IsSelected() )
        colour = options.GetColour( "accent" );

    TDrawingNoLockPtr drawing( GUCEF_NEW CDrawing() );
    drawing->SetSize( route.GetBounds().GetWidth(), route.GetBounds().GetHeight() );
    const CAffine2D place = CAffine2D::Translation( -route.GetBounds().GetX(), -route.GetBounds().GetY() );
    path.Transform( place );
    // on a small scale the line keeps the width of a pixel
    Float64 width = options.IsSelected() || options.IsHighlighted() ? 2.5 : 1.5;
    if ( options.GetZoom() > 0.0 && width * options.GetZoom() < 1.0 )
        width = 1.0 / options.GetZoom();
    SetStroke( *AddShape( *drawing, path ), colour, width, dashed );

    GUCEF::vector< CVector2D > points;
    CBoardConnectorRouter::Flatten( route, points );
    const CVector2D& tip = points.back();
    size_t before = points.size() - 1;
    while ( before > 0 && points[ before ].x == tip.x && points[ before ].y == tip.y )
        --before;
    Float64 x = tip.x - points[ before ].x;
    Float64 y = tip.y - points[ before ].y;
    const Float64 length = sqrt( x * x + y * y );
    if ( length > 0.0 )
    {
        x /= length;
        y /= length;
        const Float64 corners[ 6 ] =
        {
            tip.x, tip.y,
            tip.x - x * ArrowLength - y * ArrowWidth, tip.y - y * ArrowLength + x * ArrowWidth,
            tip.x - x * ArrowLength + y * ArrowWidth, tip.y - y * ArrowLength - x * ArrowWidth
        };
        CShapePath head;
        AddPolygon( head, corners, 3 );
        head.Transform( place );
        SetFill( *AddShape( *drawing, head ), colour );
    }
    return drawing;
}

/*-------------------------------------------------------------------------*/

TDrawingNoLockPtr
CBoardDrawingBuilder::BuildConnectorLabel( const CBoardContext& context, UInt64 connectorId, const CBoardDrawingOptions& options )
{GUCEF_TRACE;

    const CSceneElement* element = GUCEF_NULL != context.GetDocument() ? context.GetDocument()->FindElement( connectorId ) : GUCEF_NULL;
    CBoardConnector connector;
    if ( GUCEF_NULL == element || !CBoardConnector::FromElement( *element, connector ) || connector.GetLabel().IsNULLOrEmpty() )
        return TDrawingNoLockPtr();
    const Float64 size = CBoardSizeRule().GetTextSize();
    STextLayoutResult layout;
    CBoardMeasure::LayoutText( context, connector.GetLabel(), size, 200.0, layout );
    TDrawingNoLockPtr drawing( GUCEF_NEW CDrawing() );
    drawing->SetSize( ceil( layout.width + 8.0 ), ceil( layout.height + 4.0 ) );
    CShapePath path;
    AddRoundedRectangle( path, 0.0, 0.0, drawing->GetWidth(), drawing->GetHeight(), 3.0, 3.0 );
    SetFill( *AddShape( *drawing, path ), options.GetColour( "board" ) );
    AddText( *drawing, context, connector.GetLabel(), size, 4.0, 2.0, 200.0, 0.0, options.GetColour( "connectorText" ) );
    return drawing;
}

/*-------------------------------------------------------------------------*/

TDrawingNoLockPtr
CBoardDrawingBuilder::BuildSymbol( const CBoardContext& context, const CORE::CString& text, const SRgba8& plate, const SRgba8& letters )
{GUCEF_TRACE;

    const Float64 size = SymbolSize * 0.62;
    Float64 textWidth = 0.0;
    Float64 capHeight = size * 0.7;
    Float64 baseline = size * 0.8;
    if ( !context.GetFont().IsNULL() )
    {
        textWidth = CTextLayout::MeasureWidth( *context.GetFont(), text, size, 0.0 );
        const CGlyphFontMetrics metrics = context.GetFont()->GetMetrics();
        capHeight = metrics.GetCapHeight() * size;
        baseline = metrics.GetAscent() * size;
    }
    const Float64 width = textWidth + 8.0 > SymbolSize ? ceil( textWidth + 8.0 ) : SymbolSize;
    TDrawingNoLockPtr drawing( GUCEF_NEW CDrawing() );
    drawing->SetSize( width, SymbolSize );
    CShapePath path;
    AddRoundedRectangle( path, 0.0, 0.0, width, SymbolSize, SymbolSize * 0.5, SymbolSize * 0.5 );
    SetFill( *AddShape( *drawing, path ), plate );
    AddText( *drawing, context, text, size, ( width - textWidth ) * 0.5, ( SymbolSize + capHeight ) * 0.5 - baseline, 0.0, 0.0, letters );
    return drawing;
}

/*-------------------------------------------------------------------------*/

TDrawingNoLockPtr
CBoardDrawingBuilder::BuildOrderLabel( const CBoardContext& context, UInt32 number, const CBoardDrawingOptions& options )
{GUCEF_TRACE;

    if ( 0 == number )
        return TDrawingNoLockPtr();
    return BuildSymbol( context, CORE::ToString( number ), options.GetColour( options.IsSelected() ? "accent" : "port" ), options.GetColour( "orderText" ) );
}

/*-------------------------------------------------------------------------*/

CBoardDrawingBuilder::CSymbol::CSymbol( void )
    : m_text()
    , m_plate()
    , m_letters()
    , m_rect()
    , m_outline()
    , m_hasOutline( false )
    , m_activity( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

namespace {

Float64
GetSymbolWidth( const CBoardContext& context, const CORE::CString& text )
{
    const Float64 width = context.GetFont().IsNULL() ? 0.0 : CTextLayout::MeasureWidth( *context.GetFont(), text, SymbolSize * 0.62, 0.0 );
    return width + 8.0 > SymbolSize ? ceil( width + 8.0 ) : SymbolSize;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** The text in the rectangle of a symbol, which grows to the left or the right when the text needs more */
void
AddSymbol( const CBoardContext& context, const CORE::CString& text, const SRgba8& plate, const SRgba8& letters, const CSceneRect& rect, Float64 scale, bool toTheRight, CBoardDrawingBuilder::TSymbolVector& symbols )
{
    CBoardDrawingBuilder::CSymbol symbol;
    symbol.SetText( text );
    symbol.SetPlate( plate );
    symbol.SetLetters( letters );
    const Float64 width = GetSymbolWidth( context, text ) * scale * rect.GetHeight() / SymbolSize;
    const Float64 height = rect.GetHeight() * scale;
    const Float64 left = rect.GetX() + rect.GetWidth() * ( 1.0 - scale ) * 0.5;
    const Float64 right = left + rect.GetWidth() * scale;
    symbol.SetRect( CSceneRect::Make( toTheRight ? left : right - width, rect.GetY() + ( rect.GetHeight() - height ) * 0.5, width, height ) );
    symbols.push_back( symbol );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** Letters that can be read on the plate */
SRgba8
GetLetters( const SRgba8& plate, const CBoardDrawingOptions& options )
{
    const Float64 brightness = 0.299 * plate.r + 0.587 * plate.g + 0.114 * plate.b;
    return options.GetColour( brightness > 118.0 ? "orderText" : "title" );
}

/*-------------------------------------------------------------------------*/

void
AddState( const CBoardController& controller, UInt64 elementId, const CSceneRect& bounds, const CORE::CString& foldedStateId, const CBoardDrawingOptions& options, Float64 scale, UInt64 timeInMs, bool isConnector, bool isRow, CBoardDrawingBuilder::TSymbolVector& symbols )
{
    const CBoardContext& context = controller.GetContext();
    const CBoardElementState* state = controller.GetOverlay().FindState( elementId );
    const CBoardStateType* type = context.GetStateTypes().Find( foldedStateId.IsNULLOrEmpty() ? ( GUCEF_NULL != state ? state->GetStateId() : CORE::CString() ) : foldedStateId );
    CORE::CString text;
    if ( GUCEF_NULL != type )
        text = scale < 1.0 && !type->GetSymbol().IsNULLOrEmpty() ? type->GetSymbol() : ( type->GetSymbol().IsNULLOrEmpty() ? type->GetName() : type->GetSymbol() + " " + type->GetName() );
    if ( GUCEF_NULL != state && scale >= 1.0 )
    {
        if ( isConnector && state->IsActiveConnection() && text.IsNULLOrEmpty() )
            text = state->IsReversed() ? "active, back" : "active";
        if ( !state->GetText().IsNULLOrEmpty() )
            text += ( text.IsNULLOrEmpty() ? CORE::CString() : CORE::CString( ": " ) ) + state->GetText();
        if ( state->GetProgress() >= 0.0f )
            text += " " + CORE::ToString( (UInt32) ( ( state->GetProgress() > 1.0f ? 1.0f : state->GetProgress() ) * 100.0f + 0.5f ) ) + "%";
    }
    if ( text.IsNULLOrEmpty() )
        return;
    const SRgba8 plate = options.GetColour( GUCEF_NULL != type && !type->GetColour().IsNULLOrEmpty() ? type->GetColour() : CORE::CString( "state" ) );
    const Float64 y = isConnector ? bounds.GetY() + bounds.GetHeight() * 0.5 + SymbolSize * 0.5 : bounds.GetY() + bounds.GetHeight();
    const Float64 x = isConnector ? bounds.GetX() + bounds.GetWidth() * 0.5 - SymbolSize : bounds.GetX() + SymbolSize * 0.5;
    if ( isRow )
    {
        // at the end of the row, which starts with its own text, beside the badge of a problem
        const CSceneRect place = CSceneRect::Make( bounds.GetX() + bounds.GetWidth() - SymbolSize * 1.6, bounds.GetY() + ( bounds.GetHeight() - SymbolSize ) * 0.5, SymbolSize, SymbolSize );
        AddSymbol( context, text, plate, GetLetters( plate, options ), place, scale, false, symbols );
    }
    else
        AddSymbol( context, text, plate, GetLetters( plate, options ), CSceneRect::Make( x - SymbolSize * 0.5, y - SymbolSize * 0.5, SymbolSize, SymbolSize ), scale, true, symbols );
    symbols.back().SetOutline( bounds );
    symbols.back().SetHasOutline( !isConnector );
    symbols.back().SetActivity( GUCEF_NULL != state ? CBoardOverlayState::GetActivity( *state, timeInMs ) : 0.0f );
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

void
CBoardDrawingBuilder::GetSymbols( const CBoardController& controller, const GUCEF::vector< UInt64 >& ids, const CBoardDrawingOptions& options, UInt64 timeInMs, TSymbolVector& symbols )
{GUCEF_TRACE;

    symbols.clear();
    const CBoardContext& context = controller.GetContext();
    const CSceneViewport& viewport = controller.GetView().GetViewport();
    const Float64 zoom = viewport.GetZoom();
    const SRgba8 letters = options.GetColour( "orderText" );
    const char* const severityColours[] = { "problemNote", "problemWarning", "problemError" };
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const CSceneElement& element = *context.GetDocument()->FindElement( ids[ i ] );
        const bool isConnector = CBoardContext::IsConnector( element );
        CSceneRect bounds;
        CBoardMeasuredElement measured;
        if ( isConnector )
        {
            const CBoardConnectorRoute* route = controller.GetRoutes().FindRoute( ids[ i ] );
            if ( GUCEF_NULL == route )
                continue;
            bounds = CSceneRect::Make( route->GetLabelPosition().x, route->GetLabelPosition().y, 0.0, 0.0 );
        }
        else
        if ( !controller.GetMeasure().GetBounds( context, ids[ i ], bounds ) || !controller.GetMeasure().Measure( context, ids[ i ], measured ) )
        {
            continue;
        }
        Float64 viewX = 0.0;
        Float64 viewY = 0.0;
        viewport.ToView( bounds.GetX(), bounds.GetY(), viewX, viewY );
        const CSceneRect onScreen = CSceneRect::Make( viewX, viewY, bounds.GetWidth() * zoom, bounds.GetHeight() * zoom );
        // small nodes get small symbols, so that they do not cover each other
        Float64 scale = isConnector ? zoom * 1.6 : onScreen.GetWidth() / 80.0;
        scale = scale > 1.0 ? 1.0 : ( scale < 0.4 ? 0.4 : scale );
        CSceneRect rect;

        UInt32 foldedCount = 0;
        bool foldedProblem = false;
        EBoardProblemSeverity foldedSeverity = BOARDPROBLEMSEVERITY_NOTE;
        CORE::CString foldedState;
        const bool isFolded = !isConnector && controller.GetFoldSummary( ids[ i ], foldedCount, foldedProblem, foldedSeverity, foldedState );
        for ( size_t row=0; row<=measured.GetAttachments().size(); ++row )
        {
            const UInt64 id = 0 == row ? ids[ i ] : measured.GetAttachments()[ row-1 ].GetElementId();
            CSceneRect own( onScreen );
            if ( row > 0 )
            {
                const CSceneRect& part = measured.GetAttachments()[ row-1 ].GetRect();
                own = CSceneRect::Make( onScreen.GetX() + part.GetX() * zoom, onScreen.GetY() + part.GetY() * zoom, part.GetWidth() * zoom, part.GetHeight() * zoom );
            }
            AddState( controller, id, own, 0 == row ? foldedState : CORE::CString(), options, scale, timeInMs, isConnector, row > 0, symbols );
            TBoardMarkVector marks;
            controller.GetMarks( id, marks );
            for ( size_t mark=0; mark<marks.size(); ++mark )
            {
                CORE::CString text( "*" );
                CORE::CString colour( "accent" );
                for ( size_t n=0; n<context.GetMarkTypes().size(); ++n )
                {
                    if ( context.GetMarkTypes()[ n ].GetId() != marks[ mark ].GetTypeId() )
                        continue;
                    text = context.GetMarkTypes()[ n ].GetSymbol().IsNULLOrEmpty() ? context.GetMarkTypes()[ n ].GetName() : context.GetMarkTypes()[ n ].GetSymbol();
                    colour = context.GetMarkTypes()[ n ].GetColour().IsNULLOrEmpty() ? colour : context.GetMarkTypes()[ n ].GetColour();
                }
                if ( CSceneHitTester::GetSymbolRect( controller, id, BOARDPLACEKIND_MARK, (UInt32) mark, rect ) )
                    AddSymbol( context, text, options.GetColour( colour ), GetLetters( options.GetColour( colour ), options ), rect, scale, true, symbols );
            }
            EBoardProblemSeverity severity = BOARDPROBLEMSEVERITY_NOTE;
            bool hasProblem = controller.GetProblemSeverity( id, severity );
            if ( 0 == row && foldedProblem )
            {
                severity = hasProblem && severity > foldedSeverity ? severity : foldedSeverity;
                hasProblem = true;
            }
            if ( hasProblem && CSceneHitTester::GetSymbolRect( controller, id, BOARDPLACEKIND_BADGE, 0, rect ) )
                AddSymbol( context, BOARDPROBLEMSEVERITY_NOTE == severity ? "i" : ( BOARDPROBLEMSEVERITY_ERROR == severity ? "!!" : "!" ), options.GetColour( severityColours[ severity ] ), options.GetColour( "problemText" ), rect, scale, true, symbols );
        }
        if ( isConnector )
        {
            const UInt32 number = controller.GetOrderNumber( ids[ i ] );
            if ( number > 0 && CSceneHitTester::GetOrderLabelRect( controller, ids[ i ], rect ) )
                AddSymbol( context, CORE::ToString( number ), options.GetColour( controller.GetView().GetSelection().Contains( ids[ i ] ) ? "accent" : "port" ), letters, rect, 1.0, true, symbols );
        }
        else
        if ( ( isFolded || ( zoom >= 0.5 && controller.CanFold( ids[ i ] ) ) ) && CSceneHitTester::GetSymbolRect( controller, ids[ i ], BOARDPLACEKIND_FOLD_MARK, 0, rect ) )
        {
            AddSymbol( context, isFolded ? "+" + CORE::ToString( foldedCount ) : CORE::CString( "-" ), options.GetColour( isFolded ? "accent" : "nodeLine" ), options.GetColour( isFolded ? "orderText" : "title" ), rect, isFolded && scale < 0.7 ? 0.7 : scale, true, symbols );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CBoardDrawingBuilder::GetOrderArrows( const CBoardController& controller, const GUCEF::vector< UInt64 >& ids, GUCEF::vector< CBoardConnectorRoute >& arrows )
{GUCEF_TRACE;

    arrows.clear();
    if ( !controller.GetShowOrderArrows() )
        return;
    // by output and number
    typedef GUCEF::map< std::pair< std::pair< UInt64, CORE::CString >, UInt32 >, UInt64 > TTargetMap;
    TTargetMap targets;
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const UInt32 number = controller.GetOrderNumber( ids[ i ] );
        CBoardConnector connector;
        if ( number > 0 && CBoardConnector::FromElement( *controller.GetContext().GetDocument()->FindElement( ids[ i ] ), connector ) )
            targets[ std::make_pair( std::make_pair( connector.GetSource().GetElementId(), connector.GetSource().GetPortId() ), number ) ] = connector.GetTarget().GetElementId();
    }
    for ( TTargetMap::const_iterator i = targets.begin(); i != targets.end(); ++i )
    {
        TTargetMap::const_iterator next = targets.find( std::make_pair( (*i).first.first, (*i).first.second + 1 ) );
        if ( next == targets.end() )
            continue;
        CBoardConnector connector;
        connector.SetRouteStyle( BOARDROUTESTYLE_STRAIGHT );
        connector.SetSource( CBoardConnectorEnd::AtPort( (*i).second, CORE::CString() ) );
        connector.SetTarget( CBoardConnectorEnd::AtPort( (*next).second, CORE::CString() ) );
        CBoardConnectorRoute arrow;
        if ( CBoardRouteCache::MakeRoute( controller.GetContext(), controller.GetMeasure(), connector, arrow ) )
            arrows.push_back( arrow );
    }
}

/*-------------------------------------------------------------------------*/

TDrawingNoLockPtr
CBoardDrawingBuilder::BuildOrderArrow( const CBoardConnectorRoute& arrow, const CBoardDrawingOptions& options )
{GUCEF_TRACE;

    CBoardContext none;
    TDrawingNoLockPtr drawing = BuildConnector( none, 0, arrow, options );
    if ( drawing.IsNULL() || drawing->GetNodes().empty() )
        return drawing;
    CDrawingNode& line = *drawing->GetNodes()[ 0 ];
    SetStroke( line, options.GetColour( "highlight" ), options.GetZoom() > 0.0 && options.GetZoom() < 1.0 ? 1.0 / options.GetZoom() : 1.0, true );
    return drawing;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
