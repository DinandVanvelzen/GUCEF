/*
 *  gucefVECTORGFX: a change of a scene document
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

#ifndef GUCEF_VECTORGFX_CSCENEID_H
#include "gucefVECTORGFX_CSceneId.h"
#define GUCEF_VECTORGFX_CSCENEID_H
#endif /* GUCEF_VECTORGFX_CSCENEID_H ? */

#ifndef GUCEF_VECTORGFX_CSCENESTORAGE_H
#include "gucefVECTORGFX_CSceneStorage.h"
#define GUCEF_VECTORGFX_CSCENESTORAGE_H
#endif /* GUCEF_VECTORGFX_CSCENESTORAGE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefVECTORGFX_CSceneOperation.h"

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

CSceneOperation::CSceneOperation( void )
    : m_type( SCENEOPERATIONTYPE_BATCH )
    , m_elementId( 0 )
    , m_typeId()
    , m_typeVersion( 1 )
    , m_property()
    , m_value()
    , m_previousValue()
    , m_elements()
    , m_operations()
    , m_label()
    , m_operationId( 0 )
    , m_clientId( 0 )
    , m_clock( 0 )
    , m_baseRevision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneOperation
CSceneOperation::MakeCreate( const CSceneElement& element )
{GUCEF_TRACE;

    CSceneOperation operation;
    operation.m_type = SCENEOPERATIONTYPE_CREATE;
    operation.m_elementId = element.GetId();
    operation.m_typeId = element.GetTypeId();
    operation.m_typeVersion = element.GetTypeVersion();
    operation.m_elements.push_back( element );
    return operation;
}

/*-------------------------------------------------------------------------*/

CSceneOperation
CSceneOperation::MakeSet( UInt64 elementId, const CORE::CString& property, const CSceneValue& value )
{GUCEF_TRACE;

    CSceneOperation operation;
    operation.m_type = SCENEOPERATIONTYPE_SET;
    operation.m_elementId = elementId;
    operation.m_property = property;
    operation.m_value = value;
    return operation;
}

/*-------------------------------------------------------------------------*/

CSceneOperation
CSceneOperation::MakeDelete( UInt64 elementId )
{GUCEF_TRACE;

    CSceneOperation operation;
    operation.m_type = SCENEOPERATIONTYPE_DELETE;
    operation.m_elementId = elementId;
    return operation;
}

/*-------------------------------------------------------------------------*/

CSceneOperation
CSceneOperation::MakeBatch( const CORE::CString& label )
{GUCEF_TRACE;

    CSceneOperation operation;
    operation.m_type = SCENEOPERATIONTYPE_BATCH;
    operation.m_label = label;
    return operation;
}

/*-------------------------------------------------------------------------*/

bool
CSceneOperation::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "op", CORE::CString( SceneOperationTypeToString( m_type ) ) );
    if ( 0 != m_elementId )
        node.SetAttribute( "element", CSceneId::ToText( m_elementId ) );
    if ( 0 != m_operationId )
        node.SetAttribute( "id", CSceneId::ToText( m_operationId ) );
    if ( 0 != m_clientId )
        node.SetAttribute( "client", CORE::ToString( m_clientId ) );
    if ( 0 != m_clock )
        node.SetAttribute( "clock", CORE::ToString( m_clock ) );
    if ( 0 != m_baseRevision )
        node.SetAttribute( "base", CORE::ToString( m_baseRevision ) );
    DrawingWriteText( node, "label", m_label );
    if ( SCENEOPERATIONTYPE_SET == m_type )
    {
        node.SetAttribute( "property", m_property );
        return CSceneStorage::WriteValue( m_value, "value", node ) && CSceneStorage::WriteValue( m_previousValue, "previous", node );
    }
    if ( !m_elements.empty() )
    {
        CORE::CDataNode* list = node.AddChild( "elements", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<m_elements.size(); ++i )
            if ( GUCEF_NULL == list || !CSceneStorage::WriteElement( m_elements[ i ], *list->AddChild( CORE::CString::Empty ) ) )
                return false;
    }
    if ( !m_operations.empty() )
    {
        CORE::CDataNode* list = node.AddChild( "operations", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<m_operations.size(); ++i )
            if ( GUCEF_NULL == list || !m_operations[ i ].Serialize( *list->AddChild( CORE::CString::Empty ) ) )
                return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneOperation::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CSceneOperation read;
    if ( !SceneOperationTypeFromString( DrawingReadText( node, "op" ), read.m_type ) )
        return false;
    if ( node.IsAttribute( "element" ) && !CSceneId::FromText( DrawingReadText( node, "element" ), read.m_elementId ) )
        return false;
    if ( node.IsAttribute( "id" ) && !CSceneId::FromText( DrawingReadText( node, "id" ), read.m_operationId ) )
        return false;
    read.m_clientId = CORE::StringToUInt32( DrawingReadText( node, "client" ), 0 );
    read.m_clock = CORE::StringToUInt64( DrawingReadText( node, "clock" ), 0 );
    read.m_baseRevision = CORE::StringToUInt64( DrawingReadText( node, "base" ), 0 );
    read.m_label = DrawingReadText( node, "label" );
    if ( SCENEOPERATIONTYPE_SET == read.m_type )
    {
        read.m_property = DrawingReadText( node, "property" );
        if ( 0 == read.m_elementId || read.m_property.IsNULLOrEmpty() || !CSceneStorage::ReadValue( node, "value", read.m_value ) ||
             !CSceneStorage::ReadValue( node, "previous", read.m_previousValue ) )
            return false;
    }
    const CORE::CDataNode* list = node.FindChild( "elements" );
    if ( GUCEF_NULL != list )
    {
        CORE::CString reason;
        for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
        {
            CSceneElement element;
            if ( !CSceneStorage::ReadElement( *(*i), element, reason ) )
                return false;
            read.m_elements.push_back( element );
        }
    }
    if ( SCENEOPERATIONTYPE_CREATE == read.m_type )
    {
        if ( read.m_elements.empty() )
            return false;
        read.m_typeId = read.m_elements[ 0 ].GetTypeId();
        read.m_typeVersion = read.m_elements[ 0 ].GetTypeVersion();
    }
    list = node.FindChild( "operations" );
    if ( GUCEF_NULL != list )
    {
        for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
        {
            CSceneOperation operation;
            if ( !operation.Deserialize( *(*i) ) )
                return false;
            read.m_operations.push_back( operation );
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

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
