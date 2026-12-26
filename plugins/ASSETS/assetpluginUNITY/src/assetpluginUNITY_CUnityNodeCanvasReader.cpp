/*
 *  assetpluginUNITY: converts NodeCanvas behavior trees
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H
#include "assetpluginUNITY_CUnityScriptTypeReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#include "gucefBEHAVETREE_CBehaveBuiltInTasks.h"
#define GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H ? */

#include "assetpluginUNITY_CUnityNodeCanvasReader.h"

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

const char* const TreeNamespace = "NodeCanvas.BehaviourTrees";
const char* const TaskNamespace = "NodeCanvas";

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

/** Whether a value of an enumeration is the one with the name or the number */
bool
IsChoice( const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& field, const CORE::CString& name, const Int32 number, const Int32 defaultNumber )
{GUCEF_TRACE;

    const CORE::CString value = source.GetText( field );
    return value.IsNULLOrEmpty() ? number == defaultNumber : ( value == name || value == CORE::Int32ToString( number ) );
}

/*-------------------------------------------------------------------------*/

/** The variable of a value that is set in place or linked to a variable: only these members */
bool
IsParameter( const CORE::CDataNode& data )
{GUCEF_TRACE;

    static const char* const members[] = { "_value", "_name", "_targetVariableID", "$type", "_useBlackboard", GUCEF_NULL };
    for ( UInt32 a=0; a<data.GetAttCount(); ++a )
        if ( !IsWord( data.GetAttribute( a )->first, members ) )
            return false;
    for ( const CORE::CDataNode* child = data.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        if ( !IsWord( child->GetName(), members ) )
            return false;
    return data.IsAttribute( "_value" ) || data.IsAttribute( "_name" ) || GUCEF_NULL != data.FindChild( "_value" );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CUnityNodeCanvasReader::CUnityNodeCanvasReader( CUnityProject& project, BEHAVETREE::CBehaveTreeImport& result, const TReferenceVector& objects )
    : CUnityBehaviorReader( project, result )
    , m_objects( objects )
    , m_nodes()
    , m_links()
    , m_isReached()
    , m_readCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityNodeCanvasReader::~CUnityNodeCanvasReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityNodeCanvasReader::GetGraphText( const CORE::CDataNode& body )
{GUCEF_TRACE;

    const char* const members[] = { "_serializedGraph", "_boundGraphSerialization" };
    for ( UInt32 m=0; m<2; ++m )
    {
        const CORE::CString text = CUnityYamlReader::GetString( body, members[ m ] );
        if ( !text.IsNULLOrEmpty() )
            return text;
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CUnityNodeCanvasReader::IsTreeObject( const CORE::CDataNode& body )
{GUCEF_TRACE;

    // the type of the graph; an older file has it in the types of the nodes only
    const CORE::CString text = GetGraphText( body );
    if ( text.IsNULLOrEmpty() || text.HasSubstr( "NodeCanvas" ) < 0 )
        return false;
    return text.HasSubstr( "\"type\":\"NodeCanvas.BehaviourTrees.BehaviourTree\"" ) >= 0 || text.HasSubstr( "\"$type\":\"NodeCanvas.BehaviourTrees." ) >= 0;
}

/*-------------------------------------------------------------------------*/

void
CUnityNodeCanvasReader::ReadFields( BEHAVETREE::CBehaveSourceNode& node, const CORE::CDataNode& data )
{GUCEF_TRACE;

    static const char* const skipped[] =
    {
        "$type", "$id", "_position", "_UID", "_uid", "_tag", "_name", "_comment", "_action", "_condition", "_isDisabled", "_isUserEnabled", "_invert", "invert", "actions", "conditions", "_isBreakpoint", "isBreakpoint", "_collapsed", GUCEF_NULL
    };
    for ( UInt32 a=0; a<data.GetAttCount(); ++a )
    {
        const CORE::CString& name = data.GetAttribute( a )->first;
        if ( !IsWord( name, skipped ) )
            node.SetField( BEHAVETREE::CBehaveSourceField( name, CORE::CString::Empty, data.GetAttribute( a )->second ) );
    }
    for ( const CORE::CDataNode* member = data.GetFirstChild(); GUCEF_NULL != member; member = member->GetNext() )
    {
        if ( IsWord( member->GetName(), skipped ) || ( !member->HasChildren() && 0 == member->GetAttCount() ) )
            continue;
        CORE::CString typeName = GetTypeArgument( CUnityYamlReader::GetString( *member, "$type" ) );
        if ( !IsParameter( *member ) )
        {
            BEHAVETREE::CBehaveSourceField field( member->GetName(), typeName, CORE::CVariant() );
            const CORE::CString vector = GetVectorText( *member );
            if ( vector.IsNULLOrEmpty() )
                field.SetData( *member );
            else
                field.SetValue( CORE::CVariant( vector ) );
            node.SetField( field );
            continue;
        }

        BEHAVETREE::CBehaveSourceField field( member->GetName(), typeName, member->GetAttributeValue( "_value" ) );
        const CORE::CDataNode* composed = member->FindChild( "_value" );
        if ( GUCEF_NULL != composed && ( composed->HasChildren() || composed->GetAttCount() > 0 ) )
        {
            // the components of a vector that are zero are left out of the file
            CORE::CDataNode vector( "vector" );
            bool isVector = !composed->HasChildren();
            for ( UInt32 a=0; a<composed->GetAttCount() && isVector; ++a )
                isVector = "x" == composed->GetAttribute( a )->first || "y" == composed->GetAttribute( a )->first || "z" == composed->GetAttribute( a )->first;
            if ( isVector )
                field.SetValue( CORE::CVariant( composed->GetAttributeValue( "x", CORE::CVariant( "0" ) ).AsString() + "," + composed->GetAttributeValue( "y", CORE::CVariant( "0" ) ).AsString() + "," +
                                                composed->GetAttributeValue( "z", CORE::CVariant( "0" ) ).AsString() ) );
            else
                field.SetData( *composed );
        }
        field.SetKeyName( CUnityYamlReader::GetString( *member, "_name" ) );
        node.SetField( field );
    }
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaveSourceNodeNoLockPtr
CUnityNodeCanvasReader::ReadTask( const CORE::CDataNode& task, const UInt32 depth )
{GUCEF_TRACE;

    const CORE::CString className = CUnityYamlReader::GetString( task, "$type" );
    if ( className.IsNULLOrEmpty() || depth > MaxDepth )
        return BEHAVETREE::TBehaveSourceNodeNoLockPtr();
    const Int32 assembly = className.HasSubstr( ", ", true );
    BEHAVETREE::TBehaveSourceNodeNoLockPtr node = BEHAVETREE::CBehaveSourceNode::Make( assembly > 0 && className.HasSubstr( "[[" ) < 0 ? className.SubstrFromRange( 0, (UInt32) assembly ) : className, GetShortTypeName( className ) );
    if ( CUnityYamlReader::GetBool( task, "_isDisabled", false ) || !CUnityYamlReader::GetBool( task, "_isUserEnabled", true ) )
    {
        GetResult().AddNote( "A task of the class " + className + " is switched off: it is left out" );
        return BEHAVETREE::TBehaveSourceNodeNoLockPtr();
    }
    node->SetInverted( CUnityYamlReader::GetBool( task, "_invert", false ) );
    ReadFields( *node, task );
    const CORE::CDataNode* list = task.FindChild( "actions" );
    for ( const CORE::CDataNode* item = GUCEF_NULL == list ? GUCEF_NULL : list->GetFirstChild(); GUCEF_NULL != item; item = item->GetNext() )
        node->AddChild( ReadTask( *item, depth + 1 ) );
    list = task.FindChild( "conditions" );
    for ( const CORE::CDataNode* item = GUCEF_NULL == list ? GUCEF_NULL : list->GetFirstChild(); GUCEF_NULL != item; item = item->GetNext() )
        node->AddCondition( ReadTask( *item, depth + 1 ) );
    return node;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaveSourceNodeNoLockPtr
CUnityNodeCanvasReader::ReadNode( const size_t index, const UInt32 depth )
{GUCEF_TRACE;

    if ( depth > MaxDepth || ++m_readCount > MaxNodeCount )
        return BEHAVETREE::TBehaveSourceNodeNoLockPtr();
    m_isReached[ index ] = true;
    const CORE::CDataNode& data = *m_nodes[ index ];
    const CORE::CString className = CUnityYamlReader::GetString( data, "$type" );
    CORE::CString name = CUnityYamlReader::GetString( data, "_name" );
    if ( name.IsNULLOrEmpty() )
        name = CUnityYamlReader::GetString( data, "_tag" );
    BEHAVETREE::TBehaveSourceNodeNoLockPtr node = BEHAVETREE::CBehaveSourceNode::Make( className, name.IsNULLOrEmpty() ? GetShortTypeName( className ) : name );
    node->SetComment( CUnityYamlReader::GetString( data, "_comment" ) );
    const CORE::CDataNode* position = data.FindChild( "_position" );
    if ( GUCEF_NULL != position )
        node->SetPlace( CUnityYamlReader::GetFloat( *position, "x", 0.0f ), CUnityYamlReader::GetFloat( *position, "y", 0.0f ) );
    ReadFields( *node, data );

    const CORE::CDataNode* task = data.FindChild( "_condition" );
    if ( GUCEF_NULL != task )
    {
        const BEHAVETREE::TBehaveSourceNodeNoLockPtr condition = ReadTask( *task, depth + 1 );
        if ( !condition.IsNULL() && condition->GetClassName().EndsWith( ".ConditionList" ) )
        {
            // the list itself is only how its conditions combine
            for ( size_t c=0; c<condition->GetConditions().size(); ++c )
                node->AddCondition( condition->GetConditions()[ c ] );
            node->SetEveryConditionRequired( !IsChoice( *condition, "checkMode", "AnyTrueSuffice", 1, 0 ) );
            node->SetInverted( condition->IsInverted() );
        }
        else
            node->AddCondition( condition );
    }
    task = data.FindChild( "_action" );
    if ( GUCEF_NULL != task )
    {
        BEHAVETREE::TBehaveSourceNodeNoLockPtr action = ReadTask( *task, depth + 1 );
        if ( !action.IsNULL() )
        {
            if ( node->HasPlace() )
                action->SetPlace( node->GetX(), node->GetY() );
            node->AddChild( action );
        }
    }
    for ( size_t l=0; l<m_links[ index ].size(); ++l )
        node->AddChild( ReadNode( m_links[ index ][ l ], depth + 1 ) );
    return node;
}

/*-------------------------------------------------------------------------*/

void
CUnityNodeCanvasReader::ReadVariables( const CORE::CDataNode& graph )
{GUCEF_TRACE;

    const CORE::CDataNode* blackboard = graph.FindChild( "localBlackboard" );
    const CORE::CDataNode* variables = GUCEF_NULL == blackboard ? GUCEF_NULL : blackboard->FindChild( "_variables" );
    for ( const CORE::CDataNode* variable = GUCEF_NULL == variables ? GUCEF_NULL : variables->GetFirstChild(); GUCEF_NULL != variable; variable = variable->GetNext() )
    {
        const CORE::CString typeName = GetTypeArgument( CUnityYamlReader::GetString( *variable, "$type" ) );
        CORE::CString name = CUnityYamlReader::GetString( *variable, "_name" );
        if ( name.IsNULLOrEmpty() )
            name = variable->GetName();
        BEHAVETREE::CBehaveSourceNode holder;
        CORE::CDataNode data( "variable" );
        CORE::CDataNode* copy = data.AddChild( *variable );
        copy->SetName( "value" );
        ReadFields( holder, data );
        const BEHAVETREE::CBehaveSourceField* value = holder.FindField( "value" );
        CORE::CVariant initialValue;
        if ( GUCEF_NULL != value && !value->HasData() )
            initialValue = value->GetValue();
        const Int32 object = initialValue.IsInteger() ? initialValue.AsInt32( 0 ) : 0;
        if ( object > 0 && typeName.StartsWith( "UnityEngine." ) && "object" == CUnityScriptTypeReader::GetValueType( GetShortTypeName( typeName ) ) )
        {
            // the number of an asset
            initialValue = CORE::CVariant();
            const CORE::CString asset = (size_t) object < m_objects.size() ? DescribeObject( m_objects[ (size_t) object ] ) : CORE::CString::Empty;
            GetResult().AddNote( "The variable " + name + " starts with the asset " + asset + ": the product sets the key" );
        }
        GetResult().AddKey( MakeKey( name, typeName, initialValue ) );
        const CORE::CString property = CUnityYamlReader::GetString( *variable, "_propertyPath" );
        if ( !property.IsNULLOrEmpty() )
            GetResult().AddNote( "The variable " + name + " is bound to the member " + property + ": the product keeps the key up to date" );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityNodeCanvasReader::ReadGroups( const CORE::CDataNode& graph )
{GUCEF_TRACE;

    const CORE::CDataNode* groups = graph.FindChild( "canvasGroups" );
    for ( const CORE::CDataNode* group = GUCEF_NULL == groups ? GUCEF_NULL : groups->GetFirstChild(); GUCEF_NULL != group; group = group->GetNext() )
    {
        const CORE::CDataNode* rectangle = group->FindChild( "rect" );
        BEHAVETREE::CBehaveViewNote note;
        note.SetText( CUnityYamlReader::GetString( *group, "name" ) );
        if ( GUCEF_NULL != rectangle )
        {
            note.SetX( CUnityYamlReader::GetFloat( *rectangle, "x", CUnityYamlReader::GetFloat( *rectangle, "xMin", 0.0f ) ) );
            note.SetY( CUnityYamlReader::GetFloat( *rectangle, "y", CUnityYamlReader::GetFloat( *rectangle, "yMin", 0.0f ) ) );
            note.SetWidth( CUnityYamlReader::GetFloat( *rectangle, "width", 0.0f ) );
            note.SetHeight( CUnityYamlReader::GetFloat( *rectangle, "height", 0.0f ) );
        }
        if ( !note.GetText().IsNULLOrEmpty() )
            GetResult().GetViewData().AddNote( note );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityNodeCanvasReader::Import( CUnityProject& project, const CORE::CDataNode& body, const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CString text = GetGraphText( body );
    CORE::CDataNode graph;
    CORE::CDynamicBuffer bytes;
    if ( text.ByteSize() > 1 )
        bytes.LinkTo( text.C_String(), text.ByteSize() - 1 );
    if ( !ASSETCONVERTER::CDataFileCodec::FromBuffer( bytes, "object.json", graph ) )
    {
        project.GetReport().AddError( CUnityProject::SourceName, name, "The behaviour tree cannot be read: its JSON text is not valid" );
        return false;
    }
    TReferenceVector objects;
    const char* const lists[] = { "_objectReferences", "_boundGraphObjectReferences" };
    for ( UInt32 l=0; l<2 && objects.empty(); ++l )
    {
        CUnityYamlReader::TNodeList items;
        CUnityYamlReader::GetItems( body.FindChild( lists[ l ] ), items );
        for ( size_t i=0; i<items.size(); ++i )
        {
            CUnityReference reference;
            reference.Read( items[ i ] );
            objects.push_back( reference );
        }
    }

    BEHAVETREE::CBehaveTreeImport result( name );
    CUnityNodeCanvasReader reader( project, result, objects );
    TIndexMap indices;
    const CORE::CDataNode* list = graph.FindChild( "nodes" );
    for ( const CORE::CDataNode* node = GUCEF_NULL == list ? GUCEF_NULL : list->GetFirstChild(); GUCEF_NULL != node; node = node->GetNext() )
    {
        const CORE::CString id = CUnityYamlReader::GetString( *node, "$id" );
        if ( !id.IsNULLOrEmpty() )
            indices[ id ] = reader.m_nodes.size();
        reader.m_nodes.push_back( node );
    }
    if ( reader.m_nodes.empty() )
    {
        project.GetReport().AddWarning( CUnityProject::SourceName, name, "The behaviour tree has no nodes" );
        return false;
    }
    reader.m_links.resize( reader.m_nodes.size() );
    reader.m_isReached.resize( reader.m_nodes.size(), false );
    list = graph.FindChild( "connections" );
    for ( const CORE::CDataNode* link = GUCEF_NULL == list ? GUCEF_NULL : list->GetFirstChild(); GUCEF_NULL != link; link = link->GetNext() )
    {
        const CORE::CDataNode* source = link->FindChild( "_sourceNode" );
        const CORE::CDataNode* target = link->FindChild( "_targetNode" );
        if ( GUCEF_NULL == source || GUCEF_NULL == target )
            continue;
        const TIndexMap::const_iterator from = indices.find( CUnityYamlReader::GetString( *source, "$ref" ) ), to = indices.find( CUnityYamlReader::GetString( *target, "$ref" ) );
        if ( from == indices.end() || to == indices.end() )
            result.AddNote( "A connection of the graph names a node that it does not have" );
        else if ( CUnityYamlReader::GetBool( *link, "_isDisabled", false ) )
            result.AddNote( "A connection of the graph is switched off: what is below it is kept beside the tree" );
        else
            reader.m_links[ (*from).second ].push_back( (*to).second );
    }

    reader.ReadVariables( graph );
    reader.ReadGroups( graph );
    size_t root = 0;
    const CORE::CDataNode* prime = graph.FindChild( "primeNode" );
    if ( GUCEF_NULL != prime && indices.find( CUnityYamlReader::GetString( *prime, "$ref" ) ) != indices.end() )
        root = indices[ CUnityYamlReader::GetString( *prime, "$ref" ) ];
    const BEHAVETREE::TBehaveSourceNodeNoLockPtr tree = reader.ReadNode( root, 0 );

    // what the root does not reach: first the nodes that no connection leads to, they bring those below them
    TNodeVector parkedNodes;
    GUCEF::vector< bool > isTarget( reader.m_nodes.size(), false );
    for ( size_t n=0; n<reader.m_links.size(); ++n )
        for ( size_t l=0; l<reader.m_links[ n ].size(); ++l )
            isTarget[ reader.m_links[ n ][ l ] ] = true;
    for ( UInt32 pass=0; pass<2; ++pass )
        for ( size_t n=0; n<reader.m_nodes.size(); ++n )
            if ( !reader.m_isReached[ n ] && ( 1 == pass || !isTarget[ n ] ) )
            {
                const BEHAVETREE::TBehaveSourceNodeNoLockPtr parked = reader.ReadNode( n, 0 );
                if ( !parked.IsNULL() )
                    parkedNodes.push_back( parked );
            }

    const CORE::CDataNode* derived = graph.FindChild( "derivedData" );
    if ( !CUnityYamlReader::GetBool( GUCEF_NULL == derived ? graph : *derived, "repeat", true ) )
        result.AddNote( "The tree does not repeat: it is to be run once, the product stops the instance when it finished" );
    return reader.ConvertToScene( *tree, parkedNodes, "BehaviourTree" );
}

/*-------------------------------------------------------------------------*/

bool
CUnityNodeCanvasReader::MakeTest( const BEHAVETREE::CBehaveSourceNode& source, BEHAVETREE::CBehaviorTreeDecoratorDefinition& test )
{GUCEF_TRACE;

    static const char* const operators[] = { "EqualTo", "GreaterThan", "LessThan", "GreaterOrEqualTo", "LessOrEqualTo" };
    static const char* const plain[] = { "CheckBoolean", "CheckString", "CheckEnum", "CheckVariable", "CheckUnityObject", GUCEF_NULL };
    if ( !IsClassInNamespace( source, TaskNamespace ) )
        return false;
    const CORE::CString kind = source.GetShortClassName();
    BEHAVETREE::TBlackboardOperation operation = BEHAVETREE::BLACKBOARDOPERATION_EQUAL;
    bool isTest = false;
    if ( "CheckInt" == kind || "CheckFloat" == kind )
    {
        const CORE::CString compared = source.GetText( "checkType", source.GetText( "comparison", "0" ) );
        isTest = GetComparison( compared, operators, 5, operation ) && GetResult().MakeComparison( source.GetKeyName( "valueA" ), operation, source, "valueB", test );
    }
    else if ( IsWord( kind, plain ) )
        isTest = GetResult().MakeComparison( source.GetKeyName( "valueA" ), operation, source, "valueB", test );
    else if ( "CheckNull" == kind && !source.GetKeyName( "variable" ).IsNULLOrEmpty() )
    {
        test.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_BLACKBOARD );
        test.SetCondition( BEHAVETREE::CBlackboardCondition( source.GetKeyName( "variable" ), BEHAVETREE::BLACKBOARDOPERATION_NOT_SET ) );
        isTest = true;
    }
    else if ( "Probability" == kind && source.GetKeyName( "maxValue" ).IsNULLOrEmpty() && source.GetNumber( "maxValue", 1.0f ) > 0.0f )
    {
        test.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_CHANCE );
        BEHAVETREE::CBehaveTreeImport::SetNumber( test, "probability", source, "probability", 0.5f );
        if ( source.GetKeyName( "probability" ).IsNULLOrEmpty() )
            test.SetParameter( "probability", source.GetNumber( "probability", 0.5f ) / source.GetNumber( "maxValue", 1.0f ) );
        isTest = source.GetKeyName( "probability" ).IsNULLOrEmpty() || 1.0f == source.GetNumber( "maxValue", 1.0f );
    }
    if ( isTest )
        test.SetConditionInverted( source.IsInverted() );
    return isTest;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::CBehaviorTreeDecoratorDefinition
CUnityNodeCanvasReader::ConvertCondition( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    BEHAVETREE::CBehaviorTreeDecoratorDefinition test;
    if ( MakeTest( source, test ) )
        return test;
    test = GetResult().MakeExternalDecorator( source );
    test.SetConditionInverted( source.IsInverted() );
    if ( !source.GetConditions().empty() )
        GetResult().AddNote( "A list of conditions within a list is kept as an external decorator without the conditions in it" );
    return test;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CUnityNodeCanvasReader::ConvertTask( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveTreeImport& result = GetResult();
    const CORE::CString kind = source.GetShortClassName();
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node;
    if ( "ActionList" == kind )
    {
        if ( 1 == source.GetChildren().size() )
            return MakeChild( source );
        return IsChoice( source, "executionMode", "ActionsRunInParallel", 1, 0 ) ? MakeParallel( source, 0, 1 ) : MakeComposite( BEHAVETREE::BTNODETYPE_SEQUENCE, source );
    }
    if ( "Wait" == kind )
    {
        node = result.MakeNode( BEHAVETREE::BTNODETYPE_WAIT, source );
        BEHAVETREE::CBehaveTreeImport::SetNumber( node, "waitTime", source, "waitTime", 1.0f );
        return IsChoice( source, "finishStatus", "Failure", 0, 1 ) ? BEHAVETREE::CBehaviorTreeNodeDefinition::Decorate( node, MakeForceResult( false ) ) : node;
    }
    if ( ( "DebugLogText" == kind || "DebugLogVariable" == kind ) && source.GetKeyName( "log" ).IsNULLOrEmpty() && !source.GetText( "log" ).IsNULLOrEmpty() )
    {
        node = result.MakeNode( BEHAVETREE::BTNODETYPE_EXTERNAL, source );
        node->SetClassName( BEHAVETREE::CBehaveBuiltInTasks::LogClass );
        node->SetParameter( "text", source.GetText( "log" ) );
        return node;
    }
    if ( "SetBoolean" == kind && "Toggle" != source.GetText( "setTo", "True" ) && "2" != source.GetText( "setTo", "True" ) && !source.GetKeyName( "boolVariable" ).IsNULLOrEmpty() )
    {
        BEHAVETREE::CBehaveSourceNode value( source );
        const CORE::CString setTo = source.GetText( "setTo", "True" );
        value.SetField( BEHAVETREE::CBehaveSourceField( "setTo", "Boolean", CORE::CVariant( "True" == setTo || "1" == setTo ) ) );
        return result.MakeSetValue( source.GetKeyName( "boolVariable" ), value, "setTo" );
    }
    const bool isSet = IsChoice( source, "Operation", "Set", 0, 0 ), isAdd = IsChoice( source, "Operation", "Add", 1, 0 );
    if ( ( ( "SetInt" == kind || "SetFloat" == kind ) && isSet ) || "SetVariable" == kind || "SetString" == kind )
        return result.MakeSetValue( source.GetKeyName( source.HasField( "valueA" ) ? "valueA" : "stringVariable" ), source, "valueB" );
    if ( ( "SetInt" == kind || "SetFloat" == kind ) && isAdd && !source.GetKeyName( "valueA" ).IsNULLOrEmpty() && source.GetKeyName( "valueB" ).IsNULLOrEmpty() )
    {
        node = result.MakeNode( BEHAVETREE::BTNODETYPE_EXTERNAL, source );
        node->SetClassName( BEHAVETREE::CBehaveBuiltInTasks::AddToNumberClass );
        node->SetParameter( "key", source.GetKeyName( "valueA" ) );
        node->SetParameter( "amount", source.GetNumber( "valueB", 0.0f ) );
        return node;
    }
    const CORE::CString goal = "MoveToGameObject" == kind ? source.GetKeyName( "target" ) : ( "MoveToPosition" == kind ? source.GetKeyName( "targetPosition" ) : CORE::CString::Empty );
    if ( !goal.IsNULLOrEmpty() )
    {
        node = result.MakeNode( BEHAVETREE::BTNODETYPE_MOVE_TO, source );
        CORE::CDataNode parameters( "parameters" );
        source.WriteParameters( parameters );
        node->SetParameters( parameters );
        node->SetParameter( "key", goal );
        BEHAVETREE::CBehaveTreeImport::SetNumber( node, "acceptableRadius", source, "keepDistance", 0.1f );
    }
    return node;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CUnityNodeCanvasReader::ConvertDecorator( const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& kind )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveTreeImport& result = GetResult();
    if ( "Inverter" == kind )
        return MakeDecorated( source, BEHAVETREE::CBehaviorTreeDecoratorDefinition( BEHAVETREE::BTDECORATORTYPE_INVERT ) );
    if ( "Repeater" == kind )
    {
        if ( IsChoice( source, "repeaterMode", "RepeatForever", 2, 0 ) )
            return MakeDecorated( source, MakeRepeat( 0, false, false ) );
        if ( IsChoice( source, "repeaterMode", "RepeatUntil", 1, 0 ) )
        {
            const bool untilSuccess = IsChoice( source, "repeatUntilStatus", "Success", 1, 1 );
            return MakeDecorated( source, MakeRepeat( 0, !untilSuccess, untilSuccess ) );
        }
        BEHAVETREE::CBehaviorTreeDecoratorDefinition repeat = MakeRepeat( (UInt32) source.GetInteger( "repeatTimes", 1 ), false, false );
        if ( !source.GetKeyName( "repeatTimes" ).IsNULLOrEmpty() )
            repeat.SetParameter( "countKey", source.GetKeyName( "repeatTimes" ) );
        return MakeDecorated( source, repeat );
    }
    if ( "Timeout" == kind )
    {
        BEHAVETREE::CBehaviorTreeDecoratorDefinition limit( BEHAVETREE::BTDECORATORTYPE_TIME_LIMIT );
        BEHAVETREE::CBehaveTreeImport::SetNumber( limit, "seconds", source, "timeout", 1.0f );
        return MakeDecorated( source, limit );
    }
    if ( "Remapper" == kind )
    {
        const bool successStays = IsChoice( source, "successRemap", "Success", 1, 1 ), failureStays = IsChoice( source, "failureRemap", "Failure", 0, 0 );
        if ( successStays && failureStays )
            return MakeChild( source );
        if ( !successStays && !failureStays )
            return MakeDecorated( source, BEHAVETREE::CBehaviorTreeDecoratorDefinition( BEHAVETREE::BTDECORATORTYPE_INVERT ) );
        return MakeDecorated( source, MakeForceResult( successStays ) );
    }
    if ( "Filter" == kind )
    {
        const bool isCooldown = IsChoice( source, "filterMode", "CoolDown", 1, 1 );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition limit( isCooldown ? BEHAVETREE::BTDECORATORTYPE_COOLDOWN : BEHAVETREE::BTDECORATORTYPE_RUN_LIMIT );
        BEHAVETREE::CBehaveTreeImport::SetNumber( limit, isCooldown ? "seconds" : "count", source, isCooldown ? "coolDownTime" : "maxCount", isCooldown ? 5.0f : 1.0f );
        result.AddNote( "The filter " + source.GetName() + " fails while it is closed; the source leaves the node out of the result of its parent then" );
        return MakeDecorated( source, limit );
    }
    if ( "ConditionalEvaluator" == kind && !source.GetConditions().empty() )
        return MakeGuarded( source, source.GetFlag( "isDynamic", false ) ? BEHAVETREE::BTFLOWABORT_SELF : BEHAVETREE::BTFLOWABORT_NONE );
    if ( ( "Interruptor" == kind || "Interrupter" == kind ) && !source.GetConditions().empty() )
    {
        BEHAVETREE::CBehaveSourceNode inverted( source );
        inverted.SetInverted( !source.IsInverted() );
        return MakeGuarded( inverted, BEHAVETREE::BTFLOWABORT_SELF );
    }
    return BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr();
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CUnityNodeCanvasReader::Convert( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveTreeImport& result = GetResult();
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node;
    if ( !IsClassInNamespace( source, TreeNamespace ) )
    {
        if ( IsClassInNamespace( source, TaskNamespace ) )
            node = ConvertTask( source );
        return node.IsNULL() ? MakeExternalNode( source ) : node;
    }

    const CORE::CString kind = source.GetShortClassName();
    if ( "ActionNode" == kind || "ConditionNode" == kind )
    {
        if ( source.GetChildren().empty() && source.GetConditions().empty() )
        {
            result.AddNote( "The node " + source.GetName() + " has no task: it is left out" );
            return node;
        }
        return "ActionNode" == kind ? MakeChild( source ) : result.MakeTestTask( source, ConvertConditions( source ), source.IsEveryConditionRequired(), source.IsInverted() );
    }
    if ( "Sequencer" == kind || "Selector" == kind || "ProbabilitySelector" == kind )
    {
        node = MakeComposite( "Sequencer" == kind ? BEHAVETREE::BTNODETYPE_SEQUENCE : BEHAVETREE::BTNODETYPE_SELECTOR, source );
        if ( BEHAVETREE::BTNODETYPE_EXTERNAL == node->GetNodeType() )
            return node;
        if ( source.GetFlag( "dynamic", source.GetFlag( "isDynamic", false ) ) )
            node->SetParameter( "reactive", true );
        if ( source.GetFlag( "random", source.GetFlag( "isRandom", false ) ) )
            node->SetParameter( "childOrder", "random" );
        if ( "ProbabilitySelector" == kind )
        {
            node->SetParameter( "childOrder", "weighted" );
            const BEHAVETREE::CBehaveSourceField* weights = source.FindField( "childWeights" );
            const CORE::CDataNode* weight = GUCEF_NULL != weights && weights->HasData() ? weights->GetData().GetFirstChild() : GUCEF_NULL;
            if ( node->GetChildren().size() == source.GetChildren().size() )
                for ( size_t c=0; c<node->GetChildren().size() && GUCEF_NULL != weight; ++c, weight = weight->GetNext() )
                {
                    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr child( node->GetChildren()[ c ] );
                    child->SetWeight( CUnityYamlReader::GetFloat( *weight, "_value", 1.0f ) );
                    if ( !CUnityYamlReader::GetString( *weight, "_name" ).IsNULLOrEmpty() )
                        result.AddNote( "The weight of the child " + child->GetName() + " of " + source.GetName() + " comes from the variable " + CUnityYamlReader::GetString( *weight, "_name" ) + ": the weight is fixed in the result" );
                }
            if ( source.GetNumber( "failChance", 0.0f ) > 0.0f )
                result.AddNote( "The node " + source.GetName() + " fails by chance without running a child, with the weight " + source.GetText( "failChance" ) + ": this is not kept" );
        }
        return node;
    }
    if ( "Parallel" == kind )
    {
        if ( IsChoice( source, "policy", "FirstSuccess", 1, 0 ) )
            node = MakeParallel( source, 1, 0 );
        else
            node = IsChoice( source, "policy", "FirstSuccessOrFailure", 2, 0 ) ? MakeParallel( source, 1, 1 ) : MakeParallel( source, 0, 1 );
        if ( source.GetFlag( "dynamic", source.GetFlag( "isDynamic", false ) ) && BEHAVETREE::BTNODETYPE_PARALLEL == node->GetNodeType() )
            node->SetParameter( "repeat", true );
        return node;
    }
    if ( "BinarySelector" == kind && !source.GetConditions().empty() )
    {
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr branches[ 2 ];
        for ( size_t i=0; i<2 && i<source.GetChildren().size(); ++i )
            branches[ i ] = ConvertNode( *source.GetChildren()[ i ] );
        TDecoratorVector tests = ConvertConditions( source );
        for ( size_t i=0; i<tests.size() && source.GetFlag( "isDynamic", false ); ++i )
            tests[ i ].SetFlowAbortMode( BEHAVETREE::BTFLOWABORT_BOTH );
        return MakeBranch( source, tests, source.IsEveryConditionRequired(), branches[ source.IsInverted() ? 1 : 0 ], branches[ source.IsInverted() ? 0 : 1 ] );
    }
    if ( "SubTree" == kind || "NestedBT" == kind )
    {
        const char* const members[] = { "_subTree", "_nestedTree", "_subGraph" };
        for ( UInt32 m=0; m<3; ++m )
        {
            const Int32 index = source.GetInteger( members[ m ], 0 );
            // the first object of the list stands for none
            const CORE::CString tree = index > 0 && (size_t) index < m_objects.size() ? GetTreeName( m_objects[ (size_t) index ] ) : CORE::CString::Empty;
            if ( tree.IsNULLOrEmpty() )
                continue;
            node = result.MakeNode( BEHAVETREE::BTNODETYPE_RUN_BEHAVIOR, source );
            node->SetParameter( "tree", tree );
            return node;
        }
        result.AddNote( "The node " + source.GetName() + " runs a tree that is not in the pack or that a variable names" );
    }
    node = ConvertDecorator( source, kind );
    return node.IsNULL() ? MakeExternalNode( source ) : node;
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
