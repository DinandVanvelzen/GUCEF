/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_MATH_CCOORDINATESYSTEM_H
#include "gucefMATH_CCoordinateSystem.h"
#define GUCEF_MATH_CCOORDINATESYSTEM_H
#endif /* GUCEF_MATH_CCOORDINATESYSTEM_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#include "gucefANIMATION_CRigUnitRegistry.h"
#define GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGUNITREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CRIGLITERALPARSER_H
#include "gucefANIMATION_CRigLiteralParser.h"
#define GUCEF_ANIMATION_CRIGLITERALPARSER_H
#endif /* GUCEF_ANIMATION_CRIGLITERALPARSER_H ? */

#include "gucefANIMATION_CRigProgramInstance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

static const char* const RunPinName = "$run";
static const char* const LoopPinName = "$loop";

/** A schedule entry with this bit set names a block of a loop (the index of the block in the low bits); the others are node indices */
static const UInt32 BlockEntryFlag = 0x80000000;

/** What has to happen to a value before the unit of a node runs */
enum EPrepKind
{
    PREPKIND_PROJECT_COMPONENT = 0  ,   /**< dst number = component of src */
    PREPKIND_PROJECT_AGGREGATE      ,   /**< dst vector or quaternion = part of src transform */
    PREPKIND_COMPOSE_COMPONENT      ,   /**< component of dst = src number */
    PREPKIND_COMPOSE_AGGREGATE      ,   /**< part of dst transform = src vector or quaternion */
    PREPKIND_ITEM_NAME              ,   /**< dst name = the name of the item src */
    PREPKIND_ITEM_TYPE              ,   /**< dst name = the type name of the item src */
    PREPKIND_ITEM_FROM_NAME             /**< dst item = the bone that has the name src */
};

enum EAggregate
{
    AGGREGATE_ROTATION = 0          ,
    AGGREGATE_TRANSLATION           ,
    AGGREGATE_SCALE
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The private state of an instance */
class CRigProgramInstance::CImpl
{
    public:

    /** A step done on values before a unit runs: a part of a structured output is copied out, or sub pins are put together */
    class CPrep
    {
        public:

        EPrepKind kind;
        const CRigValue* source;
        CRigValue* target;
        UInt32 component;
        EAggregate aggregate;

        CPrep( void ) : kind( PREPKIND_PROJECT_COMPONENT ), source( GUCEF_NULL ), target( GUCEF_NULL ), component( 0 ), aggregate( AGGREGATE_ROTATION ) {}
    };

    /** The unit of one node of the program and what runs around it */
    class CNodeRuntime
    {
        public:

        CRigUnitRegistry::TProductPtr unit;
        CIRigUnit* unitObject;
        const CRigValue* gate;
        GUCEF::vector< CPrep > preps;
        bool isBound;

        CNodeRuntime( void ) : unit(), unitObject( GUCEF_NULL ), gate( GUCEF_NULL ), preps(), isBound( false ) {}
    };

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** The nodes that run once per iteration of a loop, in running order: node indices and, for loops inside the loop, block entries */
    class CBlock
    {
        public:

        UInt32 iterator;
        TUInt32Vector entries;

        CBlock( void ) : iterator( 0 ), entries() {}
    };

    typedef GUCEF::map< CORE::CString, UInt32 > TIndexMap;
    typedef GUCEF::map< CORE::CString, CRigValue* > TValueMap;

    CRigProgramInstance* m_owner;
    TRigProgramDefinitionPtr m_program;
    TSkeletonDefinitionPtr m_skeleton;
    CRigHierarchy m_initial;
    CRigHierarchy m_current;
    GUCEF::vector< CRigValue* > m_values;           /**< every value the instance made: owned */
    GUCEF::vector< CRigValue* > m_variables;        /**< the variables, in the order of the program: not owned */
    GUCEF::vector< CORE::CString > m_variableNames;
    TValueMap m_outputs;
    GUCEF::map< CORE::CString, Float64 > m_controlValues;
    GUCEF::map< CORE::CString, CRigValue > m_metadata;
    TIndexMap m_nodeIndices;
    GUCEF::vector< CNodeRuntime > m_nodes;
    TUInt32Vector m_schedules[ RIGEVENT_COUNT ];
    GUCEF::vector< CBlock > m_blocks;
    UInt32 m_maxLoopIterations;
    UInt32 m_loopLimitHits;
    CORE::CString::StringVector m_warnings;
    CORE::CString::StringVector m_unsupported;
    Int32 m_bindingNode;
    bool m_isBinding;
    bool m_isBound;
    bool m_isStateful;
    Float32 m_deltaTime;
    const CIAnimationGroundProbe* m_groundProbe;
    bool m_isConverting;
    MATH::TFloat32Matrix3D m_positionMatrix;
    MATH::TFloat32Matrix3D m_directionMatrix;
    MATH::CCoordinateSystem m_sourceSystem;
    MATH::CCoordinateSystem m_targetSystem;
    Float32 m_lengthScale;
    GUCEF::vector< const CRigProgramDefinition::SHierarchyItem* > m_items;  /**< per item after the bones: its definition */
    GUCEF::vector< UInt8 > m_itemVisible;                                     /**< per item after the bones: whether its shape is shown */

    CImpl( CRigProgramInstance* owner );
    ~CImpl();

    void Release( void );
    CRigValue* NewValue( TRigValueType type );
    bool PrepareConversion( const CRigProgramDefinition& program, CORE::CString::StringVector& problems );
    void AddProgramItems( void );
    Int32 FindItem( const CORE::CString& name, const CORE::CString& type ) const;
    bool ParseLiteral( const CORE::CString& text, TRigValueType type, TLiteralKind kind, CRigValue& out, CORE::CString& problem );
    bool BuildSchedules( CORE::CString::StringVector& problems );
    void BuildLoops( UInt32 event );
    Int32 FindLoopOfNode( UInt32 node, bool isExplicit, const GUCEF::vector< Int32 >& loopOf );
    bool IsIteratorNode( UInt32 node ) const;
    void ExecuteEntries( const TUInt32Vector& entries ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void ExecuteNode( UInt32 node ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void ExecuteBlock( UInt32 block ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool VisitNode( UInt32 node, UInt32 event, const TUInt32Vector& inEvent, const GUCEF::vector< UInt8 >& isOtherEvent, GUCEF::vector< UInt8 >& state, CORE::CString::StringVector& problems );
    bool BindNodes( CORE::CString::StringVector& problems );
    bool BindVariables( CORE::CString::StringVector& problems );
    void ExecuteSchedule( UInt32 event ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void RunPrep( const CPrep& prep ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void RunConstruction( void );

    static CORE::CString OutputKey( const CORE::CString& nodeId, const CORE::CString& pin );
    const CRigValue* FindOutput( const CORE::CString& nodeId, const CORE::CString& pin ) const;
    bool ResolveLink( const CRigProgramDefinition::SInput& input, const CRigProgramDefinition::SNode& node, TRigValueType type, const CRigValue*& value, CORE::CString& problem );
    bool ResolveSingle( const CRigProgramDefinition::SInput& input, const CRigProgramDefinition::SNode& node, TRigValueType type, TLiteralKind kind, const CRigValue*& value, CORE::CString& problem );
    bool ResolveComposite( const CRigProgramDefinition::SNode& node, const CORE::CString& pin, TRigValueType type, TLiteralKind kind, const char* defaultText, const CRigValue*& value, CORE::CString& problem );
    bool ResolveItemSubPin( const CRigProgramDefinition::SNode& node, const CORE::CString& pin, const CRigValue*& value, CORE::CString& problem );
};

/*-------------------------------------------------------------------------*/

CRigProgramInstance::CImpl::CImpl( CRigProgramInstance* owner )
    : m_owner( owner )
    , m_program()
    , m_skeleton()
    , m_initial()
    , m_current()
    , m_values()
    , m_variables()
    , m_variableNames()
    , m_outputs()
    , m_nodeIndices()
    , m_nodes()
    , m_blocks()
    , m_maxLoopIterations( 65536 )
    , m_loopLimitHits( 0 )
    , m_warnings()
    , m_unsupported()
    , m_bindingNode( -1 )
    , m_isBinding( false )
    , m_isBound( false )
    , m_isStateful( false )
    , m_deltaTime( 0.0f )
    , m_groundProbe( GUCEF_NULL )
    , m_isConverting( false )
    , m_positionMatrix()
    , m_directionMatrix()
    , m_sourceSystem()
    , m_targetSystem()
    , m_lengthScale( 1.0f )
    , m_items()
    , m_itemVisible()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigProgramInstance::CImpl::~CImpl()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::CImpl::Release( void )
{GUCEF_TRACE;

    // the units go first: they hold pointers to values
    m_nodes.clear();
    for ( size_t i=0; i<m_values.size(); ++i )
        GUCEF_DELETE m_values[ i ];
    m_values.clear();
    m_variables.clear();
    m_variableNames.clear();
    m_outputs.clear();
    m_metadata.clear();
    m_nodeIndices.clear();
    for ( UInt32 e=0; e<RIGEVENT_COUNT; ++e )
        m_schedules[ e ].clear();
    m_blocks.clear();
    m_loopLimitHits = 0;
    m_warnings.clear();
    m_unsupported.clear();
    m_bindingNode = -1;
    m_isBound = false;
    m_isStateful = false;
}

/*-------------------------------------------------------------------------*/

CRigValue*
CRigProgramInstance::CImpl::NewValue( TRigValueType type )
{GUCEF_TRACE;

    CRigValue* value = GUCEF_NEW CRigValue( type );
    m_values.push_back( value );
    return value;
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::CImpl::AddProgramItems( void )
{GUCEF_TRACE;

    // the items of the hierarchy of the program that are not bones come after the bones of the skeleton, in both hierarchies
    m_items.clear();
    m_itemVisible.clear();
    const CRigProgramDefinition& program = *m_program;
    for ( size_t h=0; h<program.hierarchy.size(); ++h )
    {
        const CRigProgramDefinition::SHierarchyItem& item = program.hierarchy[ h ];
        if ( "Bone" == item.type )
        {
            if ( m_skeleton->FindBone( item.name ) < 0 )
                m_warnings.push_back( "the skeleton has no bone \"" + item.name + "\" of the hierarchy of the program" );
            continue;
        }
        Int32 parent = -1;
        if ( !item.parent.IsNULLOrEmpty() )
        {
            parent = FindItem( item.parent, item.parentType );
            if ( parent < 0 )
                m_warnings.push_back( "the parent " + item.parentType + " \"" + item.parent + "\" of \"" + item.name + "\" is not an item: it has no parent" );
        }
        CORE::CString reason;
        CRigValue offset( RIGVALUE_TRANSFORM );
        CRigValue initial( RIGVALUE_TRANSFORM );
        if ( !item.offset.IsNULLOrEmpty() && !ParseLiteral( item.offset, RIGVALUE_TRANSFORM, LITERALKIND_PLAIN, offset, reason ) )
            m_warnings.push_back( "the offset of \"" + item.name + "\" is not a transform: " + reason );
        if ( !item.initial.IsNULLOrEmpty() && !ParseLiteral( item.initial, RIGVALUE_TRANSFORM, LITERALKIND_PLAIN, initial, reason ) )
            m_warnings.push_back( "the initial transform of \"" + item.name + "\" is not a transform: " + reason );
        const Int32 index = m_initial.AddItem( parent, offset.GetTransform(), initial.GetTransform() );
        m_current.AddItem( parent, offset.GetTransform(), initial.GetTransform() );
        if ( item.isInitialGlobal )
        {
            m_initial.SetGlobal( static_cast< UInt32 >( index ), initial.GetTransform(), true );
            m_current.SetGlobal( static_cast< UInt32 >( index ), initial.GetTransform(), true );
        }
        m_items.push_back( &item );
        m_itemVisible.push_back( item.isShapeVisible ? 1 : 0 );

        // the initial value of a scalar control is the translation along its primary axis, in the units of the program
        if ( "Control" == item.type && ( "Float" == item.controlType || "ScaleFloat" == item.controlType || "Integer" == item.controlType || "Bool" == item.controlType ) )
        {
            CRigValue::TTransform source;
            if ( !item.initial.IsNULLOrEmpty() && CRigLiteralParser::ParseTransform( item.initial, source ) )
            {
                const UInt32 axis = "Y" == item.primaryAxis ? 1 : ( "Z" == item.primaryAxis ? 2 : 0 );
                const Float64 value = 0 == axis ? source.position.x : ( 1 == axis ? source.position.y : source.position.z );
                const CORE::CString slot = "Control" == item.parentType && "AnimationChannel" == item.animationType ? item.parent + "." + item.name : item.name;
                if ( m_controlValues.find( slot ) == m_controlValues.end() )
                    m_controlValues[ slot ] = value;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

Int32
CRigProgramInstance::CImpl::FindItem( const CORE::CString& name, const CORE::CString& type ) const
{GUCEF_TRACE;

    // the type as the hierarchy names it ("Control"), also from "ERigElementType::Control"; an empty type is any type, bones first
    const Int32 cut = type.HasSubstr( "::", true );
    const CORE::CString plainType = cut >= 0 ? type.CutChars( static_cast< UInt32 >( cut ) + 2, true ) : type;
    const bool isAnyType = plainType.IsNULLOrEmpty() || "None" == plainType;
    if ( isAnyType || "Bone" == plainType )
    {
        const Int32 bone = m_skeleton->FindBone( name );
        if ( bone >= 0 )
            return bone;
    }
    const UInt32 boneCount = m_skeleton->GetBoneCount();
    Int32 anyType = -1;
    for ( UInt32 i=0; i<m_items.size(); ++i )
    {
        if ( m_items[ i ]->name != name )
            continue;
        if ( isAnyType || m_items[ i ]->type == plainType )
            return static_cast< Int32 >( boneCount + i );
        if ( anyType < 0 )
            anyType = static_cast< Int32 >( boneCount + i );
    }
    if ( anyType >= 0 )
        return anyType;
    return isAnyType ? -1 : m_skeleton->FindBone( name );
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::CImpl::PrepareConversion( const CRigProgramDefinition& program, CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    m_targetSystem = MATH::CCoordinateSystem::GucefDefault();
    m_sourceSystem = m_targetSystem;
    const CORE::CString axes = program.axes.Lowercase();
    const CORE::CString units = program.units.Lowercase();
    if ( axes.IsNULLOrEmpty() || "engine" == axes || "gucef" == axes || "ogre" == axes )
        m_sourceSystem = MATH::CCoordinateSystem::GucefDefault();
    else
    if ( "unreal" == axes )
        m_sourceSystem = MATH::CCoordinateSystem::Unreal();
    else
    if ( "unity" == axes )
        m_sourceSystem = MATH::CCoordinateSystem::Unity();
    else
    if ( "blender" == axes )
        m_sourceSystem = MATH::CCoordinateSystem::Blender();
    else
    if ( "godot" == axes )
        m_sourceSystem = MATH::CCoordinateSystem::Godot();
    else
    {
        problems.push_back( "axes: \"" + program.axes + "\" is not a known convention" );
        return false;
    }
    Float64 unitsPerMetre = m_sourceSystem.GetUnitsPerMetre();
    if ( !units.IsNULLOrEmpty() )
    {
        if ( "m" == units )
            unitsPerMetre = 1.0;
        else
        if ( "cm" == units )
            unitsPerMetre = 100.0;
        else
        if ( "mm" == units )
            unitsPerMetre = 1000.0;
        else
        {
            problems.push_back( "units: \"" + program.units + "\" is not a known unit of length" );
            return false;
        }
    }
    m_sourceSystem = MATH::CCoordinateSystem( m_sourceSystem.GetRightAxis(), m_sourceSystem.GetUpAxis(), m_sourceSystem.GetForwardAxis(), unitsPerMetre );
    const MATH::CCoordinateSystem sourceDirections( m_sourceSystem.GetRightAxis(), m_sourceSystem.GetUpAxis(), m_sourceSystem.GetForwardAxis(), 1.0 );
    m_positionMatrix = m_sourceSystem.GetConversionMatrixTo< Float32 >( m_targetSystem );
    m_directionMatrix = sourceDirections.GetConversionMatrixTo< Float32 >( m_targetSystem );
    m_lengthScale = static_cast< Float32 >( m_sourceSystem.GetConversionScale( m_targetSystem ) );
    m_isConverting = m_sourceSystem != m_targetSystem;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::CImpl::ParseLiteral( const CORE::CString& text, TRigValueType type, TLiteralKind kind, CRigValue& out, CORE::CString& problem )
{GUCEF_TRACE;

    const TRigValueType keptElementType = out.GetElementType();
    out.SetType( type );
    if ( RIGVALUE_ARRAY == type )
        out.SetArrayType( keptElementType );
    if ( text.Trim( true ).Trim( false ).IsNULLOrEmpty() )
        return true;
    switch ( type )
    {
        case RIGVALUE_BOOL:
        {
            bool flag = false;
            Float64 number = 0.0;
            if ( CRigLiteralParser::ParseBool( text, flag ) )
                out.SetBool( flag );
            else
            if ( CRigLiteralParser::ParseNumber( text, number ) )
                out.SetBool( 0.0 != number );
            else
            {
                problem = "\"" + text + "\" is not a boolean";
                return false;
            }
            return true;
        }
        case RIGVALUE_INT:
        case RIGVALUE_FLOAT:
        {
            Float64 number = 0.0;
            bool flag = false;
            if ( CRigLiteralParser::ParseNumber( text, number ) )
            {
                if ( RIGVALUE_FLOAT == type && LITERALKIND_LENGTH == kind )
                    number *= m_lengthScale;
                out.SetNumber( RIGVALUE_INT == type ? static_cast< Float64 >( static_cast< Int32 >( number ) ) : number );
            }
            else
            if ( CRigLiteralParser::ParseBool( text, flag ) )
                out.SetNumber( flag ? 1.0 : 0.0 );
            else
            {
                problem = "\"" + text + "\" is not a number";
                return false;
            }
            return true;
        }
        case RIGVALUE_NAME:
            out.SetName( CRigLiteralParser::Unquote( text ) );
            return true;
        case RIGVALUE_VECTOR:
        {
            TVector vector;
            if ( !CRigLiteralParser::ParseVector( text, vector ) )
            {
                problem = "\"" + text + "\" is not a vector";
                return false;
            }
            if ( LITERALKIND_LENGTH == kind )
                vector = m_positionMatrix * vector;
            else
            if ( LITERALKIND_DIRECTION == kind )
                vector = m_directionMatrix * vector;
            out.SetVector( vector );
            return true;
        }
        case RIGVALUE_QUATERNION:
        {
            TQuaternion rotation;
            if ( !CRigLiteralParser::ParseQuaternion( text, rotation ) )
            {
                problem = "\"" + text + "\" is not a quaternion";
                return false;
            }
            out.SetQuaternion( m_owner->ConvertRotationFromSource( rotation ) );
            return true;
        }
        case RIGVALUE_TRANSFORM:
        {
            CRigValue::TTransform transform;
            if ( !CRigLiteralParser::ParseTransform( text, transform ) )
            {
                problem = "\"" + text + "\" is not a transform";
                return false;
            }
            out.SetTransform( m_isConverting ? m_sourceSystem.ConvertTransform( m_targetSystem, transform ) : transform );
            return true;
        }
        case RIGVALUE_ITEM:
        {
            CORE::CString name;
            CORE::CString typeName;
            if ( !CRigLiteralParser::ParseItem( text, name, typeName ) )
            {
                problem = "\"" + text + "\" is not an item";
                return false;
            }
            out.SetItem( name.IsNULLOrEmpty() ? -1 : m_owner->FindItem( name, typeName ) );
            return true;
        }
        case RIGVALUE_ITEMARRAY:
        {
            CORE::CString::StringVector names;
            if ( !CRigLiteralParser::ParseItemList( text, names ) )
            {
                problem = "\"" + text + "\" is not a list of items";
                return false;
            }
            out.ReserveItems( static_cast< UInt32 >( names.size() > m_initial.GetItemCount() ? names.size() : m_initial.GetItemCount() ) );
            for ( size_t i=0; i<names.size(); ++i )
                out.AddItem( m_owner->FindItem( names[ i ], CORE::CString::Empty ) );
            return true;
        }
        case RIGVALUE_ARRAY:
        {
            CORE::CString::StringVector keys;
            CORE::CString::StringVector texts;
            if ( !CRigLiteralParser::SplitStruct( text, keys, texts ) )
            {
                problem = "\"" + text + "\" is not a list";
                return false;
            }
            const TRigValueType elementType = out.GetElementType();
            out.ReserveElements( static_cast< UInt32 >( texts.size() > m_skeleton->GetBoneCount() ? texts.size() : m_skeleton->GetBoneCount() ) );
            for ( size_t i=0; i<texts.size(); ++i )
            {
                CRigValue element( elementType );
                CORE::CString reason;
                if ( !ParseLiteral( texts[ i ], elementType, kind, element, reason ) )
                {
                    // an element that is not of the form of the type is the default of the type, as the editor shows it
                    element = CRigValue( elementType );
                    m_warnings.push_back( "the list element \"" + texts[ i ] + "\" is not a " + CRigValue::GetTypeName( elementType ) + ": the default is used" );
                }
                out.AddElement( element );
            }
            return true;
        }
        case RIGVALUE_SPLINE:
            return true;
        default:
            problem = "values of this type have no literal form";
            return false;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigProgramInstance::CImpl::OutputKey( const CORE::CString& nodeId, const CORE::CString& pin )
{GUCEF_TRACE;

    return nodeId + "\x1f" + pin;
}

/*-------------------------------------------------------------------------*/

const CRigValue*
CRigProgramInstance::CImpl::FindOutput( const CORE::CString& nodeId, const CORE::CString& pin ) const
{GUCEF_TRACE;

    TValueMap::const_iterator i = m_outputs.find( OutputKey( nodeId, pin ) );
    return i != m_outputs.end() ? i->second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The value a link points at, with the part of a structured output the link names copied out by a step before the unit runs */
bool
CRigProgramInstance::CImpl::ResolveLink( const CRigProgramDefinition::SInput& input, const CRigProgramDefinition::SNode& node, TRigValueType type, const CRigValue*& value, CORE::CString& problem )
{GUCEF_TRACE;

    // the longest prefix of the pin name that is an output of the node
    CORE::CString pin = input.outputPin;
    CORE::CString rest;
    const CRigValue* source = FindOutput( input.node, pin );
    while ( GUCEF_NULL == source )
    {
        const Int32 dot = pin.HasChar( '.', false );
        if ( dot < 0 )
            break;
        const CORE::CString tail = pin.SubstrFromRange( (UInt32) dot + 1, pin.Length() );
        rest = rest.IsNULLOrEmpty() ? tail : tail + "." + rest;
        pin = pin.SubstrToIndex( (UInt32) dot );
        source = FindOutput( input.node, pin );
    }
    if ( GUCEF_NULL == source )
    {
        problem = "pin \"" + input.pin + "\" of node \"" + node.id + "\" takes \"" + input.outputPin + "\" of node \"" + input.node + "\", which has no such output";
        return false;
    }
    if ( rest.IsNULLOrEmpty() )
    {
        if ( !CRigValue::IsCompatible( type, source->GetType() ) )
        {
            problem = "pin \"" + input.pin + "\" of node \"" + node.id + "\" reads a " + CRigValue::GetTypeName( type ) + " but \"" + input.outputPin + "\" is a " + CRigValue::GetTypeName( source->GetType() );
            return false;
        }
        value = source;
        return true;
    }

    // a part of a structured output
    CPrep prep;
    prep.source = source;
    CRigValue* projected = GUCEF_NULL;
    const CORE::CString lower = rest.Lowercase();
    if ( RIGVALUE_TRANSFORM == source->GetType() && ( "rotation" == lower || "translation" == lower || "scale3d" == lower || "scale" == lower ) )
    {
        prep.kind = PREPKIND_PROJECT_AGGREGATE;
        prep.aggregate = "rotation" == lower ? AGGREGATE_ROTATION : ( "translation" == lower ? AGGREGATE_TRANSLATION : AGGREGATE_SCALE );
        projected = NewValue( AGGREGATE_ROTATION == prep.aggregate ? RIGVALUE_QUATERNION : RIGVALUE_VECTOR );
    }
    else
    if ( RIGVALUE_ITEM == source->GetType() && ( "name" == lower || "type" == lower ) )
    {
        prep.kind = "name" == lower ? PREPKIND_ITEM_NAME : PREPKIND_ITEM_TYPE;
        projected = NewValue( RIGVALUE_NAME );
    }
    else
    {
        UInt32 component = 0;
        if ( !CRigValue::FindComponent( source->GetType(), rest, component ) )
        {
            problem = "pin \"" + input.pin + "\" of node \"" + node.id + "\" names the part \"" + rest + "\" of \"" + pin + "\", which has no such part";
            return false;
        }
        prep.kind = PREPKIND_PROJECT_COMPONENT;
        prep.component = component;
        projected = NewValue( RIGVALUE_FLOAT );
    }
    if ( !CRigValue::IsCompatible( type, projected->GetType() ) )
    {
        problem = "pin \"" + input.pin + "\" of node \"" + node.id + "\" reads a " + CRigValue::GetTypeName( type ) + " but \"" + input.outputPin + "\" is a " + CRigValue::GetTypeName( projected->GetType() );
        return false;
    }
    prep.target = projected;
    m_nodes[ static_cast< size_t >( m_bindingNode ) ].preps.push_back( prep );
    value = projected;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::CImpl::ResolveSingle( const CRigProgramDefinition::SInput& input, const CRigProgramDefinition::SNode& node, TRigValueType type, TLiteralKind kind, const CRigValue*& value, CORE::CString& problem )
{GUCEF_TRACE;

    if ( input.IsLink() )
        return ResolveLink( input, node, type, value, problem );
    CRigValue* literal = NewValue( type );
    CORE::CString reason;
    if ( !ParseLiteral( input.literal, type, kind, *literal, reason ) )
    {
        problem = "pin \"" + input.pin + "\" of node \"" + node.id + "\": " + reason;
        return false;
    }
    value = literal;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::CImpl::ResolveItemSubPin( const CRigProgramDefinition::SNode& node, const CORE::CString& pin, const CRigValue*& value, CORE::CString& problem )
{GUCEF_TRACE;

    const CRigProgramDefinition::SInput* name = node.FindInput( pin + ".Name" );
    if ( GUCEF_NULL == name )
        return false;
    if ( name->IsLink() )
    {
        const CRigValue* source = FindOutput( name->node, name->outputPin );
        if ( GUCEF_NULL == source )
        {
            // the name part of an item output of another unit ("Item.Name" of an iterator): the item itself is the value
            const UInt32 length = name->outputPin.Length();
            if ( length > 5 && name->outputPin.SubstrFromRange( length - 5, length ).Lowercase() == ".name" )
            {
                const CORE::CString baseOutput = name->outputPin.SubstrFromRange( 0, length - 5 );
                const CRigValue* whole = FindOutput( name->node, baseOutput );
                if ( GUCEF_NULL != whole && RIGVALUE_ITEM == whole->GetType() )
                {
                    value = whole;
                    return true;
                }
            }
        }
        if ( GUCEF_NULL != source && RIGVALUE_NAME == source->GetType() && m_bindingNode >= 0 )
        {
            // the name of an item that is made while the program runs: the bone of that name is looked up before the unit runs
            CPrep prep;
            prep.kind = PREPKIND_ITEM_FROM_NAME;
            prep.source = source;
            prep.target = NewValue( RIGVALUE_ITEM );
            m_nodes[ static_cast< size_t >( m_bindingNode ) ].preps.push_back( prep );
            value = prep.target;
            return true;
        }
        if ( GUCEF_NULL == source || RIGVALUE_ITEM != source->GetType() )
        {
            problem = "pin \"" + pin + ".Name\" of node \"" + node.id + "\" is linked to a " + ( GUCEF_NULL == source ? CORE::CString( "pin that has no value" ) : CORE::CString( CRigValue::GetTypeName( source->GetType() ) ) ) + ", not an item; item names are literals";
            return true;
        }
        value = source;
        return true;
    }
    CRigValue* literal = NewValue( RIGVALUE_ITEM );
    CORE::CString reason;
    if ( !ParseLiteral( name->literal, RIGVALUE_ITEM, LITERALKIND_PLAIN, *literal, reason ) )
    {
        problem = "pin \"" + pin + ".Name\" of node \"" + node.id + "\": " + reason;
        return true;
    }
    value = literal;
    return true;
}

/*-------------------------------------------------------------------------*/

/** A value put together from the sub pins "pin.X", "pin.Rotation", ... of a node */
bool
CRigProgramInstance::CImpl::ResolveComposite( const CRigProgramDefinition::SNode& node, const CORE::CString& pin, TRigValueType type, TLiteralKind kind, const char* defaultText, const CRigValue*& value, CORE::CString& problem )
{GUCEF_TRACE;

    CRigValue* composed = NewValue( type );
    if ( GUCEF_NULL != defaultText )
    {
        CORE::CString reason;
        if ( !ParseLiteral( defaultText, type, kind, *composed, reason ) )
        {
            problem = "the default of pin \"" + pin + "\": " + reason;
            return false;
        }
    }
    const CORE::CString prefix = pin + ".";
    bool anyLink = false;
    CORE::CString::StringVector literalPaths;
    CORE::CString::StringVector literalTexts;
    for ( size_t i=0; i<node.inputs.size(); ++i )
    {
        const CRigProgramDefinition::SInput& input = node.inputs[ i ];
        if ( !input.pin.StartsWith( prefix ) )
            continue;
        const CORE::CString path = input.pin.SubstrFromRange( prefix.Length(), input.pin.Length() );
        const CORE::CString lower = path.Lowercase();
        const bool isAggregate = RIGVALUE_TRANSFORM == type && ( "rotation" == lower || "translation" == lower || "scale3d" == lower || "scale" == lower );
        UInt32 component = 0;
        if ( !isAggregate && !CRigValue::FindComponent( type, path, component ) )
        {
            // sub pins of sub pins that were not named as a component are left to the whole value
            continue;
        }
        if ( !input.IsLink() )
        {
            literalPaths.push_back( path );
            literalTexts.push_back( input.literal );
            continue;
        }
        const CRigValue* source = GUCEF_NULL;
        if ( !ResolveLink( input, node, isAggregate ? ( "rotation" == lower ? RIGVALUE_QUATERNION : RIGVALUE_VECTOR ) : RIGVALUE_FLOAT, source, problem ) )
            return false;
        CPrep prep;
        prep.source = source;
        prep.target = composed;
        if ( isAggregate )
        {
            prep.kind = PREPKIND_COMPOSE_AGGREGATE;
            prep.aggregate = "rotation" == lower ? AGGREGATE_ROTATION : ( "translation" == lower ? AGGREGATE_TRANSLATION : AGGREGATE_SCALE );
        }
        else
        {
            prep.kind = PREPKIND_COMPOSE_COMPONENT;
            prep.component = component;
        }
        m_nodes[ static_cast< size_t >( m_bindingNode ) ].preps.push_back( prep );
        anyLink = true;
    }

    // the literal parts are written now, the linked parts every run
    for ( size_t i=0; i<literalPaths.size(); ++i )
    {
        const CORE::CString lower = literalPaths[ i ].Lowercase();
        CORE::CString reason;
        if ( RIGVALUE_TRANSFORM == type && ( "rotation" == lower || "translation" == lower || "scale3d" == lower || "scale" == lower ) )
        {
            if ( "rotation" == lower )
            {
                TQuaternion rotation;
                CRigValue::TTransform transform = composed->GetTransform();
                if ( !CRigLiteralParser::ParseQuaternion( literalTexts[ i ], rotation ) )
                {
                    problem = "pin \"" + pin + "." + literalPaths[ i ] + "\" of node \"" + node.id + "\": not a quaternion";
                    return false;
                }
                transform.rotation = rotation;
                composed->SetTransform( transform );
            }
            else
            {
                TVector vector = "translation" == lower ? composed->GetTransform().position : composed->GetTransform().scale;
                CRigValue::TTransform transform = composed->GetTransform();
                if ( !CRigLiteralParser::ParseVector( literalTexts[ i ], vector ) )
                {
                    problem = "pin \"" + pin + "." + literalPaths[ i ] + "\" of node \"" + node.id + "\": not a vector";
                    return false;
                }
                if ( "translation" == lower )
                    transform.position = vector;
                else
                    transform.scale = vector;
                composed->SetTransform( transform );
            }
            continue;
        }
        UInt32 component = 0;
        Float64 number = 0.0;
        CRigValue::FindComponent( type, literalPaths[ i ], component );
        if ( !CRigLiteralParser::ParseNumber( literalTexts[ i ], number ) )
        {
            problem = "pin \"" + pin + "." + literalPaths[ i ] + "\" of node \"" + node.id + "\": not a number";
            return false;
        }
        composed->SetComponent( component, number );
    }

    // the whole value is converted from the program axes when nothing is linked in
    if ( !anyLink && m_isConverting && !literalPaths.empty() )
    {
        if ( RIGVALUE_VECTOR == type && LITERALKIND_LENGTH == kind )
            composed->SetVector( m_positionMatrix * composed->GetVector() );
        else
        if ( RIGVALUE_VECTOR == type && LITERALKIND_DIRECTION == kind )
            composed->SetVector( m_directionMatrix * composed->GetVector() );
        else
        if ( RIGVALUE_QUATERNION == type )
            composed->SetQuaternion( m_owner->ConvertRotationFromSource( composed->GetQuaternion() ) );
        else
        if ( RIGVALUE_TRANSFORM == type )
            composed->SetTransform( m_sourceSystem.ConvertTransform( m_targetSystem, composed->GetTransform() ) );
    }
    value = composed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::CImpl::BindVariables( CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    const CRigProgramDefinition& program = *m_program;
    for ( size_t i=0; i<program.variables.size(); ++i )
    {
        const CRigProgramDefinition::SVariable& variable = program.variables[ i ];
        TRigValueType type = RIGVALUE_NONE;
        TRigValueType elementType = RIGVALUE_NONE;
        if ( !CRigValue::FindType( variable.type, type, elementType ) )
        {
            problems.push_back( "variable \"" + variable.name + "\" has the unknown type \"" + variable.type + "\"" );
            return false;
        }
        CRigValue* value = NewValue( type );
        if ( RIGVALUE_ARRAY == type )
            value->SetArrayType( elementType );
        if ( CRigValue::IsArrayType( type ) )
            value->ReserveElements( m_skeleton->GetBoneCount() );
        CORE::CString reason;
        if ( !ParseLiteral( variable.defaultValue, type, LITERALKIND_PLAIN, *value, reason ) )
        {
            problems.push_back( "variable \"" + variable.name + "\": " + reason );
            return false;
        }
        m_variables.push_back( value );
        m_variableNames.push_back( variable.name );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Orders the nodes of an event: a node after the nodes it takes input from; nodes of other events are left where they run */
bool
CRigProgramInstance::CImpl::VisitNode( UInt32 node, UInt32 event, const TUInt32Vector& inEvent, const GUCEF::vector< UInt8 >& isOtherEvent, GUCEF::vector< UInt8 >& state, CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    if ( 2 == state[ node ] )
        return true;
    const CRigProgramDefinition::SNode& definition = m_program->nodes[ node ];
    if ( 1 == state[ node ] )
    {
        problems.push_back( "node \"" + definition.id + "\" takes input from itself through a cycle of links" );
        return false;
    }
    state[ node ] = 1;
    for ( size_t i=0; i<definition.inputs.size(); ++i )
    {
        const CRigProgramDefinition::SInput& input = definition.inputs[ i ];
        if ( !input.IsLink() )
            continue;
        TIndexMap::const_iterator found = m_nodeIndices.find( input.node );
        if ( found == m_nodeIndices.end() )
        {
            problems.push_back( "node \"" + definition.id + "\" takes input from the unknown node \"" + input.node + "\"" );
            return false;
        }
        const UInt32 producer = found->second;
        // a node that another event runs keeps its values from there
        if ( 0 != isOtherEvent[ producer ] )
            continue;
        if ( !VisitNode( producer, event, inEvent, isOtherEvent, state, problems ) )
            return false;
    }
    state[ node ] = 2;
    m_schedules[ event ].push_back( node );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::CImpl::BuildSchedules( CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    const char* const names[ RIGEVENT_COUNT ] = { CRigProgramDefinition::EventConstruction, CRigProgramDefinition::EventForward, CRigProgramDefinition::EventBackward };
    const CRigProgramDefinition& program = *m_program;
    const size_t nodeCount = program.nodes.size();

    // which events name a node
    GUCEF::vector< TUInt32Vector > eventNodes( RIGEVENT_COUNT );
    GUCEF::vector< UInt8 > namedBy( nodeCount * RIGEVENT_COUNT, 0 );
    for ( UInt32 e=0; e<RIGEVENT_COUNT; ++e )
    {
        const CORE::CString::StringVector* list = program.FindEvent( names[ e ] );
        if ( GUCEF_NULL == list )
            continue;
        for ( size_t i=0; i<list->size(); ++i )
        {
            TIndexMap::const_iterator found = m_nodeIndices.find( ( *list )[ i ] );
            if ( found == m_nodeIndices.end() )
            {
                problems.push_back( CORE::CString( "event \"" ) + names[ e ] + "\" names the unknown node \"" + ( *list )[ i ] + "\"" );
                return false;
            }
            eventNodes[ e ].push_back( found->second );
            namedBy[ found->second * RIGEVENT_COUNT + e ] = 1;
        }
    }
    for ( UInt32 e=0; e<RIGEVENT_COUNT; ++e )
    {
        GUCEF::vector< UInt8 > isOtherEvent( nodeCount, 0 );
        for ( size_t n=0; n<nodeCount; ++n )
        {
            bool other = false;
            for ( UInt32 o=0; o<RIGEVENT_COUNT; ++o )
            {
                if ( o != e && 0 != namedBy[ n * RIGEVENT_COUNT + o ] )
                    other = true;
            }
            isOtherEvent[ n ] = ( other && 0 == namedBy[ n * RIGEVENT_COUNT + e ] ) ? 1 : 0;
        }
        GUCEF::vector< UInt8 > state( nodeCount, 0 );
        for ( size_t i=0; i<eventNodes[ e ].size(); ++i )
        {
            if ( !VisitNode( eventNodes[ e ][ i ], e, eventNodes[ e ], isOtherEvent, state, problems ) )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::CImpl::BindNodes( CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    CRigUnitRegistry& registry = CAnimationGlobal::Instance()->GetRigUnitRegistry();
    bool success = true;
    for ( UInt32 e=0; e<RIGEVENT_COUNT; ++e )
    {
        for ( size_t s=0; s<m_schedules[ e ].size(); ++s )
        {
            const UInt32 index = m_schedules[ e ][ s ];
            CNodeRuntime& runtime = m_nodes[ index ];
            if ( runtime.isBound )
                continue;
            const CRigProgramDefinition::SNode& definition = m_program->nodes[ index ];
            runtime.unit = registry.Create( definition.unit );
            if ( runtime.unit.IsNULL() )
            {
                problems.push_back( "node \"" + definition.id + "\": the unit \"" + definition.unit + "\" is not supported" );
                bool known = false;
                for ( size_t u=0; u<m_unsupported.size(); ++u )
                    known = known || m_unsupported[ u ] == definition.unit;
                if ( !known )
                    m_unsupported.push_back( definition.unit );
                success = false;
                continue;
            }
            runtime.unitObject = runtime.unit.GetPointerAlways();
            m_bindingNode = static_cast< Int32 >( index );
            CORE::CString reason;
            const CRigProgramDefinition::SInput* run = definition.FindInput( RunPinName );
            if ( GUCEF_NULL != run )
            {
                if ( !ResolveSingle( *run, definition, RIGVALUE_BOOL, LITERALKIND_PLAIN, runtime.gate, reason ) )
                {
                    problems.push_back( reason );
                    success = false;
                    continue;
                }
            }
            if ( !runtime.unitObject->Bind( definition, *m_owner, reason ) )
            {
                problems.push_back( "node \"" + definition.id + "\" (" + definition.unit + "): " + reason );
                success = false;
                continue;
            }
            if ( runtime.unitObject->IsStateful() )
                m_isStateful = true;
            runtime.isBound = true;
        }
    }
    m_bindingNode = -1;
    return success;
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::CImpl::RunPrep( const CPrep& prep ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    switch ( prep.kind )
    {
        case PREPKIND_PROJECT_COMPONENT:
            prep.target->SetNumber( prep.source->GetComponent( prep.component ) );
            break;
        case PREPKIND_PROJECT_AGGREGATE:
        {
            const CRigValue::TTransform& transform = prep.source->GetTransform();
            if ( AGGREGATE_ROTATION == prep.aggregate )
                prep.target->SetQuaternion( transform.rotation );
            else
                prep.target->SetVector( AGGREGATE_TRANSLATION == prep.aggregate ? transform.position : transform.scale );
            break;
        }
        case PREPKIND_ITEM_NAME:
            prep.target->SetName( m_owner->GetItemName( prep.source->GetItem() ) );
            break;
        case PREPKIND_ITEM_FROM_NAME:
            prep.target->SetItem( FindItem( prep.source->GetName(), CORE::CString::Empty ) );
            break;
        case PREPKIND_ITEM_TYPE:
            prep.target->SetName( m_owner->GetItemType( prep.source->GetItem() ) );
            break;
        case PREPKIND_COMPOSE_COMPONENT:
            prep.target->SetComponent( prep.component, prep.source->GetNumber() );
            break;
        case PREPKIND_COMPOSE_AGGREGATE:
        {
            CRigValue::TTransform transform = prep.target->GetTransform();
            if ( AGGREGATE_ROTATION == prep.aggregate )
                transform.rotation = prep.source->GetQuaternion();
            else
            if ( AGGREGATE_TRANSLATION == prep.aggregate )
                transform.position = prep.source->GetVector();
            else
                transform.scale = prep.source->GetVector();
            prep.target->SetTransform( transform );
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::CImpl::ExecuteSchedule( UInt32 event ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    ExecuteEntries( m_schedules[ event ] );
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::CImpl::ExecuteEntries( const TUInt32Vector& entries ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t s=0; s<entries.size(); ++s )
    {
        if ( 0 != ( entries[ s ] & BlockEntryFlag ) )
            ExecuteBlock( entries[ s ] & ~BlockEntryFlag );
        else
            ExecuteNode( entries[ s ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::CImpl::ExecuteNode( UInt32 node ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CNodeRuntime& runtime = m_nodes[ node ];
    if ( GUCEF_NULL != runtime.gate && !runtime.gate->GetBool() )
        return;
    for ( size_t p=0; p<runtime.preps.size(); ++p )
        RunPrep( runtime.preps[ p ] );
    runtime.unitObject->Execute( *m_owner );
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::CImpl::ExecuteBlock( UInt32 block ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const CBlock& body = m_blocks[ block ];
    CNodeRuntime& iterator = m_nodes[ body.iterator ];
    // an iterator that did not run (its own gate is closed) has no iterations
    if ( GUCEF_NULL != iterator.gate && !iterator.gate->GetBool() )
        return;
    UInt32 count = iterator.unitObject->GetLoopCount();
    if ( count > m_maxLoopIterations )
    {
        count = m_maxLoopIterations;
        ++m_loopLimitHits;
    }
    for ( UInt32 i=0; i<count; ++i )
    {
        iterator.unitObject->SetLoopIteration( i, count );
        ExecuteEntries( body.entries );
    }
    iterator.unitObject->SetLoopIteration( 0, count );
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::CImpl::IsIteratorNode( UInt32 node ) const
{GUCEF_TRACE;

    return node < m_nodes.size() && GUCEF_NULL != m_nodes[ node ].unitObject && m_nodes[ node ].unitObject->IsLoopIterator();
}

/*-------------------------------------------------------------------------*/

/**
 *  The iterator of the loop that a node belongs to, -1 for none: the iterator that the "$loop" pin links to, else, for a
 *  node that no event lists (a value node), the loop of a node it takes input from or the iterator it takes an element,
 *  an index or a ratio from.
 */
Int32
CRigProgramInstance::CImpl::FindLoopOfNode( UInt32 node, bool isExplicit, const GUCEF::vector< Int32 >& loopOf )
{GUCEF_TRACE;

    const CRigProgramDefinition::SNode& definition = m_program->nodes[ node ];
    const CRigProgramDefinition::SInput* loop = definition.FindInput( LoopPinName );
    if ( GUCEF_NULL != loop && loop->IsLink() )
    {
        TIndexMap::const_iterator found = m_nodeIndices.find( loop->node );
        if ( found != m_nodeIndices.end() && found->second != node && IsIteratorNode( found->second ) )
            return static_cast< Int32 >( found->second );
        m_warnings.push_back( "node \"" + definition.id + "\": the loop \"" + loop->node + "\" is not an iterator, the node runs outside a loop" );
        return -1;
    }
    if ( isExplicit )
        return -1;
    for ( size_t i=0; i<definition.inputs.size(); ++i )
    {
        const CRigProgramDefinition::SInput& input = definition.inputs[ i ];
        if ( !input.IsLink() || input.pin == RunPinName )
            continue;
        TIndexMap::const_iterator found = m_nodeIndices.find( input.node );
        if ( found == m_nodeIndices.end() || found->second == node )
            continue;
        if ( IsIteratorNode( found->second ) )
        {
            // the count is the same in every iteration
            if ( input.outputPin != "Count" )
                return static_cast< Int32 >( found->second );
        }
        else
        if ( loopOf[ found->second ] >= 0 )
            return loopOf[ found->second ];
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

/** Moves the nodes of the loops of an event into blocks: a block runs at the position of its last node */
void
CRigProgramInstance::CImpl::BuildLoops( UInt32 event )
{GUCEF_TRACE;

    const char* const names[ RIGEVENT_COUNT ] = { CRigProgramDefinition::EventConstruction, CRigProgramDefinition::EventForward, CRigProgramDefinition::EventBackward };
    const size_t nodeCount = m_program->nodes.size();
    GUCEF::vector< UInt8 > isExplicit( nodeCount, 0 );
    const CORE::CString::StringVector* list = m_program->FindEvent( names[ event ] );
    if ( GUCEF_NULL != list )
    {
        for ( size_t i=0; i<list->size(); ++i )
        {
            TIndexMap::const_iterator found = m_nodeIndices.find( ( *list )[ i ] );
            if ( found != m_nodeIndices.end() )
                isExplicit[ found->second ] = 1;
        }
    }
    TUInt32Vector entries = m_schedules[ event ];
    GUCEF::vector< Int32 > loopOf( nodeCount, -1 );
    bool hasLoops = false;
    for ( size_t s=0; s<entries.size(); ++s )
    {
        loopOf[ entries[ s ] ] = FindLoopOfNode( entries[ s ], 0 != isExplicit[ entries[ s ] ], loopOf );
        hasLoops = hasLoops || loopOf[ entries[ s ] ] >= 0;
    }
    if ( !hasLoops )
        return;

    // a value node whose consumers are all in one loop is evaluated in that loop, so that it reads what the body wrote earlier
    GUCEF::vector< TUInt32Vector > consumers( nodeCount );
    for ( size_t s=0; s<entries.size(); ++s )
    {
        const CRigProgramDefinition::SNode& definition = m_program->nodes[ entries[ s ] ];
        for ( size_t i=0; i<definition.inputs.size(); ++i )
        {
            TIndexMap::const_iterator found = definition.inputs[ i ].IsLink() ? m_nodeIndices.find( definition.inputs[ i ].node ) : m_nodeIndices.end();
            if ( found != m_nodeIndices.end() && found->second != entries[ s ] )
                consumers[ found->second ].push_back( entries[ s ] );
        }
    }
    for ( size_t s=entries.size(); s>0; --s )
    {
        const UInt32 node = entries[ s - 1 ];
        if ( loopOf[ node ] >= 0 || 0 != isExplicit[ node ] || consumers[ node ].empty() )
            continue;
        Int32 loop = loopOf[ consumers[ node ][ 0 ] ];
        for ( size_t c=1; c<consumers[ node ].size() && loop >= 0; ++c )
            loop = loopOf[ consumers[ node ][ c ] ] == loop ? loop : -1;
        if ( loop >= 0 && static_cast< UInt32 >( loop ) != node )
            loopOf[ node ] = loop;
    }

    // innermost loops first: a loop inside a loop is a member of the outer block as one entry
    TUInt32Vector iterators;
    for ( size_t n=0; n<nodeCount; ++n )
    {
        if ( loopOf[ n ] >= 0 )
        {
            bool known = false;
            for ( size_t i=0; i<iterators.size(); ++i )
                known = known || static_cast< Int32 >( iterators[ i ] ) == loopOf[ n ];
            if ( !known )
                iterators.push_back( static_cast< UInt32 >( loopOf[ n ] ) );
        }
    }
    GUCEF::vector< UInt32 > depths;
    for ( size_t i=0; i<iterators.size(); ++i )
    {
        UInt32 depth = 0;
        for ( Int32 at = loopOf[ iterators[ i ] ]; at >= 0 && depth <= nodeCount; at = loopOf[ at ] )
            ++depth;
        depths.push_back( depth );
    }
    for ( size_t i=1; i<iterators.size(); ++i )
    {
        for ( size_t j=i; j>0 && depths[ j ] > depths[ j - 1 ]; --j )
        {
            const UInt32 d = depths[ j ]; depths[ j ] = depths[ j - 1 ]; depths[ j - 1 ] = d;
            const UInt32 it = iterators[ j ]; iterators[ j ] = iterators[ j - 1 ]; iterators[ j - 1 ] = it;
        }
    }

    for ( size_t l=0; l<iterators.size(); ++l )
    {
        const Int32 loop = static_cast< Int32 >( iterators[ l ] );
        CBlock block;
        block.iterator = iterators[ l ];
        TUInt32Vector rest;
        size_t last = 0;
        TUInt32Vector memberPositions;
        for ( size_t s=0; s<entries.size(); ++s )
        {
            const UInt32 node = ( 0 != ( entries[ s ] & BlockEntryFlag ) ) ? m_blocks[ entries[ s ] & ~BlockEntryFlag ].iterator : entries[ s ];
            if ( loopOf[ node ] == loop )
            {
                memberPositions.push_back( static_cast< UInt32 >( s ) );
                last = s;
            }
        }
        if ( memberPositions.empty() )
            continue;
        size_t next = 0;
        const UInt32 blockIndex = static_cast< UInt32 >( m_blocks.size() );
        for ( size_t s=0; s<entries.size(); ++s )
        {
            if ( next < memberPositions.size() && memberPositions[ next ] == s )
            {
                block.entries.push_back( entries[ s ] );
                ++next;
                if ( s == last )
                    rest.push_back( blockIndex | BlockEntryFlag );
            }
            else
                rest.push_back( entries[ s ] );
        }
        m_blocks.push_back( block );
        entries = rest;
    }
    m_schedules[ event ] = entries;
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::CImpl::RunConstruction( void )
{GUCEF_TRACE;

    if ( m_schedules[ RIGEVENT_CONSTRUCTION ].empty() )
        return;
    m_current.CopyFrom( m_initial );
    ExecuteSchedule( RIGEVENT_CONSTRUCTION );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CRigProgramInstance                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigProgramInstance::CRigProgramInstance( void )
    : m_impl( GUCEF_NEW CImpl( this ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigProgramInstance::~CRigProgramInstance()
{GUCEF_TRACE;

    GUCEF_DELETE m_impl;
    m_impl = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::Bind( const TRigProgramDefinitionPtr& program, const TSkeletonDefinitionPtr& skeleton, CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    m_impl->Release();
    m_impl->m_program = TRigProgramDefinitionPtr();
    m_impl->m_skeleton = TSkeletonDefinitionPtr();
    if ( program.IsNULL() || skeleton.IsNULL() )
    {
        problems.push_back( "a program and a skeleton are required" );
        return false;
    }
    CORE::CString reason;
    if ( !program->Validate( reason ) )
    {
        problems.push_back( "the program is not valid: " + reason );
        return false;
    }
    if ( !m_impl->m_initial.Bind( *skeleton ) || !m_impl->m_current.Bind( *skeleton ) )
    {
        problems.push_back( "the skeleton has no bones" );
        return false;
    }
    m_impl->m_program = program;
    m_impl->m_skeleton = skeleton;
    m_impl->m_isBinding = true;

    bool success = m_impl->PrepareConversion( *program, problems );
    if ( success )
        m_impl->AddProgramItems();
    success = success && m_impl->BindVariables( problems );
    if ( success )
    {
        for ( size_t n=0; n<program->nodes.size(); ++n )
            m_impl->m_nodeIndices[ program->nodes[ n ].id ] = static_cast< UInt32 >( n );
        m_impl->m_nodes.resize( program->nodes.size() );
        success = m_impl->BuildSchedules( problems ) && m_impl->BindNodes( problems );
        for ( UInt32 e=0; success && e<RIGEVENT_COUNT; ++e )
            m_impl->BuildLoops( e );
    }
    m_impl->m_isBinding = false;
    if ( !success )
    {
        // keep the problem lists, drop the half bound units
        CORE::CString::StringVector warnings = m_impl->m_warnings;
        CORE::CString::StringVector unsupported = m_impl->m_unsupported;
        m_impl->Release();
        m_impl->m_warnings = warnings;
        m_impl->m_unsupported = unsupported;
        return false;
    }
    m_impl->m_isBound = true;
    m_impl->RunConstruction();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::IsBound( void ) const
{GUCEF_TRACE;

    return m_impl->m_isBound;
}

/*-------------------------------------------------------------------------*/

const TRigProgramDefinitionPtr&
CRigProgramInstance::GetProgram( void ) const
{GUCEF_TRACE;

    return m_impl->m_program;
}

/*-------------------------------------------------------------------------*/

const CSkeletonDefinition&
CRigProgramInstance::GetSkeleton( void ) const
{GUCEF_TRACE;

    return *m_impl->m_skeleton;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CRigProgramInstance::GetWarnings( void ) const
{GUCEF_TRACE;

    return m_impl->m_warnings;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CRigProgramInstance::GetUnsupportedUnits( void ) const
{GUCEF_TRACE;

    return m_impl->m_unsupported;
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::Reset( void )
{GUCEF_TRACE;

    if ( !m_impl->m_isBound )
        return;
    m_impl->m_initial.Bind( *m_impl->m_skeleton );
    m_impl->m_current.Bind( *m_impl->m_skeleton );
    m_impl->AddProgramItems();
    const CRigProgramDefinition& program = *m_impl->m_program;
    for ( size_t v=0; v<m_impl->m_variables.size(); ++v )
    {
        CORE::CString reason;
        m_impl->ParseLiteral( program.variables[ v ].defaultValue, m_impl->m_variables[ v ]->GetType(), LITERALKIND_PLAIN, *m_impl->m_variables[ v ], reason );
    }
    for ( size_t n=0; n<m_impl->m_nodes.size(); ++n )
    {
        if ( GUCEF_NULL != m_impl->m_nodes[ n ].unitObject )
            m_impl->m_nodes[ n ].unitObject->Reset();
    }
    m_impl->RunConstruction();
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::IsStateful( void ) const
{GUCEF_TRACE;

    return m_impl->m_isStateful;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigProgramInstance::GetVariableCount( void ) const
{GUCEF_TRACE;

    return static_cast< UInt32 >( m_impl->m_variables.size() );
}

/*-------------------------------------------------------------------------*/

Int32
CRigProgramInstance::FindVariable( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_impl->m_variableNames.size(); ++i )
    {
        if ( m_impl->m_variableNames[ i ] == name )
            return static_cast< Int32 >( i );
    }

    // a name that differs only by whitespace around it names the same variable: editors keep such names as typed, the
    // text form of a pin does not keep the whitespace
    const CORE::CString trimmed = name.Trim( true ).Trim( false );
    for ( size_t i=0; i<m_impl->m_variableNames.size(); ++i )
    {
        if ( m_impl->m_variableNames[ i ].Trim( true ).Trim( false ) == trimmed )
            return static_cast< Int32 >( i );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CRigProgramInstance::FindVariableForUnit( const CORE::CString& name ) const
{GUCEF_TRACE;

    return FindVariable( name );
}

/*-------------------------------------------------------------------------*/

CRigValue&
CRigProgramInstance::GetVariableValue( UInt32 index ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return *m_impl->m_variables[ index ];
}

/*-------------------------------------------------------------------------*/

const CRigValue&
CRigProgramInstance::GetVariableValue( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return *m_impl->m_variables[ index ];
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigProgramInstance::GetVariableName( UInt32 index ) const
{GUCEF_TRACE;

    return m_impl->m_variableNames[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::SetVariableFromText( const CORE::CString& name, const CORE::CString& text, CORE::CString& problem )
{GUCEF_TRACE;

    const Int32 index = FindVariable( name );
    if ( index < 0 )
    {
        problem = "the program has no variable \"" + name + "\"";
        return false;
    }
    CRigValue& value = *m_impl->m_variables[ static_cast< size_t >( index ) ];
    CRigValue parsed;
    if ( !m_impl->ParseLiteral( text, value.GetType(), LITERALKIND_PLAIN, parsed, problem ) )
        return false;
    value = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::SetDeltaTime( Float32 deltaTime ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_impl->m_deltaTime = deltaTime;
}

/*-------------------------------------------------------------------------*/

Float32
CRigProgramInstance::GetDeltaTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_impl->m_deltaTime;
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::SetGroundProbe( const CIAnimationGroundProbe* probe ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_impl->m_groundProbe = probe;
}

/*-------------------------------------------------------------------------*/

const CIAnimationGroundProbe*
CRigProgramInstance::GetGroundProbe( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_impl->m_groundProbe;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::HasEvent( TRigEvent event ) const
{GUCEF_TRACE;

    return (UInt32) event < (UInt32) RIGEVENT_COUNT && !m_impl->m_schedules[ event ].empty();
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::SetMaxLoopIterations( UInt32 maxIterations ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_impl->m_maxLoopIterations = maxIterations;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigProgramInstance::GetMaxLoopIterations( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_impl->m_maxLoopIterations;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigProgramInstance::GetLoopLimitHitCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_impl->m_loopLimitHits;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::Run( TRigEvent event, const CPose& input, bool resetToInitial, CPose& output ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !m_impl->m_isBound || (UInt32) event >= (UInt32) RIGEVENT_COUNT || m_impl->m_schedules[ event ].empty() )
        return false;
    if ( output.GetBoneCount() != m_impl->m_current.GetBoneCount() )
        return false;
    if ( resetToInitial )
        m_impl->m_current.CopyFrom( m_impl->m_initial );
    else
    if ( !m_impl->m_current.SetFromLocalPose( input ) )
        return false;
    m_impl->ExecuteSchedule( event );
    return m_impl->m_current.ExportLocalPose( output );
}

/*-------------------------------------------------------------------------*/

CRigHierarchy&
CRigProgramInstance::GetHierarchy( bool initial ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return initial ? m_impl->m_initial : m_impl->m_current;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::HasInput( const CRigProgramDefinition::SNode& node, const CORE::CString& pin )
{GUCEF_TRACE;

    const CORE::CString prefix = pin + ".";
    for ( size_t i=0; i<node.inputs.size(); ++i )
    {
        if ( node.inputs[ i ].pin == pin || node.inputs[ i ].pin.StartsWith( prefix ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigProgramInstance::GetLiteral( const CRigProgramDefinition::SNode& node, const char* pin, const char* fallback )
{GUCEF_TRACE;

    const CRigProgramDefinition::SInput* input = node.FindInput( pin );
    if ( GUCEF_NULL == input || input->IsLink() )
        return fallback;
    return input->literal;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::ResolveInput( const CRigProgramDefinition::SNode& node ,
                                   const char* pin                          ,
                                   TRigValueType type                       ,
                                   TLiteralKind kind                        ,
                                   const char* defaultText                  ,
                                   const CRigValue*& value                  ,
                                   CORE::CString& problem                   )
{GUCEF_TRACE;

    value = GUCEF_NULL;
    if ( m_impl->m_bindingNode < 0 )
    {
        problem = "inputs are resolved while a unit is being bound";
        return false;
    }
    const CRigProgramDefinition::SInput* input = node.FindInput( pin );
    if ( GUCEF_NULL != input )
        return m_impl->ResolveSingle( *input, node, type, kind, value, problem );

    if ( RIGVALUE_ITEM == type )
    {
        CORE::CString reason;
        if ( m_impl->ResolveItemSubPin( node, pin, value, reason ) )
        {
            if ( GUCEF_NULL == value )
            {
                problem = reason;
                return false;
            }
            return true;
        }
    }
    if ( ( RIGVALUE_VECTOR == type || RIGVALUE_QUATERNION == type || RIGVALUE_TRANSFORM == type ) && HasInput( node, pin ) )
        return m_impl->ResolveComposite( node, pin, type, kind, defaultText, value, problem );

    if ( GUCEF_NULL == defaultText )
    {
        problem = CORE::CString( "the pin \"" ) + pin + "\" is required";
        return false;
    }
    CRigValue* literal = m_impl->NewValue( type );
    CORE::CString reason;
    if ( !m_impl->ParseLiteral( defaultText, type, kind, *literal, reason ) )
    {
        problem = CORE::CString( "the default of pin \"" ) + pin + "\": " + reason;
        return false;
    }
    value = literal;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::FindInputType( const CRigProgramDefinition::SNode& node, const char* pin, TRigValueType& type )
{GUCEF_TRACE;

    const CRigProgramDefinition::SInput* input = node.FindInput( pin );
    if ( GUCEF_NULL == input )
        return false;
    if ( input->IsLink() )
    {
        const CRigValue* source = m_impl->FindOutput( input->node, input->outputPin );
        if ( GUCEF_NULL == source )
            return false;
        type = source->GetType();
        return true;
    }
    return CRigLiteralParser::GuessType( input->literal, type );
}

/*-------------------------------------------------------------------------*/

CRigValue*
CRigProgramInstance::ResolveOutput( const CRigProgramDefinition::SNode& node, const char* pin, TRigValueType type )
{GUCEF_TRACE;

    const CORE::CString key = CImpl::OutputKey( node.id, pin );
    CImpl::TValueMap::iterator i = m_impl->m_outputs.find( key );
    if ( i != m_impl->m_outputs.end() )
    {
        i->second->SetType( type );
        return i->second;
    }
    CRigValue* value = m_impl->NewValue( type );
    m_impl->m_outputs[ key ] = value;
    return value;
}

/*-------------------------------------------------------------------------*/

Float64*
CRigProgramInstance::AcquireControlValue( const CORE::CString& name )
{GUCEF_TRACE;

    return &m_impl->m_controlValues[ name ];
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::SetControlValue( const CORE::CString& name, Float64 value )
{GUCEF_TRACE;

    m_impl->m_controlValues[ name ] = value;
}

/*-------------------------------------------------------------------------*/

CRigValue*
CRigProgramInstance::AcquireMetadata( Int32 item, const CORE::CString& name )
{GUCEF_TRACE;

    return &m_impl->m_metadata[ CORE::Int32ToString( item ) + ":" + name ];
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::AddBindWarning( const CORE::CString& text )
{GUCEF_TRACE;

    for ( size_t w=0; w<m_impl->m_warnings.size(); ++w )
    {
        if ( m_impl->m_warnings[ w ] == text )
            return;
    }
    m_impl->m_warnings.push_back( text );
}

/*-------------------------------------------------------------------------*/

const CRigValue*
CRigProgramInstance::FindInputSource( const CRigProgramDefinition::SNode& node, const char* pin ) const
{GUCEF_TRACE;

    const CRigProgramDefinition::SInput* input = node.FindInput( pin );
    if ( GUCEF_NULL == input || !input->IsLink() )
        return GUCEF_NULL;
    return m_impl->FindOutput( input->node, input->outputPin );
}

/*-------------------------------------------------------------------------*/

CRigValue*
CRigProgramInstance::ResolveArrayInput( const CRigProgramDefinition::SNode& node, const char* pin, TRigValueType elementType, CORE::CString& problem )
{GUCEF_TRACE;

    const CRigValue* source = FindInputSource( node, pin );
    if ( GUCEF_NULL != source )
    {
        if ( !CRigValue::IsArrayType( source->GetType() ) || ( RIGVALUE_NONE != elementType && source->GetElementType() != elementType ) )
        {
            problem = CORE::CString( "the pin \"" ) + pin + "\" is not linked to an array of the wanted type";
            return GUCEF_NULL;
        }
        // the arrays of a program are changed in place by the units that take them as input, as the arrays of the editor are
        return const_cast< CRigValue* >( source );
    }
    CRigValue* own = m_impl->NewValue( RIGVALUE_ITEM == elementType ? RIGVALUE_ITEMARRAY : RIGVALUE_ARRAY );
    if ( RIGVALUE_ARRAY == own->GetType() )
        own->SetArrayType( elementType );
    own->ReserveElements( m_impl->m_skeleton->GetBoneCount() );
    const CRigProgramDefinition::SInput* input = node.FindInput( pin );
    if ( GUCEF_NULL != input && !m_impl->ParseLiteral( input->literal, own->GetType(), LITERALKIND_PLAIN, *own, problem ) )
        return GUCEF_NULL;
    return own;
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::AliasOutput( const CRigProgramDefinition::SNode& node, const char* pin, CRigValue* target )
{GUCEF_TRACE;

    m_impl->m_outputs[ CImpl::OutputKey( node.id, pin ) ] = target;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigProgramInstance::GetItemName( Int32 item ) const
{GUCEF_TRACE;

    if ( item < 0 || GUCEF_NULL == m_impl->m_skeleton.GetPointerAlways() )
        return CORE::CString::Empty;
    const UInt32 boneCount = m_impl->m_skeleton->GetBoneCount();
    if ( static_cast< UInt32 >( item ) < boneCount )
        return m_impl->m_skeleton->GetBone( static_cast< UInt32 >( item ) ).name;
    const UInt32 index = static_cast< UInt32 >( item ) - boneCount;
    return index < m_impl->m_items.size() ? m_impl->m_items[ index ]->name : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigProgramInstance::GetItemType( Int32 item ) const
{GUCEF_TRACE;

    if ( item < 0 || GUCEF_NULL == m_impl->m_skeleton.GetPointerAlways() )
        return CORE::CString::Empty;
    const UInt32 boneCount = m_impl->m_skeleton->GetBoneCount();
    if ( static_cast< UInt32 >( item ) < boneCount )
        return "Bone";
    const UInt32 index = static_cast< UInt32 >( item ) - boneCount;
    return index < m_impl->m_items.size() ? m_impl->m_items[ index ]->type : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigProgramInstance::GetItemCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_impl->m_initial.GetItemCount();
}

/*-------------------------------------------------------------------------*/

const CRigProgramDefinition::SHierarchyItem*
CRigProgramInstance::GetItemDefinition( Int32 item ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( item < 0 || GUCEF_NULL == m_impl->m_skeleton.GetPointerAlways() )
        return GUCEF_NULL;
    const UInt32 boneCount = m_impl->m_skeleton->GetBoneCount();
    if ( static_cast< UInt32 >( item ) < boneCount || static_cast< UInt32 >( item ) - boneCount >= m_impl->m_items.size() )
        return GUCEF_NULL;
    return m_impl->m_items[ static_cast< UInt32 >( item ) - boneCount ];
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::IsItemVisible( Int32 item ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 boneCount = GUCEF_NULL != m_impl->m_skeleton.GetPointerAlways() ? m_impl->m_skeleton->GetBoneCount() : 0;
    if ( item < static_cast< Int32 >( boneCount ) || static_cast< UInt32 >( item ) - boneCount >= m_impl->m_itemVisible.size() )
        return false;
    return 0 != m_impl->m_itemVisible[ static_cast< UInt32 >( item ) - boneCount ];
}

/*-------------------------------------------------------------------------*/

void
CRigProgramInstance::SetItemVisible( Int32 item, bool isVisible ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 boneCount = GUCEF_NULL != m_impl->m_skeleton.GetPointerAlways() ? m_impl->m_skeleton->GetBoneCount() : 0;
    if ( item >= static_cast< Int32 >( boneCount ) && static_cast< UInt32 >( item ) - boneCount < m_impl->m_itemVisible.size() )
        m_impl->m_itemVisible[ static_cast< UInt32 >( item ) - boneCount ] = isVisible ? 1 : 0;
}

/*-------------------------------------------------------------------------*/

Int32
CRigProgramInstance::FindItem( const CORE::CString& name, const CORE::CString& type )
{GUCEF_TRACE;

    // no name ("" or the "None" of the editor) is no item, and no reason for a warning
    if ( GUCEF_NULL == m_impl->m_skeleton.GetPointerAlways() || name.IsNULLOrEmpty() || "None" == name )
        return -1;
    const Int32 item = m_impl->FindItem( name, type );
    if ( item < 0 && m_impl->m_isBinding )
    {
        bool known = false;
        const CORE::CString warning = "the hierarchy has no item \"" + name + "\"" + ( type.IsNULLOrEmpty() ? CORE::CString::Empty : " of the type " + type );
        for ( size_t w=0; w<m_impl->m_warnings.size() && !known; ++w )
            known = m_impl->m_warnings[ w ] == warning;
        if ( !known )
            m_impl->m_warnings.push_back( warning );
    }
    return item;
}

/*-------------------------------------------------------------------------*/

Int32
CRigProgramInstance::FindBone( const CORE::CString& name )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_impl->m_skeleton.GetPointerAlways() )
        return -1;
    const Int32 bone = m_impl->m_skeleton->FindBone( name );
    if ( bone < 0 && m_impl->m_isBinding )
    {
        bool known = false;
        const CORE::CString warning = "the skeleton has no bone \"" + name + "\"";
        for ( size_t w=0; w<m_impl->m_warnings.size() && !known; ++w )
            known = m_impl->m_warnings[ w ] == warning;
        if ( !known )
            m_impl->m_warnings.push_back( warning );
    }
    return bone;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramInstance::IsConvertingFromSource( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_impl->m_isConverting;
}

/*-------------------------------------------------------------------------*/

Float32
CRigProgramInstance::ConvertLengthFromSource( Float32 length ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return length * m_impl->m_lengthScale;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CRigProgramInstance::ConvertPositionFromSource( const MATH::TFloat32Vector3D& position ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_impl->m_positionMatrix * position;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CRigProgramInstance::ConvertDirectionFromSource( const MATH::TFloat32Vector3D& direction ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_impl->m_directionMatrix * direction;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CRigProgramInstance::ConvertRotationFromSource( const MATH::TFloat32Quaternion& rotation ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_impl->m_isConverting ? m_impl->m_sourceSystem.ConvertRotation( m_impl->m_targetSystem, rotation ) : rotation;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CRigProgramInstance::ConvertRotationToSource( const MATH::TFloat32Quaternion& rotation ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_impl->m_isConverting ? m_impl->m_targetSystem.ConvertRotation( m_impl->m_sourceSystem, rotation ) : rotation;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
