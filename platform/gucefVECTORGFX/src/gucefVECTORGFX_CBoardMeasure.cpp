/*
 *  gucefVECTORGFX: measures the elements of a board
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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#include "gucefVECTORGFX_CBoardConnectorEnd.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOREND_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENERECT_H
#include "gucefVECTORGFX_CSceneRect.h"
#define GUCEF_VECTORGFX_CSCENERECT_H
#endif /* GUCEF_VECTORGFX_CSCENERECT_H ? */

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

#ifndef GUCEF_VECTORGFX_CTEXTLAYOUT_H
#include "gucefVECTORGFX_CTextLayout.h"
#define GUCEF_VECTORGFX_CTEXTLAYOUT_H
#endif /* GUCEF_VECTORGFX_CTEXTLAYOUT_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#include "gucefVECTORGFX_CGlyphOutlineFont.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H ? */

#include <math.h>


#include "gucefVECTORGFX_CBoardMeasure.h"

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

namespace {

const Float64 PortDistance = 18.0;
const Float64 LineHeight = 1.25;
const Float64 AssumedLetterWidth = 0.6;

/*-------------------------------------------------------------------------*/

Float64
Larger( Float64 a, Float64 b )
{
    return a > b ? a : b;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** The zones of a type from top to bottom, then those that only the attachments name */
void
GetRowOrder( const CSceneDocument& document, const CBoardContext& context, const CBoardElementType& type, UInt64 nodeId,
             GUCEF::vector< UInt64 >& above, GUCEF::vector< UInt64 >& below )
{
    GUCEF::vector< UInt64 > children;
    document.GetChildren( nodeId, children );
    if ( children.empty() )
        return;
    GUCEF::vector< UInt64 > unknown;
    for ( size_t zone=0; zone<=type.GetZones().size(); ++zone )
    {
        for ( size_t i=0; i<children.size(); ++i )
        {
            const CSceneElement& child = *document.FindElement( children[ i ] );
            if ( !context.IsAttachment( child ) )
                continue;
            const CSceneValue* zoneValue = child.FindProperty( CSceneProperties::Zone );
            const CORE::CString zoneId = GUCEF_NULL != zoneValue ? zoneValue->GetText() : CORE::CString();
            if ( zone < type.GetZones().size() )
            {
                if ( zoneId == type.GetZones()[ zone ].GetId() )
                    ( type.GetZones()[ zone ].IsAboveTitle() ? above : below ).push_back( children[ i ] );
            }
            else
            if ( GUCEF_NULL == type.FindZone( zoneId ) )
            {
                unknown.push_back( children[ i ] );
            }
        }
    }
    below.insert( below.end(), unknown.begin(), unknown.end() );
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CBoardMeasure::CBoardMeasure( void )
    : m_measured()
    , m_offsets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardMeasure::~CBoardMeasure()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBoardMeasure::SetPreviewOffsets( const TBoardOffsetMap& offsets )
{GUCEF_TRACE;

    m_offsets = offsets;
}

/*-------------------------------------------------------------------------*/

const TBoardOffsetMap&
CBoardMeasure::GetPreviewOffsets( void ) const
{GUCEF_TRACE;

    return m_offsets;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBoardMeasure::GetTitle( const CBoardContext& context, const CSceneElement& element )
{GUCEF_TRACE;

    const CBoardElementType* type = context.FindType( element );
    if ( GUCEF_NULL == type )
    {
        const CSceneValue* name = element.FindProperty( CSceneProperties::Name );
        return GUCEF_NULL != name && !name->GetText().IsNULLOrEmpty() ? name->GetText() : element.GetTypeId();
    }
    const CORE::CString title = type->GetValue( element, type->GetTitleProperty() ).ToText();
    return title.IsNULLOrEmpty() && ( type->IsNode() || type->IsAttachment() ) ? type->GetName() : title;
}

/*-------------------------------------------------------------------------*/

void
CBoardMeasure::GetTextLines( const CBoardContext& context, const CSceneElement& element, CORE::CString::StringVector& lines )
{GUCEF_TRACE;

    lines.clear();
    const CBoardElementType* type = context.FindType( element );
    if ( GUCEF_NULL == type )
        return;
    for ( size_t i=0; i<type->GetTextProperties().size(); ++i )
    {
        const CORE::CString& name = type->GetTextProperties()[ i ];
        const CORE::CString text = type->GetValue( element, name ).ToText();
        if ( text.IsNULLOrEmpty() )
            continue;
        const CScenePropertyDescriptor* descriptor = type->GetProperties().Find( name );
        const CORE::CString shownName = GUCEF_NULL != descriptor && !descriptor->GetDisplayName().IsNULLOrEmpty() ? descriptor->GetDisplayName() : name;
        lines.push_back( 1 == type->GetTextProperties().size() ? text : shownName + ": " + text );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBoardMeasure::GetRowText( const CBoardContext& context, const CSceneElement& attachment )
{GUCEF_TRACE;

    CORE::CString text = GetTitle( context, attachment );
    CORE::CString::StringVector lines;
    GetTextLines( context, attachment, lines );
    for ( size_t i=0; i<lines.size(); ++i )
        text += ( 0 == i ? "  " : ", " ) + lines[ i ];
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CBoardMeasure::LayoutText( const CBoardContext& context, const CORE::CString& text, Float64 size, Float64 width, STextLayoutResult& layout )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() )
    {
        layout = STextLayoutResult();
        return false;
    }
    if ( context.GetFont().IsNULL() )
    {
        layout = STextLayoutResult();
        const Float64 length = text.Length() * size * AssumedLetterWidth;
        layout.lineCount = width > 0.0 && length > width ? (UInt32) ceil( length / width ) : 1;
        layout.width = layout.lineCount > 1 ? width : length;
        layout.lineAdvance = size * LineHeight;
        layout.height = layout.lineCount * layout.lineAdvance;
        return false;
    }
    STextLayoutOptions options;
    options.size = size;
    const Float64 length = CTextLayout::MeasureWidth( *context.GetFont(), text, size, 0.0 );
    options.boxWidth = width > 0.0 && ( length > width || text.HasChar( '\n' ) >= 0 ) ? width : 0.0;
    if ( !CTextLayout::Layout( *context.GetFont(), text, options, layout ) )
        return false;
    if ( options.boxWidth > 0.0 && length <= width )
        layout.width = length;
    return true;
}

/*-------------------------------------------------------------------------*/

Float64
CBoardMeasure::GetIconWidth( const CBoardElementType& type )
{GUCEF_TRACE;

    return type.GetIcon().IsNULLOrEmpty() ? 0.0 : type.GetSizeRule().GetTitleSize() * 1.5;
}

/*-------------------------------------------------------------------------*/

void
CBoardMeasure::PlacePorts( const CBoardContext& context, const CSceneElement& element, const CBoardElementType& type, CBoardMeasuredElement& measured ) const
{GUCEF_TRACE;

    TBoardPortVector ports;
    type.GetPorts( element, ports );
    UInt32 counts[ BOARDSIDE_COUNT ] = { 0 };
    UInt32 used[ BOARDSIDE_COUNT ] = { 0 };
    for ( size_t i=0; i<ports.size(); ++i )
        if ( ports[ i ].GetZoneId().IsNULLOrEmpty() )
            ++counts[ ports[ i ].GetSide() ];
    for ( size_t i=0; i<ports.size(); ++i )
    {
        const EBoardSide side = ports[ i ].GetSide();
        CBoardMeasuredPart part;
        part.SetElementId( element.GetId() );
        part.SetPortId( ports[ i ].GetId() );
        part.SetZoneId( ports[ i ].GetZoneId() );
        part.SetSide( side );
        Float64 share = 0.5;
        Float64 top = 0.0;
        Float64 height = measured.GetHeight();
        if ( ports[ i ].GetZoneId().IsNULLOrEmpty() )
        {
            share = (Float64) ++used[ side ] / ( counts[ side ] + 1 );
        }
        else
        {
            // beside the rows of its zone
            CSceneRect rows;
            bool found = false;
            for ( size_t n=0; n<measured.GetAttachments().size(); ++n )
            {
                if ( measured.GetAttachments()[ n ].GetZoneId() != ports[ i ].GetZoneId() )
                    continue;
                if ( found )
                    rows.Include( measured.GetAttachments()[ n ].GetRect() );
                else
                    rows = measured.GetAttachments()[ n ].GetRect();
                found = true;
            }
            if ( found )
            {
                top = rows.GetY();
                height = rows.GetHeight();
            }
        }
        switch ( side )
        {
            case BOARDSIDE_LEFT:    part.SetRect( CSceneRect::Make( 0.0, top + height * share, 0.0, 0.0 ) ); break;
            case BOARDSIDE_RIGHT:   part.SetRect( CSceneRect::Make( measured.GetWidth(), top + height * share, 0.0, 0.0 ) ); break;
            case BOARDSIDE_TOP:     part.SetRect( CSceneRect::Make( measured.GetWidth() * share, 0.0, 0.0, 0.0 ) ); break;
            case BOARDSIDE_BOTTOM:  part.SetRect( CSceneRect::Make( measured.GetWidth() * share, measured.GetHeight(), 0.0, 0.0 ) ); break;
            default:                part.SetRect( CSceneRect::Make( measured.GetWidth() * 0.5, measured.GetHeight() * 0.5, 0.0, 0.0 ) ); break;
        }
        measured.GetPorts().push_back( part );
    }
}

/*-------------------------------------------------------------------------*/

bool
CBoardMeasure::MeasureElement( const CBoardContext& context, const CSceneElement& element, CBoardMeasuredElement& measured ) const
{GUCEF_TRACE;

    const CBoardElementType type = context.GetType( element );
    const CBoardSizeRule& rule = type.GetSizeRule();
    measured = CBoardMeasuredElement();
    measured.SetWidth( rule.GetMinWidth() );
    measured.SetHeight( rule.GetMinHeight() );

    if ( !rule.IsFromContent() )
    {
        const CSceneValue* size = element.FindProperty( CSceneProperties::Size );
        Float64 width = 0.0;
        Float64 height = 0.0;
        if ( GUCEF_NULL != size && size->GetPair( width, height ) && width > 0.0 && height > 0.0 )
        {
            measured.SetWidth( width );
            measured.SetHeight( height );
        }
        measured.SetTitleRect( CSceneRect::Make( rule.GetPadding(), rule.GetPadding(), Larger( 1.0, measured.GetWidth() - 2.0 * rule.GetPadding() ), Larger( 1.0, measured.GetHeight() - 2.0 * rule.GetPadding() ) ) );
        measured.SetTextRect( measured.GetTitleRect() );
        PlacePorts( context, element, type, measured );
        return true;
    }

    GUCEF::vector< UInt64 > above;
    GUCEF::vector< UInt64 > below;
    GetRowOrder( *context.GetDocument(), context, type, element.GetId(), above, below );

    const Float64 iconWidth = GetIconWidth( type );
    const Float64 room = Larger( rule.GetMinWidth(), rule.GetMaxWidth() ) - 2.0 * rule.GetPadding();
    STextLayoutResult layout;
    LayoutText( context, GetTitle( context, element ), rule.GetTitleSize(), room - iconWidth, layout );
    Float64 contentWidth = layout.width + iconWidth;
    const Float64 titleHeight = layout.height;

    CORE::CString::StringVector lines;
    GetTextLines( context, element, lines );
    Float64 textHeight = 0.0;
    for ( size_t i=0; i<lines.size(); ++i )
    {
        LayoutText( context, lines[ i ], rule.GetTextSize(), room, layout );
        contentWidth = Larger( contentWidth, layout.width );
        textHeight += layout.height;
    }
    for ( size_t i=0; i<above.size() + below.size(); ++i )
    {
        const CSceneElement& row = *context.GetDocument()->FindElement( i < above.size() ? above[ i ] : below[ i - above.size() ] );
        const CBoardElementType rowType = context.GetType( row );
        LayoutText( context, GetRowText( context, row ), rowType.GetSizeRule().GetTextSize(), 0.0, layout );
        contentWidth = Larger( contentWidth, layout.width + GetIconWidth( rowType ) + rule.GetPadding() );
    }
    if ( contentWidth > room )
        contentWidth = room;
    measured.SetWidth( Larger( rule.GetMinWidth(), ceil( contentWidth + 2.0 * rule.GetPadding() ) ) );

    const Float64 rowGap = above.empty() && below.empty() ? 0.0 : rule.GetPadding() * 0.5;
    Float64 y = rule.GetPadding();
    for ( size_t i=0; i<above.size() + below.size() + 1; ++i )
    {
        if ( i == above.size() )
        {
            if ( !above.empty() )
                y += rowGap;
            measured.SetTitleRect( CSceneRect::Make( rule.GetPadding() + iconWidth, y, measured.GetWidth() - 2.0 * rule.GetPadding() - iconWidth, titleHeight ) );
            y += titleHeight;
            measured.SetTextRect( CSceneRect::Make( rule.GetPadding(), y, measured.GetWidth() - 2.0 * rule.GetPadding(), textHeight ) );
            y += textHeight;
            if ( !below.empty() )
                y += rowGap;
            continue;
        }
        const UInt64 rowId = i < above.size() ? above[ i ] : below[ i - above.size() - 1 ];
        const CSceneElement& row = *context.GetDocument()->FindElement( rowId );
        const CSceneValue* zone = row.FindProperty( CSceneProperties::Zone );
        const Float64 rowHeight = context.GetType( row ).GetSizeRule().GetRowHeight();
        CBoardMeasuredPart part;
        part.SetElementId( rowId );
        part.SetZoneId( GUCEF_NULL != zone ? zone->GetText() : CORE::CString() );
        part.SetRect( CSceneRect::Make( rule.GetPadding() * 0.5, y, measured.GetWidth() - rule.GetPadding(), rowHeight ) );
        measured.GetAttachments().push_back( part );
        y += rowHeight;
    }

    // ports on one side need room between them
    TBoardPortVector ports;
    type.GetPorts( element, ports );
    UInt32 counts[ BOARDSIDE_COUNT ] = { 0 };
    for ( size_t i=0; i<ports.size(); ++i )
        if ( ports[ i ].GetZoneId().IsNULLOrEmpty() )
            ++counts[ ports[ i ].GetSide() ];
    const UInt32 beside = counts[ BOARDSIDE_LEFT ] > counts[ BOARDSIDE_RIGHT ] ? counts[ BOARDSIDE_LEFT ] : counts[ BOARDSIDE_RIGHT ];
    const UInt32 over = counts[ BOARDSIDE_TOP ] > counts[ BOARDSIDE_BOTTOM ] ? counts[ BOARDSIDE_TOP ] : counts[ BOARDSIDE_BOTTOM ];
    measured.SetHeight( Larger( Larger( rule.GetMinHeight(), ceil( y + rule.GetPadding() ) ), ( beside + 1 ) * PortDistance ) );
    const Float64 wider = Larger( measured.GetWidth(), ( over + 1 ) * PortDistance ) - measured.GetWidth();
    measured.SetWidth( measured.GetWidth() + wider );
    measured.GetTitleRect().SetWidth( measured.GetTitleRect().GetWidth() + wider );
    measured.GetTextRect().SetWidth( measured.GetTextRect().GetWidth() + wider );
    for ( size_t i=0; i<measured.GetAttachments().size(); ++i )
        measured.GetAttachments()[ i ].GetRect().SetWidth( measured.GetAttachments()[ i ].GetRect().GetWidth() + wider );

    PlacePorts( context, element, type, measured );
    for ( size_t i=0; i<measured.GetAttachments().size(); ++i )
    {
        const CSceneElement& row = *context.GetDocument()->FindElement( measured.GetAttachments()[ i ].GetElementId() );
        const CBoardElementType rowType = context.GetType( row );
        TBoardPortVector rowPorts;
        rowType.GetPorts( row, rowPorts );
        for ( size_t n=0; n<rowPorts.size(); ++n )
        {
            CBoardMeasuredPart part;
            part.SetElementId( row.GetId() );
            part.SetPortId( rowPorts[ n ].GetId() );
            part.SetZoneId( measured.GetAttachments()[ i ].GetZoneId() );
            part.SetSide( BOARDDIRECTION_INPUT == rowPorts[ n ].GetDirection() ? BOARDSIDE_LEFT : BOARDSIDE_RIGHT );
            const CSceneRect& rect = measured.GetAttachments()[ i ].GetRect();
            part.SetRect( CSceneRect::Make( BOARDSIDE_LEFT == part.GetSide() ? 0.0 : measured.GetWidth(), rect.GetY() + rect.GetHeight() * ( n + 1 ) / ( rowPorts.size() + 1 ), 0.0, 0.0 ) );
            measured.GetPorts().push_back( part );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoardMeasure::Measure( const CBoardContext& context, UInt64 elementId, CBoardMeasuredElement& measured ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == context.GetDocument() )
        return false;
    TBoardMeasuredElementMap::const_iterator known = m_measured.find( elementId );
    if ( known != m_measured.end() )
    {
        measured = (*known).second;
        return true;
    }
    const CSceneElement* element = context.GetDocument()->FindElement( elementId );
    if ( GUCEF_NULL == element || CBoardContext::IsConnector( *element ) || CBoardContext::IsLayer( *element ) )
        return false;
    if ( context.IsAttachment( *element ) )
    {
        CBoardMeasuredElement node;
        if ( !Measure( context, element->GetParentId(), node ) )
            return false;
        measured = CBoardMeasuredElement();
        for ( size_t i=0; i<node.GetAttachments().size(); ++i )
        {
            if ( node.GetAttachments()[ i ].GetElementId() != elementId )
                continue;
            measured.SetWidth( node.GetAttachments()[ i ].GetRect().GetWidth() );
            measured.SetHeight( node.GetAttachments()[ i ].GetRect().GetHeight() );
            measured.SetTitleRect( CSceneRect::Make( 0.0, 0.0, measured.GetWidth(), measured.GetHeight() ) );
            measured.SetTextRect( measured.GetTitleRect() );
            return true;
        }
        return false;
    }
    if ( !MeasureElement( context, *element, measured ) )
        return false;
    m_measured[ elementId ] = measured;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoardMeasure::GetBounds( const CBoardContext& context, UInt64 elementId, CSceneRect& bounds ) const
{GUCEF_TRACE;

    const CSceneElement* element = GUCEF_NULL != context.GetDocument() ? context.GetDocument()->FindElement( elementId ) : GUCEF_NULL;
    if ( GUCEF_NULL == element )
        return false;
    if ( element->GetTypeId() == CBoardElementType::Group )
    {
        // a group has no size of its own
        GUCEF::vector< UInt64 > children;
        context.GetDocument()->GetChildren( elementId, children );
        bool found = false;
        for ( size_t i=0; i<children.size(); ++i )
        {
            CSceneRect rect;
            if ( !GetBounds( context, children[ i ], rect ) )
                continue;
            if ( found )
                bounds.Include( rect );
            else
                bounds = rect;
            found = true;
        }
        return found;
    }
    if ( context.IsAttachment( *element ) )
    {
        CBoardMeasuredElement node;
        CSceneRect nodeBounds;
        if ( !Measure( context, element->GetParentId(), node ) || !GetBounds( context, element->GetParentId(), nodeBounds ) )
            return false;
        for ( size_t i=0; i<node.GetAttachments().size(); ++i )
        {
            if ( node.GetAttachments()[ i ].GetElementId() == elementId )
            {
                bounds = node.GetAttachments()[ i ].GetRect();
                bounds.SetX( bounds.GetX() + nodeBounds.GetX() );
                bounds.SetY( bounds.GetY() + nodeBounds.GetY() );
                return true;
            }
        }
        return false;
    }
    CBoardMeasuredElement measured;
    Float64 x = 0.0;
    Float64 y = 0.0;
    if ( !Measure( context, elementId, measured ) || !context.GetDocument()->GetAbsolutePosition( elementId, x, y ) )
        return false;
    if ( !m_offsets.empty() )
    {
        for ( const CSceneElement* current = element; GUCEF_NULL != current; current = context.GetDocument()->FindElement( current->GetParentId() ) )
        {
            TBoardOffsetMap::const_iterator offset = m_offsets.find( current->GetId() );
            if ( offset != m_offsets.end() )
            {
                x += (*offset).second.x;
                y += (*offset).second.y;
            }
        }
    }
    bounds = CSceneRect::Make( x, y, measured.GetWidth(), measured.GetHeight() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoardMeasure::GetPortPosition( const CBoardContext& context, const CBoardConnectorEnd& end, CVector2D& position, EBoardSide& side ) const
{GUCEF_TRACE;

    if ( 0 == end.GetElementId() )
    {
        position = CVector2D( end.GetX(), end.GetY() );
        side = BOARDSIDE_AUTO;
        return true;
    }
    CSceneRect bounds;
    if ( !GetBounds( context, end.GetElementId(), bounds ) )
        return false;
    if ( !end.GetPortId().IsNULLOrEmpty() )
    {
        const UInt64 nodeId = context.GetNodeId( *context.GetDocument(), end.GetElementId() );
        CBoardMeasuredElement measured;
        CSceneRect nodeBounds;
        if ( !Measure( context, nodeId, measured ) || !GetBounds( context, nodeId, nodeBounds ) )
            return false;
        for ( size_t i=0; i<measured.GetPorts().size(); ++i )
        {
            if ( measured.GetPorts()[ i ].GetPortId() == end.GetPortId() && measured.GetPorts()[ i ].GetElementId() == end.GetElementId() )
            {
                position = CVector2D( nodeBounds.GetX() + measured.GetPorts()[ i ].GetRect().GetX(), nodeBounds.GetY() + measured.GetPorts()[ i ].GetRect().GetY() );
                side = measured.GetPorts()[ i ].GetSide();
                return true;
            }
        }
        // a port that is not known keeps its connection, which is drawn to the element
    }
    side = end.GetPortId().IsNULLOrEmpty() ? end.GetSide() : BOARDSIDE_AUTO;
    position = CVector2D( bounds.GetX() + bounds.GetWidth() * 0.5, bounds.GetY() + bounds.GetHeight() * 0.5 );
    switch ( side )
    {
        case BOARDSIDE_LEFT:    position.x = bounds.GetX(); break;
        case BOARDSIDE_RIGHT:   position.x = bounds.GetX() + bounds.GetWidth(); break;
        case BOARDSIDE_TOP:     position.y = bounds.GetY(); break;
        case BOARDSIDE_BOTTOM:  position.y = bounds.GetY() + bounds.GetHeight(); break;
        default:                break;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBoardMeasure::Invalidate( UInt64 elementId )
{GUCEF_TRACE;

    m_measured.erase( elementId );
}

/*-------------------------------------------------------------------------*/

void
CBoardMeasure::Clear( void )
{GUCEF_TRACE;

    m_measured.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
