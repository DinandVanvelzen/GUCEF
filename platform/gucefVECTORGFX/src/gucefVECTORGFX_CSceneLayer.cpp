/*
 *  gucefVECTORGFX: a named layer of a scene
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

#ifndef GUCEF_VECTORGFX_CDRAWINGVALUE_H
#include "gucefVECTORGFX_CDrawingValue.h"
#define GUCEF_VECTORGFX_CDRAWINGVALUE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGVALUE_H ? */

#ifndef GUCEF_VECTORGFX_DRAWINGIO_H
#include "gucefVECTORGFX_DrawingIo.h"
#define GUCEF_VECTORGFX_DRAWINGIO_H
#endif /* GUCEF_VECTORGFX_DRAWINGIO_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEID_H
#include "gucefVECTORGFX_CSceneId.h"
#define GUCEF_VECTORGFX_CSCENEID_H
#endif /* GUCEF_VECTORGFX_CSCENEID_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H
#include "gucefVECTORGFX_CBoardElementType.h"
#define GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H
#endif /* GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#include "gucefVECTORGFX_CSceneLayer.h"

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

CSceneLayer::CSceneLayer( void )
    : m_id()
    , m_name()
    , m_visible( true )
    , m_locked( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSceneLayer::FromElement( const CSceneElement& element, CSceneLayer& layer )
{GUCEF_TRACE;

    if ( element.GetTypeId() != CBoardElementType::LayerElement )
        return false;
    const CSceneValue* nameValue = element.FindProperty( CSceneProperties::Name );
    const CSceneValue* visibleValue = element.FindProperty( CSceneProperties::Visible );
    const CSceneValue* lockedValue = element.FindProperty( CSceneProperties::Locked );
    layer.m_id = CSceneId::ToText( element.GetId() );
    layer.m_name = GUCEF_NULL != nameValue ? nameValue->GetText() : CORE::CString();
    layer.m_visible = GUCEF_NULL == visibleValue || visibleValue->GetBoolean( true );
    layer.m_locked = GUCEF_NULL != lockedValue && lockedValue->GetBoolean( false );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSceneLayer::GetLayers( const CSceneDocument& document, GUCEF::vector< CSceneLayer >& layers )
{GUCEF_TRACE;

    layers.clear();
    GUCEF::vector< UInt64 > ids;
    document.GetChildren( 0, ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const CSceneElement* element = document.FindElement( ids[ i ] );
        CSceneLayer layer;
        if ( GUCEF_NULL != element && FromElement( *element, layer ) )
            layers.push_back( layer );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSceneLayer::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    return node.SetAttribute( "id", m_id ) && node.SetAttribute( "name", m_name ) &&
           node.SetAttribute( "visible", m_visible ) && node.SetAttribute( "locked", m_locked );
}

/*-------------------------------------------------------------------------*/

bool
CSceneLayer::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    if ( !node.IsAttribute( "id" ) )
        return false;
    m_id = DrawingReadText( node, "id" );
    m_name = DrawingReadText( node, "name" );
    m_visible = node.GetAttributeValue( "visible", true ).AsBool( true );
    m_locked = node.GetAttributeValue( "locked", false ).AsBool( false );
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
