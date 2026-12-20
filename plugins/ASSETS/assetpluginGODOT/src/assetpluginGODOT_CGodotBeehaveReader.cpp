/*
 *  assetpluginGODOT: behavior trees of the Beehave addon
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

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTPATHS_H
#include "assetpluginGODOT_CGodotPaths.h"
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTPATHS_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTVARIANT_H
#include "assetpluginGODOT_CGodotVariant.h"
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTVARIANT_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTVARIANT_H ? */

#include "assetpluginGODOT_CGodotBeehaveReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace GODOT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 MaxInstanceDepth = 32;
const size_t MaxSceneNodes = 100000;
const char* const BaseTypeField = "baseType";
const char* const ConditionClass = "ConditionLeaf";

/*-------------------------------------------------------------------------*/

/** The files of the addon below its folder of nodes, and the classes that they declare */
const char* const AddonClasses[][ 2 ] =
{
    { "beehave_tree.gd", "BeehaveTree" },
    { "composites/composite.gd", "Composite" },
    { "composites/selector.gd", "SelectorComposite" },
    { "composites/selector_star.gd", "SelectorComposite" },
    { "composites/selector_random.gd", "SelectorRandomComposite" },
    { "composites/selector_reactive.gd", "SelectorReactiveComposite" },
    { "composites/sequence.gd", "SequenceComposite" },
    { "composites/sequence_random.gd", "SequenceRandomComposite" },
    { "composites/sequence_reactive.gd", "SequenceReactiveComposite" },
    { "composites/sequence_star.gd", "SequenceStarComposite" },
    { "composites/simple_parallel.gd", "SimpleParallelComposite" },
    { "decorators/decorator.gd", "Decorator" },
    { "decorators/cooldown.gd", "CooldownDecorator" },
    { "decorators/delayer.gd", "DelayDecorator" },
    { "decorators/failer.gd", "AlwaysFailDecorator" },
    { "decorators/inverter.gd", "InverterDecorator" },
    { "decorators/limiter.gd", "LimiterDecorator" },
    { "decorators/repeater.gd", "RepeaterDecorator" },
    { "decorators/succeeder.gd", "AlwaysSucceedDecorator" },
    { "decorators/time_limiter.gd", "TimeLimiterDecorator" },
    { "decorators/until_fail.gd", "UntilFailDecorator" },
    { "leaves/action.gd", "ActionLeaf" },
    { "leaves/condition.gd", "ConditionLeaf" },
    { "leaves/blackboard_compare.gd", "BlackboardCompareCondition" },
    { "leaves/blackboard_erase.gd", "BlackboardEraseAction" },
    { "leaves/blackboard_has.gd", "BlackboardHasCondition" },
    { "leaves/blackboard_set.gd", "BlackboardSetAction" },
    { GUCEF_NULL, GUCEF_NULL }
};

/*-------------------------------------------------------------------------*/

CORE::CString
JoinPath( const CORE::CString& parent, const CORE::CString& name )
{GUCEF_TRACE;

    return parent.IsNULLOrEmpty() || "." == parent ? name : parent + "/" + name;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CGodotBeehaveReader::CSceneNode::CSceneNode( void )
    : name()
    , sections()
    , children()
    , parent( 0 )
    , hasParent( false )
    , isInstanced( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGodotBeehaveReader::CScene::CScene( void )
    : nodes()
    , documents()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGodotBeehaveReader::CScene::~CScene()
{GUCEF_TRACE;

    for ( size_t d=0; d<documents.size(); ++d )
        GUCEF_DELETE documents[ d ];
}

/*-------------------------------------------------------------------------*/

CGodotBeehaveReader::CGodotBeehaveReader( CWork& work, BEHAVETREE::CBehaveTreeImport& result, const CScene& scene )
    : CGodotBehaviorReader( work, result )
    , m_scene( scene )
    , m_readCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGodotBeehaveReader::~CGodotBeehaveReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGodotBeehaveReader::ReadScene( CWork& work, CScene& scene, const CGodotDocument& document, const UInt32 depth, TPathMap& paths, size_t& root )
{GUCEF_TRACE;

    bool hasRoot = false;
    const CGodotDocument::TSectionVector& sections = document.GetNodeSections();
    for ( size_t s=0; s<sections.size(); ++s )
    {
        const CORE::CDataNode& section = *sections[ s ];
        const CORE::CString name = section.GetAttributeValue( "name" ).AsString();
        const bool hasParent = section.IsAttribute( "parent" );
        const CORE::CString parentPath = hasParent ? section.GetAttributeValue( "parent" ).AsString() : CORE::CString::Empty;
        const CORE::CString path = hasParent ? JoinPath( parentPath, name ) : CORE::CString( "." );
        const TPathMap::const_iterator parent = paths.find( parentPath );
        const TPathMap::const_iterator known = paths.find( path );
        if ( known != paths.end() )
        {
            // a node of an instanced scene that this one changes
            scene.nodes[ (*known).second ].sections.push_back( TSourceSection( &document, &section ) );
            continue;
        }
        if ( scene.nodes.size() >= MaxSceneNodes || ( hasParent && parent == paths.end() ) || ( !hasParent && hasRoot ) )
            continue;

        size_t index = scene.nodes.size();
        const CORE::CDataNode* instance = section.IsAttribute( "instance" ) ? GUCEF_NULL : section.FindChild( "instance" );
        CORE::CString kind, id, type, resourcePath, uid, assetPath;
        bool isRead = false;
        if ( GUCEF_NULL != instance ? CGodotVariant::GetReference( instance, kind, id ) : section.IsAttribute( "instance" ) )
        {
            if ( GUCEF_NULL == instance )
                id = section.GetAttributeValue( "instance" ).AsString();
            if ( depth < MaxInstanceDepth && document.GetExtResourceInfo( id, type, resourcePath, uid ) &&
                 CGodotPaths::Resolve( work.context, document.GetAssetPath(), resourcePath, uid, assetPath ) && "tscn" == ASSETCONVERTER::CVfsPaths::ExtensionOf( assetPath ) )
            {
                CGodotDocument* other = GUCEF_NEW CGodotDocument();
                scene.documents.push_back( other );
                TPathMap otherPaths;
                size_t otherRoot = 0;
                if ( other->Load( work.context, assetPath ) && ReadScene( work, scene, *other, depth + 1, otherPaths, otherRoot ) )
                {
                    isRead = true;
                    index = otherRoot;
                    work.scene.AddDependency( work.context.ToVfsPath( assetPath ) );
                    for ( TPathMap::const_iterator p = otherPaths.begin(); p != otherPaths.end(); ++p )
                    {
                        scene.nodes[ (*p).second ].isInstanced = hasParent;
                        if ( "." != (*p).first )
                            paths[ hasParent ? path + "/" + (*p).first : (*p).first ] = (*p).second;
                    }
                }
            }
        }
        if ( !isRead )
            scene.nodes.push_back( CSceneNode() );
        CSceneNode& node = scene.nodes[ index ];
        node.name = name;
        node.sections.push_back( TSourceSection( &document, &section ) );
        paths[ path ] = index;
        if ( !hasParent )
        {
            root = index;
            hasRoot = true;
            continue;
        }
        const size_t parentIndex = (*parent).second;
        node.parent = parentIndex;
        node.hasParent = true;
        TIndexVector& children = scene.nodes[ parentIndex ].children;
        const Int64 place = section.IsAttribute( "index" ) ? section.GetAttributeValue( "index" ).AsInt64( -1, true ) : -1;
        if ( place >= 0 && (size_t) place < children.size() )
            children.insert( children.begin() + (size_t) place, index );
        else
            children.push_back( index );
    }
    return hasRoot;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CGodotBeehaveReader::FindProperty( const CSceneNode& node, const CORE::CString& name, const CGodotDocument*& document )
{GUCEF_TRACE;

    for ( size_t s=node.sections.size(); s>0; --s )
    {
        const CORE::CDataNode* value = CGodotVariant::FindProperty( *node.sections[ s-1 ].second, name );
        if ( GUCEF_NULL != value )
        {
            document = node.sections[ s-1 ].first;
            return value;
        }
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CGodotBehaviorReader::CScript*
CGodotBeehaveReader::GetNodeScript( const CSceneNode& node )
{GUCEF_TRACE;

    for ( size_t s=node.sections.size(); s>0; --s )
    {
        const CScript* script = GetScript( *node.sections[ s-1 ].first, *node.sections[ s-1 ].second );
        if ( GUCEF_NULL != script )
            return script;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGodotBeehaveReader::GetAddonClass( const CScript& script )
{GUCEF_TRACE;

    for ( UInt32 c=0; GUCEF_NULL != AddonClasses[ c ][ 0 ]; ++c )
        if ( script.path.EndsWith( CORE::CString( "beehave/nodes/" ) + AddonClasses[ c ][ 0 ] ) )
            return AddonClasses[ c ][ 1 ];
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CGodotBeehaveReader::IsTree( const CSceneNode& node )
{GUCEF_TRACE;

    const CScript* script = GetNodeScript( node );
    return GUCEF_NULL != script && ( "BeehaveTree" == GetAddonClass( *script ) || script->IsKindOf( "BeehaveTree" ) );
}

/*-------------------------------------------------------------------------*/

bool
CGodotBeehaveReader::FindNode( const size_t from, const CORE::CString& path, size_t& found ) const
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = path.ParseElements( '/', false );
    if ( parts.empty() || path.StartsWith( "/" ) )
        return false;
    found = from;
    for ( size_t p=0; p<parts.size(); ++p )
    {
        if ( "." == parts[ p ] )
            continue;
        const CSceneNode& node = m_scene.nodes[ found ];
        if ( ".." == parts[ p ] )
        {
            if ( !node.hasParent )
                return false;
            found = node.parent;
            continue;
        }
        bool isChild = false;
        for ( size_t c=0; c<node.children.size() && !isChild; ++c )
            if ( m_scene.nodes[ node.children[ c ] ].name == parts[ p ] )
            {
                found = node.children[ c ];
                isChild = true;
            }
        if ( !isChild )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGodotBeehaveReader::ReadBlackboard( const size_t tree )
{GUCEF_TRACE;

    const CGodotDocument* document = GUCEF_NULL;
    const CORE::CDataNode* reference = FindProperty( m_scene.nodes[ tree ], "blackboard", document );
    const CORE::CString path = GUCEF_NULL == reference ? CORE::CString::Empty : CGodotVariant::GetString( reference );
    if ( path.IsNULLOrEmpty() )
        return;
    size_t holder = 0;
    if ( !FindNode( tree, path, holder ) )
    {
        GetResult().AddNote( "The blackboard node " + path + " of the tree is not in the scene" );
        return;
    }
    GetResult().AddNote( "The tree uses the blackboard node " + m_scene.nodes[ holder ].name + ": trees that share it are to be given one blackboard by the product" );
    const CORE::CDataNode* values = FindProperty( m_scene.nodes[ holder ], "blackboard", document );
    for ( const CORE::CDataNode* value = GUCEF_NULL == values ? GUCEF_NULL : values->GetFirstChild(); GUCEF_NULL != value; value = value->GetNext() )
    {
        const BEHAVETREE::CBehaveSourceField field = MakeField( *document, value->GetName(), *value, 0 );
        GetResult().AddKey( MakeKey( value->GetName(), field.GetSourceType(), field.GetValue() ) );
        if ( field.HasData() )
            GetResult().AddNote( "The value that the variable " + value->GetName() + " starts with is not kept: the product sets the key" );
    }
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaveSourceNodeNoLockPtr
CGodotBeehaveReader::ReadNode( const size_t index, const UInt32 depth )
{GUCEF_TRACE;

    if ( depth > MaxDepth || ++m_readCount > MaxNodeCount )
        return BEHAVETREE::TBehaveSourceNodeNoLockPtr();
    const CSceneNode& sceneNode = m_scene.nodes[ index ];
    const CScript* script = GetNodeScript( sceneNode );
    CORE::CString className;
    BEHAVETREE::TBehaveSourceNodeNoLockPtr node = BEHAVETREE::CBehaveSourceNode::Make( CORE::CString::Empty, sceneNode.name );
    if ( GUCEF_NULL != script )
    {
        className = GetAddonClass( *script );
        if ( className.IsNULLOrEmpty() )
        {
            // a class of the project: what it derives from tells what it is
            static const char* const bases[] = { "Composite", "Decorator", "ConditionLeaf", "ActionLeaf", GUCEF_NULL };
            className = script->className;
            CORE::CString base = "BeehaveNode";
            for ( const char* const* b = bases; GUCEF_NULL != *b; ++b )
                if ( script->IsKindOf( *b ) )
                    base = *b;
            node->SetField( BEHAVETREE::CBehaveSourceField( BaseTypeField, "String", CORE::CVariant( base ) ) );
            node->SetField( BEHAVETREE::CBehaveSourceField( "script", "Script", CORE::CVariant( script->path ) ) );
        }
        AddClassScript( className, *script );
    }
    else
    {
        // the root of a scene that cannot be read, or a node that is no task
        const CGodotDocument* document = sceneNode.sections.back().first;
        CORE::CString type, path, assetPath, kind, id;
        const CORE::CDataNode* instance = sceneNode.sections.back().second->FindChild( "instance" );
        if ( GUCEF_NULL != instance )
            CGodotVariant::GetReference( instance, kind, id );
        else
            id = sceneNode.sections.back().second->GetAttributeValue( "instance" ).AsString();
        if ( id.IsNULLOrEmpty() )
        {
            GetResult().AddNote( "The node " + sceneNode.name + " below the tree has no script: it is no task and is left out" );
            return BEHAVETREE::TBehaveSourceNodeNoLockPtr();
        }
        FindResource( *document, id, type, path, assetPath );
        className = ASSETCONVERTER::CVfsPaths::StemOf( path );
        node->SetField( BEHAVETREE::CBehaveSourceField( BaseTypeField, "String", CORE::CVariant( "BeehaveNode" ) ) );
        node->SetField( BEHAVETREE::CBehaveSourceField( "scene", "PackedScene", CORE::CVariant( path ) ) );
        GetResult().AddNote( "The task " + sceneNode.name + " is an instance of the scene " + path + ", which cannot be read: its class has the name of the file" );
    }
    node->SetClassName( className );

    GUCEF::map< CORE::CString, Float32 > weights;
    for ( size_t s=0; s<sceneNode.sections.size(); ++s )
    {
        const CORE::CDataNode* properties = sceneNode.sections[ s ].second->FindChild( "properties" );
        for ( const CORE::CDataNode* property = GUCEF_NULL == properties ? GUCEF_NULL : properties->GetFirstChild(); GUCEF_NULL != property; property = property->GetNext() )
        {
            const CORE::CString& name = property->GetName();
            if ( "script" == name || "unique_name_in_owner" == name || name.StartsWith( "metadata/" ) )
                continue;
            if ( "editor_description" == name )
                node->SetComment( CGodotVariant::GetString( property ) );
            else if ( name.StartsWith( "Weights/" ) )
                weights[ name.SubstrFromRange( 8, name.Length() ) ] = (Float32) CGodotVariant::GetNumber( property, 1.0 );
            else
                node->SetField( MakeField( *sceneNode.sections[ s ].first, name, *property, 0 ) );
        }
    }
    for ( size_t c=0; c<sceneNode.children.size(); ++c )
    {
        const BEHAVETREE::TBehaveSourceNodeNoLockPtr child = ReadNode( sceneNode.children[ c ], depth + 1 );
        if ( child.IsNULL() )
            continue;
        const GUCEF::map< CORE::CString, Float32 >::const_iterator weight = weights.find( child->GetName() );
        SetChildWeight( child, weight == weights.end() ? 1.0f : (*weight).second );
        node->AddChild( child );
    }
    return node;
}

/*-------------------------------------------------------------------------*/

bool
CGodotBeehaveReader::ReadExpression( const CORE::CString& expression, BEHAVETREE::CBehaveSourceField& field )
{GUCEF_TRACE;

    const CORE::CString text = expression.Trim( true ).Trim( false );
    const char* c = text.C_String();
    if ( "true" == text || "false" == text )
    {
        field.SetSourceType( "bool" );
        field.SetValue( CORE::CVariant( "true" == text ) );
        return true;
    }
    const UInt32 prefix = '&' == *c ? 1 : 0;
    if ( text.Length() >= 2 + prefix && ( '"' == c[ prefix ] || '\'' == c[ prefix ] ) )
    {
        // one quoted text without another quote or an escape in it
        const CORE::CString inside = 2 + prefix == text.Length() ? CORE::CString::Empty : text.SubstrFromRange( prefix + 1, text.Length() - 1 );
        if ( text.C_String()[ text.ByteSize() - 2 ] != c[ prefix ] || inside.HasChar( c[ prefix ], true ) >= 0 || inside.HasChar( '\\', true ) >= 0 )
            return false;
        field.SetSourceType( 1 == prefix ? "StringName" : "String" );
        field.SetValue( CORE::CVariant( inside ) );
        return true;
    }
    if ( text.StartsWith( "get_value(" ) && text.EndsWith( ")" ) )
    {
        BEHAVETREE::CBehaveSourceField key;
        if ( text.Length() <= 11 || !ReadExpression( text.SubstrFromRange( 10, text.Length() - 1 ), key ) || !key.GetSourceType().StartsWith( "String" ) || key.GetValue().AsString().IsNULLOrEmpty() )
            return false;
        field.SetKeyName( key.GetValue().AsString() );
        return true;
    }
    // a number: digits with at most one point, a sign in front
    UInt32 digits = 0, points = 0;
    const char* n = '-' == *c ? c + 1 : c;
    for ( ; ( *n >= '0' && *n <= '9' ) || '.' == *n; ++n )
        '.' == *n ? ++points : ++digits;
    if ( 0 != *n || 0 == digits || points > 1 )
        return false;
    field.SetSourceType( 0 == points ? "int" : "float" );
    if ( 0 == points )
        field.SetValue( CORE::CVariant( CORE::StringToInt32( text ) ) );
    else
        field.SetValue( CORE::CVariant( CORE::StringToFloat( text ) ) );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGodotBeehaveReader::GetKeyExpression( const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& field )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveSourceField key;
    return ReadExpression( source.GetText( field ), key ) && key.GetSourceType().StartsWith( "String" ) ? key.GetValue().AsString() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::CBehaviorTreeDecoratorDefinition
CGodotBeehaveReader::ConvertCondition( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    BEHAVETREE::CBehaviorTreeDecoratorDefinition decorator;
    if ( !source.HasField( BaseTypeField ) && "BlackboardHasCondition" == source.GetClassName() )
    {
        const CORE::CString key = GetKeyExpression( source, "key" );
        if ( !key.IsNULLOrEmpty() )
        {
            decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_BLACKBOARD );
            decorator.SetCondition( BEHAVETREE::CBlackboardCondition( key, BEHAVETREE::BLACKBOARDOPERATION_SET ) );
            return decorator;
        }
    }
    if ( !source.HasField( BaseTypeField ) && "BlackboardCompareCondition" == source.GetClassName() )
    {
        static const BEHAVETREE::TBlackboardOperation operations[] =
        {
            BEHAVETREE::BLACKBOARDOPERATION_EQUAL, BEHAVETREE::BLACKBOARDOPERATION_NOT_EQUAL, BEHAVETREE::BLACKBOARDOPERATION_GREATER,
            BEHAVETREE::BLACKBOARDOPERATION_LESS, BEHAVETREE::BLACKBOARDOPERATION_GREATER_OR_EQUAL, BEHAVETREE::BLACKBOARDOPERATION_LESS_OR_EQUAL
        };
        const Int32 operation = source.GetInteger( "operator", 0 );
        BEHAVETREE::CBehaveSourceField left, right;
        if ( operation >= 0 && operation < 6 && ReadExpression( source.GetText( "left_operand" ), left ) && ReadExpression( source.GetText( "right_operand" ), right ) && !left.GetKeyName().IsNULLOrEmpty() )
        {
            BEHAVETREE::CBehaveSourceNode operands;
            right.SetName( "right" );
            operands.SetField( right );
            EnsureKey( left.GetKeyName(), operands, "right" );
            if ( GetResult().MakeComparison( left.GetKeyName(), operations[ operation ], operands, "right", decorator ) )
                return decorator;
        }
    }
    return GetResult().MakeExternalDecorator( source );
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CGodotBeehaveReader::ConvertComposite( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    const CORE::CString& type = source.GetClassName();
    if ( "SimpleParallelComposite" == type )
    {
        if ( 2 != source.GetChildren().size() )
        {
            GetResult().AddNote( "The composite " + source.GetName() + " takes two children and has " + CORE::UInt32ToString( (UInt32) source.GetChildren().size() ) + ": it is kept as an external node" );
            return MakeExternalNode( source );
        }
        const Int32 runs = source.GetInteger( "secondary_node_repeat_count", 0 );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = MakeComposite( BEHAVETREE::BTNODETYPE_SIMPLE_PARALLEL, source );
        node->SetParameter( "finishMode", source.GetFlag( "delay_mode", false ) ? "delayed" : "immediate" );
        if ( runs > 0 )
            node->SetParameter( "backgroundRuns", CORE::Int32ToString( runs ) );
        return node;
    }
    const bool isSequence = type.StartsWith( "Sequence" );
    if ( !isSequence && !type.StartsWith( "Selector" ) )
        return BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr();
    const BEHAVETREE::TBehaviorTreeNodeType nodeType = isSequence ? BEHAVETREE::BTNODETYPE_SEQUENCE : BEHAVETREE::BTNODETYPE_SELECTOR;
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node;
    if ( type.EndsWith( "RandomComposite" ) )
    {
        node = MakeRandomComposite( nodeType, source, source.GetFlag( "use_weights", false ) );
        if ( 0 != source.GetInteger( "random_seed", 0 ) )
            GetResult().AddNote( "The composite " + source.GetName() + " has the random seed " + source.GetText( "random_seed" ) + ": the seed is that of the instance of the tree" );
        if ( source.GetFlag( "resume_on_interrupt", false ) )
            GetResult().AddNote( "The composite " + source.GetName() + " goes on where it was after an interruption: it starts again" );
    }
    else
        node = MakeComposite( nodeType, source );
    if ( node->GetNodeType() != nodeType )
        return node;
    if ( type.EndsWith( "ReactiveComposite" ) )
        node->SetParameter( "reactive", true );
    if ( "SequenceStarComposite" == type || source.GetFlag( "resume_on_failure", false ) )
        node->SetParameter( "resume", true );
    return node;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CGodotBeehaveReader::ConvertDecorator( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    const CORE::CString& type = source.GetClassName();
    if ( "InverterDecorator" == type )
        return MakeDecorated( source, BEHAVETREE::CBehaviorTreeDecoratorDefinition( BEHAVETREE::BTDECORATORTYPE_INVERT ) );
    if ( "AlwaysFailDecorator" == type )
        return MakeDecorated( source, MakeForceResult( false ) );
    if ( "AlwaysSucceedDecorator" == type )
        return MakeDecorated( source, MakeForceResult( true ) );
    if ( "UntilFailDecorator" == type )
        return MakeRunUntil( source, false );
    if ( "DelayDecorator" == type )
        return MakeDelayed( source, "wait_time", 0.0f );
    if ( "RepeaterDecorator" == type )
    {
        const Int32 count = source.GetInteger( "repetitions", 1 );
        if ( count > 0 )
            return MakeDecorated( source, MakeRepeat( (UInt32) count, true, false ) );
        // without a repetition it succeeds and its child never runs
        GetResult().AddNote( "The repeater " + source.GetName() + " has no repetitions: its child never runs, a task that succeeds takes its place" );
        return BEHAVETREE::CBehaveTreeImport::MakeFinish( source.GetName(), true );
    }
    if ( "CooldownDecorator" == type )
    {
        BEHAVETREE::CBehaviorTreeDecoratorDefinition decorator( BEHAVETREE::BTDECORATORTYPE_COOLDOWN );
        BEHAVETREE::CBehaveTreeImport::SetNumber( decorator, "seconds", source, "wait_time", 0.0f );
        decorator.SetParameter( "startOnAbort", false );
        return MakeDecorated( source, decorator );
    }
    if ( "TimeLimiterDecorator" == type )
    {
        BEHAVETREE::CBehaviorTreeDecoratorDefinition decorator( BEHAVETREE::BTDECORATORTYPE_TIME_LIMIT );
        BEHAVETREE::CBehaveTreeImport::SetNumber( decorator, "seconds", source, "wait_time", 0.0f );
        return MakeDecorated( source, decorator );
    }
    return BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr();
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CGodotBeehaveReader::Convert( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    const CORE::CString& type = source.GetClassName();
    if ( source.HasField( BaseTypeField ) )
        return ConditionClass == source.GetText( BaseTypeField ) && source.GetChildren().empty() ? MakeCondition( source ) : MakeExternalNode( source );
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = ConvertComposite( source );
    if ( node.IsNULL() )
        node = ConvertDecorator( source );
    if ( node.IsNULL() && ( "BlackboardSetAction" == type || "BlackboardEraseAction" == type ) )
    {
        const CORE::CString key = GetKeyExpression( source, "key" );
        BEHAVETREE::CBehaveSourceField value;
        const bool isSet = "BlackboardSetAction" == type;
        if ( !key.IsNULLOrEmpty() && ( !isSet || ReadExpression( source.GetText( "value" ), value ) ) )
        {
            BEHAVETREE::CBehaveSourceNode operands;
            operands.SetName( source.GetName() );
            operands.SetComment( source.GetComment() );
            value.SetName( "value" );
            if ( isSet )
                operands.SetField( value );
            EnsureKey( key, operands, "value" );
            node = GetResult().MakeSetValue( key, operands, "value" );
        }
    }
    if ( node.IsNULL() && type.EndsWith( "Condition" ) )
        node = MakeCondition( source );
    return node.IsNULL() ? MakeExternalNode( source ) : node;
}

/*-------------------------------------------------------------------------*/

bool
CGodotBeehaveReader::ImportTree( const size_t tree )
{GUCEF_TRACE;

    const CSceneNode& treeNode = m_scene.nodes[ tree ];
    const CORE::CString& name = GetResult().GetTree().GetName();
    ReadBlackboard( tree );
    BEHAVETREE::TBehaveSourceNodeNoLockPtr root;
    for ( size_t c=0; c<treeNode.children.size(); ++c )
    {
        const BEHAVETREE::TBehaveSourceNodeNoLockPtr child = ReadNode( treeNode.children[ c ], 0 );
        if ( child.IsNULL() )
            continue;
        if ( root.IsNULL() )
            root = child;
        else
            GetResult().AddNote( "The tree has more than one task below it: " + child->GetName() + " is left out, only the first runs" );
    }
    if ( root.IsNULL() )
    {
        GetWork().report.AddWarning( SourceName, name, "The behavior tree has no tasks" );
        return false;
    }
    const CGodotDocument* document = GUCEF_NULL;
    if ( !CGodotVariant::GetBool( FindProperty( treeNode, "enabled", document ), true ) )
        GetResult().AddNote( "The tree is switched off in the scene: the product decides when it runs" );
    const Int64 rate = CGodotVariant::GetInteger( FindProperty( treeNode, "tick_rate", document ), 1 );
    if ( rate > 1 )
        GetResult().AddNote( "The tree runs once in " + CORE::Int64ToString( rate ) + " frames: the product sets how often it updates the instance" );
    return ConvertToScene( *root, "BeehaveTree" );
}

/*-------------------------------------------------------------------------*/

UInt32
CGodotBeehaveReader::ImportTrees( CWork& work, const CORE::CString& name )
{GUCEF_TRACE;

    CScene scene;
    TPathMap paths;
    size_t root = 0;
    if ( !ReadScene( work, scene, work.document, 0, paths, root ) )
        return 0;
    UInt32 count = 0;
    CORE::CString::StringSet names;
    // the nodes in the order of the scene
    TIndexVector open( 1, root );
    while ( !open.empty() )
    {
        const size_t index = open.back();
        open.pop_back();
        const CSceneNode& node = scene.nodes[ index ];
        for ( size_t c=node.children.size(); c>0; --c )
            open.push_back( node.children[ c-1 ] );
        if ( node.isInstanced && node.hasParent )
            continue;
        CORE::CString treeName = index == root ? name : name + "." + node.name;
        const CORE::CString baseName = treeName;
        for ( UInt32 n=1; names.find( treeName ) != names.end(); ++n )
            treeName = baseName + "." + CORE::UInt32ToString( n );
        BEHAVETREE::CBehaveTreeImport result( treeName );
        CGodotBeehaveReader reader( work, result, scene );
        if ( !reader.IsTree( node ) )
            continue;
        names.insert( treeName );
        if ( reader.ImportTree( index ) )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GODOT */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
