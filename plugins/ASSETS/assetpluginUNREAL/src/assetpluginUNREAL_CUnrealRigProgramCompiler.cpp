/*
 *  assetpluginUNREAL: Compiles a RigVM model into a rig program document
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGPROGRAMCOMPILER_H
#include "assetpluginUNREAL_CUnrealRigProgramCompiler.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGPROGRAMCOMPILER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGPROGRAMCOMPILER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H
#include "gucefANIMATION_CRigProgramDefinition.h"
#define GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H
#endif /* GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#include "gucefANIMATION_CRigUnitRegistry.h"
#define GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGUNITREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITSLOOP_H
#include "gucefANIMATION_CRigUnitsLoop.h"
#define GUCEF_ANIMATION_CRIGUNITSLOOP_H
#endif /* GUCEF_ANIMATION_CRIGUNITSLOOP_H ? */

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

typedef CUnrealRigVMModel::SNode TNode;
typedef CUnrealRigVMModel::SPin TPin;
typedef ANIMATION::CRigProgramDefinition TProgram;

static const UInt32 MAX_RESOLVE_DEPTH = 256;
static const UInt32 MAX_INSTANCE_DEPTH = 64;

/** Where the value of an input pin comes from: nothing, the text of a literal or the output pin of a node of the program */
class CSource
{
    public:

    enum EKind { KIND_NONE = 0, KIND_LITERAL, KIND_LINK };

    CSource( void ) : m_kind( KIND_NONE ), m_text(), m_node(), m_pin() {}

    static CSource Literal( const CORE::CString& text )
    {GUCEF_TRACE;

        CSource source;
        source.m_kind = KIND_LITERAL;
        source.m_text = text;
        return source;
    }

    static CSource Link( const CORE::CString& node, const CORE::CString& pin )
    {GUCEF_TRACE;

        CSource source;
        source.m_kind = KIND_LINK;
        source.m_node = node;
        source.m_pin = pin;
        return source;
    }

    EKind GetKind( void ) const { return m_kind; }
    bool IsNone( void ) const { return KIND_NONE == m_kind; }
    bool IsLink( void ) const { return KIND_LINK == m_kind; }
    const CORE::CString& GetText( void ) const { return m_text; }
    const CORE::CString& GetNode( void ) const { return m_node; }
    const CORE::CString& GetPin( void ) const { return m_pin; }

    private:

    EKind m_kind;
    CORE::CString m_text;
    CORE::CString m_node;
    CORE::CString m_pin;
};

/**
 *  The nodes that run only while a boolean output of a node of the program is true (empty for no condition) and, for the
 *  body of a loop, once per iteration of the iterator node that the loop names (empty for no loop)
 */
class CGate
{
    public:

    CGate( void ) : m_node(), m_pin(), m_loop() {}
    CGate( const CORE::CString& node, const CORE::CString& pin ) : m_node( node ), m_pin( pin ), m_loop() {}
    CGate( const CORE::CString& node, const CORE::CString& pin, const CORE::CString& loop ) : m_node( node ), m_pin( pin ), m_loop( loop ) {}

    bool IsSet( void ) const { return !m_node.IsNULLOrEmpty(); }
    bool IsInLoop( void ) const { return !m_loop.IsNULLOrEmpty(); }
    const CORE::CString& GetNode( void ) const { return m_node; }
    const CORE::CString& GetPin( void ) const { return m_pin; }
    const CORE::CString& GetLoop( void ) const { return m_loop; }

    /** The same condition inside the body of the loop of the iterator node 'loop' */
    CGate InLoop( const CORE::CString& loop ) const { return CGate( m_node, m_pin, loop ); }

    private:

    CORE::CString m_node;
    CORE::CString m_pin;
    CORE::CString m_loop;
};

/** One use of a graph: the root graph, or a collapse node or function reference expanded in place */
class CInstance
{
    public:

    CInstance( Int32 graph, const CORE::CString& prefix, Int32 parent, Int32 ownerNode )
        : m_graph( graph ), m_prefix( prefix ), m_parent( parent ), m_ownerNode( ownerNode ), m_depth( 0 ) {}

    Int32 GetGraph( void ) const { return m_graph; }
    const CORE::CString& GetPrefix( void ) const { return m_prefix; }
    Int32 GetParent( void ) const { return m_parent; }
    Int32 GetOwnerNode( void ) const { return m_ownerNode; }
    UInt32 GetDepth( void ) const { return m_depth; }
    void SetDepth( UInt32 depth ) { m_depth = depth; }

    private:

    Int32 m_graph;
    CORE::CString m_prefix;
    Int32 m_parent;
    Int32 m_ownerNode;
    UInt32 m_depth;
};

static bool
Contains( const CORE::CString::StringVector& list, const CORE::CString& value )
{GUCEF_TRACE;

    for ( size_t i=0; i<list.size(); ++i )
        if ( list[ i ] == value )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

static void
AddUnique( CORE::CString::StringVector& list, const CORE::CString& value )
{GUCEF_TRACE;

    if ( !Contains( list, value ) )
        list.push_back( value );
}

/*-------------------------------------------------------------------------*/

/** The runtime type name of a C++ type text of the editor ("double", "FVector", "TArray<FRigElementKey>", "FRigElementKey,/Script/ControlRig.RigElementKey"); empty for none */
static CORE::CString
TypeOfCppType( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CString type = text.Trim( true ).Trim( false );
    const Int32 comma = type.HasChar( ',' );
    if ( comma >= 0 )
        type = type.SubstrToIndex( (UInt32) comma );
    const bool isArray = type.StartsWith( "TArray<" );
    if ( isArray )
        type = type.SubstrFromRange( 7, type.Length() > 0 ? type.Length() - 1 : 0 );
    const CORE::CString lower = type.Lowercase();
    CORE::CString result;
    if ( "bool" == lower )
        result = "bool";
    else
    if ( "float" == lower || "double" == lower || "real" == lower )
        result = "float";
    else
    if ( "int32" == lower || "int" == lower || "int64" == lower || "uint8" == lower || "byte" == lower )
        result = "int";
    else
    if ( "fname" == lower || "name" == lower || "fstring" == lower || "string" == lower )
        result = "name";
    else
    if ( "fvector" == lower || "vector" == lower || "frotator" == lower || "rotator" == lower )
        result = "vector";
    else
    if ( "fquat" == lower || "quat" == lower )
        result = "quat";
    else
    if ( "ftransform" == lower || "transform" == lower )
        result = "transform";
    else
    if ( "frigelementkey" == lower || "rigelementkey" == lower )
        result = "item";
    else
        return CORE::CString::Empty;
    if ( isArray )
        return result + "Array";
    return result;
}

/*-------------------------------------------------------------------------*/

/** The runtime type name of a variable of the blueprint: the pin type of its description */
static CORE::CString
TypeOfVariable( const CUnrealRigVMModel::SVariable& variable )
{GUCEF_TRACE;

    if ( !variable.cppType.IsNULLOrEmpty() )
    {
        const CORE::CString type = TypeOfCppType( variable.cppType );
        if ( !type.IsNULLOrEmpty() )
            return type;
        // a struct type named by its object path
        return TypeOfCppType( "F" + CUnrealObjectPathResolver::ObjectNameOf( variable.typeObject ) );
    }
    const CORE::CString& category = variable.typeCategory;
    CORE::CString type;
    if ( "bool" == category )
        type = "bool";
    else
    if ( "real" == category || "float" == category || "double" == category )
        type = "float";
    else
    if ( "int" == category || "int64" == category || "byte" == category )
        type = "int";
    else
    if ( "name" == category || "string" == category )
        type = "name";
    else
    if ( "struct" == category )
        type = TypeOfCppType( "F" + CUnrealObjectPathResolver::ObjectNameOf( variable.typeObject ) );
    if ( variable.isArray )
        return type.IsNULLOrEmpty() ? CORE::CString::Empty : type + "Array";
    return type;
}

/*-------------------------------------------------------------------------*/

static bool
IsDebugDrawUnit( const CORE::CString& unitName )
{GUCEF_TRACE;

    const CORE::CString name = ANIMATION::CRigUnitRegistry::NormalizeName( unitName );
    return name.StartsWith( "VisualDebug" ) || name.StartsWith( "Draw" ) || name.StartsWith( "Debug" );
}

/*-------------------------------------------------------------------------*/

/** The compilation of one model */
class CCompiler
{
    public:

    CCompiler( const CUnrealRigVMModel& model, TProgram& program, CORE::CString::StringVector& unsupported, CORE::CString::StringVector& notes )
        : m_model( model )
        , m_program( program )
        , m_unsupported( unsupported )
        , m_notes( notes )
        , m_registry()
        , m_instances()
        , m_childInstances()
        , m_nodeByKey()
        , m_linksByTarget()
        , m_linksBySource()
        , m_pinPaths()
        , m_emitting()
        , m_visitedExec()
        , m_gateCount( 0 )
    {GUCEF_TRACE;
    }

    bool Run( CORE::CString& error )
    {GUCEF_TRACE;

        m_program.units = "cm";
        m_program.axes = "unreal";
        IndexModel();
        DeclareVariables();

        bool hasEvent = false;
        for ( size_t g=0; g<m_model.graphs.size(); ++g )
        {
            if ( m_model.graphs[ g ].parentGraph >= 0 || m_model.graphs[ g ].isFunction )
                continue;
            m_instances.push_back( CInstance( (Int32) g, CORE::CString::Empty, -1, -1 ) );
            const Int32 instance = (Int32) m_instances.size() - 1;
            hasEvent = CompileEvents( instance ) || hasEvent;
        }
        if ( !hasEvent )
        {
            error = "The Control Rig has no event node (BeginExecution, PrepareForExecution or InverseExecution) that runs anything";
            return false;
        }
        for ( size_t n=0; n<m_program.nodes.size(); ++n )
            if ( !m_registry.IsRegistered( m_program.nodes[ n ].unit ) )
                AddUnique( m_unsupported, ANIMATION::CRigUnitRegistry::NormalizeName( m_program.nodes[ n ].unit ) );
        CORE::CString problem;
        if ( !m_program.Validate( problem ) )
        {
            error = "The compiled program is not valid: " + problem;
            return false;
        }
        return true;
    }

    private:

    // --- the model

    static CORE::CString NodeKeyOf( const CUnrealRigVMModel& model, const TNode& node )
    {GUCEF_TRACE;

        if ( node.injectedOnNode < 0 || (size_t) node.injectedOnNode >= model.nodes.size() )
            return node.objectName;
        return NodeKeyOf( model, model.nodes[ (size_t) node.injectedOnNode ] ) + "." + node.injectedOnPin + "->" + node.objectName;
    }

    void IndexModel( void )
    {GUCEF_TRACE;

        m_nodeByKey.resize( m_model.graphs.size() );
        m_linksByTarget.resize( m_model.graphs.size() );
        m_linksBySource.resize( m_model.graphs.size() );
        for ( size_t n=0; n<m_model.nodes.size(); ++n )
        {
            const TNode& node = m_model.nodes[ n ];
            if ( node.graph >= 0 && (size_t) node.graph < m_nodeByKey.size() )
                m_nodeByKey[ (size_t) node.graph ][ NodeKeyOf( m_model, node ) ] = (Int32) n;
        }
        for ( size_t l=0; l<m_model.links.size(); ++l )
        {
            const CUnrealRigVMModel::SLink& link = m_model.links[ l ];
            if ( link.graph < 0 || (size_t) link.graph >= m_linksByTarget.size() )
                continue;
            m_linksByTarget[ (size_t) link.graph ][ link.targetPinPath ].push_back( link.sourcePinPath );
            m_linksBySource[ (size_t) link.graph ][ link.sourcePinPath ].push_back( link.targetPinPath );
        }
    }

    /** The paths of the pins of a node within the node, "Item.Name" for a sub pin */
    const CORE::CString::StringVector& PinPaths( Int32 nodeIndex )
    {GUCEF_TRACE;

        GUCEF::map< Int32, CORE::CString::StringVector >::iterator found = m_pinPaths.find( nodeIndex );
        if ( found != m_pinPaths.end() )
            return found->second;
        const TNode& node = m_model.nodes[ (size_t) nodeIndex ];
        CORE::CString::StringVector paths;
        for ( size_t p=0; p<node.pins.size(); ++p )
        {
            const Int32 parent = node.pins[ p ].parent;
            if ( parent >= 0 && (size_t) parent < paths.size() )
                paths.push_back( paths[ (size_t) parent ] + "." + node.pins[ p ].name );
            else
                paths.push_back( node.pins[ p ].name );
        }
        return m_pinPaths.insert( GUCEF::map< Int32, CORE::CString::StringVector >::value_type( nodeIndex, paths ) ).first->second;
    }

    Int32 FindPin( Int32 nodeIndex, const CORE::CString& pinPath )
    {GUCEF_TRACE;

        const CORE::CString::StringVector& paths = PinPaths( nodeIndex );
        for ( size_t p=0; p<paths.size(); ++p )
            if ( paths[ p ] == pinPath )
                return (Int32) p;
        return -1;
    }

    /** The node and pin a link end names: the node is the longest prefix of the path that is a node of the graph */
    bool ParseEnd( Int32 graph, const CORE::CString& path, Int32& nodeIndex, CORE::CString& pinPath ) const
    {GUCEF_TRACE;

        if ( graph < 0 || (size_t) graph >= m_nodeByKey.size() )
            return false;
        const GUCEF::map< CORE::CString, Int32 >& nodes = m_nodeByKey[ (size_t) graph ];
        Int32 best = -1;
        CORE::CString bestPin;
        UInt32 at = 0;
        const UInt32 length = path.Length();
        while ( at < length )
        {
            const Int32 dot = path.HasChar( '.', at, true );
            if ( dot < 0 )
                break;
            GUCEF::map< CORE::CString, Int32 >::const_iterator found = nodes.find( path.SubstrToIndex( (UInt32) dot ) );
            if ( found != nodes.end() )
            {
                best = found->second;
                bestPin = path.SubstrFromRange( (UInt32) dot + 1, length );
            }
            at = (UInt32) dot + 1;
        }
        if ( best < 0 )
            return false;
        nodeIndex = best;
        pinPath = bestPin;
        return true;
    }

    CORE::CString KeyOf( Int32 nodeIndex ) const
    {GUCEF_TRACE;

        return NodeKeyOf( m_model, m_model.nodes[ (size_t) nodeIndex ] );
    }

    static bool IsExecutePin( const TPin& pin )
    {GUCEF_TRACE;

        return pin.cppType.HasSubstr( "ExecuteContext" ) >= 0;
    }

    static bool IsInputPin( const TPin& pin )
    {GUCEF_TRACE;

        return "Input" == pin.direction || "IO" == pin.direction;
    }

    static bool IsOutputPin( const TPin& pin )
    {GUCEF_TRACE;

        return "Output" == pin.direction || "IO" == pin.direction;
    }

    const CUnrealRigVMModel::SGraph& GraphOf( const CInstance& instance ) const
    {GUCEF_TRACE;

        return m_model.graphs[ (size_t) instance.GetGraph() ];
    }

    // --- variables

    void DeclareVariables( void )
    {GUCEF_TRACE;

        for ( size_t v=0; v<m_model.variables.size(); ++v )
            DeclareVariable( m_model.variables[ v ].name, TypeOfVariable( m_model.variables[ v ] ), m_model.variables[ v ].defaultValue, m_model.variables[ v ].typeCategory + ( m_model.variables[ v ].isArray ? " array " : " " ) + m_model.variables[ v ].typeObject );
    }

    /** Adds a variable to the program once; a type the runtime has no name for is kept as "unsupported" and listed */
    /** Whether the default of an array type is the text of one struct ("(Key=Value,...)") instead of a list of elements */
    static bool IsElementFormOfArray( const CORE::CString& type, const CORE::CString& text )
    {GUCEF_TRACE;

        if ( !type.EndsWith( "Array" ) || text.Length() < 3 || static_cast< UInt32 >( '(' ) != text[ 0 ] || static_cast< UInt32 >( '(' ) == text[ 1 ] )
            return false;
        // a key before the first separator: "(X=" is a struct, "(1.0,2.0)" and "(Name,Other)" are lists
        for ( UInt32 i=1; i<text.Length(); ++i )
        {
            const UInt32 c = text[ i ];
            if ( '=' == c )
                return true;
            if ( ',' == c || ')' == c || '(' == c || '"' == c )
                return false;
        }
        return false;
    }

    void DeclareVariable( const CORE::CString& name, const CORE::CString& type, const CORE::CString& defaultValue, const CORE::CString& typeText )
    {GUCEF_TRACE;

        if ( name.IsNULLOrEmpty() || GUCEF_NULL != m_program.FindVariable( name ) )
            return;
        TProgram::SVariable variable;
        variable.name = name;
        variable.type = type.IsNULLOrEmpty() ? CORE::CString( "unsupported" ) : type;
        variable.defaultValue = defaultValue;
        if ( IsElementFormOfArray( type, defaultValue ) )
        {
            // the default of an array that is the text of one struct ("(X=0,Y=0,Z=0)"): the engine cannot import it into the
            // array, which stays empty
            variable.defaultValue = "()";
            AddUnique( m_notes, "The default \"" + defaultValue + "\" of the array variable \"" + name + "\" is the text of one element: the array starts empty" );
        }
        m_program.variables.push_back( variable );
        if ( type.IsNULLOrEmpty() )
            AddUnique( m_unsupported, "variable type " + typeText.Trim( true ).Trim( false ) + " (" + name + ")" );
    }

    /**
     *  The name of the variable of the program that a variable node of the instance reads: a local variable of the function the
     *  instance (or an enclosing one) expands is a variable of the program of its own, the others are variables of the rig.
     */
    CORE::CString VariableNameOf( Int32 instanceIndex, const CORE::CString& name, const CORE::CString& cppType )
    {GUCEF_TRACE;

        for ( Int32 i=instanceIndex; i >= 0; i = m_instances[ (size_t) i ].GetParent() )
        {
            const CUnrealRigVMModel::SGraph& graph = GraphOf( m_instances[ (size_t) i ] );
            for ( size_t v=0; v<graph.localVariables.size(); ++v )
            {
                if ( graph.localVariables[ v ].name != name )
                    continue;
                const CORE::CString programName = m_instances[ (size_t) i ].GetPrefix() + name;
                DeclareVariable( programName, TypeOfVariable( graph.localVariables[ v ] ), graph.localVariables[ v ].defaultValue, graph.localVariables[ v ].cppType );
                return programName;
            }
        }
        const CORE::CString nodeType = TypeOfCppType( cppType );
        const TProgram::SVariable* existing = m_program.FindVariable( name );
        if ( GUCEF_NULL == existing )
        {
            DeclareVariable( name, nodeType, CORE::CString::Empty, cppType );
            return name;
        }
        if ( !nodeType.IsNULLOrEmpty() && existing->type != nodeType )
        {
            // a node that reads the same name as another type than the variable of that name is a variable of its own (the
            // locals of different functions share names; the editor scopes them, the program has one list)
            const CORE::CString typedName = name + " <" + nodeType + ">";
            DeclareVariable( typedName, nodeType, CORE::CString::Empty, cppType );
            return typedName;
        }
        return name;
    }

    // --- expansion of collapse nodes and function references

    Int32 ChildInstance( Int32 instanceIndex, Int32 nodeIndex )
    {GUCEF_TRACE;

        const CORE::CString key = CORE::Int32ToString( instanceIndex ) + ":" + CORE::Int32ToString( nodeIndex );
        GUCEF::map< CORE::CString, Int32 >::const_iterator found = m_childInstances.find( key );
        if ( found != m_childInstances.end() )
            return found->second;
        const TNode& node = m_model.nodes[ (size_t) nodeIndex ];
        Int32 result = -1;
        if ( node.containedGraph >= 0 && m_instances[ (size_t) instanceIndex ].GetDepth() < MAX_INSTANCE_DEPTH )
        {
            CInstance child( node.containedGraph, m_instances[ (size_t) instanceIndex ].GetPrefix() + node.objectName + "/", instanceIndex, nodeIndex );
            child.SetDepth( m_instances[ (size_t) instanceIndex ].GetDepth() + 1 );
            m_instances.push_back( child );
            result = (Int32) m_instances.size() - 1;
        }
        else
            m_notes.push_back( "The node " + node.objectName + " refers to a graph that is not available (or nested deeper than " + CORE::UInt32ToString( MAX_INSTANCE_DEPTH ) + " levels): it is left out" );
        m_childInstances[ key ] = result;
        return result;
    }

    Int32 FindNodeOfClass( Int32 graph, const CORE::CString& className ) const
    {GUCEF_TRACE;

        for ( size_t n=0; n<m_model.nodes.size(); ++n )
            if ( m_model.nodes[ n ].graph == graph && m_model.nodes[ n ].className == className && m_model.nodes[ n ].injectedOnNode < 0 )
                return (Int32) n;
        return -1;
    }

    // --- values

    /** The default of a pin of the node as a literal; none for a pin without text */
    CSource DefaultOf( Int32 nodeIndex, const CORE::CString& pinPath )
    {GUCEF_TRACE;

        const Int32 pin = FindPin( nodeIndex, pinPath );
        if ( pin < 0 || m_model.nodes[ (size_t) nodeIndex ].pins[ (size_t) pin ].defaultValue.IsNULLOrEmpty() )
            return CSource();
        return CSource::Literal( m_model.nodes[ (size_t) nodeIndex ].pins[ (size_t) pin ].defaultValue );
    }

    /** What feeds an input pin of a node: the output a link comes from, or nothing */
    CSource ResolveInput( Int32 instanceIndex, Int32 nodeIndex, const CORE::CString& pinPath, UInt32 depth )
    {GUCEF_TRACE;

        if ( depth > MAX_RESOLVE_DEPTH )
        {
            AddUnique( m_notes, "The links of the node " + m_model.nodes[ (size_t) nodeIndex ].objectName + " nest deeper than " + CORE::UInt32ToString( MAX_RESOLVE_DEPTH ) + " nodes: the value is left out" );
            return CSource();
        }
        const Int32 graph = m_instances[ (size_t) instanceIndex ].GetGraph();
        const CORE::CString target = KeyOf( nodeIndex ) + "." + pinPath;
        GUCEF::map< CORE::CString, CORE::CString::StringVector >::const_iterator links = m_linksByTarget[ (size_t) graph ].find( target );
        if ( links == m_linksByTarget[ (size_t) graph ].end() || links->second.empty() )
        {
            const Int32 pin = FindPin( nodeIndex, pinPath );
            if ( pin >= 0 && !m_model.nodes[ (size_t) nodeIndex ].pins[ (size_t) pin ].boundVariablePath.IsNULLOrEmpty() )
                return BoundVariable( instanceIndex, m_model.nodes[ (size_t) nodeIndex ].pins[ (size_t) pin ] );
            return CSource();
        }
        if ( links->second.size() > 1 )
            AddUnique( m_notes, "The pin " + target + " has " + CORE::UInt32ToString( (UInt32) links->second.size() ) + " links: the first is used" );
        Int32 sourceNode = -1;
        CORE::CString sourcePin;
        if ( !ParseEnd( graph, links->second[ 0 ], sourceNode, sourcePin ) )
        {
            AddUnique( m_notes, "The link " + links->second[ 0 ] + " -> " + target + " names a node that is not in the graph: the value is left out" );
            return CSource();
        }
        return ResolveOutput( instanceIndex, sourceNode, sourcePin, depth + 1 );
    }

    /** A pin bound to a variable: the value of the variable */
    CSource BoundVariable( Int32 instanceIndex, const TPin& pin )
    {GUCEF_TRACE;

        CORE::CString name = pin.boundVariablePath;
        CORE::CString member;
        const Int32 dot = name.HasChar( '.' );
        if ( dot >= 0 )
        {
            member = name.SubstrFromRange( (UInt32) dot, name.Length() );
            name = name.SubstrToIndex( (UInt32) dot );
        }
        const CORE::CString variable = VariableNameOf( instanceIndex, name, pin.cppType );
        const CORE::CString id = EmitVariableGetter( "bound:" + variable, variable );
        return CSource::Link( id, "Value" + member );
    }

    /** The value of an input pin of a node, else the default of the pin of that name */
    CSource ResolveInputOrDefault( Int32 instanceIndex, Int32 nodeIndex, const CORE::CString& pinPath, UInt32 depth )
    {GUCEF_TRACE;

        CSource source = ResolveInput( instanceIndex, nodeIndex, pinPath, depth );
        return source.IsNone() ? DefaultOf( nodeIndex, pinPath ) : source;
    }

    /** What a pin of a node gives, seen from the instance: a link to a node of the program, or what feeds it through */
    CSource ResolveOutput( Int32 instanceIndex, Int32 nodeIndex, const CORE::CString& pinPath, UInt32 depth )
    {GUCEF_TRACE;

        const TNode& node = m_model.nodes[ (size_t) nodeIndex ];
        if ( "RigVMRerouteNode" == node.className )
            return ResolveInputOrDefault( instanceIndex, nodeIndex, "Value", depth );
        if ( "RigVMFunctionEntryNode" == node.className )
        {
            const Int32 owner = m_instances[ (size_t) instanceIndex ].GetOwnerNode();
            const Int32 parent = m_instances[ (size_t) instanceIndex ].GetParent();
            if ( owner < 0 || parent < 0 )
                return CSource();
            return ResolveInputOrDefault( parent, owner, pinPath, depth );
        }
        if ( "RigVMCollapseNode" == node.className || "RigVMAggregateNode" == node.className || "RigVMFunctionReferenceNode" == node.className )
        {
            const Int32 child = ChildInstance( instanceIndex, nodeIndex );
            if ( child < 0 )
                return CSource();
            const Int32 result = FindNodeOfClass( m_instances[ (size_t) child ].GetGraph(), "RigVMFunctionReturnNode" );
            if ( result < 0 )
                return CSource();
            return ResolveInputOrDefault( child, result, pinPath, depth );
        }
        if ( "RigVMVariableNode" == node.className )
        {
            const Int32 namePin = FindPin( nodeIndex, "Variable" );
            const Int32 valuePin = FindPin( nodeIndex, "Value" );
            if ( namePin < 0 || valuePin < 0 )
                return CSource();
            const CORE::CString variable = VariableNameOf( instanceIndex, node.pins[ (size_t) namePin ].defaultValue, node.pins[ (size_t) valuePin ].cppType );
            const CORE::CString id = EmitVariableGetter( m_instances[ (size_t) instanceIndex ].GetPrefix() + KeyOf( nodeIndex ), variable );
            return CSource::Link( id, pinPath );
        }
        if ( "RigVMUnitNode" == node.className && IsDebugDrawUnit( node.unitName ) )
            return ResolveInputOrDefault( instanceIndex, nodeIndex, pinPath, depth );
        const CORE::CString id = EmitNode( instanceIndex, nodeIndex, CGate() );
        if ( id.IsNULLOrEmpty() )
            return CSource();
        return CSource::Link( id, pinPath );
    }

    // --- nodes of the program

    CORE::CString EmitVariableGetter( const CORE::CString& id, const CORE::CString& variable )
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_program.FindNode( id ) )
            return id;
        TProgram::SNode node;
        node.id = id;
        node.unit = "GetVariable";
        TProgram::SInput name;
        name.pin = "Variable";
        name.literal = variable;
        node.inputs.push_back( name );
        node.outputs.push_back( "Value" );
        m_program.nodes.push_back( node );
        return id;
    }

    static CORE::CString UnitOf( const TNode& node )
    {GUCEF_TRACE;

        if ( "RigVMIfNode" == node.className )
            return "If";
        if ( "RigVMSelectNode" == node.className )
            return "Select";
        if ( "RigVMBranchNode" == node.className )
            return "ControlFlowBranch";
        if ( "RigVMArrayNode" == node.className )
            return node.opCode;
        if ( !node.unitName.IsNULLOrEmpty() )
            return node.unitName;
        if ( !node.templateNotation.IsNULLOrEmpty() )
        {
            const Int32 bracket = node.templateNotation.HasChar( '(' );
            return bracket >= 0 ? node.templateNotation.SubstrToIndex( (UInt32) bracket ) : node.templateNotation;
        }
        return node.className;
    }

    static CORE::CString PreferredType( const TNode& node, const char* argument )
    {GUCEF_TRACE;

        const CORE::CString prefix = CORE::CString( argument ) + "=";
        for ( size_t p=0; p<node.preferredTypes.size(); ++p )
            if ( node.preferredTypes[ p ].StartsWith( prefix ) )
                return TypeOfCppType( node.preferredTypes[ p ].SubstrFromRange( prefix.Length(), node.preferredTypes[ p ].Length() ) );
        return CORE::CString::Empty;
    }

    /** True when the input pin (or a pin below it) of the node is linked */
    bool HasLinkBelow( Int32 instanceIndex, Int32 nodeIndex, Int32 pin )
    {GUCEF_TRACE;

        const TNode& node = m_model.nodes[ (size_t) nodeIndex ];
        const CORE::CString& path = PinPaths( nodeIndex )[ (size_t) pin ];
        if ( !ResolveInput( instanceIndex, nodeIndex, path, 0 ).IsNone() )
            return true;
        for ( size_t p=0; p<node.pins.size(); ++p )
            if ( node.pins[ p ].parent == pin && HasLinkBelow( instanceIndex, nodeIndex, (Int32) p ) )
                return true;
        return false;
    }

    /** Adds the inputs of a pin and its sub pins: the link, else the literal of the pin, else those of its sub pins */
    void EmitPinInputs( Int32 instanceIndex, Int32 nodeIndex, Int32 pin, TProgram::SNode& out )
    {GUCEF_TRACE;

        const TNode& node = m_model.nodes[ (size_t) nodeIndex ];
        const CORE::CString path = PinPaths( nodeIndex )[ (size_t) pin ];
        const CSource source = ResolveInput( instanceIndex, nodeIndex, path, 0 );
        if ( !source.IsNone() )
        {
            AddInput( out, path, source );
            return;
        }
        if ( !HasLinkBelow( instanceIndex, nodeIndex, pin ) && !node.pins[ (size_t) pin ].defaultValue.IsNULLOrEmpty() )
        {
            AddInput( out, path, CSource::Literal( node.pins[ (size_t) pin ].defaultValue ) );
            return;
        }
        for ( size_t p=0; p<node.pins.size(); ++p )
            if ( node.pins[ p ].parent == pin )
                EmitPinInputs( instanceIndex, nodeIndex, (Int32) p, out );
    }

    static void AddInput( TProgram::SNode& node, const CORE::CString& pin, const CSource& source )
    {GUCEF_TRACE;

        for ( size_t i=0; i<node.inputs.size(); ++i )
            if ( node.inputs[ i ].pin == pin )
                return;
        TProgram::SInput input;
        input.pin = pin;
        if ( source.IsLink() )
        {
            input.node = source.GetNode();
            input.outputPin = source.GetPin();
        }
        else
            input.literal = source.GetText();
        node.inputs.push_back( input );
    }

    /** Adds the output pins of a node (the pins that are no execute pins) with their sub pins */
    void EmitOutputs( Int32 nodeIndex, TProgram::SNode& out )
    {GUCEF_TRACE;

        const TNode& node = m_model.nodes[ (size_t) nodeIndex ];
        const CORE::CString::StringVector& paths = PinPaths( nodeIndex );
        for ( size_t p=0; p<node.pins.size(); ++p )
            if ( IsOutputPin( node.pins[ p ] ) && !IsExecutePin( node.pins[ p ] ) )
                AddUnique( out.outputs, paths[ p ] );
    }

    /** The id of the program node of a node of the model, made when it is not there yet; empty for a node that is not a unit */
    CORE::CString EmitNode( Int32 instanceIndex, Int32 nodeIndex, const CGate& gate )
    {GUCEF_TRACE;

        const TNode& node = m_model.nodes[ (size_t) nodeIndex ];
        const CORE::CString id = m_instances[ (size_t) instanceIndex ].GetPrefix() + KeyOf( nodeIndex );
        if ( GUCEF_NULL != m_program.FindNode( id ) )
            return id;
        if ( "RigVMUnitNode" != node.className && "RigVMDispatchNode" != node.className && "RigVMTemplateNode" != node.className &&
             "RigVMIfNode" != node.className && "RigVMSelectNode" != node.className && "RigVMArrayNode" != node.className &&
             "RigVMVariableNode" != node.className && "RigVMBranchNode" != node.className )
        {
            AddUnique( m_unsupported, node.className + " (" + node.objectName + ")" );
            return CORE::CString::Empty;
        }
        if ( !m_emitting.insert( id ).second )
        {
            AddUnique( m_notes, "The links of the node " + id + " form a cycle: the link that closes it is left out" );
            return CORE::CString::Empty;
        }
        TProgram::SNode out;
        out.id = id;
        if ( "RigVMVariableNode" == node.className )
        {
            // a setter: the value of the Value pin is written to the variable
            const Int32 namePin = FindPin( nodeIndex, "Variable" );
            const Int32 valuePin = FindPin( nodeIndex, "Value" );
            if ( namePin < 0 || valuePin < 0 )
            {
                AddUnique( m_unsupported, node.className + " (" + node.objectName + ")" );
                m_emitting.erase( id );
                return CORE::CString::Empty;
            }
            out.unit = "SetVariable";
            AddInput( out, "Variable", CSource::Literal( VariableNameOf( instanceIndex, node.pins[ (size_t) namePin ].defaultValue, node.pins[ (size_t) valuePin ].cppType ) ) );
            EmitPinInputs( instanceIndex, nodeIndex, valuePin, out );
        }
        else
        {
            out.unit = UnitOf( node );
            for ( size_t p=0; p<node.pins.size(); ++p )
                if ( node.pins[ p ].parent < 0 && IsInputPin( node.pins[ p ] ) && !IsExecutePin( node.pins[ p ] ) )
                    EmitPinInputs( instanceIndex, nodeIndex, (Int32) p, out );
            if ( "RigVMIfNode" == node.className || "RigVMSelectNode" == node.className )
            {
                CORE::CString type = PreferredType( node, "True" );
                if ( type.IsNULLOrEmpty() )
                    type = PreferredType( node, "Result" );
                if ( type.IsNULLOrEmpty() )
                    type = PreferredType( node, "Values" );
                if ( type.IsNULLOrEmpty() )
                {
                    const Int32 result = FindPin( nodeIndex, "Result" );
                    if ( result >= 0 )
                        type = TypeOfCppType( node.pins[ (size_t) result ].cppType );
                }
                if ( !type.IsNULLOrEmpty() )
                    AddInput( out, "Type", CSource::Literal( type ) );
            }
            EmitOutputs( nodeIndex, out );
        }
        if ( gate.IsSet() )
            AddInput( out, "$run", CSource::Link( gate.GetNode(), gate.GetPin() ) );
        if ( gate.IsInLoop() )
            AddInput( out, "$loop", CSource::Link( gate.GetLoop(), "Index" ) );
        m_program.nodes.push_back( out );
        m_emitting.erase( id );
        return id;
    }

    // --- execution

    /** A gate that holds when both hold; the nodes of the gate are added to the program */
    CGate Combine( const CGate& outer, const CORE::CString& node, const CORE::CString& pin )
    {GUCEF_TRACE;

        if ( !outer.IsSet() )
            return CGate( node, pin, outer.GetLoop() );
        TProgram::SNode both;
        both.id = node + "/gate" + CORE::UInt32ToString( m_gateCount++ );
        both.unit = "MathBoolAnd";
        AddInput( both, "A", CSource::Link( outer.GetNode(), outer.GetPin() ) );
        AddInput( both, "B", CSource::Link( node, pin ) );
        both.outputs.push_back( "Result" );
        if ( outer.IsInLoop() )
            AddInput( both, "$loop", CSource::Link( outer.GetLoop(), "Index" ) );
        m_program.nodes.push_back( both );
        return CGate( both.id, "Result", outer.GetLoop() );
    }

    /** The nodes that the execute pin (path within the node) of a node leads to */
    void TargetsOf( Int32 instanceIndex, Int32 nodeIndex, const CORE::CString& pinPath, GUCEF::vector< Int32 >& targets )
    {GUCEF_TRACE;

        const Int32 graph = m_instances[ (size_t) instanceIndex ].GetGraph();
        GUCEF::map< CORE::CString, CORE::CString::StringVector >::const_iterator links = m_linksBySource[ (size_t) graph ].find( KeyOf( nodeIndex ) + "." + pinPath );
        if ( links == m_linksBySource[ (size_t) graph ].end() )
            return;
        for ( size_t l=0; l<links->second.size(); ++l )
        {
            Int32 target = -1;
            CORE::CString pin;
            if ( ParseEnd( graph, links->second[ l ], target, pin ) )
                targets.push_back( target );
        }
    }

    /** Follows the execute outputs of a node in pin order; a pin named in 'handled' is left to the caller */
    void WalkOutputs( Int32 instanceIndex, Int32 nodeIndex, const CGate& gate, CORE::CString::StringVector& order, UInt32 depth )
    {GUCEF_TRACE;

        const TNode& node = m_model.nodes[ (size_t) nodeIndex ];
        for ( size_t p=0; p<node.pins.size(); ++p )
        {
            if ( node.pins[ p ].parent >= 0 || !IsOutputPin( node.pins[ p ] ) || !IsExecutePin( node.pins[ p ] ) )
                continue;
            GUCEF::vector< Int32 > targets;
            TargetsOf( instanceIndex, nodeIndex, node.pins[ p ].name, targets );
            for ( size_t t=0; t<targets.size(); ++t )
                VisitExec( instanceIndex, targets[ t ], gate, order, depth + 1 );
        }
    }

    void VisitExec( Int32 instanceIndex, Int32 nodeIndex, const CGate& gate, CORE::CString::StringVector& order, UInt32 depth )
    {GUCEF_TRACE;

        const TNode& node = m_model.nodes[ (size_t) nodeIndex ];
        if ( depth > MAX_RESOLVE_DEPTH )
        {
            AddUnique( m_notes, "The execution chain reaches " + node.objectName + " after more than " + CORE::UInt32ToString( MAX_RESOLVE_DEPTH ) + " nodes: the rest is left out" );
            return;
        }
        const CORE::CString& className = node.className;
        if ( "RigVMFunctionReturnNode" == className )
            return;
        if ( "RigVMRerouteNode" == className || "RigVMFunctionEntryNode" == className )
        {
            WalkOutputs( instanceIndex, nodeIndex, gate, order, depth );
            return;
        }
        if ( "RigVMCollapseNode" == className || "RigVMAggregateNode" == className || "RigVMFunctionReferenceNode" == className )
        {
            if ( !MarkVisited( instanceIndex, nodeIndex, gate ) )
                return;
            const Int32 child = ChildInstance( instanceIndex, nodeIndex );
            if ( child >= 0 )
            {
                const Int32 entry = FindNodeOfClass( m_instances[ (size_t) child ].GetGraph(), "RigVMFunctionEntryNode" );
                if ( entry >= 0 )
                    WalkOutputs( child, entry, gate, order, depth );
            }
            WalkOutputs( instanceIndex, nodeIndex, gate, order, depth );
            return;
        }
        if ( "RigVMUnitNode" == className && IsDebugDrawUnit( node.unitName ) )
        {
            WalkOutputs( instanceIndex, nodeIndex, gate, order, depth );
            return;
        }
        CORE::CString unit;
        if ( "RigVMUnitNode" == className || "RigVMDispatchNode" == className )
            unit = ANIMATION::CRigUnitRegistry::NormalizeName( node.unitName );
        else
        if ( "RigVMBranchNode" == className )
            unit = "ControlFlowBranch";
        if ( "Sequence" == unit || "SequenceAggregate" == unit )
        {
            if ( MarkVisited( instanceIndex, nodeIndex, gate ) )
                WalkOutputs( instanceIndex, nodeIndex, gate, order, depth );
            return;
        }
        if ( "ControlFlowBranch" == unit )
        {
            if ( !MarkVisited( instanceIndex, nodeIndex, gate ) )
                return;
            const CORE::CString id = EmitNode( instanceIndex, nodeIndex, CGate().InLoop( gate.GetLoop() ) );
            if ( id.IsNULLOrEmpty() )
                return;
            order.push_back( id );
            const CGate whenTrue = Combine( gate, id, "True" );
            const CGate whenFalse = Combine( gate, id, "False" );
            for ( size_t p=0; p<node.pins.size(); ++p )
            {
                if ( node.pins[ p ].parent >= 0 || !IsOutputPin( node.pins[ p ] ) || !IsExecutePin( node.pins[ p ] ) )
                    continue;
                const CGate& pinGate = "True" == node.pins[ p ].name ? whenTrue : ( "False" == node.pins[ p ].name ? whenFalse : gate );
                GUCEF::vector< Int32 > targets;
                TargetsOf( instanceIndex, nodeIndex, node.pins[ p ].name, targets );
                for ( size_t t=0; t<targets.size(); ++t )
                    VisitExec( instanceIndex, targets[ t ], pinGate, order, depth + 1 );
            }
            return;
        }
        if ( !MarkVisited( instanceIndex, nodeIndex, gate ) )
            return;
        const CORE::CString id = EmitNode( instanceIndex, nodeIndex, gate );
        if ( !id.IsNULLOrEmpty() )
            order.push_back( id );
        if ( !id.IsNULLOrEmpty() && ANIMATION::CRigUnitsLoop::IsIteratorName( UnitOf( node ) ) )
        {
            // the body is behind every execute pin but Completed; what follows the loop is behind Completed
            const CGate body = gate.InLoop( id );
            for ( size_t p=0; p<node.pins.size(); ++p )
            {
                if ( node.pins[ p ].parent >= 0 || !IsOutputPin( node.pins[ p ] ) || !IsExecutePin( node.pins[ p ] ) )
                    continue;
                GUCEF::vector< Int32 > targets;
                TargetsOf( instanceIndex, nodeIndex, node.pins[ p ].name, targets );
                for ( size_t t=0; t<targets.size(); ++t )
                    VisitExec( instanceIndex, targets[ t ], "Completed" == node.pins[ p ].name ? gate : body, order, depth + 1 );
            }
            return;
        }
        WalkOutputs( instanceIndex, nodeIndex, gate, order, depth );
    }

    /** False when the node was reached before; a second path to a node does not run it again */
    bool MarkVisited( Int32 instanceIndex, Int32 nodeIndex, const CGate& gate )
    {GUCEF_TRACE;

        const CORE::CString key = CORE::Int32ToString( instanceIndex ) + ":" + CORE::Int32ToString( nodeIndex );
        if ( m_visitedExec.insert( key ).second )
            return true;
        AddUnique( m_notes, "The node " + m_instances[ (size_t) instanceIndex ].GetPrefix() + m_model.nodes[ (size_t) nodeIndex ].objectName + " is reached by several execution paths" + ( gate.IsSet() ? CORE::CString( " with conditions" ) : CORE::CString::Empty ) + ": it runs once, at the first" );
        return false;
    }

    /** Compiles the events of the root graph of an instance; true when an event runs something */
    bool CompileEvents( Int32 instanceIndex )
    {GUCEF_TRACE;

        const Int32 graph = m_instances[ (size_t) instanceIndex ].GetGraph();
        bool found = false;
        for ( size_t n=0; n<m_model.nodes.size(); ++n )
        {
            const TNode& node = m_model.nodes[ n ];
            if ( node.graph != graph || "RigVMUnitNode" != node.className || node.injectedOnNode >= 0 )
                continue;
            const CORE::CString unit = ANIMATION::CRigUnitRegistry::NormalizeName( node.unitName );
            CORE::CString event;
            if ( "BeginExecution" == unit )
                event = TProgram::EventForward;
            else
            if ( "PrepareForExecution" == unit )
                event = TProgram::EventConstruction;
            else
            if ( "InverseExecution" == unit )
                event = TProgram::EventBackward;
            else
                continue;
            CORE::CString::StringVector order;
            WalkOutputs( instanceIndex, (Int32) n, CGate(), order, 0 );
            if ( order.empty() )
                continue;
            CORE::CString::StringVector& list = m_program.events[ event ];
            for ( size_t o=0; o<order.size(); ++o )
                list.push_back( order[ o ] );
            found = true;
        }
        return found;
    }

    private:

    const CUnrealRigVMModel& m_model;
    TProgram& m_program;
    CORE::CString::StringVector& m_unsupported;
    CORE::CString::StringVector& m_notes;
    ANIMATION::CRigUnitRegistry m_registry;
    GUCEF::vector< CInstance > m_instances;
    GUCEF::map< CORE::CString, Int32 > m_childInstances;
    GUCEF::vector< GUCEF::map< CORE::CString, Int32 > > m_nodeByKey;
    GUCEF::vector< GUCEF::map< CORE::CString, CORE::CString::StringVector > > m_linksByTarget;
    GUCEF::vector< GUCEF::map< CORE::CString, CORE::CString::StringVector > > m_linksBySource;
    GUCEF::map< Int32, CORE::CString::StringVector > m_pinPaths;
    GUCEF::set< CORE::CString > m_emitting;       /**< the nodes whose inputs are being resolved: a cycle of links is cut */
    GUCEF::set< CORE::CString > m_visitedExec;
    UInt32 m_gateCount;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealRigProgramCompiler::Compile( const CUnrealRigVMModel& model, ASSETCONVERTER::CAssetRigDocument& program, CORE::CString::StringVector& unsupported, CORE::CString::StringVector& notes, CORE::CString& error )
{GUCEF_TRACE;

    unsupported.clear();
    notes.clear();
    error.Clear();
    if ( model.graphs.empty() )
    {
        error = "The model holds no graph";
        return false;
    }
    TProgram definition;
    CCompiler compiler( model, definition, unsupported, notes );
    if ( !compiler.Run( error ) )
        return false;

    // the hierarchy, parents first (stable: an element waits for its parent); a parent the hierarchy lacks is dropped with a note
    const CUnrealRigVMModel::THierarchyElementVector& elements = model.hierarchy;
    GUCEF::vector< UInt8 > isPlaced( elements.size(), 0 );
    size_t placed = 0;
    bool isProgressing = true;
    while ( placed < elements.size() && isProgressing )
    {
        isProgressing = false;
        for ( size_t e=0; e<elements.size(); ++e )
        {
            if ( 0 != isPlaced[ e ] )
                continue;
            const CUnrealRigVMModel::SHierarchyElement& element = elements[ e ];
            bool isParentKnown = element.parentName.IsNULLOrEmpty();
            bool isParentPlaced = isParentKnown;
            for ( size_t q=0; q<elements.size() && !isParentKnown; ++q )
            {
                if ( elements[ q ].name == element.parentName && elements[ q ].type == element.parentType )
                {
                    isParentKnown = true;
                    isParentPlaced = 0 != isPlaced[ q ];
                }
            }
            if ( !isParentPlaced && isParentKnown )
                continue;
            ANIMATION::CRigProgramDefinition::SHierarchyItem item;
            item.name = element.name;
            item.type = element.type;
            if ( isParentKnown )
            {
                item.parentType = element.parentType;
                item.parent = element.parentName;
            }
            else
                notes.push_back( "The parent " + element.parentType + " \"" + element.parentName + "\" of \"" + element.name + "\" is not in the hierarchy: the item has no parent" );
            item.otherParents = element.otherParents;
            item.initial = element.initial;
            item.isInitialGlobal = element.isInitialGlobal;
            item.offset = element.offset;
            item.controlType = element.controlType;
            item.animationType = element.animationType;
            item.primaryAxis = element.primaryAxis;
            item.isShapeVisible = element.isShapeVisible;
            definition.hierarchy.push_back( item );
            isPlaced[ e ] = 1;
            ++placed;
            isProgressing = true;
        }
    }
    if ( placed < elements.size() )
        notes.push_back( CORE::ToString( static_cast< UInt32 >( elements.size() - placed ) ) + " hierarchy elements are left out: their parents form a cycle" );

    ASSETCONVERTER::CAssetRigDocument document;
    document.kind = ASSETCONVERTER::CAssetRigDocument::KindRigProgram;
    document.name = model.name;
    if ( !definition.Serialize( document.document, CORE::CDataNodeSerializableSettings() ) )
    {
        error = "The program cannot be written as a document";
        return false;
    }
    program = document;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigProgramCompiler::Compile( const CUnrealRigVMModel& model, ASSETCONVERTER::CAssetRigDocument& program, CORE::CString::StringVector& unsupported, CORE::CString& error )
{GUCEF_TRACE;

    CORE::CString::StringVector notes;
    return Compile( model, program, unsupported, notes, error );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
