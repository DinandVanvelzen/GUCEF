/*
 *  assetpluginUNREAL: Converts an AnimBlueprint of Unreal into an animation graph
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTCONVERTER_H
#include "assetpluginUNREAL_CUnrealAnimBlueprintConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSITIONRULE_H
#include "assetpluginUNREAL_CUnrealTransitionRule.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSITIONRULE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSITIONRULE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACECONVERTER_H
#include "assetpluginUNREAL_CUnrealBlendSpaceConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACEREADER_H
#include "assetpluginUNREAL_CUnrealBlendSpaceReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLENDSPACEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#include "assetpluginUNREAL_CUnrealPackageIndex.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H ? */

#include <stdlib.h>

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef ASSETCONVERTER::CAssetAnimationGraph TGraph;
typedef CUnrealAnimBlueprint::SPoseNode TNode;
typedef CUnrealTransitionRule TRule;

static const UInt32 MAX_POSE_DEPTH = 64;
static const UInt32 MAX_CONDUIT_DEPTH = 8;
static const UInt32 MAX_RULE_GROUPS = 64;
static const UInt32 PINFLAG_HIDDEN = 1;

/** The result of the rules of a transition: what the rule is and, for conditions, its groups */
struct SRulePart
{
    TRule::EResult result;
    TRule::TGroupVector groups;
    CORE::CString reason;

    SRulePart( void ) : result( TRule::RESULT_ALWAYS ), groups(), reason() {}
};

/** A value that a node takes from a pin: a variable, a constant or the property of the node */
struct SValue
{
    bool wired;
    CORE::CString parameter;
    Float64 constant;

    SValue( void ) : wired( false ), parameter(), constant( 0.0 ) {}
};

static void
AddName( CORE::CDataNode* list, const CORE::CString& name )
{GUCEF_TRACE;

    list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( name ) );
}

static bool
Contains( const CORE::CString::StringVector& list, const CORE::CString& value )
{GUCEF_TRACE;

    for ( size_t i=0; i<list.size(); ++i )
        if ( list[ i ] == value )
            return true;
    return false;
}

/** The easing name of the runtime for a blend option of Unreal; empty when there is none */
static CORE::CString
EasingOf( const CORE::CString& blendMode )
{GUCEF_TRACE;

    if ( "Linear" == blendMode || "TBM_Linear" == blendMode || "Custom" == blendMode )
        return "Linear";
    if ( "Cubic" == blendMode || "HermiteCubic" == blendMode || "TBM_Cubic" == blendMode )
        return "SmoothStep";
    if ( "Sinusoidal" == blendMode ) return "EaseInOutSine";
    if ( "QuadraticInOut" == blendMode ) return "EaseInOutQuad";
    if ( "CubicInOut" == blendMode ) return "EaseInOutCubic";
    if ( "QuarticInOut" == blendMode ) return "EaseInOutQuart";
    if ( "QuinticInOut" == blendMode ) return "EaseInOutQuint";
    if ( "CircularIn" == blendMode ) return "EaseInCirc";
    if ( "CircularOut" == blendMode ) return "EaseOutCirc";
    if ( "CircularInOut" == blendMode ) return "EaseInOutCirc";
    if ( "ExpIn" == blendMode ) return "EaseInExpo";
    if ( "ExpOut" == blendMode ) return "EaseOutExpo";
    if ( "ExpInOut" == blendMode ) return "EaseInOutExpo";
    return CORE::CString::Empty;
}

/** An input of a layered bone blend: the pose, its weight and the bones of its branch filters */
struct SLayerInput
{
    CORE::CString input;
    SValue weight;
    GUCEF::vector< CORE::CString > bones;

    SLayerInput( void ) : input(), weight(), bones() {}
};

/** One conversion of an AnimBlueprint */
class CConversion
{
    public:

    CConversion( const CUnrealAnimBlueprint& blueprint, CUnrealPackage& package, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CConversionReport& report )
        : m_blueprint( blueprint )
        , m_package( package )
        , m_resolver( resolver )
        , m_report( report )
        , m_graph()
        , m_reachedClip( false )
        , m_notedClasses()
        , m_notedVariables()
        , m_cachedUses()
        , m_blendSpaces()
        , m_machineCount( 0 )
        , m_stateCount( 0 )
        , m_transitionCount( 0 )
        , m_conditionTransitions( 0 )
        , m_exitTransitions( 0 )
        , m_fallbackCount( 0 )
        , m_poseNodesNotConverted( 0 )
        , m_notConvertedClasses()
    {GUCEF_TRACE;
    }

    TGraph& Graph( void ) { return m_graph; }

    bool Run( void )
    {GUCEF_TRACE;

        m_graph.name = m_blueprint.name;
        m_graph.units = "source:unreal";
        if ( !m_blueprint.skeletonPath.IsNULLOrEmpty() )
        {
            CORE::CString skeletonVfsPath;
            m_resolver.ResolveReference( m_blueprint.skeletonPath, ASSETCONVERTER::CAssetReference::KindDependsOn, skeletonVfsPath, true );
        }
        DeclareParameters();

        CUnrealAnimBlueprint::TNodeMap::const_iterator root = m_blueprint.nodes.find( m_blueprint.rootNode );
        if ( m_blueprint.rootNode < 0 || root == m_blueprint.nodes.end() )
        {
            m_report.AddSkipped( "unreal", m_blueprint.name, "Class AnimBlueprint: the package holds no AnimGraph (the editor data is not in the package)" );
            return false;
        }
        const CUnrealEdGraphPin* result = FindPin( root->second, "Result" );
        const CORE::CString rootId = GUCEF_NULL == result ? CORE::CString::Empty : MapPoseInput( *result, 0 );
        if ( rootId.IsNULLOrEmpty() || !m_reachedClip )
        {
            m_report.AddSkipped( "unreal", m_blueprint.name, "Class AnimBlueprint: no clip or blend space is reachable from the AnimGraph" );
            return false;
        }
        m_graph.root = rootId;
        m_graph.drivenByGameLogic = m_blueprint.variablesWrittenByLogic;
        for ( size_t w=0; w<m_graph.drivenByGameLogic.size(); ++w )
            if ( m_graph.FindParameter( m_graph.drivenByGameLogic[ w ] ) < 0 )
            {
                m_graph.drivenByGameLogic.erase( m_graph.drivenByGameLogic.begin() + w );
                --w;
            }
        if ( !m_graph.drivenByGameLogic.empty() )
        {
            CORE::CString list;
            for ( size_t w=0; w<m_graph.drivenByGameLogic.size(); ++w )
                list += ( 0 == w ? "" : ", " ) + m_graph.drivenByGameLogic[ w ];
            m_report.AddInfo( "unreal", m_blueprint.name, "driven by game logic: " + list );
        }

        CORE::CString classes;
        for ( size_t c=0; c<m_notConvertedClasses.size(); ++c )
            classes += ( 0 == c ? "" : ", " ) + m_notConvertedClasses[ c ];
        m_report.AddInfo( "unreal", m_blueprint.name, "anim graph " + m_blueprint.name + ": " + CORE::UInt32ToString( m_machineCount ) + " machines, " + CORE::UInt32ToString( m_stateCount ) + " states, " +
                          CORE::UInt32ToString( m_transitionCount ) + " transitions (" + CORE::UInt32ToString( m_conditionTransitions ) + " with conditions, " + CORE::UInt32ToString( m_exitTransitions ) +
                          " exit rules, " + CORE::UInt32ToString( m_fallbackCount ) + " fallback parameters), " + CORE::UInt32ToString( m_poseNodesNotConverted ) + " pose nodes not converted" +
                          ( classes.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + classes + ")" ) );
        return true;
    }

    private:

    // --- the parameters

    /** The parameters of the variables of the blueprint, with the defaults of the class default object */
    void DeclareParameters( void )
    {GUCEF_TRACE;

        for ( size_t v=0; v<m_blueprint.variables.size(); ++v )
        {
            const CUnrealAnimBlueprint::SVariable& variable = m_blueprint.variables[ v ];
            TGraph::SParameter parameter;
            parameter.name = variable.name;
            parameter.origin = "variable " + variable.name;
            const CORE::CString& category = variable.category;
            const CORE::CString& sub = variable.subCategoryObject;
            Float64 number = 0.0;
            if ( variable.hasCdoValue )
                number = variable.cdoValue.GetValue().AsFloat64( 0.0, true );
            else
            if ( !variable.defaultText.IsNULLOrEmpty() )
                number = variable.defaultText.Equals( "true", false ) ? 1.0 : atof( variable.defaultText.C_String() );
            if ( "bool" == category )
            {
                parameter.type = "bool";
                if ( variable.hasCdoValue )
                    number = variable.cdoValue.GetValue().AsBool( false, true ) ? 1.0 : 0.0;
                parameter.defaultValue[ 0 ] = (Float32) number;
            }
            else
            if ( "real" == category || "float" == category || "double" == category )
            {
                parameter.type = "float";
                parameter.defaultValue[ 0 ] = (Float32) number;
            }
            else
            if ( "int" == category || "int64" == category || "byte" == category )
            {
                parameter.type = "int";
                parameter.defaultValue[ 0 ] = (Float32) number;
                if ( !sub.IsNULLOrEmpty() )
                    m_report.AddInfo( "unreal", m_blueprint.name, "variable " + variable.name + " is the enum " + sub + ": its values are the positions of the enumerators" );
            }
            else
            if ( "struct" == category && sub.HasSubstr( "Vector2D" ) >= 0 )
                parameter.type = "vector2";
            else
            if ( "struct" == category && sub.HasSubstr( "Vector" ) >= 0 )
                parameter.type = "vector3";
            else
                continue;
            m_graph.AddParameter( parameter );
        }
    }

    /** The parameter of a variable that a pin of the graph reads; a variable without declaration is a float parameter */
    CORE::CString VariableParameter( const CORE::CString& name )
    {GUCEF_TRACE;

        if ( m_graph.FindParameter( name ) < 0 )
        {
            TGraph::SParameter parameter;
            parameter.name = name;
            parameter.type = "float";
            parameter.origin = "variable " + name + " of the parent class";
            m_graph.AddParameter( parameter );
            if ( !Contains( m_notedVariables, name ) )
            {
                m_notedVariables.push_back( name );
                m_report.AddInfo( "unreal", m_blueprint.name, "the variable " + name + " is not declared in the package (a variable of the parent class): float parameter with the default 0" );
            }
        }
        return name;
    }

    /** A parameter for a constant that the source holds in a pin or property of a node */
    CORE::CString ConstantParameter( const CORE::CString& name, const CORE::CString& type, Float64 value )
    {GUCEF_TRACE;

        TGraph::SParameter parameter;
        parameter.name = name;
        parameter.type = type;
        parameter.defaultValue[ 0 ] = (Float32) value;
        parameter.origin = "constant of the node " + name;
        m_graph.AddParameter( parameter );
        return name;
    }

    // --- the graph

    const TNode* NodeAt( Int32 packageIndex ) const
    {GUCEF_TRACE;

        if ( packageIndex <= 0 )
            return GUCEF_NULL;
        CUnrealAnimBlueprint::TNodeMap::const_iterator it = m_blueprint.nodes.find( packageIndex - 1 );
        return it == m_blueprint.nodes.end() ? GUCEF_NULL : &it->second;
    }

    CORE::CString NodeName( const TNode& node ) const
    {GUCEF_TRACE;

        const CUnrealPackage::TExportVector& exports = m_package.GetExports();
        if ( node.exportIndex >= 0 && (UInt32) node.exportIndex < exports.size() )
            return exports[ node.exportIndex ].objectName;
        return node.className;
    }

    static const CUnrealEdGraphPin* FindPin( const TNode& node, const char* name )
    {GUCEF_TRACE;

        for ( size_t p=0; p<node.pins.size(); ++p )
            if ( CUnrealEdGraphPin::DIRECTION_INPUT == node.pins[ p ].direction && node.pins[ p ].name == name )
                return &node.pins[ p ];
        return GUCEF_NULL;
    }

    static bool IsPoseInput( const CUnrealEdGraphPin& pin )
    {GUCEF_TRACE;

        return CUnrealEdGraphPin::DIRECTION_INPUT == pin.direction && "struct" == pin.category && pin.subCategoryObject.HasSubstr( "PoseLink" ) >= 0;
    }

    /** The pose input pins whose name starts with 'prefix', in the order of the number that ends their name */
    static void PosePinsByPrefix( const TNode& node, const char* prefix, GUCEF::vector< const CUnrealEdGraphPin* >& pins )
    {GUCEF_TRACE;

        GUCEF::vector< Int32 > numbers;
        for ( size_t p=0; p<node.pins.size(); ++p )
        {
            const CUnrealEdGraphPin& pin = node.pins[ p ];
            if ( !IsPoseInput( pin ) || 0 != pin.name.HasSubstr( prefix ) )
                continue;
            const Int32 underscore = pin.name.HasChar( '_', false );
            const Int32 number = underscore >= 0 ? atoi( pin.name.SubstrToIndex( (UInt32) underscore + 1, false ).C_String() ) : 0;
            size_t at = numbers.size();
            while ( at > 0 && numbers[ at - 1 ] > number )
                --at;
            numbers.insert( numbers.begin() + at, number );
            pins.insert( pins.begin() + at, &pin );
        }
    }

    /** The node that produces the value a pin is linked to, reroute nodes followed; NULL when the pin is not linked */
    const TNode* ProducerOf( const CUnrealEdGraphPin& pin ) const
    {GUCEF_TRACE;

        const TNode* node = pin.linkedTo.empty() ? GUCEF_NULL : NodeAt( pin.linkedTo[ 0 ].owningNode );
        for ( UInt32 depth=0; GUCEF_NULL != node && "K2Node_Knot" == node->className && depth < MAX_POSE_DEPTH; ++depth )
        {
            const CUnrealEdGraphPin* input = GUCEF_NULL;
            for ( size_t p=0; p<node->pins.size() && GUCEF_NULL == input; ++p )
                if ( CUnrealEdGraphPin::DIRECTION_INPUT == node->pins[ p ].direction )
                    input = &node->pins[ p ];
            node = GUCEF_NULL == input || input->linkedTo.empty() ? GUCEF_NULL : NodeAt( input->linkedTo[ 0 ].owningNode );
        }
        return node;
    }

    /**
     *  The value of an input of a node: a variable when the pin is wired to one, else the default of the pin when the pin
     *  is shown, else the property of the node 'property' (default 'defaultValue').
     */
    SValue ReadValueInput( const TNode& node, const char* pinName, const char* property, Float64 defaultValue )
    {GUCEF_TRACE;

        SValue value;
        const CUnrealEdGraphPin* pin = FindPin( node, pinName );
        if ( GUCEF_NULL != pin && 0 == ( pin->bitField & PINFLAG_HIDDEN ) )
        {
            const TNode* producer = ProducerOf( *pin );
            if ( GUCEF_NULL != producer )
            {
                if ( "K2Node_VariableGet" == producer->className )
                {
                    value.wired = true;
                    value.parameter = VariableParameter( CUnrealObjectProperties( producer->node ).GetString( "VariableReference/MemberName" ) );
                    return value;
                }
                m_report.AddApproximation( "unreal", m_blueprint.name, "the pin " + CORE::CString( pinName ) + " of " + NodeName( node ) + " is computed by " + producer->className + ": its value is not converted, the default is used" );
            }
            else
            if ( pin->linkedTo.empty() && !pin->defaultValue.IsNULLOrEmpty() )
            {
                value.constant = pin->defaultValue.Equals( "true", false ) ? 1.0 : ( pin->defaultValue.Equals( "false", false ) ? 0.0 : atof( pin->defaultValue.C_String() ) );
                return value;
            }
        }
        const CUnrealObjectProperties values( node.node );
        if ( values.Has( property ) )
        {
            const CORE::CString text = values.GetString( property );
            value.constant = text.Equals( "true", false ) ? 1.0 : ( text.Equals( "false", false ) ? 0.0 : values.GetDouble( property, defaultValue ) );
        }
        else
            value.constant = defaultValue;
        return value;
    }

    /** The node of the graph for the pose that is wired to a pose input pin; empty when there is none */
    CORE::CString MapPoseInput( const CUnrealEdGraphPin& pin, UInt32 depth )
    {GUCEF_TRACE;

        if ( pin.linkedTo.empty() )
            return CORE::CString::Empty;
        const TNode* producer = NodeAt( pin.linkedTo[ 0 ].owningNode );
        if ( GUCEF_NULL == producer )
            return CORE::CString::Empty;
        return MapPose( *producer, depth + 1 );
    }

    void NoteNotConverted( const CORE::CString& className )
    {GUCEF_TRACE;

        ++m_poseNodesNotConverted;
        if ( Contains( m_notedClasses, className ) )
            return;
        m_notedClasses.push_back( className );
        m_notConvertedClasses.push_back( className );
        m_report.AddApproximation( "unreal", m_blueprint.name, className + " is not converted: the pose input passes through" );
    }

    /** The clip index of an animation that a node plays */
    UInt32 ClipOf( const CORE::CString& animationPath )
    {GUCEF_TRACE;

        CORE::CString vfsPath;
        if ( !m_resolver.ResolveReference( animationPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath ) )
        {
            m_report.AddInfo( "unreal", m_blueprint.name, "the animation " + animationPath + " is not in the pack: its clip will not load" );
            vfsPath = CUnrealObjectPathResolver::PackageNameOf( animationPath );
        }
        return m_graph.AddClip( vfsPath, CUnrealBlendSpaceConverter::AnimationNameOf( animationPath ) );
    }

    /** The speed of a clip or blend space player: the rate of the node as a constant or as the parameter of a variable */
    void SetSpeed( CORE::CDataNode& node, const SValue& rate )
    {GUCEF_TRACE;

        if ( rate.wired )
            node.SetAttribute( "speedParam", rate.parameter );
        else
        if ( rate.constant > 0.0 && rate.constant != 1.0 )
            node.SetAttribute( "speed", (Float32) rate.constant );
    }

    bool LoadBlendSpace( const CORE::CString& path, CUnrealBlendSpace& space )
    {GUCEF_TRACE;

        GUCEF::map< CORE::CString, CUnrealBlendSpace >::const_iterator known = m_blendSpaces.find( path );
        if ( known != m_blendSpaces.end() )
        {
            space = known->second;
            return true;
        }
        CORE::CString vfsPath;
        if ( !m_resolver.Resolve( path, vfsPath ) )
        {
            m_report.AddApproximation( "unreal", m_blueprint.name, "the blend space " + path + " is not in the pack: the node is left out" );
            return false;
        }
        CUnrealPackage package;
        if ( !package.Open( vfsPath ) )
        {
            m_report.AddApproximation( "unreal", m_blueprint.name, "the blend space " + path + " cannot be read: " + package.GetError() );
            return false;
        }
        const Int32 index = package.FindExport( CUnrealBlendSpaceConverter::AnimationNameOf( path ) );
        CUnrealBlendSpaceReader reader;
        if ( index < 0 || !reader.Read( package, (UInt32) index, space ) )
        {
            m_report.AddApproximation( "unreal", m_blueprint.name, "the blend space " + path + " cannot be read: " + ( index < 0 ? CORE::CString( "the object is not in its package" ) : reader.GetError() ) );
            return false;
        }
        m_blendSpaces[ path ] = space;
        return true;
    }

    CORE::CString MapPose( const TNode& node, UInt32 depth )
    {GUCEF_TRACE;

        if ( depth > MAX_POSE_DEPTH )
        {
            m_report.AddApproximation( "unreal", m_blueprint.name, "the pose graph is nested deeper than " + CORE::UInt32ToString( MAX_POSE_DEPTH ) + " nodes: the rest is left out" );
            return CORE::CString::Empty;
        }
        const CORE::CString& className = node.className;
        if ( "AnimGraphNode_SequencePlayer" == className )
            return MapSequencePlayer( node );
        if ( "AnimGraphNode_BlendSpacePlayer" == className )
            return MapBlendSpacePlayer( node );
        if ( "AnimGraphNode_StateMachine" == className )
            return MapStateMachine( node, depth );
        if ( "AnimGraphNode_BlendListByInt" == className || "AnimGraphNode_BlendListByBool" == className || "AnimGraphNode_BlendListByEnum" == className )
            return MapBlendList( node, depth );
        if ( "AnimGraphNode_TwoWayBlend" == className )
            return MapTwoWayBlend( node, depth );
        if ( "AnimGraphNode_ApplyAdditive" == className )
            return MapApplyAdditive( node, depth );
        if ( "AnimGraphNode_LayeredBoneBlend" == className )
            return MapLayeredBoneBlend( node, depth );
        if ( "AnimGraphNode_ControlRig" == className )
            return MapControlRig( node, depth );
        if ( "AnimGraphNode_UseCachedPose" == className )
            return MapUseCachedPose( node, depth );
        if ( "AnimGraphNode_SaveCachedPose" == className )
        {
            for ( size_t p=0; p<node.pins.size(); ++p )
                if ( IsPoseInput( node.pins[ p ] ) )
                    return MapPoseInput( node.pins[ p ], depth );
            return CORE::CString::Empty;
        }
        if ( 0 != className.HasSubstr( "AnimGraphNode_" ) )
        {
            m_report.AddApproximation( "unreal", m_blueprint.name, className + " in the pose graph is not converted" );
            return CORE::CString::Empty;
        }
        // any other pose node passes its first pose input through
        NoteNotConverted( className );
        for ( size_t p=0; p<node.pins.size(); ++p )
            if ( IsPoseInput( node.pins[ p ] ) )
                return MapPoseInput( node.pins[ p ], depth );
        return CORE::CString::Empty;
    }

    CORE::CString MapSequencePlayer( const TNode& node )
    {GUCEF_TRACE;

        const CUnrealObjectProperties values( node.node );
        const CORE::CString path = values.GetString( "Node/Sequence" );
        if ( path.IsNULLOrEmpty() )
        {
            m_report.AddApproximation( "unreal", m_blueprint.name, "the sequence player " + NodeName( node ) + " has no sequence: the node is left out" );
            return CORE::CString::Empty;
        }
        const UInt32 clip = ClipOf( path );
        const SValue rate = ReadValueInput( node, "PlayRate", "Node/PlayRate", 1.0 );
        const CORE::CString id = m_graph.MakeUniqueNodeId( NodeName( node ) );
        CORE::CDataNode* clipNode = m_graph.AddNode( id, "clip" );
        if ( GUCEF_NULL == clipNode )
            return CORE::CString::Empty;
        clipNode->SetAttribute( "clip", TGraph::ClipToken( clip ) );
        clipNode->SetAttribute( "loop", CORE::CString( values.GetBool( "Node/bLoopAnimation", true ) ? "loop" : "once" ) );
        SetSpeed( *clipNode, rate );
        if ( values.GetDouble( "Node/StartPosition", 0.0 ) > 0.0 )
            m_report.AddApproximation( "unreal", m_blueprint.name, "the sequence player " + id + " starts at a position: it starts at 0" );
        m_reachedClip = true;
        return id;
    }

    CORE::CString MapBlendSpacePlayer( const TNode& node )
    {GUCEF_TRACE;

        const CUnrealObjectProperties values( node.node );
        const CORE::CString path = values.GetString( "Node/BlendSpace" );
        CUnrealBlendSpace space;
        if ( path.IsNULLOrEmpty() || !LoadBlendSpace( path, space ) )
            return CORE::CString::Empty;
        const CORE::CString id = m_graph.MakeUniqueNodeId( NodeName( node ) );
        CORE::CString names[ 2 ];
        const UInt32 axes = space.twoDimensions ? 2 : 1;
        for ( UInt32 a=0; a<axes; ++a )
        {
            const SValue input = ReadValueInput( node, 0 == a ? "X" : "Y", 0 == a ? "Node/X" : "Node/Y", 0.0 );
            if ( input.wired )
                names[ a ] = input.parameter;
            else
                names[ a ] = ConstantParameter( id + ( 0 == a ? "_x" : "_y" ), "float", input.constant );
        }
        CORE::CString::StringVector notes = space.notes;
        if ( !CUnrealBlendSpaceConverter::BuildNode( space, m_resolver, id, names[ 0 ], names[ 1 ], m_graph, notes ) )
        {
            m_report.AddApproximation( "unreal", m_blueprint.name, "the blend space " + path + " is not converted: " + ( notes.empty() ? CORE::CString( "the node cannot be built" ) : notes.back() ) );
            return CORE::CString::Empty;
        }
        for ( size_t n=0; n<notes.size(); ++n )
            m_report.AddApproximation( "unreal", m_blueprint.name, notes[ n ] );
        CORE::CDataNode* blendNode = m_graph.FindNode( id );
        if ( GUCEF_NULL != blendNode )
            SetSpeed( *blendNode, ReadValueInput( node, "PlayRate", "Node/PlayRate", 1.0 ) );
        m_reachedClip = true;
        return id;
    }

    CORE::CString MapUseCachedPose( const TNode& node, UInt32 depth )
    {GUCEF_TRACE;

        const CUnrealObjectProperties values( node.node );
        Int32 saveIndex = -1;
        const CORE::CDataNode* reference = node.node.FindChild( "SaveCachedPoseNode" );
        if ( GUCEF_NULL != reference )
        {
            const CUnrealPackageIndex packageIndex( reference->GetValue().AsInt32( 0 ) );
            if ( packageIndex.IsExport() )
                saveIndex = (Int32) packageIndex.ToExportIndex();
        }
        const CORE::CString cacheName = values.GetString( "NameOfCache" );
        if ( saveIndex < 0 || m_blueprint.nodes.find( saveIndex ) == m_blueprint.nodes.end() )
        {
            saveIndex = -1;
            for ( CUnrealAnimBlueprint::TNodeMap::const_iterator i = m_blueprint.nodes.begin(); i != m_blueprint.nodes.end() && saveIndex < 0; ++i )
                if ( "AnimGraphNode_SaveCachedPose" == i->second.className && CUnrealObjectProperties( i->second.node ).GetString( "CacheName" ) == cacheName )
                    saveIndex = i->first;
        }
        if ( saveIndex < 0 )
        {
            m_report.AddApproximation( "unreal", m_blueprint.name, "the cached pose " + cacheName + " is not saved anywhere in the graph: the node is left out" );
            return CORE::CString::Empty;
        }
        const UInt32 uses = ++m_cachedUses[ saveIndex ];
        if ( 2 == uses )
            m_report.AddApproximation( "unreal", m_blueprint.name, "the cached pose " + cacheName + " is used more than once: its nodes are duplicated per use" );
        return MapPose( m_blueprint.nodes.find( saveIndex )->second, depth + 1 );
    }

    CORE::CString MapBlendList( const TNode& node, UInt32 depth )
    {GUCEF_TRACE;

        GUCEF::vector< const CUnrealEdGraphPin* > pins;
        PosePinsByPrefix( node, "BlendPose", pins );
        CORE::CString::StringVector inputs;
        for ( size_t p=0; p<pins.size(); ++p )
        {
            const CORE::CString child = MapPoseInput( *pins[ p ], depth );
            if ( child.IsNULLOrEmpty() )
            {
                m_report.AddApproximation( "unreal", m_blueprint.name, "the input " + pins[ p ]->name + " of " + NodeName( node ) + " holds no pose that converts: the node is left out" );
                return CORE::CString::Empty;
            }
            inputs.push_back( child );
        }
        if ( inputs.empty() )
            return CORE::CString::Empty;
        const CORE::CString& className = node.className;
        const bool byBool = "AnimGraphNode_BlendListByBool" == className;
        const CORE::CString id = m_graph.MakeUniqueNodeId( NodeName( node ) );
        SValue selector;
        if ( byBool )
            selector = ReadValueInput( node, "bActiveValue", "Node/bActiveValue", 0.0 );
        else
        if ( "AnimGraphNode_BlendListByEnum" == className )
            selector = ReadValueInput( node, "ActiveEnumValue", "Node/ActiveEnumValue", 0.0 );
        else
            selector = ReadValueInput( node, "ActiveChildIndex", "Node/ActiveChildIndex", 0.0 );
        const CORE::CString parameter = selector.wired ? selector.parameter : ConstantParameter( id + "_index", byBool ? "bool" : "int", selector.constant );
        // the engine plays input 0 for true and input 1 for false
        if ( byBool && 2 == inputs.size() )
        {
            const CORE::CString first = inputs[ 0 ];
            inputs[ 0 ] = inputs[ 1 ];
            inputs[ 1 ] = first;
        }
        // the blend time of each input; one duration for the node: the largest
        const CUnrealObjectProperties values( node.node );
        Float64 duration = 0.0;
        bool differ = false;
        for ( UInt32 b=0; b<values.GetCount( "Node/BlendTime" ) && b < inputs.size(); ++b )
        {
            const Float64 time = values.GetDouble( "Node/BlendTime/" + CORE::UInt32ToString( b ), 0.0 );
            if ( b > 0 && time != duration )
                differ = true;
            if ( time > duration )
                duration = time;
        }
        if ( differ )
            m_report.AddApproximation( "unreal", m_blueprint.name, "the blend times of " + id + " differ per input: the largest, " + CORE::DoubleToString( duration ) + " s, is used for all" );
        CORE::CDataNode* select = m_graph.AddNode( id, "select" );
        if ( GUCEF_NULL == select )
            return CORE::CString::Empty;
        CORE::CDataNode* list = select->AddChild( "inputs", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<inputs.size(); ++i )
            AddName( list, inputs[ i ] );
        select->SetAttribute( "parameter", parameter );
        if ( duration > 0.0 )
            select->SetAttribute( "duration", (Float32) duration );
        return id;
    }

    CORE::CString MapTwoWayBlend( const TNode& node, UInt32 depth )
    {GUCEF_TRACE;

        const CUnrealEdGraphPin* a = FindPin( node, "A" );
        const CUnrealEdGraphPin* b = FindPin( node, "B" );
        const CORE::CString first = GUCEF_NULL == a ? CORE::CString::Empty : MapPoseInput( *a, depth );
        const CORE::CString second = GUCEF_NULL == b ? CORE::CString::Empty : MapPoseInput( *b, depth );
        if ( first.IsNULLOrEmpty() || second.IsNULLOrEmpty() )
            return first.IsNULLOrEmpty() ? second : first;
        const SValue alpha = ReadValueInput( node, "Alpha", "Node/Alpha", 0.0 );
        const CORE::CString id = m_graph.MakeUniqueNodeId( NodeName( node ) );
        CORE::CDataNode* blend = m_graph.AddNode( id, "blend" );
        if ( GUCEF_NULL == blend )
            return CORE::CString::Empty;
        CORE::CDataNode* list = blend->AddChild( "inputs", GUCEF_DATATYPE_ARRAY );
        AddName( list, first );
        AddName( list, second );
        if ( alpha.wired )
            blend->SetAttribute( "alphaParam", alpha.parameter );
        else
            blend->SetAttribute( "alpha", (Float32) alpha.constant );
        return id;
    }

    CORE::CString MapApplyAdditive( const TNode& node, UInt32 depth )
    {GUCEF_TRACE;

        const CUnrealEdGraphPin* base = FindPin( node, "Base" );
        const CUnrealEdGraphPin* additive = FindPin( node, "Additive" );
        const CORE::CString baseId = GUCEF_NULL == base ? CORE::CString::Empty : MapPoseInput( *base, depth );
        const CORE::CString additiveId = GUCEF_NULL == additive ? CORE::CString::Empty : MapPoseInput( *additive, depth );
        if ( baseId.IsNULLOrEmpty() || additiveId.IsNULLOrEmpty() )
            return baseId;
        const SValue alpha = ReadValueInput( node, "Alpha", "Node/Alpha", 1.0 );
        const CORE::CString id = m_graph.MakeUniqueNodeId( NodeName( node ) );
        CORE::CDataNode* add = m_graph.AddNode( id, "additive" );
        if ( GUCEF_NULL == add )
            return CORE::CString::Empty;
        add->SetAttribute( "base", baseId );
        add->SetAttribute( "additive", additiveId );
        if ( alpha.wired )
            add->SetAttribute( "weightParam", alpha.parameter );
        else
            add->SetAttribute( "weight", (Float32) alpha.constant );
        return id;
    }

    /**
     *  A Control Rig node: a rigProgram node on the pose of the Source pin. The program is the rig document that the conversion of
     *  the Control Rig asset writes (named by a program token, the exporter makes the path); the pins of the variables the node
     *  exposes (CustomPinProperties) become the variables of the node: the parameter of a wired ABP variable or the default of the
     *  pin.
     */
    CORE::CString MapControlRig( const TNode& node, UInt32 depth )
    {GUCEF_TRACE;

        const CUnrealEdGraphPin* source = FindPin( node, "Source" );
        const CORE::CString inputId = GUCEF_NULL == source ? CORE::CString::Empty : MapPoseInput( *source, depth );
        if ( inputId.IsNULLOrEmpty() )
            return CORE::CString::Empty;
        const CUnrealObjectProperties values( node.node );
        const CORE::CString classPath = values.GetString( "Node/ControlRigClass" );
        if ( classPath.IsNULLOrEmpty() )
        {
            m_report.AddApproximation( "unreal", m_blueprint.name, NodeName( node ) + " names no Control Rig class: the pose input passes through" );
            return inputId;
        }

        // the generated class of the rig is "<rig>_C"
        CORE::CString rigPath = classPath;
        if ( rigPath.EndsWith( "_C" ) )
            rigPath = rigPath.SubstrToIndex( rigPath.Length() - 2 );
        CORE::CString vfsPath;
        if ( !m_resolver.ResolveReference( rigPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath ) )
        {
            m_report.AddApproximation( "unreal", m_blueprint.name, "the Control Rig " + rigPath + " of " + NodeName( node ) + " is not in the pack: the pose input passes through" );
            return inputId;
        }
        const CORE::CString programName = CUnrealObjectPathResolver::ObjectNameOf( rigPath );
        const UInt32 program = m_graph.AddProgram( vfsPath, programName );

        const CORE::CString id = m_graph.MakeUniqueNodeId( NodeName( node ) );
        CORE::CDataNode* rig = m_graph.AddNode( id, "rigProgram" );
        if ( GUCEF_NULL == rig )
            return inputId;
        rig->SetAttribute( "input", inputId );
        rig->SetAttribute( "program", TGraph::ProgramToken( program ) );

        // the alpha: a float, or the switch of the boolean form
        SValue alpha;
        if ( values.GetString( "Node/AlphaInputType" ).HasSubstr( "Bool" ) >= 0 )
            alpha = ReadValueInput( node, "bEnabled", "Node/bAlphaBoolEnabled", 1.0 );
        else
        {
            if ( values.GetString( "Node/AlphaInputType" ).HasSubstr( "Curve" ) >= 0 )
                m_report.AddApproximation( "unreal", m_blueprint.name, NodeName( node ) + " takes its alpha from a curve: the Alpha pin is used" );
            alpha = ReadValueInput( node, "Alpha", "Node/Alpha", 1.0 );
        }
        if ( alpha.wired )
            rig->SetAttribute( "alphaParam", alpha.parameter );
        else
        if ( alpha.constant != 1.0 )
            rig->SetAttribute( "alpha", (Float32) alpha.constant );
        if ( values.GetBool( "Node/bResetInputPoseToInitial", false ) )
            rig->SetAttribute( "resetToInitial", true );

        // the variables of the rig that the node exposes as pins
        CORE::CDataNode* variables = GUCEF_NULL;
        const UInt32 pinCount = values.GetCount( "CustomPinProperties" );
        for ( UInt32 p=0; p<pinCount; ++p )
        {
            const CORE::CString pinName = values.GetString( "CustomPinProperties/" + CORE::UInt32ToString( p ) + "/PropertyName" );
            const CUnrealEdGraphPin* pin = pinName.IsNULLOrEmpty() ? GUCEF_NULL : FindPin( node, pinName.C_String() );
            if ( GUCEF_NULL == pin || 0 != ( pin->bitField & PINFLAG_HIDDEN ) )
                continue;
            CORE::CString value;
            const TNode* producer = ProducerOf( *pin );
            if ( GUCEF_NULL != producer )
            {
                if ( "K2Node_VariableGet" == producer->className )
                    value = VariableParameter( CUnrealObjectProperties( producer->node ).GetString( "VariableReference/MemberName" ) );
                else
                {
                    m_report.AddApproximation( "unreal", m_blueprint.name, "the pin " + pinName + " of " + NodeName( node ) + " is computed by " + producer->className + ": the default of the rig variable is used" );
                    continue;
                }
            }
            else
            if ( pin->linkedTo.empty() && !pin->defaultValue.IsNULLOrEmpty() )
                value = pin->defaultValue;
            if ( value.IsNULLOrEmpty() )
                continue;
            if ( GUCEF_NULL == variables )
                variables = rig->AddChild( "variables", GUCEF_DATATYPE_OBJECT );
            variables->SetAttribute( pinName, value );
        }
        m_report.AddInfo( "unreal", m_blueprint.name, NodeName( node ) + " runs the Control Rig " + programName );
        return id;
    }

    CORE::CString MapLayeredBoneBlend( const TNode& node, UInt32 depth )
    {GUCEF_TRACE;

        const CUnrealEdGraphPin* basePin = FindPin( node, "BasePose" );
        const CORE::CString baseId = GUCEF_NULL == basePin ? CORE::CString::Empty : MapPoseInput( *basePin, depth );
        if ( baseId.IsNULLOrEmpty() )
            return CORE::CString::Empty;
        GUCEF::vector< const CUnrealEdGraphPin* > pins;
        PosePinsByPrefix( node, "BlendPose", pins );
        const CUnrealObjectProperties values( node.node );
        GUCEF::vector< SLayerInput > layers;
        for ( size_t p=0; p<pins.size(); ++p )
        {
            const CORE::CString input = MapPoseInput( *pins[ p ], depth );
            if ( input.IsNULLOrEmpty() )
                continue;
            SLayerInput layer;
            layer.input = input;
            const Int32 underscore = pins[ p ]->name.HasChar( '_', false );
            const CORE::CString number = underscore >= 0 ? pins[ p ]->name.SubstrToIndex( (UInt32) underscore + 1, false ) : CORE::CString( "0" );
            const CORE::CString weightPin = FindPin( node, ( "BlendWeights_" + number ).C_String() ) != GUCEF_NULL ? "BlendWeights_" + number : "BlendWeight_" + number;
            layer.weight = ReadValueInput( node, weightPin.C_String(), ( "Node/BlendWeights/" + number ).C_String(), 1.0 );
            const CORE::CString setup = "Node/LayerSetup/" + number + "/BranchFilters";
            for ( UInt32 f=0; f<values.GetCount( setup ); ++f )
            {
                const CORE::CString filter = setup + "/" + CORE::UInt32ToString( f );
                layer.bones.push_back( values.GetString( filter + "/BoneName" ) );
                if ( values.GetInt32( filter + "/BlendDepth", 0 ) != 0 )
                    m_report.AddApproximation( "unreal", m_blueprint.name, "the branch filter " + layer.bones.back() + " of " + NodeName( node ) + " blends over a depth of bones: the whole branch is taken" );
            }
            layers.push_back( layer );
        }
        if ( layers.empty() )
            return baseId;
        const CORE::CString id = m_graph.MakeUniqueNodeId( NodeName( node ) );
        CORE::CDataNode* layerNode = m_graph.AddNode( id, "layer" );
        if ( GUCEF_NULL == layerNode )
            return CORE::CString::Empty;
        layerNode->SetAttribute( "base", baseId );
        CORE::CDataNode* list = layerNode->AddChild( "layers", GUCEF_DATATYPE_ARRAY );
        for ( size_t l=0; l<layers.size(); ++l )
        {
            CORE::CDataNode* item = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            item->SetAttribute( "input", layers[ l ].input );
            item->SetAttribute( "mode", CORE::CString( "override" ) );
            if ( layers[ l ].weight.wired )
                item->SetAttribute( "weightParam", layers[ l ].weight.parameter );
            else
                item->SetAttribute( "weight", (Float32) layers[ l ].weight.constant );
            if ( !layers[ l ].bones.empty() )
            {
                CORE::CDataNode* include = item->AddChild( "mask", GUCEF_DATATYPE_OBJECT )->AddChild( "include", GUCEF_DATATYPE_ARRAY );
                for ( size_t b=0; b<layers[ l ].bones.size(); ++b )
                {
                    CORE::CDataNode* bone = include->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                    bone->SetAttribute( "bone", layers[ l ].bones[ b ] );
                    bone->SetAttribute( "subtree", true );
                    bone->SetAttribute( "weight", 1.0f );
                }
            }
        }
        return id;
    }

    // --- the state machines

    static bool IsExport( const CORE::CDataNode* reference, Int32& exportIndex )
    {GUCEF_TRACE;

        if ( GUCEF_NULL == reference )
            return false;
        const CUnrealPackageIndex packageIndex( reference->GetValue().AsInt32( 0 ) );
        if ( !packageIndex.IsExport() )
            return false;
        exportIndex = (Int32) packageIndex.ToExportIndex();
        return true;
    }

    SRulePart RuleOf( Int32 ruleResultNode )
    {GUCEF_TRACE;

        SRulePart part;
        if ( ruleResultNode < 0 )
            return part;
        part.result = TRule::Compile( m_blueprint, ruleResultNode, "bCanEnterTransition", part.groups, part.reason, MAX_RULE_GROUPS );
        return part;
    }

    /** The rule of a transition: the exit rule of its automatic rule, or the rule graph */
    SRulePart RuleOf( const CUnrealAnimBlueprint::STransition& transition )
    {GUCEF_TRACE;

        if ( !transition.automaticRule )
            return RuleOf( transition.ruleResultNode );
        SRulePart part;
        part.result = TRule::RESULT_CONDITIONS;
        TRule::SGroup group;
        group.hasExitRemaining = true;
        group.exitRemaining = transition.automaticRuleTime >= 0.0 ? transition.automaticRuleTime : transition.crossfade;
        part.groups.push_back( group );
        return part;
    }

    /** The AND of rules: never when one is never, unsupported when one is, else the product of the groups */
    static SRulePart Conjunction( const GUCEF::vector< SRulePart >& parts )
    {GUCEF_TRACE;

        SRulePart out;
        for ( size_t p=0; p<parts.size(); ++p )
            if ( TRule::RESULT_NEVER == parts[ p ].result )
            {
                out.result = TRule::RESULT_NEVER;
                return out;
            }
        for ( size_t p=0; p<parts.size(); ++p )
            if ( TRule::RESULT_UNSUPPORTED == parts[ p ].result )
                return parts[ p ];
        bool haveGroups = false;
        for ( size_t p=0; p<parts.size(); ++p )
        {
            if ( TRule::RESULT_CONDITIONS != parts[ p ].result )
                continue;
            if ( !haveGroups )
            {
                out.groups = parts[ p ].groups;
                haveGroups = true;
                continue;
            }
            TRule::TGroupVector next;
            if ( !TRule::And( out.groups, parts[ p ].groups, MAX_RULE_GROUPS, next ) )
            {
                out.result = TRule::RESULT_UNSUPPORTED;
                out.reason = "the rules of the transitions expand to more than " + CORE::UInt32ToString( MAX_RULE_GROUPS ) + " groups";
                out.groups.clear();
                return out;
            }
            out.groups = next;
        }
        out.result = haveGroups ? TRule::RESULT_CONDITIONS : TRule::RESULT_ALWAYS;
        return out;
    }

    struct SMachine
    {
        const CUnrealAnimBlueprint::SStateMachine* machine;
        GUCEF::vector< CORE::CString > stateIds;        /**< empty for a state without pose, a conduit or an alias */
        CORE::CDataNode* transitions;
        GUCEF::map< CORE::CString, UInt32 > pairCounts;
        GUCEF::set< Int32 > noted;                      /**< the transitions whose settings were reported */

        SMachine( void ) : machine( GUCEF_NULL ), stateIds(), transitions( GUCEF_NULL ), pairCounts(), noted() {}
    };

    static CORE::CString StateLabel( const SMachine& context, Int32 state )
    {GUCEF_TRACE;

        return state >= 0 && (size_t) state < context.machine->states.size() ? context.machine->states[ state ].name : CORE::CString( "?" );
    }

    /** The transition of the runtime with the settings of the transition of the source */
    CORE::CDataNode* AddItem( SMachine& context, const CORE::CString& from, const CORE::CString& to, const CUnrealAnimBlueprint::STransition& source )
    {GUCEF_TRACE;

        CORE::CDataNode* item = context.transitions->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        item->SetAttribute( "from", from );
        item->SetAttribute( "to", to );
        item->SetAttribute( "duration", (Float32) source.crossfade );
        const CORE::CString curve = EasingOf( source.blendMode );
        if ( !curve.IsNULLOrEmpty() && "Linear" != curve )
            item->SetAttribute( "curve", curve );
        item->SetAttribute( "priority", (Float32) source.priority );
        ++m_transitionCount;
        return item;
    }

    void AddWhen( CORE::CDataNode& item, const GUCEF::vector< TRule::SGroup* >& groups )
    {GUCEF_TRACE;

        CORE::CDataNode when( "when", GUCEF_DATATYPE_ARRAY );
        for ( size_t g=0; g<groups.size(); ++g )
        {
            CORE::CDataNode* group = when.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
            for ( size_t a=0; a<groups[ g ]->atoms.size(); ++a )
            {
                const TRule::SAtom& atom = groups[ g ]->atoms[ a ];
                const CORE::CString name = VariableParameter( atom.parameter );
                const Int32 parameterIndex = m_graph.FindParameter( name );
                const bool isBool = parameterIndex >= 0 && "bool" == m_graph.parameters[ parameterIndex ].type;
                CORE::CDataNode* entry = group->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                entry->SetAttribute( "param", name );
                if ( isBool )
                {
                    if ( !( "==" == atom.op && atom.value != 0.0 ) )
                    {
                        entry->SetAttribute( "op", atom.op );
                        entry->SetAttribute( "value", atom.value != 0.0 );
                    }
                }
                else
                {
                    entry->SetAttribute( "op", atom.op );
                    entry->SetAttribute( "value", (Float32) atom.value );
                }
            }
        }
        item.AddChild( when );
    }

    /** A transition that waits for a bool parameter that the game sets: for the rules that are logic */
    void AddFallback( SMachine& context, const CORE::CString& fromId, Int32 fromState, const CORE::CString& toId, Int32 toState, const CUnrealAnimBlueprint::STransition& source, const CORE::CString& reason )
    {GUCEF_TRACE;

        const CORE::CString label = context.machine->name + "/" + StateLabel( context, fromState ) + "->" + StateLabel( context, toState );
        const UInt32 count = ++context.pairCounts[ label ];
        const CORE::CString name = 1 == count ? label : label + "#" + CORE::UInt32ToString( count );
        TGraph::SParameter parameter;
        parameter.name = name;
        parameter.type = "bool";
        parameter.origin = "rule of a transition that is logic: " + reason;
        m_graph.AddParameter( parameter );
        CORE::CDataNode* item = AddItem( context, fromId, toId, source );
        CORE::CDataNode when( "when", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* group = when.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
        group->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT )->SetAttribute( "param", name );
        item->AddChild( when );
        ++m_fallbackCount;
        m_report.AddApproximation( "unreal", m_blueprint.name, "the rule of the transition " + StateLabel( context, fromState ) + " -> " + StateLabel( context, toState ) + " of " + context.machine->name +
                                   " is logic (" + reason + "): the bool parameter " + name + " stands for it, the game sets it" );
    }

    void NoteTransitionSettings( SMachine& context, const CUnrealAnimBlueprint::STransition& source )
    {GUCEF_TRACE;

        if ( context.noted.find( source.exportIndex ) != context.noted.end() )
            return;
        context.noted.insert( source.exportIndex );
        const CORE::CString label = StateLabel( context, source.fromState ) + " -> " + StateLabel( context, source.toState ) + " of " + context.machine->name;
        if ( "Custom" == source.blendMode )
            m_report.AddApproximation( "unreal", m_blueprint.name, "the transition " + label + " blends with a custom curve: Linear is used" );
        else
        if ( EasingOf( source.blendMode ).IsNULLOrEmpty() )
            m_report.AddApproximation( "unreal", m_blueprint.name, "the transition " + label + " has the blend option " + source.blendMode + " that has no easing here: Linear is used" );
        if ( "TLT_StandardBlend" != source.logicType && !source.logicType.IsNULLOrEmpty() )
            m_report.AddApproximation( "unreal", m_blueprint.name, "the transition " + label + " uses the blend logic " + source.logicType + ": it plays as a standard blend" );
    }

    /** Adds the transitions of the runtime for one rule between a source and a destination */
    void EmitTransition( SMachine& context, const GUCEF::vector< CORE::CString >& fromIds, Int32 fromState, Int32 toState, const SRulePart& rule, const CUnrealAnimBlueprint::STransition& source )
    {GUCEF_TRACE;

        const CORE::CString toId = context.stateIds[ toState ];
        NoteTransitionSettings( context, source );
        for ( size_t f=0; f<fromIds.size(); ++f )
        {
            const CORE::CString& fromId = fromIds[ f ];
            if ( TRule::RESULT_NEVER == rule.result )
            {
                m_report.AddApproximation( "unreal", m_blueprint.name, "the transition " + StateLabel( context, fromState ) + " -> " + StateLabel( context, toState ) + " of " + context.machine->name + " is never true: it is left out" );
                continue;
            }
            if ( TRule::RESULT_UNSUPPORTED == rule.result )
            {
                AddFallback( context, fromId, fromState, toId, toState, source, rule.reason );
                continue;
            }
            if ( TRule::RESULT_ALWAYS == rule.result )
            {
                CORE::CDataNode* item = AddItem( context, fromId, toId, source );
                item->SetAttribute( "exitTime", 0.0f );
                continue;
            }
            // the groups with an exit rule are a transition each, the others together one with a condition
            GUCEF::vector< TRule::SGroup* > plain;
            TRule::TGroupVector groups = rule.groups;
            for ( size_t g=0; g<groups.size(); ++g )
            {
                if ( !groups[ g ].hasExitTime && !groups[ g ].hasExitRemaining )
                {
                    plain.push_back( &groups[ g ] );
                    continue;
                }
                CORE::CDataNode* item = AddItem( context, fromId, toId, source );
                if ( !groups[ g ].atoms.empty() )
                {
                    GUCEF::vector< TRule::SGroup* > one;
                    one.push_back( &groups[ g ] );
                    AddWhen( *item, one );
                    ++m_conditionTransitions;
                }
                if ( groups[ g ].hasExitTime )
                    item->SetAttribute( "exitTime", (Float32) groups[ g ].exitTime );
                if ( groups[ g ].hasExitRemaining )
                    item->SetAttribute( "exitRemaining", (Float32) groups[ g ].exitRemaining );
                ++m_exitTransitions;
            }
            if ( !plain.empty() )
            {
                CORE::CDataNode* item = AddItem( context, fromId, toId, source );
                AddWhen( *item, plain );
                ++m_conditionTransitions;
            }
        }
        if ( source.bidirectional && 1 == fromIds.size() && "any" != fromIds[ 0 ] )
        {
            AddFallback( context, toId, toState, fromIds[ 0 ], fromState, source, "the reverse transition of a bidirectional transition" );
        }
    }

    /** Follows a transition to its destination: a conduit continues with the transitions out of it */
    void ResolveDestination( SMachine& context, const GUCEF::vector< CORE::CString >& fromIds, Int32 fromState, Int32 toState, const GUCEF::vector< SRulePart >& parts, const CUnrealAnimBlueprint::STransition& last, UInt32 depth )
    {GUCEF_TRACE;

        const CUnrealAnimBlueprint::SStateMachine& machine = *context.machine;
        if ( toState < 0 || (size_t) toState >= machine.states.size() )
            return;
        if ( machine.states[ toState ].conduit )
        {
            if ( depth >= MAX_CONDUIT_DEPTH )
            {
                m_report.AddApproximation( "unreal", m_blueprint.name, "the conduits of " + machine.name + " chain deeper than " + CORE::UInt32ToString( MAX_CONDUIT_DEPTH ) + " levels: the rest is left out" );
                return;
            }
            const SRulePart conduitRule = RuleOf( machine.states[ toState ].resultNode );
            for ( size_t t=0; t<machine.transitions.size(); ++t )
            {
                const CUnrealAnimBlueprint::STransition& out = machine.transitions[ t ];
                if ( out.fromState != toState )
                    continue;
                GUCEF::vector< SRulePart > next = parts;
                next.push_back( conduitRule );
                next.push_back( RuleOf( out ) );
                ResolveDestination( context, fromIds, fromState, out.toState, next, out, depth + 1 );
            }
            return;
        }
        if ( context.stateIds[ toState ].IsNULLOrEmpty() )
        {
            m_report.AddApproximation( "unreal", m_blueprint.name, "the transition " + StateLabel( context, fromState ) + " -> " + StateLabel( context, toState ) + " of " + machine.name + " leads to a state without pose: it is left out" );
            return;
        }
        EmitTransition( context, fromIds, fromState, toState, Conjunction( parts ), last );
    }

    CORE::CString MapStateMachine( const TNode& node, UInt32 depth )
    {GUCEF_TRACE;

        Int32 graphIndex = -1;
        IsExport( node.node.FindChild( "EditorStateMachineGraph" ), graphIndex );
        const CUnrealAnimBlueprint::SStateMachine* machine = GUCEF_NULL;
        for ( size_t m=0; m<m_blueprint.machines.size() && GUCEF_NULL == machine; ++m )
            if ( m_blueprint.machines[ m ].exportIndex == graphIndex )
                machine = &m_blueprint.machines[ m ];
        if ( GUCEF_NULL == machine )
        {
            m_report.AddApproximation( "unreal", m_blueprint.name, "the state machine of " + NodeName( node ) + " is not in the editor graph: the node is left out" );
            return CORE::CString::Empty;
        }
        ++m_machineCount;

        SMachine context;
        context.machine = machine;
        context.stateIds.resize( machine->states.size() );
        GUCEF::vector< CORE::CString > stateNodes( machine->states.size() );
        GUCEF::set< CORE::CString > usedIds;
        for ( size_t s=0; s<machine->states.size(); ++s )
        {
            const CUnrealAnimBlueprint::SState& state = machine->states[ s ];
            if ( state.conduit || state.alias )
                continue;
            CUnrealAnimBlueprint::TNodeMap::const_iterator result = m_blueprint.nodes.find( state.resultNode );
            const CUnrealEdGraphPin* pin = result == m_blueprint.nodes.end() ? GUCEF_NULL : FindPin( result->second, "Result" );
            const CORE::CString poseNode = GUCEF_NULL == pin ? CORE::CString::Empty : MapPoseInput( *pin, depth );
            if ( poseNode.IsNULLOrEmpty() )
            {
                m_report.AddApproximation( "unreal", m_blueprint.name, "the state " + state.name + " of " + machine->name + " has no pose that converts: the state and its transitions are left out" );
                continue;
            }
            CORE::CString id = state.name;
            while ( usedIds.find( id ) != usedIds.end() )
                id += "#2";
            usedIds.insert( id );
            context.stateIds[ s ] = id;
            stateNodes[ s ] = poseNode;
            ++m_stateCount;
        }

        // the entry: through the conduits, to the first state with a pose
        Int32 entry = machine->entryState;
        for ( UInt32 hops=0; entry >= 0 && (size_t) entry < machine->states.size() && machine->states[ entry ].conduit && hops < MAX_CONDUIT_DEPTH; ++hops )
        {
            Int32 chosen = -1;
            for ( size_t t=0; t<machine->transitions.size() && chosen < 0; ++t )
                if ( machine->transitions[ t ].fromState == entry && TRule::RESULT_ALWAYS == RuleOf( machine->transitions[ t ] ).result )
                    chosen = (Int32) t;
            for ( size_t t=0; t<machine->transitions.size() && chosen < 0; ++t )
                if ( machine->transitions[ t ].fromState == entry )
                    chosen = (Int32) t;
            if ( chosen < 0 )
            {
                entry = -1;
                break;
            }
            m_report.AddApproximation( "unreal", m_blueprint.name, "the entry of " + machine->name + " is the conduit " + machine->states[ entry ].name + ": its first transition is taken" );
            entry = machine->transitions[ chosen ].toState;
        }
        if ( entry < 0 || (size_t) entry >= machine->states.size() || context.stateIds[ entry ].IsNULLOrEmpty() )
        {
            entry = -1;
            for ( size_t s=0; s<context.stateIds.size() && entry < 0; ++s )
                if ( !context.stateIds[ s ].IsNULLOrEmpty() )
                    entry = (Int32) s;
            if ( entry >= 0 )
                m_report.AddApproximation( "unreal", m_blueprint.name, "the entry state of " + machine->name + " has no pose: the state " + machine->states[ entry ].name + " is the entry" );
        }
        if ( entry < 0 )
        {
            m_report.AddApproximation( "unreal", m_blueprint.name, "the state machine " + machine->name + " has no state with a pose: the node is left out" );
            return CORE::CString::Empty;
        }

        const CORE::CString id = m_graph.MakeUniqueNodeId( machine->name );
        CORE::CDataNode* machineNode = m_graph.AddNode( id, "stateMachine" );
        if ( GUCEF_NULL == machineNode )
            return CORE::CString::Empty;
        CORE::CDataNode* states = machineNode->AddChild( "states", GUCEF_DATATYPE_ARRAY );
        for ( size_t s=0; s<context.stateIds.size(); ++s )
        {
            if ( context.stateIds[ s ].IsNULLOrEmpty() )
                continue;
            CORE::CDataNode* item = states->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            item->SetAttribute( "id", context.stateIds[ s ] );
            item->SetAttribute( "node", stateNodes[ s ] );
        }
        machineNode->SetAttribute( "entry", context.stateIds[ entry ] );
        context.transitions = machineNode->AddChild( "transitions", GUCEF_DATATYPE_ARRAY );

        for ( size_t t=0; t<machine->transitions.size(); ++t )
        {
            const CUnrealAnimBlueprint::STransition& transition = machine->transitions[ t ];
            if ( transition.fromState < 0 || (size_t) transition.fromState >= machine->states.size() )
                continue;
            const CUnrealAnimBlueprint::SState& from = machine->states[ transition.fromState ];
            if ( from.conduit )
                continue;
            GUCEF::vector< CORE::CString > fromIds;
            if ( from.alias )
            {
                if ( from.globalAlias )
                    fromIds.push_back( "any" );
                else
                    for ( size_t a=0; a<from.aliasedStates.size(); ++a )
                        if ( from.aliasedStates[ a ] >= 0 && (size_t) from.aliasedStates[ a ] < context.stateIds.size() && !context.stateIds[ from.aliasedStates[ a ] ].IsNULLOrEmpty() )
                            fromIds.push_back( context.stateIds[ from.aliasedStates[ a ] ] );
            }
            else
            if ( !context.stateIds[ transition.fromState ].IsNULLOrEmpty() )
                fromIds.push_back( context.stateIds[ transition.fromState ] );
            if ( fromIds.empty() )
                continue;
            GUCEF::vector< SRulePart > parts;
            parts.push_back( RuleOf( transition ) );
            ResolveDestination( context, fromIds, transition.fromState, transition.toState, parts, transition, 0 );
        }
        return id;
    }

    const CUnrealAnimBlueprint& m_blueprint;
    CUnrealPackage& m_package;
    const CUnrealObjectPathResolver& m_resolver;
    ASSETCONVERTER::CConversionReport& m_report;
    TGraph m_graph;
    bool m_reachedClip;
    CORE::CString::StringVector m_notedClasses;
    CORE::CString::StringVector m_notedVariables;
    GUCEF::map< Int32, UInt32 > m_cachedUses;
    GUCEF::map< CORE::CString, CUnrealBlendSpace > m_blendSpaces;
    UInt32 m_machineCount;
    UInt32 m_stateCount;
    UInt32 m_transitionCount;
    UInt32 m_conditionTransitions;
    UInt32 m_exitTransitions;
    UInt32 m_fallbackCount;
    UInt32 m_poseNodesNotConverted;
    CORE::CString::StringVector m_notConvertedClasses;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealAnimBlueprintConverter::AddToScene( const CUnrealAnimBlueprint& blueprint, CUnrealPackage& package, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    CConversion conversion( blueprint, package, resolver, report );
    if ( !conversion.Run() )
        return false;
    scene.m_animationGraphs.push_back( conversion.Graph() );
    return true;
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
