/*
 *  gucefVECTORGFX: describes a property of a type of elements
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

#ifndef GUCEF_VECTORGFX_DRAWINGIO_H
#include "gucefVECTORGFX_DrawingIo.h"
#define GUCEF_VECTORGFX_DRAWINGIO_H
#endif /* GUCEF_VECTORGFX_DRAWINGIO_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefVECTORGFX_CScenePropertyDescriptor.h"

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

CScenePropertyDescriptor::CScenePropertyDescriptor( void )
    : m_name()
    , m_displayName()
    , m_description()
    , m_type( SCENEVALUETYPE_TEXT )
    , m_defaultValue()
    , m_editor()
    , m_choices()
    , m_minimum( 0.0 )
    , m_maximum( 0.0 )
    , m_readOnly( false )
    , m_changesSize( false )
    , m_changesPorts( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CScenePropertyDescriptor::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", m_name );
    DrawingWriteText( node, "displayName", m_displayName );
    DrawingWriteText( node, "description", m_description );
    node.SetAttribute( "type", CORE::CString( SceneValueTypeToString( m_type ) ) );
    DrawingWriteText( node, "editor", m_editor );
    if ( SCENEVALUETYPE_NONE != m_defaultValue.GetType() )
    {
        if ( GUCEF_NULL != m_defaultValue.GetNode() )
        {
            CORE::CDataNode* child = node.AddChild( *m_defaultValue.GetNode() );
            if ( GUCEF_NULL == child )
                return false;
            child->SetName( "default" );
        }
        else
        {
            node.SetAttribute( "default", m_defaultValue.ToText() );
        }
    }
    if ( !m_choices.empty() && !node.SetValuesOfChildByName( "choices", m_choices ) )
        return false;
    if ( m_maximum > m_minimum )
    {
        node.SetAttribute( "minimum", CORE::Float64ToRoundTripString( m_minimum ) );
        node.SetAttribute( "maximum", CORE::Float64ToRoundTripString( m_maximum ) );
    }
    node.SetAttribute( "readOnly", m_readOnly );
    node.SetAttribute( "changesSize", m_changesSize );
    return node.SetAttribute( "changesPorts", m_changesPorts );
}

/*-------------------------------------------------------------------------*/

bool
CScenePropertyDescriptor::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CScenePropertyDescriptor read;
    read.m_name = DrawingReadText( node, "name" );
    if ( read.m_name.IsNULLOrEmpty() || !SceneValueTypeFromString( DrawingReadText( node, "type", "text" ), read.m_type ) )
        return false;
    read.m_displayName = DrawingReadText( node, "displayName" );
    read.m_description = DrawingReadText( node, "description" );
    read.m_editor = DrawingReadText( node, "editor" );
    const CORE::CDataNode* defaultNode = node.FindChild( "default" );
    if ( SCENEVALUETYPE_NODE == read.m_type && GUCEF_NULL != defaultNode )
        read.m_defaultValue = CSceneValue::FromNode( *defaultNode );
    else
    if ( node.IsAttribute( "default" ) && !CSceneValue::Parse( read.m_type, DrawingReadText( node, "default" ), read.m_defaultValue ) )
        return false;
    node.GetValuesOfChildByName( "choices", read.m_choices );
    if ( node.IsAttribute( "minimum" ) && !CORE::TryParseFloat64Invariant( DrawingReadText( node, "minimum" ), read.m_minimum ) )
        return false;
    if ( node.IsAttribute( "maximum" ) && !CORE::TryParseFloat64Invariant( DrawingReadText( node, "maximum" ), read.m_maximum ) )
        return false;
    read.m_readOnly = node.GetAttributeValue( "readOnly", false ).AsBool( false );
    read.m_changesSize = node.GetAttributeValue( "changesSize", false ).AsBool( false );
    read.m_changesPorts = node.GetAttributeValue( "changesPorts", false ).AsBool( false );
    *this = read;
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
