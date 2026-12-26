/*
 *  gucefVECTORGFX: what belongs to a board beside its document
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

#ifndef GUCEF_VECTORGFX_CIBOARDCHANGERULE_H
#include "gucefVECTORGFX_CIBoardChangeRule.h"
#define GUCEF_VECTORGFX_CIBOARDCHANGERULE_H
#endif /* GUCEF_VECTORGFX_CIBOARDCHANGERULE_H ? */

#ifndef GUCEF_VECTORGFX_CIBOARDCLIPBOARD_H
#include "gucefVECTORGFX_CIBoardClipboard.h"
#define GUCEF_VECTORGFX_CIBOARDCLIPBOARD_H
#endif /* GUCEF_VECTORGFX_CIBOARDCLIPBOARD_H ? */

#ifndef GUCEF_VECTORGFX_CIBOARDCONNECTIONRULE_H
#include "gucefVECTORGFX_CIBoardConnectionRule.h"
#define GUCEF_VECTORGFX_CIBOARDCONNECTIONRULE_H
#endif /* GUCEF_VECTORGFX_CIBOARDCONNECTIONRULE_H ? */

#ifndef GUCEF_VECTORGFX_CIBOARDDROPHANDLER_H
#include "gucefVECTORGFX_CIBoardDropHandler.h"
#define GUCEF_VECTORGFX_CIBOARDDROPHANDLER_H
#endif /* GUCEF_VECTORGFX_CIBOARDDROPHANDLER_H ? */

#ifndef GUCEF_VECTORGFX_CIBOARDELEMENTRIGHTS_H
#include "gucefVECTORGFX_CIBoardElementRights.h"
#define GUCEF_VECTORGFX_CIBOARDELEMENTRIGHTS_H
#endif /* GUCEF_VECTORGFX_CIBOARDELEMENTRIGHTS_H ? */

#ifndef GUCEF_VECTORGFX_CIBOARDPROBLEMSOURCE_H
#include "gucefVECTORGFX_CIBoardProblemSource.h"
#define GUCEF_VECTORGFX_CIBOARDPROBLEMSOURCE_H
#endif /* GUCEF_VECTORGFX_CIBOARDPROBLEMSOURCE_H ? */

#ifndef GUCEF_VECTORGFX_CIBOARDSTATESOURCE_H
#include "gucefVECTORGFX_CIBoardStateSource.h"
#define GUCEF_VECTORGFX_CIBOARDSTATESOURCE_H
#endif /* GUCEF_VECTORGFX_CIBOARDSTATESOURCE_H ? */

#ifndef GUCEF_VECTORGFX_CIBOARDUNDOSOURCE_H
#include "gucefVECTORGFX_CIBoardUndoSource.h"
#define GUCEF_VECTORGFX_CIBOARDUNDOSOURCE_H
#endif /* GUCEF_VECTORGFX_CIBOARDUNDOSOURCE_H ? */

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

#ifndef GUCEF_VECTORGFX_CSCENEID_H
#include "gucefVECTORGFX_CSceneId.h"
#define GUCEF_VECTORGFX_CSCENEID_H
#endif /* GUCEF_VECTORGFX_CSCENEID_H ? */

#include "gucefVECTORGFX_CBoardContext.h"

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

CBoardContext::CBoardContext( void )
    : m_document( GUCEF_NULL )
    , m_elementTypes()
    , m_portTypes()
    , m_stateTypes()
    , m_markTypes()
    , m_connectionRules()
    , m_changeRule( GUCEF_NULL )
    , m_undoSource( GUCEF_NULL )
    , m_dropHandler( GUCEF_NULL )
    , m_clipboard( GUCEF_NULL )
    , m_problemSource( GUCEF_NULL )
    , m_stateSource( GUCEF_NULL )
    , m_elementRights( GUCEF_NULL )
    , m_rights()
    , m_font()
    , m_gridSize( 8.0 )
    , m_movesEverythingBelow( false )
    , m_deletesTiedNotes( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CBoardElementType*
CBoardContext::FindType( const CSceneElement& element ) const
{GUCEF_TRACE;

    return m_elementTypes.Find( element.GetTypeId() );
}

/*-------------------------------------------------------------------------*/

CBoardElementType
CBoardContext::GetType( const CSceneElement& element ) const
{GUCEF_TRACE;

    const CBoardElementType* type = FindType( element );
    if ( GUCEF_NULL != type )
        return *type;
    CBoardElementType card;
    card.SetId( element.GetTypeId() );
    card.SetName( element.GetTypeId() );
    card.SetIsNode( true );
    card.SetIsAttachment( GUCEF_NULL != element.FindProperty( CSceneProperties::Zone ) );
    card.GetSizeRule().SetIsFromContent( GUCEF_NULL == element.FindProperty( CSceneProperties::Size ) );
    return card;
}

/*-------------------------------------------------------------------------*/

bool
CBoardContext::IsAttachment( const CSceneElement& element ) const
{GUCEF_TRACE;

    if ( 0 == element.GetParentId() )
        return false;
    if ( GUCEF_NULL != element.FindProperty( CSceneProperties::Zone ) )
        return true;
    const CBoardElementType* type = FindType( element );
    return GUCEF_NULL != type && type->IsAttachment();
}

/*-------------------------------------------------------------------------*/

bool
CBoardContext::IsConnector( const CSceneElement& element )
{GUCEF_TRACE;

    return element.GetTypeId() == CBoardElementType::Connector;
}

/*-------------------------------------------------------------------------*/

bool
CBoardContext::IsLayer( const CSceneElement& element )
{GUCEF_TRACE;

    return element.GetTypeId() == CBoardElementType::LayerElement;
}

/*-------------------------------------------------------------------------*/

bool
CBoardContext::IsContainer( const CSceneElement& element ) const
{GUCEF_TRACE;

    const CBoardElementType* type = FindType( element );
    return ( GUCEF_NULL != type && type->IsContainer() ) || element.GetTypeId() == CBoardElementType::Group || element.GetTypeId() == CBoardElementType::Frame;
}

/*-------------------------------------------------------------------------*/

bool
CBoardContext::IsGraphNode( const CSceneElement& element ) const
{GUCEF_TRACE;

    if ( IsConnector( element ) || IsLayer( element ) || IsContainer( element ) || IsAttachment( element ) )
        return false;
    const CBoardElementType* type = FindType( element );
    if ( GUCEF_NULL == type || type->IsNode() )
        return true;
    if ( GUCEF_NULL == m_document )
        return false;
    const GUCEF::set< UInt64 >& referrers = m_document->GetReferrers( element.GetId() );
    for ( GUCEF::set< UInt64 >::const_iterator i = referrers.begin(); i != referrers.end(); ++i )
    {
        const CSceneElement* referrer = m_document->FindElement( *i );
        if ( GUCEF_NULL != referrer && IsConnector( *referrer ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt64
CBoardContext::GetNodeId( const CSceneDocument& inDocument, UInt64 elementId ) const
{GUCEF_TRACE;

    const CSceneElement* element = inDocument.FindElement( elementId );
    return GUCEF_NULL != element && IsAttachment( *element ) ? element->GetParentId() : elementId;
}

/*-------------------------------------------------------------------------*/

bool
CBoardContext::FindPort( const CSceneDocument& inDocument, UInt64 elementId, const CORE::CString& portId, CBoardPort& port ) const
{GUCEF_TRACE;

    const CSceneElement* element = inDocument.FindElement( elementId );
    const CBoardElementType* type = GUCEF_NULL != element ? FindType( *element ) : GUCEF_NULL;
    if ( GUCEF_NULL == type )
        return false;
    TBoardPortVector ports;
    type->GetPorts( *element, ports );
    for ( size_t i=0; i<ports.size(); ++i )
    {
        if ( ports[ i ].GetId() == portId )
        {
            port = ports[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CBoardContext::IsOrderedPort( const CSceneDocument& inDocument, UInt64 elementId, const CORE::CString& portId ) const
{GUCEF_TRACE;

    CBoardPort port;
    if ( !FindPort( inDocument, elementId, portId, port ) || BOARDDIRECTION_OUTPUT != port.GetDirection() )
        return false;
    const CBoardPortType* type = m_portTypes.Find( port.GetTypeId() );
    return GUCEF_NULL != type && type->IsOrdered();
}

/*-------------------------------------------------------------------------*/

bool
CBoardContext::IsLocked( const CSceneElement& element ) const
{GUCEF_TRACE;

    const CSceneElement* current = &element;
    while ( GUCEF_NULL != current )
    {
        const CSceneValue* locked = current->FindProperty( CSceneProperties::Locked );
        if ( GUCEF_NULL != locked && locked->GetBoolean( false ) )
            return true;
        if ( GUCEF_NULL == m_document )
            return false;
        const CSceneValue* layerValue = current->FindProperty( CSceneProperties::Layer );
        UInt64 layerId = 0;
        if ( GUCEF_NULL != layerValue && CSceneId::FromText( layerValue->GetText(), layerId ) )
        {
            const CSceneElement* layer = m_document->FindElement( layerId );
            locked = GUCEF_NULL != layer ? layer->FindProperty( CSceneProperties::Locked ) : GUCEF_NULL;
            if ( GUCEF_NULL != locked && locked->GetBoolean( false ) )
                return true;
        }
        current = 0 != current->GetParentId() ? m_document->FindElement( current->GetParentId() ) : GUCEF_NULL;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CBoardRights
CBoardContext::GetRights( const CSceneElement& element ) const
{GUCEF_TRACE;

    if ( IsLocked( element ) )
        return CBoardRights::MakeReadOnly();
    CBoardRights result( m_rights );
    if ( GUCEF_NULL != m_elementRights )
    {
        const CBoardRights own = m_elementRights->GetElementRights( element );
        result.SetCanMove( result.CanMove() && own.CanMove() );
        result.SetCanCreate( result.CanCreate() && own.CanCreate() );
        result.SetCanEdit( result.CanEdit() && own.CanEdit() );
        result.SetCanConnect( result.CanConnect() && own.CanConnect() );
        result.SetCanDelete( result.CanDelete() && own.CanDelete() );
        result.SetCanReorder( result.CanReorder() && own.CanReorder() );
    }
    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
