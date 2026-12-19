/*
 *  assetpluginUNREAL_TestApp: Tests of the Control Rig reader, compiler, converter and AnimBlueprint hook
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib.h"
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#include "gucefANIMATION_CRigProgramDefinition.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealRigVMModel.h"
#include "assetpluginUNREAL_CUnrealRigVMLinkReader.h"
#include "assetpluginUNREAL_CUnrealRigVMModelReader.h"
#include "assetpluginUNREAL_CUnrealRigProgramCompiler.h"
#include "assetpluginUNREAL_CUnrealControlRigConverter.h"
#include "assetpluginUNREAL_CUnrealAnimBlueprint.h"
#include "assetpluginUNREAL_CUnrealAnimBlueprintConverter.h"
#include "assetpluginUNREAL_CUnrealEdGraphPins.h"

#include "TestUnrealWriter.h"

#include "TestUnrealControlRig.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

typedef ANIMATION::CRigProgramDefinition TProgram;

static const char* const ExecType = "FRigVMExecuteContext";
static const char* const TransformType = "FTransform";
static const char* const IdentityTransform = "(Rotation=(X=0,Y=0,Z=0,W=1),Translation=(X=0,Y=0,Z=0),Scale3D=(X=1,Y=1,Z=1))";

/*-------------------------------------------------------------------------*/

/** The items of the report of the given kind whose message holds the text; an empty text matches every item */
static UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{GUCEF_TRACE;

    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && ( text.IsNULLOrEmpty() || entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 ) )
                ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

/** Whether a text of the list holds the part */
static bool
HasPart( const CORE::CString::StringVector& list, const char* part )
{GUCEF_TRACE;

    for ( size_t i=0; i<list.size(); ++i )
        if ( list[ i ].HasSubstr( part ) >= 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** A model that tests build in code: graph 0 is the root graph */
class CModelFixture
{
    public:

    CUnrealRigVMModel model;

    CModelFixture( void )
        : model()
    {GUCEF_TRACE;

        model.name = "CR_Test";
        AddGraph( -1, -1, false, "RigVMModel" );
    }

    Int32 AddGraph( Int32 parent, Int32 owner, bool isFunction, const char* name )
    {GUCEF_TRACE;

        CUnrealRigVMModel::SGraph graph;
        graph.name = name;
        graph.parentGraph = parent;
        graph.ownerNode = owner;
        graph.isFunction = isFunction;
        model.graphs.push_back( graph );
        return (Int32) model.graphs.size() - 1;
    }

    Int32 AddNode( Int32 graph, const char* className, const char* name, const char* unit )
    {GUCEF_TRACE;

        CUnrealRigVMModel::SNode node;
        node.className = className;
        node.objectName = name;
        node.unitName = unit;
        node.graph = graph;
        model.nodes.push_back( node );
        return (Int32) model.nodes.size() - 1;
    }

    Int32 AddPin( Int32 node, const char* name, const char* direction, const char* cppType, const char* defaultValue = "", Int32 parent = -1 )
    {GUCEF_TRACE;

        CUnrealRigVMModel::SPin pin;
        pin.name = name;
        pin.direction = direction;
        pin.cppType = cppType;
        pin.defaultValue = defaultValue;
        pin.parent = parent;
        model.nodes[ (size_t) node ].pins.push_back( pin );
        return (Int32) model.nodes[ (size_t) node ].pins.size() - 1;
    }

    /** A pin of the type FRigElementKey with its Type and Name sub pins */
    void AddItemPin( Int32 node, const char* name, const char* bone )
    {GUCEF_TRACE;

        const Int32 item = AddPin( node, name, "Input", "FRigElementKey" );
        AddPin( node, "Type", "Input", "ERigElementType", "Bone", item );
        AddPin( node, "Name", "Input", "FName", bone, item );
    }

    void AddLink( Int32 graph, const char* source, const char* target )
    {GUCEF_TRACE;

        CUnrealRigVMModel::SLink link;
        link.graph = graph;
        link.sourcePinPath = source;
        link.targetPinPath = target;
        model.links.push_back( link );
    }

    /** The BeginExecution event of the graph */
    Int32 AddBegin( Int32 graph )
    {GUCEF_TRACE;

        const Int32 node = AddNode( graph, "RigVMUnitNode", "BeginExecution", "FRigUnit_BeginExecution::Execute" );
        AddPin( node, "ExecuteContext", "Output", ExecType );
        return node;
    }

    /** A unit node that has an execute pin */
    Int32 AddExecUnit( Int32 graph, const char* name, const char* unit )
    {GUCEF_TRACE;

        const Int32 node = AddNode( graph, "RigVMUnitNode", name, unit );
        AddPin( node, "ExecuteContext", "IO", ExecType );
        return node;
    }

    /** A SetTransform unit: the bone, the transform and a weight */
    Int32 AddSetTransform( Int32 graph, const char* name, const char* bone )
    {GUCEF_TRACE;

        const Int32 node = AddExecUnit( graph, name, "FRigUnit_SetTransform::Execute" );
        AddItemPin( node, "Item", bone );
        AddPin( node, "Value", "Input", TransformType, IdentityTransform );
        AddPin( node, "Weight", "Input", "float", "1.000000" );
        return node;
    }

    /** A GetTransform unit: the bone and the transform that is read */
    Int32 AddGetTransform( Int32 graph, const char* name, const char* bone )
    {GUCEF_TRACE;

        const Int32 node = AddNode( graph, "RigVMUnitNode", name, "FRigUnit_GetTransform::Execute" );
        AddItemPin( node, "Item", bone );
        AddPin( node, "Transform", "Output", TransformType );
        return node;
    }
};

/*-------------------------------------------------------------------------*/

/** Compiles the model and reads the result as the runtime does */
static bool
CompileModel( const CUnrealRigVMModel& model, TProgram& program, CORE::CString::StringVector& unsupported, CORE::CString::StringVector& notes, CORE::CString& error )
{GUCEF_TRACE;

    CAssetRigDocument document;
    if ( !CUnrealRigProgramCompiler::Compile( model, document, unsupported, notes, error ) )
        return false;
    if ( CAssetRigDocument::KindRigProgram != document.kind || model.name != document.name )
        return false;
    return program.Deserialize( document.document, CORE::CDataNodeSerializableSettings() );
}

/*-------------------------------------------------------------------------*/

/** True when the input of the node is a link to the output pin of the node */
static bool
IsLinkTo( const TProgram& program, const char* node, const char* pin, const char* sourceNode, const char* sourcePin )
{GUCEF_TRACE;

    const TProgram::SNode* found = program.FindNode( node );
    const TProgram::SInput* input = GUCEF_NULL == found ? GUCEF_NULL : found->FindInput( pin );
    return GUCEF_NULL != input && input->IsLink() && input->node == sourceNode && input->outputPin == sourcePin;
}

/*-------------------------------------------------------------------------*/

/** True when the input of the node is the literal */
static bool
IsLiteral( const TProgram& program, const char* node, const char* pin, const char* literal )
{GUCEF_TRACE;

    const TProgram::SNode* found = program.FindNode( node );
    const TProgram::SInput* input = GUCEF_NULL == found ? GUCEF_NULL : found->FindInput( pin );
    return GUCEF_NULL != input && !input->IsLink() && input->literal == literal;
}

/*-------------------------------------------------------------------------*/

/** True when the event runs exactly the nodes, in that order */
static bool
RunsInOrder( const TProgram& program, const char* event, const char* const* ids, UInt32 count )
{GUCEF_TRACE;

    const CORE::CString::StringVector* list = program.FindEvent( event );
    if ( GUCEF_NULL == list || list->size() != count )
        return false;
    for ( UInt32 i=0; i<count; ++i )
        if ( (*list)[ i ] != ids[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  The objects of a Control Rig package. An object is declared first (Add() returns its package index, 1 based) and filled
 *  after, so that the objects can refer to each other.
 */
class CRigPackageBuilder
{
    public:

    class SProperty
    {
        public:

        CORE::CString name;
        CORE::CString kind;                 /**< "str", "enum", "ref", "refs" or "client" */
        CORE::CString text;
        CORE::CString enumType;
        Int32 reference;
        GUCEF::vector< Int32 > references;

        SProperty( void ) : reference( 0 ) {}
    };

    class SObject
    {
        public:

        CORE::CString className;
        Int32 outer;
        CORE::CString name;
        GUCEF::vector< SProperty > properties;
        bool isLink;
        CORE::CString source;
        CORE::CString target;

        SObject( void ) : outer( 0 ), isLink( false ) {}
    };

    GUCEF::vector< SObject > objects;

    Int32 Add( const char* className, Int32 outer, const char* name )
    {GUCEF_TRACE;

        SObject object;
        object.className = className;
        object.outer = outer;
        object.name = name;
        objects.push_back( object );
        return (Int32) objects.size();
    }

    SProperty& Property( Int32 object, const char* name, const char* kind )
    {GUCEF_TRACE;

        SObject& target = objects[ (size_t) object - 1 ];
        for ( size_t p=0; p<target.properties.size(); ++p )
            if ( target.properties[ p ].name == name )
                return target.properties[ p ];
        SProperty property;
        property.name = name;
        property.kind = kind;
        target.properties.push_back( property );
        return target.properties.back();
    }

    void Str( Int32 object, const char* name, const char* text )
    {GUCEF_TRACE;

        Property( object, name, "str" ).text = text;
    }

    void Enum( Int32 object, const char* name, const char* enumType, const char* text )
    {GUCEF_TRACE;

        SProperty& property = Property( object, name, "enum" );
        property.enumType = enumType;
        property.text = text;
    }

    void Ref( Int32 object, const char* name, Int32 reference )
    {GUCEF_TRACE;

        Property( object, name, "ref" ).reference = reference;
    }

    /** Appends to the array of references of the property */
    void AddTo( Int32 object, const char* name, Int32 reference )
    {GUCEF_TRACE;

        Property( object, name, "refs" ).references.push_back( reference );
    }

    void Link( Int32 object, const char* source, const char* target )
    {GUCEF_TRACE;

        objects[ (size_t) object - 1 ].isLink = true;
        objects[ (size_t) object - 1 ].source = source;
        objects[ (size_t) object - 1 ].target = target;
    }

    /** A pin of a node or of a pin (the owner), listed in the Pins or SubPins of the owner */
    Int32 Pin( Int32 node, Int32 ownerPin, const char* name, const char* direction, const char* cppType, const char* defaultValue = "" )
    {GUCEF_TRACE;

        const Int32 pin = Add( "RigVMPin", ownerPin > 0 ? ownerPin : node, name );
        Enum( pin, "Direction", "ERigVMPinDirection", direction );
        Str( pin, "CPPType", cppType );
        if ( 0 != *defaultValue )
            Str( pin, "DefaultValue", defaultValue );
        AddTo( ownerPin > 0 ? ownerPin : node, ownerPin > 0 ? "SubPins" : "Pins", pin );
        return pin;
    }

    Int32 Unit( Int32 graph, const char* name, const char* function )
    {GUCEF_TRACE;

        const Int32 node = Add( "RigVMUnitNode", graph, name );
        Str( node, "ResolvedFunctionName", function );
        AddTo( graph, "Nodes", node );
        return node;
    }

    Int32 Class( CTestPackageWriter& writer, Int32 scriptPackage, const CORE::CString& name, GUCEF::vector< CORE::CString >& names, GUCEF::vector< Int32 >& imports ) const
    {GUCEF_TRACE;

        for ( size_t c=0; c<names.size(); ++c )
            if ( names[ c ] == name )
                return imports[ c ];
        names.push_back( name );
        imports.push_back( writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, name ) );
        return imports.back();
    }

    static CTestType T( const char* name ) { return CTestType( name ); }
    static CTestType T( const char* name, const CTestType& a ) { return CTestType( name, a ); }

    static void WriteRefs( CTestPropertyWriter& p, CTestByteWriter& body, const SProperty& property )
    {GUCEF_TRACE;

        CTestPropertyWriter::SOpen o = p.Begin( property.name, T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( (Int32) property.references.size() );
        for ( size_t r=0; r<property.references.size(); ++r )
            body.I32( property.references[ r ] );
        p.End( o );
    }

    void Build( Int32 ue5, GUCEF::vector< UInt8 >& bytes ) const
    {GUCEF_TRACE;

        CTestPackageWriter writer( -8, 522, ue5 );
        writer.packageName = "/Game/A/CR_Test";
        const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/RigVM" );
        GUCEF::vector< CORE::CString > classNames;
        GUCEF::vector< Int32 > classImports;
        for ( size_t o=0; o<objects.size(); ++o )
        {
            const SObject& object = objects[ o ];
            CTestByteWriter body;
            if ( object.isLink )
            {
                body.Str( object.source );
                body.Str( object.target );
            }
            else
            {
                writer.BeginBody( body );
                CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
                for ( size_t i=0; i<object.properties.size(); ++i )
                {
                    const SProperty& property = object.properties[ i ];
                    if ( "str" == property.kind )
                    {
                        CTestPropertyWriter::SOpen s = p.Begin( property.name, T( "StrProperty" ) );
                        body.Str( property.text );
                        p.End( s );
                    }
                    else
                    if ( "enum" == property.kind )
                    {
                        CTestPropertyWriter::SOpen s = p.Begin( property.name, T( "ByteProperty", T( property.enumType.C_String() ) ) );
                        writer.names.WriteName( body, property.enumType + "::" + property.text );
                        p.End( s );
                    }
                    else
                    if ( "ref" == property.kind )
                    {
                        CTestPropertyWriter::SOpen s = p.Begin( property.name, T( "ObjectProperty" ) );
                        body.I32( property.reference );
                        p.End( s );
                    }
                    else
                    if ( "refs" == property.kind )
                        WriteRefs( p, body, property );
                    else
                    if ( "client" == property.kind )
                    {
                        // the RigVMClient struct: the model graphs and the function library
                        CTestPropertyWriter::SOpen s = p.Begin( property.name, StructType( "RigVMClient" ) );
                        SProperty models;
                        models.name = "Models";
                        models.references = property.references;
                        WriteRefs( p, body, models );
                        CTestPropertyWriter::SOpen l = p.Begin( "FunctionLibrary", T( "ObjectProperty" ) );
                        body.I32( property.reference );
                        p.End( l );
                        p.None();
                        p.End( s );
                    }
                }
                p.None();
                body.Bool32( false );
            }
            writer.AddExport( Class( writer, scriptPackage, object.className, classNames, classImports ), object.outer, object.name, body );
        }
        writer.Build( bytes );
    }
};

/*-------------------------------------------------------------------------*/

/** A rig of a node that sets the transform of a bone from another: the link between the pins is a link of the graph */
static void
BuildPackageRig( CRigPackageBuilder& rig, bool clientForm )
{GUCEF_TRACE;

    const Int32 blueprint = rig.Add( "ControlRigBlueprint", 0, "CR_Test" );
    const Int32 graph = rig.Add( "RigVMGraph", blueprint, "RigVMModel" );
    if ( clientForm )
    {
        CRigPackageBuilder::SProperty& client = rig.Property( blueprint, "RigVMClient", "client" );
        client.references.push_back( graph );
    }
    else
        rig.Ref( blueprint, "Model", graph );

    const Int32 begin = rig.Unit( graph, "BeginExecution", "FRigUnit_BeginExecution::Execute" );
    rig.Pin( begin, 0, "ExecuteContext", "Output", ExecType );

    const Int32 get = rig.Unit( graph, "GetPelvis", "FRigUnit_GetTransform::Execute" );
    const Int32 getItem = rig.Pin( get, 0, "Item", "Input", "FRigElementKey" );
    rig.Pin( get, getItem, "Type", "Input", "ERigElementType", "Bone" );
    rig.Pin( get, getItem, "Name", "Input", "FName", "pelvis" );
    rig.Pin( get, 0, "Transform", "Output", TransformType );

    const Int32 set = rig.Unit( graph, "SetFoot", "FRigUnit_SetTransform::Execute" );
    rig.Pin( set, 0, "ExecuteContext", "IO", ExecType );
    const Int32 setItem = rig.Pin( set, 0, "Item", "Input", "FRigElementKey" );
    rig.Pin( set, setItem, "Type", "Input", "ERigElementType", "Bone" );
    rig.Pin( set, setItem, "Name", "Input", "FName", "foot_l" );
    rig.Pin( set, 0, "Value", "Input", TransformType, IdentityTransform );

    // a comment is not a node of the program
    const Int32 comment = rig.Add( "RigVMCommentNode", graph, "Comment" );
    rig.AddTo( graph, "Nodes", comment );

    const Int32 first = rig.Add( "RigVMLink", graph, "RigVMLink_0" );
    rig.Link( first, "BeginExecution.ExecuteContext", "SetFoot.ExecuteContext" );
    rig.AddTo( graph, "Links", first );
    const Int32 second = rig.Add( "RigVMLink", graph, "RigVMLink_1" );
    rig.Link( second, "GetPelvis.Transform", "SetFoot.Value" );
    rig.AddTo( graph, "Links", second );
}

/*-------------------------------------------------------------------------*/

static bool
ReadPackageRig( const CRigPackageBuilder& rig, Int32 ue5, CUnrealRigVMModel& model, CORE::CString::StringVector& notes, CORE::CString& error )
{GUCEF_TRACE;

    GUCEF::vector< UInt8 > bytes;
    rig.Build( ue5, bytes );
    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "rig" ) )
        return false;
    CUnrealRigVMModelReader reader;
    const bool ok = reader.Read( package, 0, model );
    notes = reader.GetNotes();
    error = reader.GetError();
    return ok;
}

/*-------------------------------------------------------------------------*/

/** The node of the model of that object name; NULL for none */
static const CUnrealRigVMModel::SNode*
FindModelNode( const CUnrealRigVMModel& model, const char* name )
{GUCEF_TRACE;

    for ( size_t n=0; n<model.nodes.size(); ++n )
        if ( model.nodes[ n ].objectName == name )
            return &model.nodes[ n ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** A hand built AnimGraph of pose nodes for the Control Rig hook of the converter */
class CRigPoseFixture
{
    public:

    CUnrealAnimBlueprint blueprint;

    CRigPoseFixture( void )
        : blueprint()
    {GUCEF_TRACE;

        blueprint.name = "ABP_Rig";
        blueprint.rootNode = AddNode( "AnimGraphNode_Root" );
        AddPin( blueprint.rootNode, "Result", false, "struct", "" );
    }

    Int32 AddNode( const char* className )
    {GUCEF_TRACE;

        const Int32 index = (Int32) blueprint.nodes.size();
        CUnrealAnimBlueprint::SPoseNode node;
        node.className = className;
        node.exportIndex = 1000 + index;
        blueprint.nodes[ index ] = node;
        return index;
    }

    void AddPin( Int32 node, const char* name, bool output, const char* category, const char* defaultValue )
    {GUCEF_TRACE;

        CUnrealEdGraphPin pin;
        pin.name = name;
        pin.direction = output ? CUnrealEdGraphPin::DIRECTION_OUTPUT : CUnrealEdGraphPin::DIRECTION_INPUT;
        pin.category = category;
        if ( CORE::CString( "struct" ) == category )
            pin.subCategoryObject = "/Script/Engine.PoseLink";
        pin.defaultValue = defaultValue;
        blueprint.nodes[ node ].pins.push_back( pin );
    }

    /** Wires the first output pin of 'from' to the input pin 'inName' of 'to' */
    void Link( Int32 from, Int32 to, const char* inName )
    {GUCEF_TRACE;

        CUnrealAnimBlueprint::SPoseNode& source = blueprint.nodes[ from ];
        CUnrealAnimBlueprint::SPoseNode& target = blueprint.nodes[ to ];
        for ( size_t o=0; o<source.pins.size(); ++o )
        {
            if ( CUnrealEdGraphPin::DIRECTION_OUTPUT != source.pins[ o ].direction )
                continue;
            for ( size_t i=0; i<target.pins.size(); ++i )
            {
                if ( CUnrealEdGraphPin::DIRECTION_INPUT != target.pins[ i ].direction || target.pins[ i ].name != inName )
                    continue;
                CUnrealEdGraphPinRef toTarget;
                toTarget.owningNode = to + 1;
                source.pins[ o ].linkedTo.push_back( toTarget );
                CUnrealEdGraphPinRef toSource;
                toSource.owningNode = from + 1;
                target.pins[ i ].linkedTo.push_back( toSource );
                return;
            }
        }
    }

    Int32 Sequence( const char* path )
    {GUCEF_TRACE;

        const Int32 node = AddNode( "AnimGraphNode_SequencePlayer" );
        blueprint.nodes[ node ].node.AddChild( "Node" )->AddChild( "Sequence" )->SetValue( path );
        AddPin( node, "Pose", true, "struct", "" );
        return node;
    }

    Int32 Variable( const char* name, const char* category )
    {GUCEF_TRACE;

        CUnrealAnimBlueprint::SVariable variable;
        variable.name = name;
        variable.category = category;
        blueprint.variables.push_back( variable );
        const Int32 node = AddNode( "K2Node_VariableGet" );
        blueprint.nodes[ node ].node.AddChild( "VariableReference" )->AddChild( "MemberName" )->SetValue( name );
        AddPin( node, name, true, category, "" );
        return node;
    }

    /** A Control Rig node on the pose of 'source': 'rigClass' is the class of the rig ("/Game/A/CR_Test.CR_Test_C"), empty for none */
    Int32 ControlRig( Int32 source, const char* rigClass )
    {GUCEF_TRACE;

        const Int32 node = AddNode( "AnimGraphNode_ControlRig" );
        AddPin( node, "Source", false, "struct", "" );
        AddPin( node, "Pose", true, "struct", "" );
        if ( 0 != *rigClass )
            blueprint.nodes[ node ].node.AddChild( "Node" )->AddChild( "ControlRigClass" )->SetValue( rigClass );
        Link( source, node, "Source" );
        return node;
    }

    bool Convert( const CUnrealObjectPathResolver& resolver, CAssetScene& scene, CConversionReport& report )
    {GUCEF_TRACE;

        CUnrealPackage package;
        return CUnrealAnimBlueprintConverter::AddToScene( blueprint, package, resolver, scene, report );
    }
};

/*-------------------------------------------------------------------------*/

static CORE::CString
Attr( const CORE::CDataNode* node, const char* name )
{GUCEF_TRACE;

    return GUCEF_NULL == node ? CORE::CString::Empty : node->GetAttributeValue( name ).AsString();
}

/*-------------------------------------------------------------------------*/

/** The document of the graph with the clip and program tokens replaced by paths, validated by the runtime reader */
static bool
ValidateGraph( const CAssetAnimationGraph& graph, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CString::StringVector clipPaths;
    for ( size_t c=0; c<graph.clips.size(); ++c )
        clipPaths.push_back( graph.clips[ c ].assetPath + "/" + graph.clips[ c ].animationName + ".gucanim" );
    CORE::CString::StringVector programPaths;
    for ( size_t p=0; p<graph.programs.size(); ++p )
        programPaths.push_back( graph.programs[ p ].assetPath + "/" + graph.programs[ p ].programName + ".rigprogram.json" );
    CORE::CDataNode document;
    if ( !graph.BuildDocument( clipPaths, programPaths, document, problem ) )
        return false;
    ANIMATION::CAnimationGraphDefinition definition;
    if ( definition.Read( document, problem ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "The graph " << graph.name << " is not valid: " << problem );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealControlRigTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.ControlRig" );

    GUCEF_TESTFW_TESTCASE( "ControlRig: the RigVMLink reader gives nothing for an export that is not in the package" )
    try
    {
        CUnrealPackage package;
        CORE::CString source = "Node.Pin";
        CORE::CString target = "Other.Pin";
        ASSERT_FALSE( CUnrealRigVMLinkReader::Read( package, 0, source, target ) );
        ASSERT_TRUE( source.IsNULLOrEmpty() && target.IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig reader: a package of the legacy form gives the graph, the nodes with their pin trees, the links; a comment node is no node" )
    try
    {
        CRigPackageBuilder rig;
        BuildPackageRig( rig, false );
        CUnrealRigVMModel model;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( ReadPackageRig( rig, 1012, model, notes, error ) );
        ASSERT_TRUE( "CR_Test" == model.name && 1 == model.graphs.size() && 3 == model.nodes.size() && 2 == model.links.size() );
        ASSERT_TRUE( "RigVMModel" == model.graphs[ 0 ].name && -1 == model.graphs[ 0 ].parentGraph && !model.graphs[ 0 ].isFunction );
        const CUnrealRigVMModel::SNode* set = FindModelNode( model, "SetFoot" );
        ASSERT_TRUE( GUCEF_NULL != set && "RigVMUnitNode" == set->className && "FRigUnit_SetTransform::Execute" == set->unitName );
        ASSERT_TRUE( GUCEF_NULL != set && 5 == set->pins.size() );
        if ( GUCEF_NULL != set && 5 == set->pins.size() )
        {
            ASSERT_TRUE( "ExecuteContext" == set->pins[ 0 ].name && "IO" == set->pins[ 0 ].direction && "FRigVMExecuteContext" == set->pins[ 0 ].cppType );
            ASSERT_TRUE( "Item" == set->pins[ 1 ].name && -1 == set->pins[ 1 ].parent );
            ASSERT_TRUE( "Name" == set->pins[ 3 ].name && 1 == set->pins[ 3 ].parent && "foot_l" == set->pins[ 3 ].defaultValue );
            ASSERT_TRUE( "Value" == set->pins[ 4 ].name && "Input" == set->pins[ 4 ].direction && IdentityTransform == set->pins[ 4 ].defaultValue );
        }
        ASSERT_TRUE( "BeginExecution.ExecuteContext" == model.links[ 0 ].sourcePinPath && "SetFoot.ExecuteContext" == model.links[ 0 ].targetPinPath );
        ASSERT_TRUE( "GetPelvis.Transform" == model.links[ 1 ].sourcePinPath && "SetFoot.Value" == model.links[ 1 ].targetPinPath );
        ASSERT_TRUE( notes.empty() );

        // the model compiles to the program
        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector compileNotes;
        ASSERT_TRUE( CompileModel( model, program, unsupported, compileNotes, error ) );
        ASSERT_TRUE( unsupported.empty() );
        const char* const forward[ 1 ] = { "SetFoot" };
        ASSERT_TRUE( RunsInOrder( program, "forward", forward, 1 ) );
        ASSERT_TRUE( IsLinkTo( program, "SetFoot", "Value", "GetPelvis", "Transform" ) );
        ASSERT_TRUE( IsLiteral( program, "SetFoot", "Item.Name", "foot_l" ) && IsLiteral( program, "GetPelvis", "Item.Name", "pelvis" ) );
        ASSERT_TRUE( IsLiteral( program, "SetFoot", "Item.Type", "Bone" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig reader: the RigVMClient form and an older package version give the same model" )
    try
    {
        CRigPackageBuilder rig;
        BuildPackageRig( rig, true );
        CUnrealRigVMModel client;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( ReadPackageRig( rig, 1012, client, notes, error ) );
        ASSERT_TRUE( 1 == client.graphs.size() && 3 == client.nodes.size() && 2 == client.links.size() );

        CRigPackageBuilder legacy;
        BuildPackageRig( legacy, false );
        CUnrealRigVMModel older;
        ASSERT_TRUE( ReadPackageRig( legacy, 1008, older, notes, error ) );
        ASSERT_TRUE( 1 == older.graphs.size() && 3 == older.nodes.size() && 2 == older.links.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig reader: a package without a model fails with the reason, an export outside the package too" )
    try
    {
        CRigPackageBuilder rig;
        rig.Add( "ControlRigBlueprint", 0, "CR_Empty" );
        CUnrealRigVMModel model;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_FALSE( ReadPackageRig( rig, 1012, model, notes, error ) );
        ASSERT_TRUE( error.HasSubstr( "holds no RigVM model" ) >= 0 );
        ASSERT_TRUE( model.graphs.empty() && model.nodes.empty() );

        GUCEF::vector< UInt8 > bytes;
        rig.Build( 1012, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "rig" ) );
        CUnrealRigVMModelReader reader;
        ASSERT_FALSE( reader.Read( package, 7, model ) );
        ASSERT_TRUE( reader.GetError().HasSubstr( "is not in the package" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig reader: collapse nodes read their contained graph, function references the graph of the function in the library, with its local variables" )
    try
    {
        CRigPackageBuilder rig;
        const Int32 blueprint = rig.Add( "ControlRigBlueprint", 0, "CR_Test" );
        const Int32 graph = rig.Add( "RigVMGraph", blueprint, "RigVMModel" );
        const Int32 library = rig.Add( "RigVMFunctionLibrary", blueprint, "RigVMFunctionLibrary" );
        CRigPackageBuilder::SProperty& client = rig.Property( blueprint, "RigVMClient", "client" );
        client.references.push_back( graph );
        client.reference = library;

        const Int32 collapse = rig.Add( "RigVMCollapseNode", graph, "Foot" );
        rig.AddTo( graph, "Nodes", collapse );
        const Int32 inner = rig.Add( "RigVMGraph", collapse, "Foot_ContainedGraph" );
        rig.Ref( collapse, "ContainedGraph", inner );
        rig.Unit( inner, "Apply", "FRigUnit_SetTransform::Execute" );

        const Int32 function = rig.Add( "RigVMCollapseNode", library, "Step" );
        rig.AddTo( library, "Nodes", function );
        const Int32 functionGraph = rig.Add( "RigVMGraph", function, "Step_ContainedGraph" );
        rig.Ref( function, "ContainedGraph", functionGraph );
        rig.Unit( functionGraph, "Move", "FRigUnit_SetTransform::Execute" );

        const Int32 reference = rig.Add( "RigVMFunctionReferenceNode", graph, "StepCall" );
        rig.AddTo( graph, "Nodes", reference );
        rig.Str( reference, "ReferencedNodePtr", "/Game/A/CR_Test.CR_Test:RigVMFunctionLibrary.Step" );
        const Int32 missing = rig.Add( "RigVMFunctionReferenceNode", graph, "OtherCall" );
        rig.AddTo( graph, "Nodes", missing );
        rig.Str( missing, "ReferencedNodePtr", "/Game/B/Other.Other:RigVMFunctionLibrary.Absent" );

        CUnrealRigVMModel model;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( ReadPackageRig( rig, 1012, model, notes, error ) );
        ASSERT_TRUE( 3 == model.graphs.size() );
        const CUnrealRigVMModel::SNode* collapseNode = FindModelNode( model, "Foot" );
        ASSERT_TRUE( GUCEF_NULL != collapseNode && collapseNode->containedGraph >= 0 );
        if ( GUCEF_NULL != collapseNode && collapseNode->containedGraph >= 0 )
        {
            const CUnrealRigVMModel::SGraph& contained = model.graphs[ (size_t) collapseNode->containedGraph ];
            ASSERT_TRUE( "Foot_ContainedGraph" == contained.name && !contained.isFunction && contained.parentGraph >= 0 && "RigVMModel" == model.graphs[ (size_t) contained.parentGraph ].name );
        }
        const CUnrealRigVMModel::SNode* call = FindModelNode( model, "StepCall" );
        ASSERT_TRUE( GUCEF_NULL != call && "Step" == call->referencedFunction && call->containedGraph >= 0 );
        if ( GUCEF_NULL != call && call->containedGraph >= 0 )
            ASSERT_TRUE( model.graphs[ (size_t) call->containedGraph ].isFunction && "Step_ContainedGraph" == model.graphs[ (size_t) call->containedGraph ].name );
        const CUnrealRigVMModel::SNode* other = FindModelNode( model, "OtherCall" );
        ASSERT_TRUE( GUCEF_NULL != other && "Absent" == other->referencedFunction && other->containedGraph < 0 );
        ASSERT_TRUE( HasPart( notes, "The function Absent of the node OtherCall is not in the function library" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig compiler: a chain of units becomes the forward event, the literals and the links of the pins are kept, units and axes are those of the engine" )
    try
    {
        CModelFixture f;
        const Int32 begin = f.AddBegin( 0 );
        (void) begin;
        f.AddGetTransform( 0, "GetPelvis", "pelvis" );
        f.AddSetTransform( 0, "SetFoot", "foot_l" );
        f.AddLink( 0, "BeginExecution.ExecuteContext", "SetFoot.ExecuteContext" );
        f.AddLink( 0, "GetPelvis.Transform", "SetFoot.Value" );

        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CompileModel( f.model, program, unsupported, notes, error ) );
        ASSERT_TRUE( "cm" == program.units && "unreal" == program.axes );
        ASSERT_TRUE( unsupported.empty() && notes.empty() );
        const char* const forward[ 1 ] = { "SetFoot" };
        ASSERT_TRUE( RunsInOrder( program, "forward", forward, 1 ) );
        ASSERT_TRUE( GUCEF_NULL == program.FindEvent( "backward" ) && GUCEF_NULL == program.FindEvent( "construction" ) );
        ASSERT_TRUE( 2 == program.nodes.size() );
        ASSERT_TRUE( IsLinkTo( program, "SetFoot", "Value", "GetPelvis", "Transform" ) );
        ASSERT_TRUE( IsLiteral( program, "SetFoot", "Item.Name", "foot_l" ) && IsLiteral( program, "SetFoot", "Item.Type", "Bone" ) );
        ASSERT_TRUE( IsLiteral( program, "SetFoot", "Weight", "1.000000" ) );
        ASSERT_TRUE( IsLiteral( program, "GetPelvis", "Item.Name", "pelvis" ) );
        const TProgram::SNode* get = program.FindNode( "GetPelvis" );
        ASSERT_TRUE( GUCEF_NULL != get && 1 == get->outputs.size() && "Transform" == get->outputs[ 0 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig compiler: prepare, begin and inverse execution are the construction, forward and backward events" )
    try
    {
        CModelFixture f;
        f.AddBegin( 0 );
        const Int32 prepare = f.AddNode( 0, "RigVMUnitNode", "PrepareForExecution", "FRigUnit_PrepareForExecution::Execute" );
        f.AddPin( prepare, "ExecuteContext", "Output", ExecType );
        const Int32 inverse = f.AddNode( 0, "RigVMUnitNode", "InverseExecution", "FRigUnit_InverseExecution::Execute" );
        f.AddPin( inverse, "ExecuteContext", "Output", ExecType );
        f.AddSetTransform( 0, "Forward", "a" );
        f.AddSetTransform( 0, "Construct", "b" );
        f.AddSetTransform( 0, "Backward", "c" );
        f.AddLink( 0, "BeginExecution.ExecuteContext", "Forward.ExecuteContext" );
        f.AddLink( 0, "PrepareForExecution.ExecuteContext", "Construct.ExecuteContext" );
        f.AddLink( 0, "InverseExecution.ExecuteContext", "Backward.ExecuteContext" );

        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CompileModel( f.model, program, unsupported, notes, error ) );
        const char* const forward[ 1 ] = { "Forward" };
        const char* const construction[ 1 ] = { "Construct" };
        const char* const backward[ 1 ] = { "Backward" };
        ASSERT_TRUE( RunsInOrder( program, "forward", forward, 1 ) );
        ASSERT_TRUE( RunsInOrder( program, "construction", construction, 1 ) );
        ASSERT_TRUE( RunsInOrder( program, "backward", backward, 1 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig compiler: a branch gates the nodes of its True and False pins, a nested branch combines the gates, the Completed pin runs with the gate of the branch" )
    try
    {
        CModelFixture f;
        f.AddBegin( 0 );
        const char* const branchUnit = "FRigVMFunction_ControlFlowBranch::Execute";
        const Int32 outer = f.AddExecUnit( 0, "Outer", branchUnit );
        f.AddPin( outer, "Condition", "Input", "bool", "true" );
        f.AddPin( outer, "True", "Output", ExecType );
        f.AddPin( outer, "False", "Output", ExecType );
        f.AddPin( outer, "Completed", "Output", ExecType );
        // the nested branch is a RigVMBranchNode, the class of the editor for a branch node
        const Int32 inner = f.AddExecUnit( 0, "Inner", "" );
        f.model.nodes[ (size_t) inner ].className = "RigVMBranchNode";
        f.AddPin( inner, "Condition", "Input", "bool", "false" );
        f.AddPin( inner, "True", "Output", ExecType );
        f.AddPin( inner, "False", "Output", ExecType );
        f.AddPin( inner, "Completed", "Output", ExecType );
        f.AddSetTransform( 0, "BothTrue", "a" );
        f.AddSetTransform( 0, "InnerFalse", "b" );
        f.AddSetTransform( 0, "OuterFalse", "c" );
        f.AddSetTransform( 0, "Always", "d" );
        f.AddLink( 0, "BeginExecution.ExecuteContext", "Outer.ExecuteContext" );
        f.AddLink( 0, "Outer.True", "Inner.ExecuteContext" );
        f.AddLink( 0, "Inner.True", "BothTrue.ExecuteContext" );
        f.AddLink( 0, "Inner.False", "InnerFalse.ExecuteContext" );
        f.AddLink( 0, "Outer.False", "OuterFalse.ExecuteContext" );
        f.AddLink( 0, "Outer.Completed", "Always.ExecuteContext" );

        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CompileModel( f.model, program, unsupported, notes, error ) );
        ASSERT_TRUE( unsupported.empty() );
        const char* const forward[ 6 ] = { "Outer", "Inner", "BothTrue", "InnerFalse", "OuterFalse", "Always" };
        ASSERT_TRUE( RunsInOrder( program, "forward", forward, 6 ) );
        ASSERT_TRUE( IsLiteral( program, "Outer", "Condition", "true" ) );
        ASSERT_TRUE( GUCEF_NULL == program.FindNode( "Inner" )->FindInput( "$run" ) );
        ASSERT_TRUE( IsLinkTo( program, "OuterFalse", "$run", "Outer", "False" ) );
        ASSERT_TRUE( IsLinkTo( program, "BothTrue", "$run", "Inner/gate0", "Result" ) );
        ASSERT_TRUE( IsLinkTo( program, "InnerFalse", "$run", "Inner/gate1", "Result" ) );
        ASSERT_TRUE( GUCEF_NULL == program.FindNode( "Always" )->FindInput( "$run" ) );
        const TProgram::SNode* gate = program.FindNode( "Inner/gate0" );
        ASSERT_TRUE( GUCEF_NULL != gate && "MathBoolAnd" == gate->unit );
        ASSERT_TRUE( IsLinkTo( program, "Inner/gate0", "A", "Outer", "True" ) && IsLinkTo( program, "Inner/gate0", "B", "Inner", "True" ) );
        ASSERT_TRUE( IsLinkTo( program, "Inner/gate1", "B", "Inner", "False" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig compiler: the body of an array iterator names the iterator in its $loop pin, the Completed pin runs after the loop with the gate of the iterator" )
    try
    {
        CModelFixture f;
        f.AddBegin( 0 );
        const Int32 iterator = f.AddNode( 0, "RigVMArrayNode", "It", "" );
        f.model.nodes[ (size_t) iterator ].opCode = "ArrayIterator";
        f.AddPin( iterator, "ExecuteContext", "IO", ExecType );
        f.AddPin( iterator, "Array", "Input", "TArray<FRigElementKey>" );
        f.AddPin( iterator, "Element", "Output", "FRigElementKey" );
        f.AddPin( iterator, "Index", "Output", "int32" );
        f.AddPin( iterator, "Count", "Output", "int32" );
        f.AddPin( iterator, "Ratio", "Output", "float" );
        f.AddPin( iterator, "Completed", "Output", ExecType );
        f.AddSetTransform( 0, "InLoop", "a" );
        f.AddSetTransform( 0, "InLoopToo", "b" );
        f.AddSetTransform( 0, "AfterLoop", "c" );
        f.AddLink( 0, "BeginExecution.ExecuteContext", "It.ExecuteContext" );
        f.AddLink( 0, "It.ExecuteContext", "InLoop.ExecuteContext" );
        f.AddLink( 0, "InLoop.ExecuteContext", "InLoopToo.ExecuteContext" );
        f.AddLink( 0, "It.Completed", "AfterLoop.ExecuteContext" );

        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CompileModel( f.model, program, unsupported, notes, error ) );
        ASSERT_TRUE( unsupported.empty() );
        const char* const forward[ 4 ] = { "It", "InLoop", "InLoopToo", "AfterLoop" };
        ASSERT_TRUE( RunsInOrder( program, "forward", forward, 4 ) );
        ASSERT_TRUE( "ArrayIterator" == program.FindNode( "It" )->unit );
        ASSERT_TRUE( GUCEF_NULL == program.FindNode( "It" )->FindInput( "$loop" ) );
        ASSERT_TRUE( IsLinkTo( program, "InLoop", "$loop", "It", "Index" ) );
        ASSERT_TRUE( IsLinkTo( program, "InLoopToo", "$loop", "It", "Index" ) );
        ASSERT_TRUE( GUCEF_NULL == program.FindNode( "AfterLoop" )->FindInput( "$loop" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig compiler: a sequence runs its pins in order, a node reached by two paths runs once and is noted" )
    try
    {
        CModelFixture f;
        f.AddBegin( 0 );
        const Int32 sequence = f.AddExecUnit( 0, "Seq", "FRigVMFunction_SequenceExecution::Execute" );
        f.AddPin( sequence, "A", "Output", ExecType );
        f.AddPin( sequence, "B", "Output", ExecType );
        f.AddSetTransform( 0, "First", "a" );
        f.AddSetTransform( 0, "Second", "b" );
        f.AddLink( 0, "BeginExecution.ExecuteContext", "Seq.ExecuteContext" );
        f.AddLink( 0, "Seq.A", "First.ExecuteContext" );
        f.AddLink( 0, "Seq.B", "Second.ExecuteContext" );
        f.AddLink( 0, "Second.ExecuteContext", "First.ExecuteContext" );

        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CompileModel( f.model, program, unsupported, notes, error ) );
        const char* const forward[ 2 ] = { "First", "Second" };
        ASSERT_TRUE( RunsInOrder( program, "forward", forward, 2 ) );
        ASSERT_TRUE( GUCEF_NULL == program.FindNode( "Seq" ) );
        ASSERT_TRUE( HasPart( notes, "The node First is reached by several execution paths" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig compiler: a collapse node and a function reference are inlined with the id of the node as prefix, the pins of the entry take what feeds the node" )
    try
    {
        CModelFixture f;
        f.AddBegin( 0 );
        f.AddGetTransform( 0, "GetPelvis", "pelvis" );
        const Int32 collapse = f.AddExecUnit( 0, "Foot", "" );
        f.model.nodes[ (size_t) collapse ].className = "RigVMCollapseNode";
        f.AddPin( collapse, "Target", "Input", TransformType, IdentityTransform );
        const Int32 inner = f.AddGraph( 0, collapse, false, "Foot_ContainedGraph" );
        f.model.nodes[ (size_t) collapse ].containedGraph = inner;
        const Int32 entry = f.AddNode( inner, "RigVMFunctionEntryNode", "Entry", "" );
        f.AddPin( entry, "ExecuteContext", "Output", ExecType );
        f.AddPin( entry, "Target", "Output", TransformType );
        f.AddSetTransform( inner, "Apply", "foot_l" );
        const Int32 result = f.AddNode( inner, "RigVMFunctionReturnNode", "Return", "" );
        f.AddPin( result, "ExecuteContext", "Input", ExecType );
        f.AddLink( inner, "Entry.ExecuteContext", "Apply.ExecuteContext" );
        f.AddLink( inner, "Entry.Target", "Apply.Value" );
        f.AddLink( inner, "Apply.ExecuteContext", "Return.ExecuteContext" );
        f.AddLink( 0, "BeginExecution.ExecuteContext", "Foot.ExecuteContext" );
        f.AddLink( 0, "GetPelvis.Transform", "Foot.Target" );

        // a function of the library with a local variable, called from the root graph
        const Int32 library = f.AddGraph( -1, -1, true, "Step_ContainedGraph" );
        CUnrealRigVMModel::SVariable local;
        local.name = "Counter";
        local.cppType = "float";
        local.defaultValue = "0.000000";
        f.model.graphs[ (size_t) library ].localVariables.push_back( local );
        const Int32 libEntry = f.AddNode( library, "RigVMFunctionEntryNode", "Entry", "" );
        f.AddPin( libEntry, "ExecuteContext", "Output", ExecType );
        const Int32 setCounter = f.AddNode( library, "RigVMVariableNode", "SetCounter", "" );
        f.AddPin( setCounter, "ExecuteContext", "IO", ExecType );
        f.AddPin( setCounter, "Variable", "Visible", "FName", "Counter" );
        f.AddPin( setCounter, "Value", "Input", "float", "2.500000" );
        const Int32 libReturn = f.AddNode( library, "RigVMFunctionReturnNode", "Return", "" );
        f.AddPin( libReturn, "ExecuteContext", "Input", ExecType );
        f.AddLink( library, "Entry.ExecuteContext", "SetCounter.ExecuteContext" );
        f.AddLink( library, "SetCounter.ExecuteContext", "Return.ExecuteContext" );
        const Int32 call = f.AddExecUnit( 0, "StepCall", "" );
        f.model.nodes[ (size_t) call ].className = "RigVMFunctionReferenceNode";
        f.model.nodes[ (size_t) call ].referencedFunction = "Step";
        f.model.nodes[ (size_t) call ].containedGraph = library;
        f.AddLink( 0, "Foot.ExecuteContext", "StepCall.ExecuteContext" );

        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CompileModel( f.model, program, unsupported, notes, error ) );
        ASSERT_TRUE( unsupported.empty() );
        const char* const forward[ 2 ] = { "Foot/Apply", "StepCall/SetCounter" };
        ASSERT_TRUE( RunsInOrder( program, "forward", forward, 2 ) );
        ASSERT_TRUE( IsLinkTo( program, "Foot/Apply", "Value", "GetPelvis", "Transform" ) );
        ASSERT_TRUE( IsLiteral( program, "Foot/Apply", "Item.Name", "foot_l" ) );
        const TProgram::SVariable* counter = program.FindVariable( "StepCall/Counter" );
        ASSERT_TRUE( GUCEF_NULL != counter && "float" == counter->type && "0.000000" == counter->defaultValue );
        const TProgram::SNode* setter = program.FindNode( "StepCall/SetCounter" );
        ASSERT_TRUE( GUCEF_NULL != setter && "SetVariable" == setter->unit );
        ASSERT_TRUE( IsLiteral( program, "StepCall/SetCounter", "Variable", "StepCall/Counter" ) && IsLiteral( program, "StepCall/SetCounter", "Value", "2.500000" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig compiler: variables of the rig get their runtime type, a getter reads the variable, a type without a runtime name is listed" )
    try
    {
        CModelFixture f;
        CUnrealRigVMModel::SVariable speed;
        speed.name = "Speed";
        speed.typeCategory = "real";
        speed.defaultValue = "300.0";
        f.model.variables.push_back( speed );
        CUnrealRigVMModel::SVariable enabled;
        enabled.name = "bEnabled";
        enabled.typeCategory = "bool";
        f.model.variables.push_back( enabled );
        CUnrealRigVMModel::SVariable direction;
        direction.name = "Direction";
        direction.typeCategory = "struct";
        direction.typeObject = "/Script/CoreUObject.Vector";
        f.model.variables.push_back( direction );
        CUnrealRigVMModel::SVariable weird;
        weird.name = "Odd";
        weird.typeCategory = "struct";
        weird.typeObject = "/Script/Other.WeirdThing";
        f.model.variables.push_back( weird );

        f.AddBegin( 0 );
        const Int32 getter = f.AddNode( 0, "RigVMVariableNode", "GetSpeed", "" );
        f.AddPin( getter, "Variable", "Visible", "FName", "Speed" );
        f.AddPin( getter, "Value", "Output", "float" );
        f.AddSetTransform( 0, "SetFoot", "foot_l" );
        f.AddLink( 0, "BeginExecution.ExecuteContext", "SetFoot.ExecuteContext" );
        f.AddLink( 0, "GetSpeed.Value", "SetFoot.Weight" );

        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CompileModel( f.model, program, unsupported, notes, error ) );
        ASSERT_TRUE( 4 == program.variables.size() );
        const TProgram::SVariable* found = program.FindVariable( "Speed" );
        ASSERT_TRUE( GUCEF_NULL != found && "float" == found->type && "300.0" == found->defaultValue );
        found = program.FindVariable( "bEnabled" );
        ASSERT_TRUE( GUCEF_NULL != found && "bool" == found->type );
        found = program.FindVariable( "Direction" );
        ASSERT_TRUE( GUCEF_NULL != found && "vector" == found->type );
        found = program.FindVariable( "Odd" );
        ASSERT_TRUE( GUCEF_NULL != found && "unsupported" == found->type );
        ASSERT_TRUE( 1 == unsupported.size() && HasPart( unsupported, "variable type" ) && HasPart( unsupported, "Odd" ) );
        ASSERT_TRUE( IsLinkTo( program, "SetFoot", "Weight", "GetSpeed", "Value" ) );
        ASSERT_TRUE( IsLiteral( program, "GetSpeed", "Variable", "Speed" ) );
        const TProgram::SNode* getterNode = program.FindNode( "GetSpeed" );
        ASSERT_TRUE( GUCEF_NULL != getterNode && "GetVariable" == getterNode->unit );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig compiler: the hierarchy of the model is written parents first, a parent that is not in the hierarchy is dropped with a note, a cycle is left out with a note" )
    try
    {
        CModelFixture f;
        f.AddBegin( 0 );
        f.AddSetTransform( 0, "SetFoot", "foot_l" );
        f.AddLink( 0, "BeginExecution.ExecuteContext", "SetFoot.ExecuteContext" );

        // children listed before their parents
        CUnrealRigVMModel::SHierarchyElement hand;
        hand.type = "Control";
        hand.name = "hand_c";
        hand.parentType = "Null";
        hand.parentName = "space_n";
        hand.offset = IdentityTransform;
        hand.initial = IdentityTransform;
        hand.controlType = "Float";
        hand.animationType = "AnimationControl";
        hand.primaryAxis = "X";
        hand.isShapeVisible = true;
        hand.otherParents.push_back( "Bone:root_b:0.5" );
        f.model.hierarchy.push_back( hand );
        CUnrealRigVMModel::SHierarchyElement space;
        space.type = "Null";
        space.name = "space_n";
        space.parentType = "Bone";
        space.parentName = "spine_b";
        space.initial = IdentityTransform;
        f.model.hierarchy.push_back( space );
        CUnrealRigVMModel::SHierarchyElement spine;
        spine.type = "Bone";
        spine.name = "spine_b";
        spine.parentType = "Bone";
        spine.parentName = "root_b";
        f.model.hierarchy.push_back( spine );
        CUnrealRigVMModel::SHierarchyElement root;
        root.type = "Bone";
        root.name = "root_b";
        f.model.hierarchy.push_back( root );
        CUnrealRigVMModel::SHierarchyElement orphan;
        orphan.type = "Null";
        orphan.name = "orphan_n";
        orphan.parentType = "Bone";
        orphan.parentName = "ghost_b";
        f.model.hierarchy.push_back( orphan );

        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CompileModel( f.model, program, unsupported, notes, error ) );
        ASSERT_TRUE( 5 == program.hierarchy.size() );
        for ( size_t i=0; i<program.hierarchy.size(); ++i )
        {
            const TProgram::SHierarchyItem& item = program.hierarchy[ i ];
            if ( item.parent.IsNULLOrEmpty() )
                continue;
            const TProgram::SHierarchyItem* parent = program.FindHierarchyItem( item.parentType, item.parent );
            ASSERT_TRUE( GUCEF_NULL != parent );
            // an item that has a parent comes after it
            size_t parentIndex = program.hierarchy.size();
            for ( size_t q=0; q<program.hierarchy.size(); ++q )
                if ( &program.hierarchy[ q ] == parent )
                    parentIndex = q;
            ASSERT_TRUE( parentIndex < i );
        }
        const TProgram::SHierarchyItem* control = program.FindHierarchyItem( "Control", "hand_c" );
        ASSERT_TRUE( GUCEF_NULL != control && "space_n" == control->parent && "Null" == control->parentType );
        ASSERT_TRUE( "Float" == control->controlType && "AnimationControl" == control->animationType && "X" == control->primaryAxis && control->isShapeVisible );
        ASSERT_TRUE( 1 == control->otherParents.size() && "Bone:root_b:0.5" == control->otherParents[ 0 ] );
        ASSERT_TRUE( IdentityTransform == control->offset && IdentityTransform == control->initial );
        const TProgram::SHierarchyItem* orphanItem = program.FindHierarchyItem( "Null", "orphan_n" );
        ASSERT_TRUE( GUCEF_NULL != orphanItem && orphanItem->parent.IsNULLOrEmpty() );
        ASSERT_TRUE( HasPart( notes, "The parent Bone \"ghost_b\" of \"orphan_n\" is not in the hierarchy" ) );

        // two elements that are each other's parent cannot be placed: they are left out
        CUnrealRigVMModel::SHierarchyElement a;
        a.type = "Null";
        a.name = "a_n";
        a.parentType = "Null";
        a.parentName = "b_n";
        CUnrealRigVMModel::SHierarchyElement b;
        b.type = "Null";
        b.name = "b_n";
        b.parentType = "Null";
        b.parentName = "a_n";
        f.model.hierarchy.clear();
        f.model.hierarchy.push_back( root );
        f.model.hierarchy.push_back( a );
        f.model.hierarchy.push_back( b );
        TProgram cyclic;
        ASSERT_TRUE( CompileModel( f.model, cyclic, unsupported, notes, error ) );
        ASSERT_TRUE( 1 == cyclic.hierarchy.size() && "root_b" == cyclic.hierarchy[ 0 ].name );
        ASSERT_TRUE( HasPart( notes, "2 hierarchy elements are left out" ) );

        // no hierarchy: none in the program
        f.model.hierarchy.clear();
        TProgram none;
        ASSERT_TRUE( CompileModel( f.model, none, unsupported, notes, error ) );
        ASSERT_TRUE( none.hierarchy.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig compiler: a SequenceAggregate runs its pins in order like a Sequence and is no node of the program" )
    try
    {
        CModelFixture f;
        f.AddBegin( 0 );
        const Int32 aggregate = f.AddExecUnit( 0, "Agg", "FRigVMFunction_SequenceAggregate::Execute" );
        f.AddPin( aggregate, "A", "Output", ExecType );
        f.AddPin( aggregate, "B", "Output", ExecType );
        f.AddPin( aggregate, "C", "Output", ExecType );
        f.AddSetTransform( 0, "First", "a" );
        f.AddSetTransform( 0, "Second", "b" );
        f.AddSetTransform( 0, "Third", "c" );
        f.AddLink( 0, "BeginExecution.ExecuteContext", "Agg.ExecuteContext" );
        f.AddLink( 0, "Agg.A", "First.ExecuteContext" );
        f.AddLink( 0, "Agg.B", "Second.ExecuteContext" );
        f.AddLink( 0, "Agg.C", "Third.ExecuteContext" );

        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CompileModel( f.model, program, unsupported, notes, error ) );
        const char* const forward[ 3 ] = { "First", "Second", "Third" };
        ASSERT_TRUE( RunsInOrder( program, "forward", forward, 3 ) );
        ASSERT_TRUE( GUCEF_NULL == program.FindNode( "Agg" ) );
        ASSERT_TRUE( unsupported.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig compiler: the default of an array variable that is the text of one struct starts the array empty with a note, lists and struct defaults are kept" )
    try
    {
        CModelFixture f;
        CUnrealRigVMModel::SVariable points;
        points.name = "Points";
        points.typeCategory = "struct";
        points.typeObject = "/Script/CoreUObject.Vector";
        points.isArray = true;
        points.defaultValue = "(X=0,Y=0,Z=0)";
        f.model.variables.push_back( points );
        CUnrealRigVMModel::SVariable weights;
        weights.name = "Weights";
        weights.typeCategory = "real";
        weights.isArray = true;
        weights.defaultValue = "(1.0,2.0)";
        f.model.variables.push_back( weights );
        CUnrealRigVMModel::SVariable pairs;
        pairs.name = "Pairs";
        pairs.typeCategory = "struct";
        pairs.typeObject = "/Script/CoreUObject.Vector";
        pairs.isArray = true;
        pairs.defaultValue = "((X=1,Y=2,Z=3),(X=4,Y=5,Z=6))";
        f.model.variables.push_back( pairs );
        CUnrealRigVMModel::SVariable single;
        single.name = "Single";
        single.typeCategory = "struct";
        single.typeObject = "/Script/CoreUObject.Vector";
        single.defaultValue = "(X=1,Y=2,Z=3)";
        f.model.variables.push_back( single );
        f.AddBegin( 0 );
        f.AddSetTransform( 0, "SetFoot", "foot_l" );
        f.AddLink( 0, "BeginExecution.ExecuteContext", "SetFoot.ExecuteContext" );

        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CompileModel( f.model, program, unsupported, notes, error ) );
        const TProgram::SVariable* found = program.FindVariable( "Points" );
        ASSERT_TRUE( GUCEF_NULL != found && "vectorArray" == found->type && "()" == found->defaultValue );
        found = program.FindVariable( "Weights" );
        ASSERT_TRUE( GUCEF_NULL != found && "floatArray" == found->type && "(1.0,2.0)" == found->defaultValue );
        found = program.FindVariable( "Pairs" );
        ASSERT_TRUE( GUCEF_NULL != found && "((X=1,Y=2,Z=3),(X=4,Y=5,Z=6))" == found->defaultValue );
        found = program.FindVariable( "Single" );
        ASSERT_TRUE( GUCEF_NULL != found && "vector" == found->type && "(X=1,Y=2,Z=3)" == found->defaultValue );
        ASSERT_TRUE( HasPart( notes, "The default \"(X=0,Y=0,Z=0)\" of the array variable \"Points\" is the text of one element" ) );
        ASSERT_TRUE( !HasPart( notes, "\"Weights\"" ) && !HasPart( notes, "\"Pairs\"" ) && !HasPart( notes, "\"Single\"" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig compiler: a variable node of another type than the variable of its name is a variable of its own named after the name and the type" )
    try
    {
        CModelFixture f;
        CUnrealRigVMModel::SVariable speed;
        speed.name = "Speed";
        speed.typeCategory = "real";
        speed.defaultValue = "300.0";
        f.model.variables.push_back( speed );

        f.AddBegin( 0 );
        const Int32 same = f.AddNode( 0, "RigVMVariableNode", "SameType", "" );
        f.AddPin( same, "Variable", "Visible", "FName", "Speed" );
        f.AddPin( same, "Value", "Output", "float" );
        const Int32 other = f.AddNode( 0, "RigVMVariableNode", "OtherType", "" );
        f.AddPin( other, "Variable", "Visible", "FName", "Speed" );
        f.AddPin( other, "Value", "Output", "FVector" );
        const Int32 again = f.AddNode( 0, "RigVMVariableNode", "OtherAgain", "" );
        f.AddPin( again, "Variable", "Visible", "FName", "Speed" );
        f.AddPin( again, "Value", "Output", "FVector" );
        f.AddSetTransform( 0, "SetFoot", "foot_l" );
        f.AddLink( 0, "BeginExecution.ExecuteContext", "SetFoot.ExecuteContext" );
        f.AddLink( 0, "SameType.Value", "SetFoot.Weight" );
        f.AddLink( 0, "OtherType.Value", "SetFoot.Value" );

        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CompileModel( f.model, program, unsupported, notes, error ) );
        // "Speed" of the rig stays a float, the vector read is the variable "Speed <vector>", declared once
        ASSERT_TRUE( 2 == program.variables.size() );
        const TProgram::SVariable* rigVariable = program.FindVariable( "Speed" );
        ASSERT_TRUE( GUCEF_NULL != rigVariable && "float" == rigVariable->type && "300.0" == rigVariable->defaultValue );
        const TProgram::SVariable* typed = program.FindVariable( "Speed <vector>" );
        ASSERT_TRUE( GUCEF_NULL != typed && "vector" == typed->type );
        ASSERT_TRUE( IsLiteral( program, "SameType", "Variable", "Speed" ) );
        ASSERT_TRUE( IsLiteral( program, "OtherType", "Variable", "Speed <vector>" ) );
        ASSERT_TRUE( unsupported.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig compiler: debug drawing nodes are left out and pass their execution and value through, a node without a runtime unit is listed and kept" )
    try
    {
        CModelFixture f;
        f.AddBegin( 0 );
        const Int32 getter = f.AddNode( 0, "RigVMVariableNode", "GetSpeed", "" );
        f.AddPin( getter, "Variable", "Visible", "FName", "Speed" );
        f.AddPin( getter, "Value", "Output", "float" );
        const Int32 debug = f.AddExecUnit( 0, "Debug", "FRigUnit_VisualDebugFloat::Execute" );
        f.AddPin( debug, "Value", "IO", "float" );
        const Int32 exotic = f.AddExecUnit( 0, "Exotic", "FRigUnit_ExoticThing::Execute" );
        f.AddPin( exotic, "Amount", "Input", "float", "3.0" );
        f.AddSetTransform( 0, "SetFoot", "foot_l" );
        f.AddLink( 0, "BeginExecution.ExecuteContext", "Debug.ExecuteContext" );
        f.AddLink( 0, "Debug.ExecuteContext", "Exotic.ExecuteContext" );
        f.AddLink( 0, "Exotic.ExecuteContext", "SetFoot.ExecuteContext" );
        f.AddLink( 0, "GetSpeed.Value", "Debug.Value" );
        f.AddLink( 0, "Debug.Value", "SetFoot.Weight" );
        CUnrealRigVMModel::SVariable speed;
        speed.name = "Speed";
        speed.typeCategory = "real";
        f.model.variables.push_back( speed );

        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CompileModel( f.model, program, unsupported, notes, error ) );
        ASSERT_TRUE( GUCEF_NULL == program.FindNode( "Debug" ) );
        const char* const forward[ 2 ] = { "Exotic", "SetFoot" };
        ASSERT_TRUE( RunsInOrder( program, "forward", forward, 2 ) );
        ASSERT_TRUE( IsLinkTo( program, "SetFoot", "Weight", "GetSpeed", "Value" ) );
        ASSERT_TRUE( 1 == unsupported.size() && "ExoticThing" == unsupported[ 0 ] );
        ASSERT_TRUE( IsLiteral( program, "Exotic", "Amount", "3.0" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig compiler: a cycle of data links is cut and noted, the program stays valid" )
    try
    {
        CModelFixture f;
        f.AddBegin( 0 );
        const char* const addUnit = "FRigVMFunction_MathFloatAdd::Execute";
        const Int32 a = f.AddNode( 0, "RigVMUnitNode", "AddA", addUnit );
        f.AddPin( a, "A", "Input", "float", "1.0" );
        f.AddPin( a, "Result", "Output", "float" );
        const Int32 b = f.AddNode( 0, "RigVMUnitNode", "AddB", addUnit );
        f.AddPin( b, "A", "Input", "float", "2.0" );
        f.AddPin( b, "Result", "Output", "float" );
        f.AddSetTransform( 0, "SetFoot", "foot_l" );
        f.AddLink( 0, "BeginExecution.ExecuteContext", "SetFoot.ExecuteContext" );
        f.AddLink( 0, "AddA.Result", "SetFoot.Weight" );
        f.AddLink( 0, "AddB.Result", "AddA.A" );
        f.AddLink( 0, "AddA.Result", "AddB.A" );

        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CompileModel( f.model, program, unsupported, notes, error ) );
        ASSERT_TRUE( HasPart( notes, "form a cycle" ) );
        ASSERT_TRUE( GUCEF_NULL != program.FindNode( "AddA" ) && GUCEF_NULL != program.FindNode( "AddB" ) );
        ASSERT_TRUE( unsupported.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig compiler: a model without graph, without an event or with an event that runs nothing is refused with the reason" )
    try
    {
        TProgram program;
        CORE::CString::StringVector unsupported;
        CORE::CString::StringVector notes;
        CORE::CString error;
        CUnrealRigVMModel empty;
        CAssetRigDocument document;
        ASSERT_FALSE( CUnrealRigProgramCompiler::Compile( empty, document, unsupported, notes, error ) );
        ASSERT_TRUE( error.HasSubstr( "no graph" ) >= 0 && document.kind.IsNULLOrEmpty() );

        CModelFixture f;
        f.AddSetTransform( 0, "SetFoot", "foot_l" );
        ASSERT_FALSE( CompileModel( f.model, program, unsupported, notes, error ) );
        ASSERT_TRUE( error.HasSubstr( "no event node" ) >= 0 );

        f.AddBegin( 0 );
        ASSERT_FALSE( CompileModel( f.model, program, unsupported, notes, error ) );
        ASSERT_TRUE( error.HasSubstr( "no event node" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig converter: the rig document of kind rigprogram goes in the scene, the unsupported units are one approximation that names them" )
    try
    {
        CModelFixture f;
        f.AddBegin( 0 );
        const Int32 exotic = f.AddExecUnit( 0, "Exotic", "FRigUnit_ExoticThing::Execute" );
        f.AddPin( exotic, "Amount", "Input", "float", "3.0" );
        const Int32 other = f.AddExecUnit( 0, "Other", "FRigUnit_OtherThing::Execute" );
        f.AddPin( other, "Amount", "Input", "float", "4.0" );
        f.AddSetTransform( 0, "SetFoot", "foot_l" );
        f.AddLink( 0, "BeginExecution.ExecuteContext", "Exotic.ExecuteContext" );
        f.AddLink( 0, "Exotic.ExecuteContext", "Other.ExecuteContext" );
        f.AddLink( 0, "Other.ExecuteContext", "SetFoot.ExecuteContext" );

        CUnrealPackage package;
        CUnrealObjectPathResolver resolver;
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "Content/CR_Test.uasset" );
        ASSERT_TRUE( CUnrealControlRigConverter::AddToScene( package, f.model, resolver, scene, report ) );
        ASSERT_TRUE( 1 == scene.rigDocuments.size() );
        if ( 1 == scene.rigDocuments.size() )
        {
            ASSERT_TRUE( CAssetRigDocument::KindRigProgram == scene.rigDocuments[ 0 ].kind && "CR_Test" == scene.rigDocuments[ 0 ].name );
            TProgram program;
            ASSERT_TRUE( program.Deserialize( scene.rigDocuments[ 0 ].document, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( 3 == program.nodes.size() );
        }
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "uses 2 units that the runtime does not have: ExoticThing, OtherThing" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Control Rig: 3 program nodes, 0 variables, events forward 3 nodes" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) && 0 == CountReportItems( report, REPORTITEM_SKIPPED, "" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig converter: a rig that cannot be compiled is reported as skipped with the reason and adds nothing" )
    try
    {
        CModelFixture f;
        f.AddSetTransform( 0, "SetFoot", "foot_l" );
        CUnrealPackage package;
        CUnrealObjectPathResolver resolver;
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "Content/CR_Test.uasset" );
        ASSERT_FALSE( CUnrealControlRigConverter::AddToScene( package, f.model, resolver, scene, report ) );
        ASSERT_TRUE( scene.rigDocuments.empty() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "Class ControlRigBlueprint: The Control Rig has no event node" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig converter: a rig read from a package converts end to end" )
    try
    {
        CRigPackageBuilder rig;
        BuildPackageRig( rig, true );
        GUCEF::vector< UInt8 > bytes;
        rig.Build( 1012, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "rig" ) );
        CUnrealRigVMModelReader reader;
        CUnrealRigVMModel model;
        ASSERT_TRUE( reader.Read( package, 0, model ) );
        CUnrealObjectPathResolver resolver;
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "Content/CR_Test.uasset" );
        ASSERT_TRUE( CUnrealControlRigConverter::AddToScene( package, model, resolver, scene, report ) );
        ASSERT_TRUE( 1 == scene.rigDocuments.size() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Control Rig: 2 program nodes, 0 variables, events forward 1 nodes" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_APPROXIMATION, "" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig AnimBlueprint hook: a Control Rig node is a rigProgram node on the pose of its source, named by a program token the exporter resolves" )
    try
    {
        CRigPoseFixture f;
        const Int32 sequence = f.Sequence( "/Game/A/Idle.Idle" );
        const Int32 rigNode = f.ControlRig( sequence, "/Game/A/CR_Test.CR_Test_C" );
        CORE::CDataNode* settings = f.blueprint.nodes[ rigNode ].node.FindChild( "Node" );
        ASSERT_TRUE( GUCEF_NULL != settings );
        settings->AddChild( "Alpha" )->SetValue( 0.5f );
        settings->AddChild( "bResetInputPoseToInitial" )->SetValue( true );
        f.AddPin( rigNode, "Speed", false, "float", "300.0" );
        f.AddPin( rigNode, "Lean", false, "float", "" );
        f.AddPin( rigNode, "Hidden", false, "float", "7.0" );
        f.blueprint.nodes[ rigNode ].pins.back().bitField |= 1;     // hidden
        CORE::CDataNode* custom = f.blueprint.nodes[ rigNode ].node.AddChild( "CustomPinProperties" );
        custom->AddChild( "0" )->AddChild( "PropertyName" )->SetValue( "Speed" );
        custom->AddChild( "1" )->AddChild( "PropertyName" )->SetValue( "Lean" );
        custom->AddChild( "2" )->AddChild( "PropertyName" )->SetValue( "Hidden" );
        f.Link( f.Variable( "Lean", "float" ), rigNode, "Lean" );
        f.Link( rigNode, f.blueprint.rootNode, "Result" );

        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/A/CR_Test", "/vfs/a/CR_Test.uasset" );
        resolver.AddPackage( "/Game/A/Idle", "/vfs/a/Idle.uasset" );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( f.Convert( resolver, scene, report ) && 1 == scene.animationGraphs.size() );
        const CAssetAnimationGraph& graph = scene.animationGraphs[ 0 ];
        ASSERT_TRUE( 1 == graph.programs.size() );
        if ( 1 == graph.programs.size() )
            ASSERT_TRUE( "/vfs/a/CR_Test.uasset" == graph.programs[ 0 ].assetPath && "CR_Test" == graph.programs[ 0 ].programName );
        const CORE::CDataNode* node = graph.FindNode( "AnimGraphNode_ControlRig" );
        ASSERT_TRUE( GUCEF_NULL != node && "rigProgram" == Attr( node, "kind" ) );
        ASSERT_TRUE( CAssetAnimationGraph::ProgramToken( 0 ) == Attr( node, "program" ) );
        ASSERT_TRUE( "AnimGraphNode_SequencePlayer" == Attr( node, "input" ) && "AnimGraphNode_ControlRig" == graph.root );
        ASSERT_TRUE( fabs( node->GetAttributeValue( "alpha" ).AsFloat32() - 0.5f ) < 1e-5f && node->GetAttributeValue( "resetToInitial" ).AsBool() );
        const CORE::CDataNode* variables = GUCEF_NULL == node ? GUCEF_NULL : node->FindChild( "variables" );
        ASSERT_TRUE( GUCEF_NULL != variables && "300.0" == Attr( variables, "Speed" ) && "Lean" == Attr( variables, "Lean" ) && Attr( variables, "Hidden" ).IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "runs the Control Rig CR_Test" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_APPROXIMATION, "" ) );

        // the document has the path the exporter predicts in place of the token
        CORE::CString::StringVector clipPaths;
        clipPaths.push_back( "/i/Idle.gucanim" );
        CORE::CString::StringVector programPaths;
        programPaths.push_back( "/i/a/CR_Test.rigprogram.json" );
        CORE::CDataNode document;
        CORE::CString problem;
        ASSERT_TRUE( graph.BuildDocument( clipPaths, programPaths, document, problem ) );
        CORE::CString::StringVector missingPrograms;
        CORE::CDataNode rejected;
        ASSERT_FALSE( graph.BuildDocument( clipPaths, missingPrograms, rejected, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "@program:0" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ControlRig AnimBlueprint hook: a node without a rig class or with a rig that is not in the pack passes the pose through and is reported; a program of the same rig is added once" )
    try
    {
        CRigPoseFixture f;
        const Int32 sequence = f.Sequence( "/Game/A/Idle.Idle" );
        const Int32 noClass = f.ControlRig( sequence, "" );
        const Int32 absent = f.ControlRig( noClass, "/Game/B/Absent.Absent_C" );
        f.Link( absent, f.blueprint.rootNode, "Result" );

        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/A/Idle", "/vfs/a/Idle.uasset" );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( f.Convert( resolver, scene, report ) && 1 == scene.animationGraphs.size() );
        const CAssetAnimationGraph& graph = scene.animationGraphs[ 0 ];
        ASSERT_TRUE( graph.programs.empty() );
        ASSERT_TRUE( "AnimGraphNode_SequencePlayer" == graph.root );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "names no Control Rig class: the pose input passes through" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "the Control Rig /Game/B/Absent.Absent of AnimGraphNode_ControlRig is not in the pack: the pose input passes through" ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateGraph( graph, problem ) );

        CRigPoseFixture g;
        const Int32 clip = g.Sequence( "/Game/A/Idle.Idle" );
        const Int32 first = g.ControlRig( clip, "/Game/A/CR_Test.CR_Test_C" );
        const Int32 second = g.ControlRig( first, "/Game/A/CR_Test.CR_Test_C" );
        g.Link( second, g.blueprint.rootNode, "Result" );
        resolver.AddPackage( "/Game/A/CR_Test", "/vfs/a/CR_Test.uasset" );
        CAssetScene sceneB;
        CConversionReport reportB;
        ASSERT_TRUE( g.Convert( resolver, sceneB, reportB ) && 1 == sceneB.animationGraphs.size() );
        const CAssetAnimationGraph& graphB = sceneB.animationGraphs[ 0 ];
        ASSERT_TRUE( 1 == graphB.programs.size() && 3 == graphB.nodes.size() );
        ASSERT_TRUE( ValidateGraph( graphB, problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
