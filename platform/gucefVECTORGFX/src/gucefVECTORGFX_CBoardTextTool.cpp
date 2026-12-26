/*
 *  gucefVECTORGFX: edits texts in place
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

#ifndef GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#include "gucefVECTORGFX_CBoardController.h"
#define GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTROLLER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDINPUTEVENT_H
#include "gucefVECTORGFX_CBoardInputEvent.h"
#define GUCEF_VECTORGFX_CBOARDINPUTEVENT_H
#endif /* GUCEF_VECTORGFX_CBOARDINPUTEVENT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H
#include "gucefVECTORGFX_CBoardChangeOutcome.h"
#define GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H
#endif /* GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCOMMANDS_H
#include "gucefVECTORGFX_CBoardCommands.h"
#define GUCEF_VECTORGFX_CBOARDCOMMANDS_H
#endif /* GUCEF_VECTORGFX_CBOARDCOMMANDS_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H
#include "gucefVECTORGFX_CBoardConnectionOrder.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#include "gucefVECTORGFX_CBoardConnectorRoute.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDMEASURE_H
#include "gucefVECTORGFX_CBoardMeasure.h"
#define GUCEF_VECTORGFX_CBOARDMEASURE_H
#endif /* GUCEF_VECTORGFX_CBOARDMEASURE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDPLACE_H
#include "gucefVECTORGFX_CBoardPlace.h"
#define GUCEF_VECTORGFX_CBOARDPLACE_H
#endif /* GUCEF_VECTORGFX_CBOARDPLACE_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEOPERATION_H
#include "gucefVECTORGFX_CSceneOperation.h"
#define GUCEF_VECTORGFX_CSCENEOPERATION_H
#endif /* GUCEF_VECTORGFX_CSCENEOPERATION_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEHITTESTER_H
#include "gucefVECTORGFX_CSceneHitTester.h"
#define GUCEF_VECTORGFX_CSCENEHITTESTER_H
#endif /* GUCEF_VECTORGFX_CSCENEHITTESTER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefVECTORGFX_CBoardTextTool.h"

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

const CORE::CString CBoardTextTool::ToolId = "text";

/*-------------------------------------------------------------------------*/

CBoardTextTool::CBoardTextTool( void )
    : CIBoardTool()
    , m_elementId( 0 )
    , m_property()
    , m_text()
    , m_session( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardTextTool::~CBoardTextTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CBoardTextTool::GetId( void ) const
{GUCEF_TRACE;

    return ToolId;
}

/*-------------------------------------------------------------------------*/

bool
CBoardTextTool::Begin( CBoardController& controller, UInt64 elementId, const CORE::CString& property )
{GUCEF_TRACE;

    const CBoardContext& context = controller.GetContext();
    const CSceneElement* element = GUCEF_NULL != context.GetDocument() ? context.GetDocument()->FindElement( elementId ) : GUCEF_NULL;
    if ( GUCEF_NULL == element || property.IsNULLOrEmpty() )
        return false;
    const CBoardRights rights = context.GetRights( *element );
    if ( property == CSceneProperties::ConnectionOrder )
    {
        const UInt32 number = controller.GetOrderNumber( elementId );
        if ( !rights.CanReorder() || 0 == number )
            return false;
        m_text = CORE::ToString( number );
    }
    else
    {
        const CBoardElementType* type = context.FindType( *element );
        const CScenePropertyDescriptor* descriptor = GUCEF_NULL != type ? type->GetProperties().Find( property ) : GUCEF_NULL;
        if ( !rights.CanEdit() || GUCEF_NULL == type || ( GUCEF_NULL != descriptor && ( descriptor->IsReadOnly() || SCENEVALUETYPE_NODE == descriptor->GetType() ) ) )
            return false;
        m_text = type->GetValue( *element, property ).ToText();
    }
    m_elementId = elementId;
    m_property = property;
    ++m_session;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoardTextTool::BeginDefault( CBoardController& controller, UInt64 elementId )
{GUCEF_TRACE;

    const CBoardContext& context = controller.GetContext();
    const CSceneElement* element = GUCEF_NULL != context.GetDocument() ? context.GetDocument()->FindElement( elementId ) : GUCEF_NULL;
    if ( GUCEF_NULL == element )
        return false;
    if ( CBoardContext::IsConnector( *element ) )
        return Begin( controller, elementId, CSceneProperties::Text );
    const CBoardElementType type = context.GetType( *element );
    if ( type.IsAttachment() && !type.GetTextProperties().empty() && Begin( controller, elementId, type.GetTextProperties()[ 0 ] ) )
        return true;
    return Begin( controller, elementId, type.GetTitleProperty() ) || ( !type.GetTextProperties().empty() && Begin( controller, elementId, type.GetTextProperties()[ 0 ] ) );
}

/*-------------------------------------------------------------------------*/

bool
CBoardTextTool::IsEditing( void ) const
{GUCEF_TRACE;

    return 0 != m_elementId;
}

/*-------------------------------------------------------------------------*/

UInt64
CBoardTextTool::GetElementId( void ) const
{GUCEF_TRACE;

    return m_elementId;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBoardTextTool::GetProperty( void ) const
{GUCEF_TRACE;

    return m_property;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBoardTextTool::GetText( void ) const
{GUCEF_TRACE;

    return m_text;
}

/*-------------------------------------------------------------------------*/

void
CBoardTextTool::SetText( const CORE::CString& text )
{GUCEF_TRACE;

    m_text = text;
    ++m_session;
}

/*-------------------------------------------------------------------------*/

UInt32
CBoardTextTool::GetSession( void ) const
{GUCEF_TRACE;

    return m_session;
}

/*-------------------------------------------------------------------------*/

bool
CBoardTextTool::GetEditRect( const CBoardController& controller, CSceneRect& rect ) const
{GUCEF_TRACE;

    const CBoardContext& context = controller.GetContext();
    const CSceneElement* element = GUCEF_NULL != context.GetDocument() ? context.GetDocument()->FindElement( m_elementId ) : GUCEF_NULL;
    if ( GUCEF_NULL == element || !controller.IsVisible( m_elementId ) )
        return false;
    if ( CBoardContext::IsConnector( *element ) )
    {
        const CBoardConnectorRoute* route = controller.GetRoutes().FindRoute( m_elementId );
        if ( GUCEF_NULL == route )
            return false;
        const bool isNumber = m_property == CSceneProperties::ConnectionOrder;
        const CVector2D& middle = isNumber ? route->GetOrderLabelPosition() : route->GetLabelPosition();
        const Float64 width = isNumber ? 40.0 : 160.0;
        rect = CSceneRect::Make( middle.x - width * 0.5, middle.y - 12.0, width, 24.0 );
        return true;
    }
    CBoardMeasuredElement measured;
    CSceneRect bounds;
    if ( !controller.GetMeasure().Measure( context, m_elementId, measured ) || !controller.GetMeasure().GetBounds( context, m_elementId, bounds ) )
        return false;
    rect = m_property == context.GetType( *element ).GetTitleProperty() || measured.GetTextRect().GetHeight() <= 0.0 ? measured.GetTitleRect() : measured.GetTextRect();
    rect.SetX( rect.GetX() + bounds.GetX() );
    rect.SetY( rect.GetY() + bounds.GetY() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoardTextTool::Commit( CBoardController& controller, const CORE::CString& text )
{GUCEF_TRACE;

    const UInt64 elementId = m_elementId;
    const CBoardContext& context = controller.GetContext();
    const CSceneElement* element = GUCEF_NULL != context.GetDocument() ? context.GetDocument()->FindElement( elementId ) : GUCEF_NULL;
    if ( GUCEF_NULL == element )
    {
        Cancel();
        return false;
    }
    CBoardChangeOutcome outcome;
    if ( m_property == CSceneProperties::ConnectionOrder )
    {
        const UInt32 number = CORE::StringToUInt32( text, 0 );
        if ( 0 == number )
        {
            controller.SetMessage( "The number is 1 or higher" );
            return false;
        }
        CSceneOperation batch = CSceneOperation::MakeBatch( "Change order" );
        Cancel();
        return !CBoardConnectionOrder::MakeMoveTo( *context.GetDocument(), elementId, number, batch ) || controller.Propose( batch, outcome );
    }
    const CBoardElementType* type = context.FindType( *element );
    const CScenePropertyDescriptor* descriptor = GUCEF_NULL != type ? type->GetProperties().Find( m_property ) : GUCEF_NULL;
    CSceneValue value;
    CORE::CString reason;
    if ( !CSceneValue::Parse( GUCEF_NULL != descriptor ? descriptor->GetType() : SCENEVALUETYPE_TEXT, text, value ) || ( GUCEF_NULL != type && !type->GetProperties().IsValidValue( m_property, value, reason ) ) )
    {
        controller.SetMessage( reason.IsNULLOrEmpty() ? "\"" + text + "\" is no value of this property" : reason );
        return false;
    }
    const CSceneValue* old = element->FindProperty( m_property );
    const CORE::CString property = m_property;
    Cancel();
    if ( ( GUCEF_NULL != old && *old == value ) || ( GUCEF_NULL == old && text.IsNULLOrEmpty() ) )
        return true;
    CSceneOperation operation = CSceneOperation::MakeSet( elementId, property, value );
    operation.SetLabel( "Edit text" );
    return controller.Propose( operation, outcome );
}

/*-------------------------------------------------------------------------*/

void
CBoardTextTool::Cancel( void )
{GUCEF_TRACE;

    if ( 0 != m_elementId )
        ++m_session;
    m_elementId = 0;
    m_property = CORE::CString();
    m_text = CORE::CString();
}

/*-------------------------------------------------------------------------*/

bool
CBoardTextTool::OnEvent( CBoardController& controller, const CBoardInputEvent& event )
{GUCEF_TRACE;

    if ( BOARDINPUTEVENTTYPE_CANCEL == event.GetType() || ( BOARDINPUTEVENTTYPE_KEY_DOWN == event.GetType() && event.GetKey() == "Escape" ) )
    {
        const bool used = IsEditing();
        Cancel();
        return used;
    }
    CBoardPlace place;
    if ( BOARDINPUTEVENTTYPE_POINTER_DOWN != event.GetType() || BOARDPOINTERBUTTON_LEFT != event.GetButton() || !controller.HitTest( event.GetX(), event.GetY(), place ) )
        return false;
    if ( BOARDPLACEKIND_ORDER_LABEL == place.GetKind() )
        return Begin( controller, place.GetElementId(), CSceneProperties::ConnectionOrder );
    if ( BOARDPLACEKIND_EMPTY != place.GetKind() )
    {
        controller.GetView().GetSelection().Set( place.GetElementId() );
        return BeginDefault( controller, place.GetElementId() );
    }
    // a new text at the place
    CSceneOperation batch;
    UInt64 id = 0;
    CBoardChangeOutcome outcome;
    if ( !CBoardCommands::MakeCreate( controller, CBoardElementType::Text, place, id, batch ) || !controller.ProposeAndSelect( batch, outcome ) || !outcome.IsApplied() )
        return true;
    Begin( controller, id, CSceneProperties::Text );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
