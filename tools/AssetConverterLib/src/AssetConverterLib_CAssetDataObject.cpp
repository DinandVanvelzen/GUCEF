/*
 *  AssetConverterLib: library with the asset conversion pipeline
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

#include "AssetConverterLib_CAssetDataObject.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetDataObject::KindEnum = "enum";
const CORE::CString CAssetDataObject::KindStruct = "struct";
const CORE::CString CAssetDataObject::KindObject = "object";
const CORE::CString CAssetDataObject::KindTable = "table";
const CORE::CString CAssetDataObject::KindInputActions = "inputActions";
const CORE::CString CAssetDataObject::KindBehaviorTree = "behaviorTree";
const CORE::CString CAssetDataObject::KindBehaviorTreeView = "behaviorTreeView";
const CORE::CString CAssetDataObject::KindBehaviorTypes = "behaviorTypes";
const CORE::CString CAssetDataObject::KindBlackboard = "blackboard";
const CORE::CString CAssetDataObject::KindEnvQuery = "envQuery";
const CORE::CString CAssetDataObject::KindPhysicalMaterial = "physicalMaterial";
const CORE::CString CAssetDataObject::KindSoundConcurrency = "soundConcurrency";
const CORE::CString CAssetDataObject::KindUiLayout = "uiLayout";
const CORE::CString CAssetDataObject::KindFont = "font";
const CORE::CString CAssetDataObject::KindGraphReport = "graphReport";

const CORE::CString CAssetDataObject::FormatId = "gupassetdata";
const UInt32 CAssetDataObject::FormatVersion = 1;
const CORE::CString CAssetDataObject::FileExtension = "gupassetdata";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetDataObject::CAssetDataObject( void )
    : m_name()
    , m_kind()
    , m_className()
    , m_classPath()
    , m_sourcePath()
    , m_payload( "payload", GUCEF_DATATYPE_OBJECT )
    , m_references()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetDataObject::CAssetDataObject( const CORE::CString& objectName, const CORE::CString& objectKind )
    : m_name( objectName )
    , m_kind( objectKind )
    , m_className()
    , m_classPath()
    , m_sourcePath()
    , m_payload( "payload", GUCEF_DATATYPE_OBJECT )
    , m_references()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetDataObject::IsKnownKind( const CORE::CString& kind )
{GUCEF_TRACE;

    return KindEnum == kind || KindStruct == kind || KindObject == kind || KindTable == kind || KindInputActions == kind ||
           KindBehaviorTree == kind || KindBlackboard == kind || KindEnvQuery == kind || KindPhysicalMaterial == kind ||
           KindSoundConcurrency == kind || KindUiLayout == kind || KindFont == kind || KindGraphReport == kind ||
           IsEditorOnlyKind( kind );
}

/*-------------------------------------------------------------------------*/

bool
CAssetDataObject::IsEditorOnlyKind( const CORE::CString& kind )
{GUCEF_TRACE;

    return KindBehaviorTreeView == kind || KindBehaviorTypes == kind;
}

/*-------------------------------------------------------------------------*/

bool
CAssetDataObject::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", m_name );
    node.SetAttribute( "kind", m_kind );
    if ( !m_className.IsNULLOrEmpty() )
        node.SetAttribute( "className", m_className );
    if ( !m_classPath.IsNULLOrEmpty() )
        node.SetAttribute( "classPath", m_classPath );
    if ( !m_sourcePath.IsNULLOrEmpty() )
        node.SetAttribute( "sourcePath", m_sourcePath );
    CORE::CDataNode* payloadNode = node.AddChild( m_payload );
    if ( GUCEF_NULL == payloadNode )
        return false;
    payloadNode->SetName( "payload" );
    payloadNode->SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( !m_references.empty() )
        CAssetReference::SerializeList( m_references, node, "references" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetDataObject::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetDataObject read;
    read.m_name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    read.m_kind = node.GetAttributeValueOrChildValueByName( "kind" ).AsString();
    if ( read.m_name.IsNULLOrEmpty() || read.m_kind.IsNULLOrEmpty() )
        return false;
    read.m_className = node.GetAttributeValueOrChildValueByName( "className" ).AsString();
    read.m_classPath = node.GetAttributeValueOrChildValueByName( "classPath" ).AsString();
    read.m_sourcePath = node.GetAttributeValueOrChildValueByName( "sourcePath" ).AsString();
    const CORE::CDataNode* payloadNode = node.FindChild( "payload" );
    if ( GUCEF_NULL != payloadNode )
        read.m_payload = *payloadNode;
    read.m_payload.SetName( "payload" );
    read.m_payload.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( !CAssetReference::DeserializeList( node, "references", read.m_references ) )
        return false;
    *this = read;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetDataObject::BuildDocument( CORE::CDataNode& document ) const
{GUCEF_TRACE;

    document = CORE::CDataNode( "document", GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "format", FormatId );
    document.SetAttribute( "version", FormatVersion );
    document.SetAttribute( "kind", m_kind );
    document.SetAttribute( "name", m_name );
    if ( !m_className.IsNULLOrEmpty() )
        document.SetAttribute( "className", m_className );
    if ( !m_sourcePath.IsNULLOrEmpty() )
        document.SetAttribute( "source", m_sourcePath );
    CORE::CDataNode* payloadNode = document.AddChild( m_payload );
    if ( GUCEF_NULL != payloadNode )
    {
        payloadNode->SetName( "payload" );
        payloadNode->SetNodeType( GUCEF_DATATYPE_OBJECT );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetDataObject::ParseDocument( const CORE::CDataNode& document )
{GUCEF_TRACE;

    if ( FormatId != document.GetAttributeValueOrChildValueByName( "format" ).AsString() )
        return false;
    if ( document.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 ) != FormatVersion )
        return false;

    CAssetDataObject read;
    read.m_name = document.GetAttributeValueOrChildValueByName( "name" ).AsString();
    read.m_kind = document.GetAttributeValueOrChildValueByName( "kind" ).AsString();
    if ( read.m_name.IsNULLOrEmpty() || read.m_kind.IsNULLOrEmpty() )
        return false;
    read.m_className = document.GetAttributeValueOrChildValueByName( "className" ).AsString();
    read.m_sourcePath = document.GetAttributeValueOrChildValueByName( "source" ).AsString();
    const CORE::CDataNode* payloadNode = document.FindChild( "payload" );
    if ( GUCEF_NULL != payloadNode )
        read.m_payload = *payloadNode;
    read.m_payload.SetName( "payload" );
    read.m_payload.SetNodeType( GUCEF_DATATYPE_OBJECT );
    *this = read;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetDataObject::SerializeList( const TDataObjectVector& objects, CORE::CDataNode& parent, const char* name )
{GUCEF_TRACE;

    CORE::CDataNode* list = parent.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return;
    for ( size_t i=0; i<objects.size(); ++i )
        objects[ i ].Serialize( *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
}

/*-------------------------------------------------------------------------*/

bool
CAssetDataObject::DeserializeList( const CORE::CDataNode& parent, const char* name, TDataObjectVector& objects )
{GUCEF_TRACE;

    objects.clear();
    const CORE::CDataNode* list = parent.FindChild( name );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetDataObject object;
        if ( object.Deserialize( *entry ) )
            objects.push_back( object );
        else
            ok = false;
    }
    return ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
