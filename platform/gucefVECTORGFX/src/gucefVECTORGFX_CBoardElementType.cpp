/*
 *  gucefVECTORGFX: a type of the elements of a board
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

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#include "gucefVECTORGFX_CBoardElementType.h"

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

const CORE::CString CBoardElementType::ShapeRectangle = "shape.rectangle";
const CORE::CString CBoardElementType::ShapeRounded = "shape.rounded";
const CORE::CString CBoardElementType::ShapeEllipse = "shape.ellipse";
const CORE::CString CBoardElementType::ShapeDiamond = "shape.diamond";
const CORE::CString CBoardElementType::Note = "note";
const CORE::CString CBoardElementType::Text = "text";
const CORE::CString CBoardElementType::Frame = "frame";
const CORE::CString CBoardElementType::Group = "group";
const CORE::CString CBoardElementType::Connector = "connector";
const CORE::CString CBoardElementType::LayerElement = "layer";

/*-------------------------------------------------------------------------*/

CBoardElementType::CBoardElementType( void )
    : m_id()
    , m_version( 1 )
    , m_name()
    , m_category()
    , m_keywords()
    , m_icon()
    , m_colour()
    , m_drawing()
    , m_titleProperty( "name" )
    , m_textProperties()
    , m_properties()
    , m_ports()
    , m_zones()
    , m_sizeRule()
    , m_isNode( false )
    , m_isAttachment( false )
    , m_isContainer( false )
    , m_hiddenFromPalette( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CBoardZone*
CBoardElementType::FindZone( const CORE::CString& zoneId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_zones.size(); ++i )
        if ( m_zones[ i ].GetId() == zoneId )
            return &m_zones[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CSceneValue
CBoardElementType::GetValue( const CSceneElement& element, const CORE::CString& property ) const
{GUCEF_TRACE;

    const CSceneValue* value = element.FindProperty( property );
    if ( GUCEF_NULL != value )
        return *value;
    const CScenePropertyDescriptor* descriptor = m_properties.Find( property );
    return GUCEF_NULL != descriptor ? descriptor->GetDefaultValue() : CSceneValue();
}

/*-------------------------------------------------------------------------*/

void
CBoardElementType::GetPorts( const CSceneElement& element, TBoardPortVector& elementPorts ) const
{GUCEF_TRACE;

    elementPorts.clear();
    for ( size_t i=0; i<m_ports.size(); ++i )
    {
        if ( !m_ports[ i ].GetFromProperty().IsNULLOrEmpty() )
        {
            const CSceneValue value = GetValue( element, m_ports[ i ].GetFromProperty() );
            const bool exists = value.GetBoolean( false ) || 0.0 != value.GetNumber( 0.0 ) || !value.GetText().IsNULLOrEmpty();
            if ( !exists )
                continue;
        }
        elementPorts.push_back( m_ports[ i ] );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
