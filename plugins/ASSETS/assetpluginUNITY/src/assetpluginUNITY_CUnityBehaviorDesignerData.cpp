/*
 *  assetpluginUNITY: the tasks and variables of a Behavior Designer tree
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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERBINARY_H
#include "assetpluginUNITY_CUnityBehaviorDesignerBinary.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERBINARY_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERBINARY_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#include "assetpluginUNITY_CUnityBehaviorDesignerData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/*-------------------------------------------------------------------------*/

/** The types that the keys of plain properties start with, a longer one before a shorter one that it starts with */
const char* const PlainTypes[] =
{
    "AnimationCurve", "AbortType", "Boolean", "Bounds", "Color", "Double", "GameObject", "Int16", "Int32", "Int64", "LayerMask", "Material", "Matrix4x4",
    "NavMeshAgent", "Object", "Quaternion", "Rect", "ScriptableObject", "Single", "String", "Transform", "UInt32", "UInt64", "Vector2Int", "Vector2", "Vector3Int", "Vector3", "Vector4", GUCEF_NULL
};

/*-------------------------------------------------------------------------*/

bool
ReadPlace( const CORE::CString& text, Float32& x, Float32& y )
{GUCEF_TRACE;

    // "(x,y)"
    CORE::CString numbers = text.RemoveChar( '(' ).RemoveChar( ')' );
    const Int32 comma = numbers.HasChar( ',', true );
    Float64 values[ 2 ] = { 0.0, 0.0 };
    if ( comma <= 0 || !CUnityYamlReader::ParseFloat( numbers.SubstrFromRange( 0, (UInt32) comma ).Trim( true ).Trim( false ), values[ 0 ] ) ||
         !CUnityYamlReader::ParseFloat( numbers.SubstrFromRange( (UInt32) comma + 1, numbers.Length() ).Trim( true ).Trim( false ), values[ 1 ] ) )
        return false;
    x = (Float32) values[ 0 ];
    y = (Float32) values[ 1 ];
    return true;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

const char* const CUnityBehaviorDesignerData::DisabledField = "Disabled";
const char* const CUnityBehaviorDesignerData::AbortField = "abortType";

/*-------------------------------------------------------------------------*/

CUnityBehaviorDesignerData::CUnityBehaviorDesignerData( void )
    : root()
    , detachedTasks()
    , variables()
    , objects()
    , notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorDesignerData::Read( const CORE::CDataNode& taskData, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CDataNode* fields = taskData.FindChild( "fieldSerializationData" );
    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( GUCEF_NULL == fields ? GUCEF_NULL : fields->FindChild( "unityObjects" ), items );
    if ( items.empty() )
        CUnityYamlReader::GetItems( taskData.FindChild( "unityObjects" ), items );
    for ( size_t i=0; i<items.size(); ++i )
    {
        CUnityReference reference;
        reference.Read( items[ i ] );
        objects.push_back( reference );
    }
    const CORE::CString json = CUnityYamlReader::GetString( taskData, "JSONSerialization" );
    return json.IsNULLOrEmpty() ? CUnityBehaviorDesignerBinary::Read( taskData, *this, problem ) : ReadJson( json, problem );
}

/*-------------------------------------------------------------------------*/

void
CUnityBehaviorDesignerData::Place( BEHAVETREE::CBehaveSourceNode& task, const Float32 x, const Float32 y, const BEHAVETREE::CBehaveSourceNode* parent )
{GUCEF_TRACE;

    const bool isRelative = GUCEF_NULL != parent && parent->HasPlace();
    task.SetPlace( isRelative ? parent->GetX() + x : x, isRelative ? parent->GetY() + y : y );
}

/*-------------------------------------------------------------------------*/

void
CUnityBehaviorDesignerData::SplitKey( const CORE::CString& key, const CORE::CDataNode* value, CORE::CString& typeName, CORE::CString& name )
{GUCEF_TRACE;

    typeName.Clear();
    name = key;
    // an array or a generic type says where it ends
    const Int32 array = key.HasSubstr( "[]", false ), generic = key.HasSubstr( "`1", false );
    UInt32 split = array > 0 ? (UInt32) array + 2 : ( generic > 0 ? (UInt32) generic + 2 : 0 );
    if ( 0 == split && GUCEF_NULL != value )
    {
        const CORE::CString valueType = CUnityBehaviorReader::GetShortTypeName( CUnityYamlReader::GetString( *value, "Type" ) );
        if ( !valueType.IsNULLOrEmpty() && key.StartsWith( valueType ) )
            split = valueType.Length();
        else if ( key.EndsWith( "conditionalTask" ) )
            split = key.Length() - 15;
    }
    for ( const char* const* plain = PlainTypes; GUCEF_NULL != *plain && 0 == split; ++plain )
        if ( key.StartsWith( *plain ) )
            split = CORE::CString( *plain ).Length();
    // a property that is named after its type: "Operationoperation"
    if ( 0 == split && 0 == key.Length() % 2 && key.SubstrFromRange( 0, key.Length() / 2 ).Lowercase() == key.SubstrFromRange( key.Length() / 2, key.Length() ).Lowercase() )
        split = key.Length() / 2;
    if ( 0 == split || split >= key.Length() )
        return;
    typeName = key.SubstrFromRange( 0, split );
    name = key.SubstrFromRange( split, key.Length() );
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::CBehaveSourceField
CUnityBehaviorDesignerData::ReadVariable( const CORE::CString& name, const CORE::CDataNode& variable )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveSourceField field( name, CUnityBehaviorReader::GetShortTypeName( CUnityYamlReader::GetString( variable, "Type" ) ), CORE::CVariant() );
    if ( CUnityYamlReader::GetBool( variable, "IsShared", false ) || CUnityYamlReader::GetBool( variable, "IsGlobal", false ) )
        field.SetKeyName( CUnityYamlReader::GetString( variable, "Name" ) );
    for ( UInt32 a=0; a<variable.GetAttCount(); ++a )
        if ( variable.GetAttribute( a )->first.EndsWith( "mValue" ) )
            field.SetValue( variable.GetAttribute( a )->second );
    for ( const CORE::CDataNode* child = variable.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        if ( child->GetName().EndsWith( "mValue" ) && ( child->HasChildren() || child->GetAttCount() > 0 ) )
            field.SetData( *child );
    return field;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaveSourceNodeNoLockPtr
CUnityBehaviorDesignerData::ReadTask( const CORE::CDataNode& task, const BEHAVETREE::CBehaveSourceNode* parent, const UInt32 depth )
{GUCEF_TRACE;

    if ( depth > BEHAVETREE::CBehaveSourceConverter::MaxDepth )
        return BEHAVETREE::TBehaveSourceNodeNoLockPtr();
    BEHAVETREE::TBehaveSourceNodeNoLockPtr node = BEHAVETREE::CBehaveSourceNode::Make( CUnityYamlReader::GetString( task, "Type" ), CUnityYamlReader::GetString( task, "Name" ) );
    if ( node->GetName().IsNULLOrEmpty() )
        node->SetName( CUnityBehaviorReader::GetShortTypeName( node->GetClassName() ) );

    CORE::CString typeName, name;
    for ( UInt32 a=0; a<task.GetAttCount(); ++a )
    {
        const CORE::CString& key = task.GetAttribute( a )->first;
        if ( "Type" == key || "ID" == key || "Name" == key || "Instant" == key )
            continue;
        if ( DisabledField == key )
        {
            node->SetField( BEHAVETREE::CBehaveSourceField( key, "Boolean", task.GetAttribute( a )->second ) );
            continue;
        }
        SplitKey( key, GUCEF_NULL, typeName, name );
        node->SetField( BEHAVETREE::CBehaveSourceField( name, typeName, task.GetAttribute( a )->second ) );
    }
    for ( const CORE::CDataNode* member = task.GetFirstChild(); GUCEF_NULL != member; member = member->GetNext() )
    {
        const CORE::CString& key = member->GetName();
        if ( "NodeData" == key )
        {
            Float32 x = 0.0f, y = 0.0f;
            if ( ReadPlace( CUnityYamlReader::GetString( *member, "Offset" ), x, y ) )
                Place( *node, x, y, parent );
            node->SetComment( CUnityYamlReader::GetString( *member, "Comment" ) );
        }
        else if ( "Children" == key )
        {
            for ( const CORE::CDataNode* child = member->GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
                node->AddChild( ReadTask( *child, &*node, depth + 1 ) );
        }
        else
        {
            SplitKey( key, member, typeName, name );
            if ( CUnityBehaviorReader::GetShortTypeName( CUnityYamlReader::GetString( *member, "Type" ) ).StartsWith( "Shared" ) )
                node->SetField( ReadVariable( name, *member ) );
            else if ( "conditionalTask" == name )
                node->AddCondition( ReadTask( *member, &*node, depth + 1 ) );
            else if ( member->HasChildren() || member->GetAttCount() > 0 )
            {
                BEHAVETREE::CBehaveSourceField field( name, typeName, CORE::CVariant() );
                field.SetData( *member );
                node->SetField( field );
            }
        }
    }
    return node;
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorDesignerData::ReadJson( const CORE::CString& text, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDataNode document;
    CORE::CDynamicBuffer bytes;
    if ( text.ByteSize() > 1 )
        bytes.LinkTo( text.C_String(), text.ByteSize() - 1 );
    if ( !ASSETCONVERTER::CDataFileCodec::FromBuffer( bytes, "object.json", document ) )
    {
        problem = "the JSON text of the tasks cannot be read";
        return false;
    }
    const CORE::CDataNode* entryNode = document.FindChild( "EntryTask" );
    BEHAVETREE::TBehaveSourceNodeNoLockPtr entry;
    if ( GUCEF_NULL != entryNode )
        entry = ReadTask( *entryNode, GUCEF_NULL, 0 );
    const CORE::CDataNode* rootNode = document.FindChild( "RootTask" );
    if ( GUCEF_NULL != rootNode )
        root = ReadTask( *rootNode, entry.IsNULL() ? GUCEF_NULL : &*entry, 0 );
    const CORE::CDataNode* list = document.FindChild( "DetachedTasks" );
    for ( const CORE::CDataNode* task = GUCEF_NULL == list ? GUCEF_NULL : list->GetFirstChild(); GUCEF_NULL != task; task = task->GetNext() )
    {
        const BEHAVETREE::TBehaveSourceNodeNoLockPtr detached = ReadTask( *task, GUCEF_NULL, 0 );
        if ( !detached.IsNULL() )
            detachedTasks.push_back( detached );
    }
    list = document.FindChild( "Variables" );
    for ( const CORE::CDataNode* variable = GUCEF_NULL == list ? GUCEF_NULL : list->GetFirstChild(); GUCEF_NULL != variable; variable = variable->GetNext() )
        variables.push_back( ReadVariable( CUnityYamlReader::GetString( *variable, "Name" ), *variable ) );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace UNITY */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
