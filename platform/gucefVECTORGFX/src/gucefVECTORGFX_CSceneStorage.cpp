/*
 *  gucefVECTORGFX: the file form of a scene document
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

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_DRAWINGIO_H
#include "gucefVECTORGFX_DrawingIo.h"
#define GUCEF_VECTORGFX_DRAWINGIO_H
#endif /* GUCEF_VECTORGFX_DRAWINGIO_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGLOADER_H
#include "gucefVECTORGFX_CDrawingLoader.h"
#define GUCEF_VECTORGFX_CDRAWINGLOADER_H
#endif /* GUCEF_VECTORGFX_CDRAWINGLOADER_H ? */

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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefVECTORGFX_CSceneStorage.h"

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

const CORE::CString CSceneStorage::FormatName = "gupboard";
const UInt32 CSceneStorage::FormatVersion;
const CORE::CString CSceneStorage::FileExtension = "gupboard";

/*-------------------------------------------------------------------------*/

namespace {

/** The child that holds the properties of a type of values */
const char*
GroupName( ESceneValueType type )
{
    switch ( type )
    {
        case SCENEVALUETYPE_BOOLEAN:    return "booleans";
        case SCENEVALUETYPE_NUMBER:     return "numbers";
        case SCENEVALUETYPE_TEXT:       return "texts";
        case SCENEVALUETYPE_PAIR:       return "pairs";
        case SCENEVALUETYPE_NODE:       return "nodes";
        default:                        return "";
    }
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
IsGroupName( const CORE::CString& name )
{
    for ( Int32 type = SCENEVALUETYPE_BOOLEAN; type < SCENEVALUETYPE_COUNT; ++type )
        if ( name == GroupName( (ESceneValueType) type ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
CSceneStorage::WriteValue( const CSceneValue& value, const CORE::CString& name, CORE::CDataNode& node )
{GUCEF_TRACE;

    if ( SCENEVALUETYPE_NONE == value.GetType() )
        return true;
    if ( GUCEF_NULL != value.GetNode() )
    {
        CORE::CDataNode* child = node.AddChild( *value.GetNode() );
        if ( GUCEF_NULL == child )
            return false;
        child->SetName( name );
        return true;
    }
    return node.SetAttribute( name + "Type", CORE::CString( SceneValueTypeToString( value.GetType() ) ) ) &&
           node.SetAttribute( name, value.ToText() );
}

/*-------------------------------------------------------------------------*/

bool
CSceneStorage::ReadValue( const CORE::CDataNode& node, const CORE::CString& name, CSceneValue& value )
{GUCEF_TRACE;

    value = CSceneValue();
    const CORE::CString typeName = name + "Type";
    if ( node.IsAttribute( typeName ) )
    {
        ESceneValueType type = SCENEVALUETYPE_NONE;
        return SceneValueTypeFromString( node.GetAttributeValue( typeName ).AsString(), type ) &&
               CSceneValue::Parse( type, node.GetAttributeValue( name ).AsString(), value );
    }
    const CORE::CDataNode* child = node.FindChild( name );
    if ( GUCEF_NULL != child )
        value = CSceneValue::FromNode( *child );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneStorage::WriteElement( const CSceneElement& element, CORE::CDataNode& node )
{GUCEF_TRACE;

    const TScenePropertyMap& properties = element.GetProperties();
    TScenePropertyMap::const_iterator members = properties.find( CSceneProperties::FileMembers );
    if ( members != properties.end() && GUCEF_NULL != (*members).second.GetNode() )
        node = *(*members).second.GetNode();
    node.SetAttribute( "id", CSceneId::ToText( element.GetId() ) );
    node.SetAttribute( "type", element.GetTypeId() );
    if ( 1 != element.GetTypeVersion() )
        node.SetAttribute( "typeVersion", CORE::ToString( element.GetTypeVersion() ) );
    for ( TScenePropertyMap::const_iterator i = properties.begin(); i != properties.end(); ++i )
    {
        if ( i == members )
            continue;
        const CSceneValue& value = (*i).second;
        CORE::CDataNode* group = node.FindOrAddChild( GroupName( value.GetType() ) );
        if ( GUCEF_NULL == group )
            return false;
        if ( GUCEF_NULL != value.GetNode() )
        {
            CORE::CDataNode* child = group->AddChild( *value.GetNode() );
            if ( GUCEF_NULL == child )
                return false;
            child->SetName( (*i).first );
        }
        else
        {
            group->SetAttribute( (*i).first, value.ToText() );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneStorage::ReadElement( const CORE::CDataNode& node, CSceneElement& element, CORE::CString& reason )
{GUCEF_TRACE;

    UInt64 id = 0;
    if ( !CSceneId::FromText( DrawingReadText( node, "id" ), id ) || 0 == id )
    {
        reason = "An element has no valid id: \"" + DrawingReadText( node, "id" ) + "\"";
        return false;
    }
    CSceneElement read( id, DrawingReadText( node, "type" ) );
    read.SetTypeVersion( CORE::StringToUInt32( DrawingReadText( node, "typeVersion" ), 1 ) );
    for ( Int32 index = SCENEVALUETYPE_BOOLEAN; index < SCENEVALUETYPE_NODE; ++index )
    {
        const ESceneValueType type = (ESceneValueType) index;
        const CORE::CDataNode* group = node.FindChild( GroupName( type ) );
        if ( GUCEF_NULL == group )
            continue;
        for ( CORE::CDataNode::TAttributeMap::const_iterator i = group->AttributeBegin(); i != group->AttributeEnd(); ++i )
        {
            CSceneValue value;
            if ( !CSceneValue::Parse( type, (*i).second.AsString(), value ) )
            {
                reason = "The property \"" + (*i).first + "\" of the element " + CSceneId::ToText( id ) + " is no value of the type " + SceneValueTypeToString( type );
                return false;
            }
            read.SetProperty( (*i).first, value );
        }
    }
    const CORE::CDataNode* nodes = node.FindChild( GroupName( SCENEVALUETYPE_NODE ) );
    if ( GUCEF_NULL != nodes )
        for ( CORE::CDataNode::const_iterator i = nodes->ConstBegin(); i != nodes->ConstEnd(); ++i )
            read.SetProperty( (*i)->GetName(), CSceneValue::FromNode( *(*i) ) );

    // what else the file has is kept for the next one
    CORE::CDataNode members;
    for ( CORE::CDataNode::TAttributeMap::const_iterator i = node.AttributeBegin(); i != node.AttributeEnd(); ++i )
        if ( (*i).first != "id" && (*i).first != "type" && (*i).first != "typeVersion" )
            members.SetAttribute( (*i).first, (*i).second );
    for ( CORE::CDataNode::const_iterator i = node.ConstBegin(); i != node.ConstEnd(); ++i )
        if ( !IsGroupName( (*i)->GetName() ) )
            members.AddChild( *(*i) );
    if ( members.GetAttCount() > 0 || members.HasChildren() )
        read.SetProperty( CSceneProperties::FileMembers, CSceneValue::FromNode( members ) );
    element = read;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneStorage::ToNode( const CSceneDocument& document, CORE::CDataNode& node )
{GUCEF_TRACE;

    node = document.GetFileMembers();
    CORE::CDataNode* list = node.AddChild( "elements", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return false;
    GUCEF::vector< UInt64 > ids;
    document.GetElementIds( ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        CORE::CDataNode* child = list->AddChild( CORE::CString::Empty );
        if ( GUCEF_NULL == child || !WriteElement( *document.FindElement( ids[ i ] ), *child ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneStorage::FromNode( const CORE::CDataNode& node, CSceneDocument& document, CORE::CString& reason )
{GUCEF_TRACE;

    TSceneElementVector elements;
    const CORE::CDataNode* list = node.FindChild( "elements" );
    if ( GUCEF_NULL != list )
    {
        for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
        {
            CSceneElement element;
            if ( !ReadElement( *(*i), element, reason ) )
                return false;
            elements.push_back( element );
        }
    }
    CORE::CDataNode members;
    for ( CORE::CDataNode::TAttributeMap::const_iterator i = node.AttributeBegin(); i != node.AttributeEnd(); ++i )
        if ( (*i).first != "format" && (*i).first != "version" && (*i).first != "elements" )
            members.SetAttribute( (*i).first, (*i).second );
    for ( CORE::CDataNode::const_iterator i = node.ConstBegin(); i != node.ConstEnd(); ++i )
        if ( *i != list )
            members.AddChild( *(*i) );
    return document.Reset( elements, members, reason );
}

/*-------------------------------------------------------------------------*/

bool
CSceneStorage::ToJson( const CORE::CDataNode& node, CORE::CString& text )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) || codec.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SceneStorage: The codec plugin for JSON is not loaded" );
        return false;
    }
    CORE::CDynamicBuffer buffer;
    CORE::CDynamicBufferAccess access( &buffer, false );
    if ( !codec->StoreDataTree( &node, &access ) )
        return false;
    text.Set( reinterpret_cast< const char* >( buffer.GetConstBufferPtr() ), buffer.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneStorage::FromJson( const CORE::CString& text, CORE::CDataNode& node )
{GUCEF_TRACE;

    const UInt32 size = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    return size > 0 && '<' != *text.C_String() && CDrawingLoader::ParseDocument( text.C_String(), size, node );
}

/*-------------------------------------------------------------------------*/

bool
CSceneStorage::Save( const CORE::CString& vfsPath, const CSceneDocument& document )
{GUCEF_TRACE;

    CORE::CDataNode node;
    if ( !ToNode( document, node ) )
        return false;
    node.SetAttribute( "format", FormatName );
    node.SetAttribute( "version", CORE::ToString( FormatVersion ) );
    CORE::CString text;
    if ( !ToJson( node, text ) )
        return false;
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( text.ByteSize() - 1, text.C_String() );
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFileAtomically( vfsPath, buffer, true ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SceneStorage: Cannot write the board " << vfsPath );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneStorage::Load( const CORE::CString& vfsPath, CSceneDocument& document, CORE::CString& reason )
{GUCEF_TRACE;

    CORE::CDataNode node;
    if ( !CDrawingLoader::LoadDocument( vfsPath, node ) )
    {
        reason = "The file " + vfsPath + " cannot be read";
        return false;
    }
    if ( DrawingReadText( node, "format" ) != FormatName )
    {
        reason = "The file " + vfsPath + " is no board";
        return false;
    }
    if ( CORE::StringToUInt32( DrawingReadText( node, "version" ), 0 ) > FormatVersion )
    {
        reason = "The file " + vfsPath + " was made by a newer version";
        return false;
    }
    return FromNode( node, document, reason );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
