/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEDOCUMENTFILE_H
#include "gucefBEHAVETREE_CBehaveDocumentFile.h"
#define GUCEF_BEHAVETREE_CBEHAVEDOCUMENTFILE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEDOCUMENTFILE_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#include "gucefBEHAVETREE_CBehaveEnumNames.h"
#define GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefBEHAVETREE_CBehaveViewData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CBehaveViewData::FormatName = "gupbtview";
const CString CBehaveViewData::FileExtension = ".gupbtview";
const CString CBehaveViewData::DefaultCodecName = "json";
const UInt32 CBehaveViewData::FormatVersion = 1;

/*-------------------------------------------------------------------------*/

CBehaveViewData::CBehaveViewData( void )
    : CORE::CIConfigurable()
    , m_treeName()
    , m_isPlacedManually( false )
    , m_nodes()
    , m_notes()
    , m_parkedNodes()
    , m_viewX( 0.0f )
    , m_viewY( 0.0f )
    , m_zoom( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaveViewData::~CBehaveViewData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBehaveViewData::SetTreeName( const CString& treeName )
{GUCEF_TRACE;

    m_treeName = treeName;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewData::SetPlacedManually( const bool isPlacedManually )
{GUCEF_TRACE;

    m_isPlacedManually = isPlacedManually;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewData::SetView( const Float32 x, const Float32 y, const Float32 zoom )
{GUCEF_TRACE;

    m_viewX = x;
    m_viewY = y;
    m_zoom = zoom;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveViewData::GetTreeName( void ) const
{GUCEF_TRACE;

    return m_treeName;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewData::IsPlacedManually( void ) const
{GUCEF_TRACE;

    return m_isPlacedManually;
}

/*-------------------------------------------------------------------------*/

const CBehaveViewData::TNodeVector&
CBehaveViewData::GetNodes( void ) const
{GUCEF_TRACE;

    return m_nodes;
}

/*-------------------------------------------------------------------------*/

const CBehaveViewData::TNoteVector&
CBehaveViewData::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/

const CBehaveViewData::TParkedNodeVector&
CBehaveViewData::GetParkedNodes( void ) const
{GUCEF_TRACE;

    return m_parkedNodes;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveViewData::GetViewX( void ) const
{GUCEF_TRACE;

    return m_viewX;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveViewData::GetViewY( void ) const
{GUCEF_TRACE;

    return m_viewY;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveViewData::GetZoom( void ) const
{GUCEF_TRACE;

    return m_zoom;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewData::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_nodes.empty() && m_notes.empty() && m_parkedNodes.empty();
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewData::AddNode( const CBehaveViewNode& value )
{GUCEF_TRACE;

    m_nodes.push_back( value );
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewData::AddNote( const CBehaveViewNote& value )
{GUCEF_TRACE;

    m_notes.push_back( value );
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewData::AddParkedNode( const CBehaveViewParkedNode& value )
{GUCEF_TRACE;

    m_parkedNodes.push_back( value );
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewData::AddFromTree( const TBehaviorTreeNodeDefinitionNoLockPtr& root, const TPlaceMap& places, const TTextMap& texts )
{GUCEF_TRACE;

    if ( !root.IsNULL() )
        AddFromNode( *root.GetPointer(), "0", places, texts );
    if ( !m_nodes.empty() )
        m_isPlacedManually = true;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewData::AddFromNode( const CBehaviorTreeNodeDefinition& node, const CString& path, const TPlaceMap& places, const TTextMap& texts )
{GUCEF_TRACE;

    const CString typeName = CBehaveEnumNames::ToString( node.GetNodeType() );
    TPlaceMap::const_iterator place = places.find( &node );
    if ( place != places.end() )
    {
        CBehaveViewNode viewNode( (*place).second );
        viewNode.SetPath( path );
        viewNode.SetNodeTypeName( typeName );
        viewNode.SetName( node.GetName() );
        viewNode.SetClassName( node.GetClassName() );
        m_nodes.push_back( viewNode );
    }
    TTextMap::const_iterator text = texts.find( &node );
    if ( text != texts.end() && !(*text).second.IsNULLOrEmpty() )
    {
        CBehaveViewNote note;
        note.SetPath( path );
        note.SetNodeTypeName( typeName );
        note.SetName( node.GetName() );
        note.SetClassName( node.GetClassName() );
        note.SetText( (*text).second );
        m_notes.push_back( note );
    }
    const CBehaviorTreeNodeDefinition::TChildVector& children = node.GetChildren();
    for ( size_t i=0; i<children.size(); ++i )
        if ( !children[ i ].IsNULL() )
            AddFromNode( *children[ i ].GetPointer(), path + "/" + CORE::UInt32ToString( (UInt32) i ), places, texts );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewData::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    const CORE::CDataNode& document = CBehaveDocumentFile::FindDocument( config );
    if ( CBehaveConfigSupport::ReadString( document, "format" ) != FormatName )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CBehaveViewData: the document does not have the format \"" << FormatName << "\"" );
        return false;
    }
    CBehaveViewData parsed;
    parsed.m_treeName = CBehaveConfigSupport::ReadString( document, "tree" );
    parsed.m_isPlacedManually = CBehaveConfigSupport::ReadString( document, "placement", "default" ) == "manual";
    const CORE::CDataNode* nodesNode = document.FindChild( "nodes" );
    if ( GUCEF_NULL != nodesNode )
    {
        for ( CORE::CDataNode::const_iterator i = nodesNode->ConstBegin(); i != nodesNode->ConstEnd(); ++i )
        {
            CBehaveViewNode item;
            if ( !item.Deserialize( *(*i) ) )
                return false;
            parsed.m_nodes.push_back( item );
        }
    }
    const CORE::CDataNode* notesNode = document.FindChild( "notes" );
    if ( GUCEF_NULL != notesNode )
    {
        for ( CORE::CDataNode::const_iterator i = notesNode->ConstBegin(); i != notesNode->ConstEnd(); ++i )
        {
            CBehaveViewNote item;
            if ( !item.Deserialize( *(*i) ) )
                return false;
            parsed.m_notes.push_back( item );
        }
    }
    const CORE::CDataNode* parkedNodesNode = document.FindChild( "parked" );
    if ( GUCEF_NULL != parkedNodesNode )
    {
        for ( CORE::CDataNode::const_iterator i = parkedNodesNode->ConstBegin(); i != parkedNodesNode->ConstEnd(); ++i )
        {
            CBehaveViewParkedNode item;
            if ( !item.Deserialize( *(*i) ) )
                return false;
            parsed.m_parkedNodes.push_back( item );
        }
    }
    const CORE::CDataNode* viewNode = document.FindChild( "view" );
    if ( GUCEF_NULL != viewNode )
    {
        parsed.m_viewX = CBehaveConfigSupport::ReadFloat( *viewNode, "x", 0.0f );
        parsed.m_viewY = CBehaveConfigSupport::ReadFloat( *viewNode, "y", 0.0f );
        parsed.m_zoom = CBehaveConfigSupport::ReadFloat( *viewNode, "zoom", 1.0f );
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewData::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    if ( !config.SetAttribute( "format", FormatName ) || !config.SetAttribute( "version", FormatVersion ) ||
         !CBehaveConfigSupport::WriteString( config, "tree", m_treeName ) ||
         !config.SetAttribute( "placement", CString( m_isPlacedManually ? "manual" : "default" ) ) )
        return false;
    if ( !m_nodes.empty() )
    {
        CORE::CDataNode* listNode = config.AddChild( "nodes", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == listNode )
            return false;
        for ( size_t i=0; i<m_nodes.size(); ++i )
        {
            CORE::CDataNode* itemNode = listNode->AddChild( "node", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == itemNode || !m_nodes[ i ].Serialize( *itemNode ) )
                return false;
        }
    }
    if ( !m_notes.empty() )
    {
        CORE::CDataNode* listNode = config.AddChild( "notes", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == listNode )
            return false;
        for ( size_t i=0; i<m_notes.size(); ++i )
        {
            CORE::CDataNode* itemNode = listNode->AddChild( "note", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == itemNode || !m_notes[ i ].Serialize( *itemNode ) )
                return false;
        }
    }
    if ( !m_parkedNodes.empty() )
    {
        CORE::CDataNode* listNode = config.AddChild( "parked", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == listNode )
            return false;
        for ( size_t i=0; i<m_parkedNodes.size(); ++i )
        {
            CORE::CDataNode* itemNode = listNode->AddChild( "parkedNode", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == itemNode || !m_parkedNodes[ i ].Serialize( *itemNode ) )
                return false;
        }
    }
    if ( 0.0f != m_viewX || 0.0f != m_viewY || 1.0f != m_zoom )
    {
        CORE::CDataNode* viewNode = config.AddChild( "view", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == viewNode || !viewNode->SetAttribute( "x", m_viewX ) || !viewNode->SetAttribute( "y", m_viewY ) || !viewNode->SetAttribute( "zoom", m_zoom ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CBehaveViewData::MakeFileName( const CString& name, const CString& codecName )
{GUCEF_TRACE;

    return CBehaveDocumentFile::MakeFileName( name, FileExtension, codecName );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewData::LoadFromFile( const CString& path )
{GUCEF_TRACE;

    CORE::CDataNode document;
    return CBehaveDocumentFile::LoadTree( path, document ) && LoadConfig( document );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewData::SaveToFile( const CString& path ) const
{GUCEF_TRACE;

    CORE::CDataNode document;
    return SaveConfig( document ) && CBehaveDocumentFile::StoreTree( path, document );
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveViewData::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString typeName = "GUCEF::BEHAVETREE::CBehaveViewData";
    return typeName;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewData::operator!=( const CBehaveViewData& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewData::operator==( const CBehaveViewData& other ) const
{GUCEF_TRACE;

    if ( m_treeName != other.m_treeName || m_isPlacedManually != other.m_isPlacedManually || m_viewX != other.m_viewX || m_viewY != other.m_viewY ||
         m_zoom != other.m_zoom || m_nodes.size() != other.m_nodes.size() || m_notes.size() != other.m_notes.size() ||
         m_parkedNodes.size() != other.m_parkedNodes.size() )
        return false;
    for ( size_t i=0; i<m_nodes.size(); ++i )
        if ( m_nodes[ i ] != other.m_nodes[ i ] )
            return false;
    for ( size_t i=0; i<m_notes.size(); ++i )
        if ( m_notes[ i ] != other.m_notes[ i ] )
            return false;
    for ( size_t i=0; i<m_parkedNodes.size(); ++i )
        if ( m_parkedNodes[ i ] != other.m_parkedNodes[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
