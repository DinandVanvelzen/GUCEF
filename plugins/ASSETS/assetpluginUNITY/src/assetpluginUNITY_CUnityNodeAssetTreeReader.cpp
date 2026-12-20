/*
 *  assetpluginUNITY: converts behavior trees whose nodes are objects or components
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYMANAGEDREFERENCES_H
#include "assetpluginUNITY_CUnityManagedReferences.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYMANAGEDREFERENCES_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYMANAGEDREFERENCES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#include "assetpluginUNITY_CUnityYamlFile.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#include "gucefBEHAVETREE_CBehaveBuiltInTasks.h"
#define GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H ? */

#include "assetpluginUNITY_CUnityNodeAssetTreeReader.h"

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

bool
IsWord( const CORE::CString& text, const char* const* words )
{GUCEF_TRACE;

    for ( ; GUCEF_NULL != *words; ++words )
        if ( text == *words )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The class name in lower case without the word for a node: "SequencerNode" is "sequencer" */
CORE::CString
GetKind( const CORE::CString& className )
{GUCEF_TRACE;

    CORE::CString kind = CUnityBehaviorReader::GetShortTypeName( className ).Lowercase();
    static const char* const suffixes[] = { "node", "composite", "decorator", "action", "task" };
    for ( UInt32 i=0; i<5; ++i )
    {
        const CORE::CString suffix = suffixes[ i ];
        if ( kind.EndsWith( suffix ) && kind.Length() > suffix.Length() )
            kind = kind.SubstrFromRange( 0, kind.Length() - suffix.Length() );
    }
    return kind;
}

/*-------------------------------------------------------------------------*/

/** The first of the properties that a node has, empty for none */
CORE::CString
FindName( const BEHAVETREE::CBehaveSourceNode& source, const char* const* names )
{GUCEF_TRACE;

    for ( ; GUCEF_NULL != *names; ++names )
        if ( source.HasField( *names ) )
            return *names;
    return CORE::CString::Empty;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CUnityNodeAssetTreeReader::CNodeObject::CNodeObject( void )
    : body( GUCEF_NULL )
    , className()
    , name()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityNodeAssetTreeReader::CUnityNodeAssetTreeReader( CUnityProject& project, BEHAVETREE::CBehaveTreeImport& result, const CUnityYamlFile& file, const CUnityManagedReferences& objects )
    : CUnityBehaviorReader( project, result )
    , m_file( file )
    , m_objects( objects )
    , m_read()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityNodeAssetTreeReader::~CUnityNodeAssetTreeReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CUnityNodeAssetTreeReader::FindRootMember( const CORE::CDataNode& body )
{GUCEF_TRACE;

    static const char* const members[] = { "rootNode", "m_rootNode", "m_RootNode", "_rootNode", "RootNode", "root", "m_root", "m_Root", "_root", "Root", GUCEF_NULL };
    for ( const char* const* member = members; GUCEF_NULL != *member; ++member )
    {
        const CORE::CDataNode* node = body.FindChild( *member );
        if ( GUCEF_NULL != node && ( node->IsAttribute( "fileID" ) || node->IsAttribute( "rid" ) ) )
            return node;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CUnityNodeAssetTreeReader::IsNodeBody( const CORE::CDataNode& body )
{GUCEF_TRACE;

    static const char* const members[] = { "child", "children", "m_child", "m_children", "_child", "_children", "m_Child", "m_Children", "Child", "Children", GUCEF_NULL };
    for ( const char* const* member = members; GUCEF_NULL != *member; ++member )
        if ( GUCEF_NULL != body.FindChild( *member ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnityNodeAssetTreeReader::IsTreeFile( const CUnityYamlFile& file )
{GUCEF_TRACE;

    for ( UInt32 d=0; d<file.GetDocumentCount(); ++d )
    {
        const CORE::CDataNode& body = file.GetDocument( d ).body;
        const CORE::CDataNode* root = FindRootMember( body );
        if ( GUCEF_NULL == root || "MonoBehaviour" != file.GetDocument( d ).typeName )
            continue;
        if ( root->IsAttribute( "rid" ) )
        {
            const CUnityManagedReferences objects( body );
            const CORE::CDataNode* node = objects.GetData( CUnityManagedReferences::GetId( root ) );
            if ( GUCEF_NULL != node && IsNodeBody( *node ) )
                return true;
            continue;
        }
        CUnityReference reference;
        const CUnityYamlDocument* node = reference.Read( root ) && reference.IsLocal() && !reference.IsNull() ? file.FindDocument( reference.fileId ) : GUCEF_NULL;
        if ( GUCEF_NULL != node && IsNodeBody( node->body ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnityNodeAssetTreeReader::FindNode( const CORE::CDataNode* reference, CNodeObject& node )
{GUCEF_TRACE;

    if ( GUCEF_NULL == reference )
        return false;
    if ( reference->IsAttribute( "rid" ) )
    {
        const Int64 id = CUnityManagedReferences::GetId( reference );
        node.body = m_objects.GetData( id );
        node.className = m_objects.GetFullClassName( id );
        node.name = GUCEF_NULL == node.body ? CORE::CString::Empty : CUnityYamlReader::GetString( *node.body, "name" );
        return GUCEF_NULL != node.body;
    }
    CUnityReference object;
    const CUnityYamlDocument* document = object.Read( reference ) && object.IsLocal() && !object.IsNull() ? m_file.FindDocument( object.fileId ) : GUCEF_NULL;
    if ( GUCEF_NULL == document )
        return false;
    node.body = &document->body;
    node.name = CUnityYamlReader::GetString( document->body, "m_Name" );

    // the class is that of the script, the editor writes its name in a newer file
    CORE::CString path;
    const CUnityReference script = CUnityReference::Get( document->body, "m_Script" );
    const CORE::CString identifier = CUnityYamlReader::GetString( document->body, "m_EditorClassIdentifier" );
    const Int32 split = identifier.HasSubstr( "::", false );
    if ( split >= 0 )
        node.className = identifier.SubstrFromRange( (UInt32) split + 2, identifier.Length() );
    else if ( !script.IsNull() && GetProject().ResolveGuid( script.guid, path ) )
    {
        node.className = ASSETCONVERTER::CVfsPaths::StemOf( path );
        GetProject().AddDependency( path );
    }
    else
    {
        // the name of a node is that of its class unless someone changed it
        node.className = node.name.IsNULLOrEmpty() ? script.guid : node.name.RemoveChar( ' ' );
        GetResult().AddNote( "The script of the node " + node.name + " is not in the pack: the name of the node is taken for that of its class" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaveSourceNodeNoLockPtr
CUnityNodeAssetTreeReader::ReadNode( const CNodeObject& object, const UInt32 depth )
{GUCEF_TRACE;

    static const char* const childNames[] = { "child", "m_child", "_child", "m_Child", "Child", GUCEF_NULL };
    static const char* const listNames[] = { "children", "m_children", "_children", "m_Children", "Children", GUCEF_NULL };
    static const char* const skipped[] =
    {
        "m_ObjectHideFlags", "m_CorrespondingSourceObject", "m_PrefabInstance", "m_PrefabAsset", "m_GameObject", "m_Enabled", "m_EditorHideFlags", "m_Script", "m_Name", "m_EditorClassIdentifier",
        "state", "started", "guid", "position", "context", "blackboard", "description", "name", "references", "parent", "drawGizmos", GUCEF_NULL
    };
    // a node that is reached twice would run in two places, or below itself
    if ( depth > MaxDepth || !m_read.insert( object.body ).second )
        return BEHAVETREE::TBehaveSourceNodeNoLockPtr();
    BEHAVETREE::TBehaveSourceNodeNoLockPtr node = BEHAVETREE::CBehaveSourceNode::Make( object.className, object.name.IsNULLOrEmpty() ? GetShortTypeName( object.className ) : object.name );
    node->SetComment( CUnityYamlReader::GetString( *object.body, "description" ) );
    Float32 place[ 2 ] = { 0.0f, 0.0f };
    if ( CUnityYamlReader::GetComponents( *object.body, "position", "xy", place ) )
        node->SetPlace( place[ 0 ], place[ 1 ] );

    for ( UInt32 a=0; a<object.body->GetAttCount(); ++a )
    {
        const CORE::CString& name = object.body->GetAttribute( a )->first;
        if ( !IsWord( name, skipped ) )
            node->SetField( BEHAVETREE::CBehaveSourceField( name, CORE::CString::Empty, object.body->GetAttribute( a )->second ) );
    }
    for ( const CORE::CDataNode* member = object.body->GetFirstChild(); GUCEF_NULL != member; member = member->GetNext() )
    {
        const CORE::CString& name = member->GetName();
        CNodeObject child;
        if ( IsWord( name, childNames ) )
        {
            if ( FindNode( member, child ) )
                node->AddChild( ReadNode( child, depth + 1 ) );
        }
        else if ( IsWord( name, listNames ) )
        {
            CUnityYamlReader::TNodeList items;
            CUnityYamlReader::GetItems( member, items );
            for ( size_t i=0; i<items.size(); ++i )
                if ( FindNode( items[ i ], child ) )
                    node->AddChild( ReadNode( child, depth + 1 ) );
        }
        else if ( !IsWord( name, skipped ) )
        {
            // a property that holds a value or names a key of the blackboard
            const CORE::CDataNode* reference = member->FindChild( "reference" );
            const CORE::CDataNode* key = GUCEF_NULL == reference ? GUCEF_NULL : m_objects.GetData( CUnityManagedReferences::GetId( reference ) );
            BEHAVETREE::CBehaveSourceField field = member->IsAttribute( "defaultValue" ) || GUCEF_NULL != member->FindChild( "defaultValue" ) ?
                                                   MakeField( name, CORE::CString::Empty, *member, "defaultValue" ) : MakeField( name, CORE::CString::Empty, *object.body, name );
            if ( GUCEF_NULL != key )
                field.SetKeyName( CUnityYamlReader::GetString( *key, "name" ) );
            node->SetField( field );
        }
    }
    return node;
}

/*-------------------------------------------------------------------------*/

void
CUnityNodeAssetTreeReader::ReadBlackboard( const CORE::CDataNode& tree )
{GUCEF_TRACE;

    const CORE::CDataNode* blackboard = tree.FindChild( "blackboard" );
    if ( GUCEF_NULL == blackboard )
        return;
    CUnityYamlReader::TNodeList keys;
    CUnityYamlReader::GetItems( blackboard->FindChild( "keys" ), keys );
    for ( size_t k=0; k<keys.size(); ++k )
    {
        const Int64 id = CUnityManagedReferences::GetId( keys[ k ] );
        const CORE::CDataNode* key = m_objects.GetData( id );
        if ( GUCEF_NULL == key )
            continue;
        // "FloatKey" or "BlackboardKey`1[[System.Single]]"
        const CORE::CString className = m_objects.GetClassName( id );
        CORE::CString typeName = GetTypeArgument( className );
        if ( typeName == className && className.EndsWith( "Key" ) )
            typeName = className.SubstrFromRange( 0, className.Length() - 3 );
        const CORE::CString name = CUnityYamlReader::GetString( *key, "name" );
        GetResult().AddKey( MakeKey( name, typeName, MakeField( name, typeName, *key, "value" ).GetValue() ) );
    }
    if ( !keys.empty() )
        return;
    // a class of the project whose members are the values
    for ( UInt32 a=0; a<blackboard->GetAttCount(); ++a )
    {
        const CORE::CString text = blackboard->GetAttribute( a )->second.AsString();
        Float64 number = 0.0;
        const CORE::CString typeName = CUnityYamlReader::ParseFloat( text, number ) ? "float" : "string";
        if ( "fileID" == blackboard->GetAttribute( a )->first || "rid" == blackboard->GetAttribute( a )->first )
            return;
        GetResult().AddKey( MakeKey( blackboard->GetAttribute( a )->first, typeName, CORE::CVariant( text ) ) );
    }
    for ( const CORE::CDataNode* member = blackboard->GetFirstChild(); GUCEF_NULL != member; member = member->GetNext() )
    {
        const CORE::CString vector = GetVectorText( *member );
        if ( !vector.IsNULLOrEmpty() )
            GetResult().AddKey( MakeKey( member->GetName(), "Vector3", CORE::CVariant( vector ) ) );
        else if ( member->IsAttribute( "fileID" ) )
            GetResult().AddKey( MakeKey( member->GetName(), "Object", CORE::CVariant() ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityNodeAssetTreeReader::Import( CUnityProject& project, const CUnityYamlFile& file, const CORE::CString& name )
{GUCEF_TRACE;

    for ( UInt32 d=0; d<file.GetDocumentCount(); ++d )
    {
        const CORE::CDataNode& body = file.GetDocument( d ).body;
        const CORE::CDataNode* rootMember = FindRootMember( body );
        if ( GUCEF_NULL == rootMember )
            continue;
        const CUnityManagedReferences objects( body );
        BEHAVETREE::CBehaveTreeImport result( name );
        CUnityNodeAssetTreeReader reader( project, result, file, objects );
        CNodeObject root;
        if ( !reader.FindNode( rootMember, root ) )
            continue;
        reader.ReadBlackboard( body );
        BEHAVETREE::TBehaveSourceNodeNoLockPtr tree = reader.ReadNode( root, 0 );
        if ( tree.IsNULL() )
            continue;

        // the nodes that the tree lists and the root does not reach
        TNodeVector parkedNodes;
        CUnityYamlReader::TNodeList nodes;
        CUnityYamlReader::GetItems( body.FindChild( "nodes" ), nodes );
        for ( size_t n=0; n<nodes.size(); ++n )
        {
            CNodeObject object;
            if ( !reader.FindNode( nodes[ n ], object ) || reader.m_read.find( object.body ) != reader.m_read.end() )
                continue;
            const BEHAVETREE::TBehaveSourceNodeNoLockPtr parked = reader.ReadNode( object, 0 );
            if ( !parked.IsNULL() )
                parkedNodes.push_back( parked );
        }
        return reader.ConvertToScene( *tree, parkedNodes, "BehaviourTree" );
    }
    project.GetReport().AddError( CUnityProject::SourceName, name, "The behavior tree has no root node" );
    return false;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CUnityNodeAssetTreeReader::Convert( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    static const char* const sequences[] = { "sequence", "sequencer", GUCEF_NULL };
    static const char* const selectors[] = { "selector", "fallback", "priority", "interruptselector", GUCEF_NULL };
    static const char* const inverters[] = { "inverter", "invert", "not", GUCEF_NULL };
    static const char* const succeeders[] = { "succeed", "succeeder", "success", "alwayssucceed", "alwayssuccess", "returnsuccess", GUCEF_NULL };
    static const char* const failers[] = { "failure", "fail", "failer", "alwaysfail", "alwaysfailure", "returnfailure", GUCEF_NULL };
    static const char* const repeaters[] = { "repeat", "repeater", "loop", GUCEF_NULL };
    static const char* const waitNames[] = { "duration", "waitTime", "seconds", "time", "delay", GUCEF_NULL };
    static const char* const textNames[] = { "message", "text", "log", GUCEF_NULL };

    BEHAVETREE::CBehaveTreeImport& result = GetResult();
    const CORE::CString kind = GetKind( source.GetClassName() );
    const size_t childCount = source.GetChildren().size();
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node;
    if ( childCount > 0 )
    {
        if ( IsWord( kind, sequences ) )
            return MakeComposite( BEHAVETREE::BTNODETYPE_SEQUENCE, source );
        if ( IsWord( kind, selectors ) )
        {
            node = MakeComposite( BEHAVETREE::BTNODETYPE_SELECTOR, source );
            if ( "interruptselector" == kind )
                node->SetParameter( "reactive", true );
            return node;
        }
        if ( "randomselector" == kind || "randomsequence" == kind || "randomsequencer" == kind )
        {
            node = MakeComposite( "randomselector" == kind ? BEHAVETREE::BTNODETYPE_SELECTOR : BEHAVETREE::BTNODETYPE_SEQUENCE, source );
            node->SetParameter( "childOrder", "random" );
            return node;
        }
        if ( "parallel" == kind )
            return MakeParallel( source, 0, 1 );
        if ( "root" == kind || "entry" == kind )
            return MakeChild( source );
        if ( 1 == childCount && IsWord( kind, inverters ) )
            return MakeDecorated( source, BEHAVETREE::CBehaviorTreeDecoratorDefinition( BEHAVETREE::BTDECORATORTYPE_INVERT ) );
        if ( 1 == childCount && ( IsWord( kind, succeeders ) || IsWord( kind, failers ) ) )
            return MakeDecorated( source, MakeForceResult( IsWord( kind, succeeders ) ) );
        if ( 1 == childCount && IsWord( kind, repeaters ) )
        {
            BEHAVETREE::CBehaviorTreeDecoratorDefinition repeat = MakeRepeat( (UInt32) source.GetInteger( "maxRepeats", 0 ), !source.GetFlag( "restartOnFailure", true ), !source.GetFlag( "restartOnSuccess", true ) );
            return MakeDecorated( source, repeat );
        }
        const CORE::CString limitName = FindName( source, waitNames );
        if ( 1 == childCount && "timeout" == kind && !limitName.IsNULLOrEmpty() )
        {
            BEHAVETREE::CBehaviorTreeDecoratorDefinition limit( BEHAVETREE::BTDECORATORTYPE_TIME_LIMIT );
            BEHAVETREE::CBehaveTreeImport::SetNumber( limit, "seconds", source, limitName, 1.0f );
            return MakeDecorated( source, limit );
        }
        return MakeExternalNode( source );
    }
    const CORE::CString waitName = FindName( source, waitNames ), textName = FindName( source, textNames );
    if ( "wait" == kind && !waitName.IsNULLOrEmpty() )
    {
        node = result.MakeNode( BEHAVETREE::BTNODETYPE_WAIT, source );
        BEHAVETREE::CBehaveTreeImport::SetNumber( node, "waitTime", source, waitName, 1.0f );
        return node;
    }
    if ( ( "log" == kind || "debuglog" == kind ) && !textName.IsNULLOrEmpty() && source.GetKeyName( textName ).IsNULLOrEmpty() )
    {
        node = result.MakeNode( BEHAVETREE::BTNODETYPE_EXTERNAL, source );
        node->SetClassName( BEHAVETREE::CBehaveBuiltInTasks::LogClass );
        node->SetParameter( "text", source.GetText( textName ) );
        return node;
    }
    return MakeExternalNode( source );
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
