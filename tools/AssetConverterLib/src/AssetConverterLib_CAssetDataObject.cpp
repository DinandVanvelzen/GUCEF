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
    : name()
    , kind()
    , className()
    , classPath()
    , sourcePath()
    , payload( "payload", GUCEF_DATATYPE_OBJECT )
    , references()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetDataObject::CAssetDataObject( const CORE::CString& objectName, const CORE::CString& objectKind )
    : name( objectName )
    , kind( objectKind )
    , className()
    , classPath()
    , sourcePath()
    , payload( "payload", GUCEF_DATATYPE_OBJECT )
    , references()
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

    node.SetAttribute( "name", name );
    node.SetAttribute( "kind", kind );
    if ( !className.IsNULLOrEmpty() )
        node.SetAttribute( "className", className );
    if ( !classPath.IsNULLOrEmpty() )
        node.SetAttribute( "classPath", classPath );
    if ( !sourcePath.IsNULLOrEmpty() )
        node.SetAttribute( "sourcePath", sourcePath );
    CORE::CDataNode* payloadNode = node.AddChild( payload );
    if ( GUCEF_NULL == payloadNode )
        return false;
    payloadNode->SetName( "payload" );
    payloadNode->SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( !references.empty() )
        CAssetReference::SerializeList( references, node, "references" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetDataObject::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetDataObject read;
    read.name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    read.kind = node.GetAttributeValueOrChildValueByName( "kind" ).AsString();
    if ( read.name.IsNULLOrEmpty() || read.kind.IsNULLOrEmpty() )
        return false;
    read.className = node.GetAttributeValueOrChildValueByName( "className" ).AsString();
    read.classPath = node.GetAttributeValueOrChildValueByName( "classPath" ).AsString();
    read.sourcePath = node.GetAttributeValueOrChildValueByName( "sourcePath" ).AsString();
    const CORE::CDataNode* payloadNode = node.FindChild( "payload" );
    if ( GUCEF_NULL != payloadNode )
        read.payload = *payloadNode;
    read.payload.SetName( "payload" );
    read.payload.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( !CAssetReference::DeserializeList( node, "references", read.references ) )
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
    document.SetAttribute( "kind", kind );
    document.SetAttribute( "name", name );
    if ( !className.IsNULLOrEmpty() )
        document.SetAttribute( "className", className );
    if ( !sourcePath.IsNULLOrEmpty() )
        document.SetAttribute( "source", sourcePath );
    CORE::CDataNode* payloadNode = document.AddChild( payload );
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
    read.name = document.GetAttributeValueOrChildValueByName( "name" ).AsString();
    read.kind = document.GetAttributeValueOrChildValueByName( "kind" ).AsString();
    if ( read.name.IsNULLOrEmpty() || read.kind.IsNULLOrEmpty() )
        return false;
    read.className = document.GetAttributeValueOrChildValueByName( "className" ).AsString();
    read.sourcePath = document.GetAttributeValueOrChildValueByName( "source" ).AsString();
    const CORE::CDataNode* payloadNode = document.FindChild( "payload" );
    if ( GUCEF_NULL != payloadNode )
        read.payload = *payloadNode;
    read.payload.SetName( "payload" );
    read.payload.SetNodeType( GUCEF_DATATYPE_OBJECT );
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
