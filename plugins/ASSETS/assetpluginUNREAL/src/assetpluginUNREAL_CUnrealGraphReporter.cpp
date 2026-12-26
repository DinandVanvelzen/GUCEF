/*
 *  assetpluginUNREAL: what the graphs of a Blueprint do, as a report data object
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

#include "assetpluginUNREAL_CUnrealGraphReporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The depth of the outer chain of a node that is followed: nodes sit in graphs, graphs in states, states in graphs */
static const UInt32 MaxOuterDepth = 64;

/*-------------------------------------------------------------------------*/

/** "ReceiveBeginPlay" gives "BeginPlay": the name of the function that the event overrides without the prefix of the event library */
CORE::CString
GetEventName( const CORE::CString& memberName )
{GUCEF_TRACE;

    if ( memberName.Length() > 7 && memberName.StartsWith( "Receive" ) )
    {
        const char first = memberName[ 7 ];
        if ( first >= 'A' && first <= 'Z' )
            return memberName.SubstrFromRange( 7, memberName.Length() );
    }
    return memberName;
}

/*-------------------------------------------------------------------------*/

bool
IsFunctionCallClass( const CORE::CString& className )
{GUCEF_TRACE;

    return "K2Node_CallFunction" == className || "K2Node_CallArrayFunction" == className || "K2Node_CallParentFunction" == className ||
           "K2Node_CallFunctionOnMember" == className || "K2Node_CallDataTableFunction" == className || "K2Node_CommutativeAssociativeBinaryOperator" == className;
}

/*-------------------------------------------------------------------------*/

bool
NeedsProperties( const CORE::CString& className )
{GUCEF_TRACE;

    return "K2Node_Event" == className || "K2Node_CustomEvent" == className || "K2Node_ComponentBoundEvent" == className ||
           "K2Node_ActorBoundEvent" == className || "K2Node_EnhancedInputAction" == className || "K2Node_InputAction" == className ||
           "K2Node_InputAxisEvent" == className || "K2Node_InputKey" == className || "K2Node_InputAxisKeyEvent" == className ||
           "K2Node_VariableGet" == className || "K2Node_VariableSet" == className || IsFunctionCallClass( className );
}

/*-------------------------------------------------------------------------*/

void
AddCount( GUCEF::map< CORE::CString, UInt32 >& counts, const CORE::CString& name )
{GUCEF_TRACE;

    ++counts[ name ];
}

/*-------------------------------------------------------------------------*/

void
WriteCounts( const GUCEF::map< CORE::CString, UInt32 >& counts, const char* keyName, CORE::CDataNode& list )
{GUCEF_TRACE;

    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator i = counts.begin(); i != counts.end(); ++i )
    {
        CORE::CDataNode* entry = list.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( keyName, (*i).first );
        entry->SetAttribute( "count", (*i).second );
    }
}

/*-------------------------------------------------------------------------*/

/** "3 Event, 1 CallFunction" for the report: the classes of the nodes without the K2Node_ prefix */
CORE::CString
DescribeClasses( const GUCEF::map< CORE::CString, UInt32 >& counts )
{GUCEF_TRACE;

    CORE::CString text;
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator i = counts.begin(); i != counts.end(); ++i )
        text += ( text.IsNULLOrEmpty() ? "" : ", " ) + CORE::UInt32ToString( (*i).second ) + " " + (*i).first;
    return text;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealGraphReporter::SEvent::SEvent( void )
    : kind()
    , name()
    , owner()
    , action( "action" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealGraphReporter::SFunction::SFunction( void )
    : name()
    , isMacro( false )
    , nodeCount( 0 )
    , nodeClasses()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealGraphReporter::CUnrealGraphReporter( CUnrealPackage& package, const CUnrealObjectPathResolver& resolver )
    : CUnrealAiAssetReader( package, resolver )
    , m_exporter( package, resolver )
    , m_nodeCount( 0 )
    , m_unreadNodes( 0 )
    , m_events()
    , m_functions()
    , m_eventGraphClasses()
    , m_calledFunctions()
    , m_variablesRead()
    , m_variablesWritten()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealGraphReporter::~CUnrealGraphReporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnrealGraphReporter::ReadNode( UInt32 exportIndex, const CORE::CString& className )
{GUCEF_TRACE;

    CORE::CDataNode root( "root" );
    if ( !ReadProperties( exportIndex, className, root ) )
    {
        ++m_unreadNodes;
        return;
    }
    const CUnrealObjectProperties properties( root );

    SEvent event;
    if ( "K2Node_Event" == className )
    {
        CORE::CString name = properties.GetString( "EventReference/MemberName" );
        if ( name.IsNULLOrEmpty() )
            name = properties.GetString( "CustomFunctionName" );
        event.kind = "event";
        event.name = GetEventName( name );
    }
    else
    if ( "K2Node_CustomEvent" == className )
    {
        event.kind = "customEvent";
        event.name = properties.GetString( "CustomFunctionName" );
    }
    else
    if ( "K2Node_ComponentBoundEvent" == className )
    {
        event.kind = "componentBoundEvent";
        event.name = properties.GetString( "DelegatePropertyName" );
        event.owner = properties.GetString( "ComponentPropertyName" );
    }
    else
    if ( "K2Node_ActorBoundEvent" == className )
    {
        event.kind = "actorBoundEvent";
        event.name = properties.GetString( "DelegatePropertyName" );
        event.owner = GetNameOfReference( properties.Find( "EventOwner" ) );
    }
    else
    if ( "K2Node_EnhancedInputAction" == className )
    {
        const CORE::CDataNode* reference = properties.Find( "InputAction" );
        event.kind = "enhancedInputAction";
        event.name = GetNameOfReference( reference );
        if ( GUCEF_NULL != reference )
        {
            CORE::CDataNode source( "root" );
            source.AddChild( *reference );
            CORE::CDataNode exported( "properties", GUCEF_DATATYPE_ARRAY );
            m_exporter.ExportProperties( source, exported );
            const CORE::CDataNode* property = exported.GetFirstChild();
            if ( GUCEF_NULL != property )
            {
                event.action = *property;
                event.action.SetName( "action" );
            }
        }
    }
    else
    if ( "K2Node_InputAction" == className )
    {
        event.kind = "inputAction";
        event.name = properties.GetString( "InputActionName" );
    }
    else
    if ( "K2Node_InputAxisEvent" == className )
    {
        event.kind = "inputAxis";
        event.name = properties.GetString( "InputAxisName" );
    }
    else
    if ( "K2Node_InputKey" == className )
    {
        event.kind = "inputKey";
        event.name = properties.GetString( "InputKey/KeyName" );
    }
    else
    if ( "K2Node_InputAxisKeyEvent" == className )
    {
        event.kind = "inputAxisKey";
        event.name = properties.GetString( "AxisKey/KeyName" );
    }
    if ( !event.kind.IsNULLOrEmpty() )
    {
        m_events.push_back( event );
        return;
    }

    if ( "K2Node_VariableGet" == className || "K2Node_VariableSet" == className )
    {
        const CORE::CString name = properties.GetString( "VariableReference/MemberName" );
        if ( !name.IsNULLOrEmpty() )
            AddCount( "K2Node_VariableGet" == className ? m_variablesRead : m_variablesWritten, name );
        return;
    }

    if ( IsFunctionCallClass( className ) )
    {
        const CORE::CString name = properties.GetString( "FunctionReference/MemberName" );
        if ( name.IsNULLOrEmpty() )
            return;
        const CORE::CString owner = GetNameOfReference( properties.Find( "FunctionReference/MemberParent" ) );
        AddCount( m_calledFunctions, owner.IsNULLOrEmpty() ? name : owner + "::" + name );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealGraphReporter::Read( UInt32 blueprintExport )
{GUCEF_TRACE;

    m_nodeCount = 0;
    m_unreadNodes = 0;
    m_events.clear();
    m_functions.clear();
    m_eventGraphClasses.clear();
    m_calledFunctions.clear();
    m_variablesRead.clear();
    m_variablesWritten.clear();

    CUnrealPackage& package = GetPackage();
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( blueprintExport >= exports.size() )
    {
        SetError( "The export is not in the package" );
        return false;
    }

    // the function and macro graphs that the Blueprint lists; every other graph is the event graph or part of it
    CORE::CDataNode blueprintRoot( "root" );
    if ( !ReadProperties( blueprintExport, package.GetClassName( exports[ blueprintExport ] ), blueprintRoot ) )
        return false;
    const CUnrealObjectProperties blueprint( blueprintRoot );
    GUCEF::map< UInt32, size_t > functionOfGraph;
    const char* graphLists[] = { "FunctionGraphs", "MacroGraphs" };
    for ( UInt32 l=0; l<2; ++l )
    {
        const CORE::CDataNode* list = blueprint.Find( graphLists[ l ] );
        if ( GUCEF_NULL == list )
            continue;
        for ( CORE::CDataNode::const_iterator g = list->ConstBegin(); g != list->ConstEnd(); ++g )
        {
            UInt32 graphExport = 0;
            if ( !GetExportOfReference( *g, graphExport ) || functionOfGraph.find( graphExport ) != functionOfGraph.end() )
                continue;
            SFunction function;
            function.name = exports[ graphExport ].objectName;
            function.isMacro = 1 == l;
            functionOfGraph[ graphExport ] = m_functions.size();
            m_functions.push_back( function );
        }
    }

    for ( UInt32 e=0; e<exports.size(); ++e )
    {
        if ( e == blueprintExport )
            continue;
        const CORE::CString className = package.GetClassName( exports[ e ] );
        if ( !className.StartsWith( "K2Node_" ) )
            continue;

        bool inside = false;
        bool hasFunction = false;
        size_t function = 0;
        CUnrealPackageIndex current = exports[ e ].outerIndex;
        for ( UInt32 depth=0; depth<MaxOuterDepth && current.IsExport() && current.ToExportIndex() < exports.size(); ++depth )
        {
            const UInt32 at = current.ToExportIndex();
            if ( at == blueprintExport )
            {
                inside = true;
                break;
            }
            if ( !hasFunction )
            {
                GUCEF::map< UInt32, size_t >::const_iterator f = functionOfGraph.find( at );
                if ( f != functionOfGraph.end() )
                {
                    hasFunction = true;
                    function = (*f).second;
                }
            }
            current = exports[ at ].outerIndex;
        }
        if ( !inside )
            continue;

        ++m_nodeCount;
        if ( hasFunction )
        {
            ++m_functions[ function ].nodeCount;
            AddCount( m_functions[ function ].nodeClasses, className );
        }
        else
            AddCount( m_eventGraphClasses, className );
        if ( NeedsProperties( className ) )
            ReadNode( e, className );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealGraphReporter::GetNodeCount( void ) const
{GUCEF_TRACE;

    return m_nodeCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealGraphReporter::GetUnreadNodeCount( void ) const
{GUCEF_TRACE;

    return m_unreadNodes;
}

/*-------------------------------------------------------------------------*/

const CUnrealGraphReporter::TEventVector&
CUnrealGraphReporter::GetEvents( void ) const
{GUCEF_TRACE;

    return m_events;
}

/*-------------------------------------------------------------------------*/

const CUnrealGraphReporter::TFunctionVector&
CUnrealGraphReporter::GetFunctions( void ) const
{GUCEF_TRACE;

    return m_functions;
}

/*-------------------------------------------------------------------------*/

const GUCEF::map< CORE::CString, UInt32 >&
CUnrealGraphReporter::GetEventGraphClasses( void ) const
{GUCEF_TRACE;

    return m_eventGraphClasses;
}

/*-------------------------------------------------------------------------*/

const GUCEF::map< CORE::CString, UInt32 >&
CUnrealGraphReporter::GetCalledFunctions( void ) const
{GUCEF_TRACE;

    return m_calledFunctions;
}

/*-------------------------------------------------------------------------*/

const GUCEF::map< CORE::CString, UInt32 >&
CUnrealGraphReporter::GetVariablesRead( void ) const
{GUCEF_TRACE;

    return m_variablesRead;
}

/*-------------------------------------------------------------------------*/

const GUCEF::map< CORE::CString, UInt32 >&
CUnrealGraphReporter::GetVariablesWritten( void ) const
{GUCEF_TRACE;

    return m_variablesWritten;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealGraphReporter::AddToScene( CUnrealPackage& package                     ,
                                  UInt32 blueprintExport                      ,
                                  const CUnrealObjectPathResolver& resolver   ,
                                  const CORE::CString& sourcePath             ,
                                  ASSETCONVERTER::CAssetScene& scene          ,
                                  ASSETCONVERTER::CConversionReport& report   )
{GUCEF_TRACE;

    if ( blueprintExport >= package.GetExports().size() )
        return false;
    const CORE::CString name = package.GetExports()[ blueprintExport ].objectName;
    const CORE::CString className = package.GetClassName( package.GetExports()[ blueprintExport ] );

    CUnrealGraphReporter reporter( package, resolver );
    if ( !reporter.Read( blueprintExport ) )
    {
        report.AddWarning( "unreal", name, "The graph logic cannot be reported: " + reporter.GetError() );
        return false;
    }
    if ( 0 == reporter.GetNodeCount() )
        return false;

    ASSETCONVERTER::CAssetDataObject object( name + "_graphReport", ASSETCONVERTER::CAssetDataObject::KindGraphReport );
    object.m_className = className;
    object.m_sourcePath = sourcePath;
    CORE::CDataNode& payload = object.m_payload;
    payload.SetAttribute( "blueprint", name );
    payload.SetAttribute( "blueprintClass", className );
    payload.SetAttribute( "nodeCount", reporter.GetNodeCount() );
    payload.SetAttribute( "unreadNodes", reporter.GetUnreadNodeCount() );

    CORE::CDataNode* events = payload.AddChild( "events", GUCEF_DATATYPE_ARRAY );
    for ( size_t e=0; e<reporter.GetEvents().size(); ++e )
    {
        const SEvent& event = reporter.GetEvents()[ e ];
        CORE::CDataNode* entry = events->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "kind", event.kind );
        entry->SetAttribute( "name", event.name );
        if ( !event.owner.IsNULLOrEmpty() )
            entry->SetAttribute( "owner", event.owner );
        if ( event.action.HasChildren() || event.action.GetAttributeValue( "type" ).AsString().Length() > 0 )
            entry->AddChild( event.action );
    }

    CORE::CDataNode* functions = payload.AddChild( "functions", GUCEF_DATATYPE_ARRAY );
    for ( size_t f=0; f<reporter.GetFunctions().size(); ++f )
    {
        const SFunction& function = reporter.GetFunctions()[ f ];
        CORE::CDataNode* entry = functions->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "name", function.name );
        entry->SetAttribute( "macro", function.isMacro );
        entry->SetAttribute( "nodeCount", function.nodeCount );
        WriteCounts( function.nodeClasses, "class", *entry->AddChild( "nodes", GUCEF_DATATYPE_ARRAY ) );
    }
    WriteCounts( reporter.GetEventGraphClasses(), "class", *payload.AddChild( "eventGraph", GUCEF_DATATYPE_ARRAY ) );
    WriteCounts( reporter.GetCalledFunctions(), "name", *payload.AddChild( "calledFunctions", GUCEF_DATATYPE_ARRAY ) );
    WriteCounts( reporter.GetVariablesRead(), "name", *payload.AddChild( "variablesRead", GUCEF_DATATYPE_ARRAY ) );
    WriteCounts( reporter.GetVariablesWritten(), "name", *payload.AddChild( "variablesWritten", GUCEF_DATATYPE_ARRAY ) );

    object.m_references = reporter.GetReferences();
    for ( size_t r=0; r<reporter.m_exporter.GetReferences().size(); ++r )
        object.m_references.push_back( reporter.m_exporter.GetReferences()[ r ] );
    for ( size_t n=0; n<reporter.m_exporter.GetNotes().size(); ++n )
        report.AddInfo( "unreal", name, reporter.m_exporter.GetNotes()[ n ] );
    for ( size_t n=0; n<reporter.GetNotes().size(); ++n )
        report.AddInfo( "unreal", name, reporter.GetNotes()[ n ] );

    // the report names the Blueprint with its logic once
    CORE::CString inputs;
    CORE::CString events2;
    for ( size_t e=0; e<reporter.GetEvents().size(); ++e )
    {
        const SEvent& event = reporter.GetEvents()[ e ];
        CORE::CString& target = event.kind.StartsWith( "input" ) || "enhancedInputAction" == event.kind ? inputs : events2;
        target += ( target.IsNULLOrEmpty() ? "" : ", " ) + event.name;
    }
    CORE::CString text = CORE::UInt32ToString( reporter.GetNodeCount() ) + " nodes, " + CORE::UInt32ToString( (UInt32) reporter.GetEvents().size() ) + " events" +
        ( events2.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + events2 + ")" ) +
        ( inputs.IsNULLOrEmpty() ? CORE::CString::Empty : ", input " + inputs ) + ", " + CORE::UInt32ToString( (UInt32) reporter.GetFunctions().size() ) + " functions and macros, " +
        CORE::UInt32ToString( (UInt32) reporter.GetCalledFunctions().size() ) + " called functions, " + CORE::UInt32ToString( (UInt32) reporter.GetVariablesRead().size() ) +
        " variables read, " + CORE::UInt32ToString( (UInt32) reporter.GetVariablesWritten().size() ) + " written";
    report.AddInfo( "unreal", name, "Graph logic reported as data, not converted: " + text );
    if ( reporter.GetUnreadNodeCount() > 0 )
        report.AddWarning( "unreal", name, CORE::UInt32ToString( reporter.GetUnreadNodeCount() ) + " graph nodes cannot be read: they are counted by class only" );

    scene.m_dataObjects.push_back( object );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
