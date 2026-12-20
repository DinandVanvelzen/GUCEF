/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#include "gucefBEHAVETREE_CBehaveBuiltInTasks.h"
#define GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#include "gucefBEHAVETREE_CBehaveEnumNames.h"
#define GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDVALUE_H
#include "gucefBEHAVETREE_CBlackboardValue.h"
#define GUCEF_BEHAVETREE_CBLACKBOARDVALUE_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARDVALUE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefBEHAVETREE_CBehaveTreeImport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBehaveTreeImport::CBehaveTreeImport( void )
    : m_tree()
    , m_blackboard()
    , m_viewData()
    , m_types()
    , m_places()
    , m_comments()
    , m_externalClassCounts()
    , m_externalClassRoles()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaveTreeImport::CBehaveTreeImport( const CString& name )
    : m_tree( name )
    , m_blackboard( name )
    , m_viewData()
    , m_types()
    , m_places()
    , m_comments()
    , m_externalClassCounts()
    , m_externalClassRoles()
    , m_notes()
{GUCEF_TRACE;

    m_viewData.SetTreeName( name );
    m_types.SetName( name );
}

/*-------------------------------------------------------------------------*/

CBehaviorTreeDefinition&
CBehaveTreeImport::GetTree( void )
{GUCEF_TRACE;

    return m_tree;
}

/*-------------------------------------------------------------------------*/

const CBehaviorTreeDefinition&
CBehaveTreeImport::GetTree( void ) const
{GUCEF_TRACE;

    return m_tree;
}

/*-------------------------------------------------------------------------*/

CBlackboardDefinition&
CBehaveTreeImport::GetBlackboard( void )
{GUCEF_TRACE;

    return m_blackboard;
}

/*-------------------------------------------------------------------------*/

const CBlackboardDefinition&
CBehaveTreeImport::GetBlackboard( void ) const
{GUCEF_TRACE;

    return m_blackboard;
}

/*-------------------------------------------------------------------------*/

CBehaveViewData&
CBehaveTreeImport::GetViewData( void )
{GUCEF_TRACE;

    return m_viewData;
}

/*-------------------------------------------------------------------------*/

const CBehaveViewData&
CBehaveTreeImport::GetViewData( void ) const
{GUCEF_TRACE;

    return m_viewData;
}

/*-------------------------------------------------------------------------*/

CBehaveTypeCatalogue&
CBehaveTreeImport::GetTypes( void )
{GUCEF_TRACE;

    return m_types;
}

/*-------------------------------------------------------------------------*/

const CBehaveTypeCatalogue&
CBehaveTreeImport::GetTypes( void ) const
{GUCEF_TRACE;

    return m_types;
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveTreeImport::MakeExternal( const CString& className, const CString& name, const CORE::CDataNode& parameters, const bool isComposite )
{GUCEF_TRACE;

    TBehaviorTreeNodeDefinitionNoLockPtr node = CBehaviorTreeNodeDefinition::Make( isComposite ? BTNODETYPE_EXTERNAL_COMPOSITE : BTNODETYPE_EXTERNAL, name );
    node->SetClassName( className );
    node->SetParameters( parameters );
    ++m_externalClassCounts[ className ];
    m_externalClassRoles[ className ] = isComposite ? "composite" : "task";
    return node;
}

/*-------------------------------------------------------------------------*/

CBehaviorTreeDecoratorDefinition
CBehaveTreeImport::MakeExternalDecorator( const CString& className, const CString& name, const CORE::CDataNode& parameters )
{GUCEF_TRACE;

    CBehaviorTreeDecoratorDefinition decorator( BTDECORATORTYPE_EXTERNAL );
    decorator.SetClassName( className );
    decorator.SetName( name );
    decorator.SetParameters( parameters );
    ++m_externalClassCounts[ className ];
    m_externalClassRoles.insert( std::make_pair( className, CString( "decorator" ) ) );
    return decorator;
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveTreeImport::MakeExternal( const CBehaveSourceNode& source, const bool isComposite )
{GUCEF_TRACE;

    CORE::CDataNode parameters( "parameters" );
    source.WriteParameters( parameters );
    TBehaviorTreeNodeDefinitionNoLockPtr node = MakeExternal( source.GetClassName(), source.GetName(), parameters, isComposite );
    if ( source.HasPlace() )
        SetPlace( node, source.GetX(), source.GetY() );
    AddComment( node, source.GetComment() );
    return node;
}

/*-------------------------------------------------------------------------*/

CBehaviorTreeDecoratorDefinition
CBehaveTreeImport::MakeExternalDecorator( const CBehaveSourceNode& source )
{GUCEF_TRACE;

    CORE::CDataNode parameters( "parameters" );
    source.WriteParameters( parameters );
    return MakeExternalDecorator( source.GetClassName(), source.GetName(), parameters );
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveTreeImport::MakeNode( const TBehaviorTreeNodeType nodeType, const CBehaveSourceNode& source )
{GUCEF_TRACE;

    TBehaviorTreeNodeDefinitionNoLockPtr node = CBehaviorTreeNodeDefinition::Make( nodeType, source.GetName() );
    if ( source.HasPlace() )
        SetPlace( node, source.GetX(), source.GetY() );
    AddComment( node, source.GetComment() );
    return node;
}

/*-------------------------------------------------------------------------*/

void
CBehaveTreeImport::SetNumber( const TBehaviorTreeNodeDefinitionNoLockPtr& node, const CString& parameter, const CBehaveSourceNode& source, const CString& field, const Float32 defaultValue )
{GUCEF_TRACE;

    TBehaviorTreeNodeDefinitionNoLockPtr target( node );
    target->SetParameter( parameter, source.GetNumber( field, defaultValue ) );
    const CString keyName = source.GetKeyName( field );
    if ( !keyName.IsNULLOrEmpty() )
        target->SetParameter( parameter + "Key", keyName );
}

/*-------------------------------------------------------------------------*/

void
CBehaveTreeImport::SetNumber( CBehaviorTreeDecoratorDefinition& decorator, const CString& parameter, const CBehaveSourceNode& source, const CString& field, const Float32 defaultValue )
{GUCEF_TRACE;

    decorator.SetParameter( parameter, source.GetNumber( field, defaultValue ) );
    const CString keyName = source.GetKeyName( field );
    if ( !keyName.IsNULLOrEmpty() )
        decorator.SetParameter( parameter + "Key", keyName );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTreeImport::MakeComparison( const CString& keyName, const TBlackboardOperation operation, const CBehaveSourceNode& source, const CString& field, CBehaviorTreeDecoratorDefinition& decorator ) const
{GUCEF_TRACE;

    if ( keyName.IsNULLOrEmpty() )
        return false;
    const CString otherKey = source.GetKeyName( field );
    if ( !otherKey.IsNULLOrEmpty() )
    {
        decorator.SetDecoratorType( BTDECORATORTYPE_EXTERNAL );
        decorator.SetClassName( CBehaveBuiltInTasks::CompareKeysClass );
        decorator.SetParameter( "key", keyName );
        decorator.SetParameter( "otherKey", otherKey );
        decorator.SetParameter( "operation", CBehaveEnumNames::ToString( operation ) );
        return true;
    }

    const CBehaveSourceField* value = source.FindField( field );
    const bool hasValue = GUCEF_NULL != value && value->HasValue();
    const CBlackboardKeyDefinition* key = m_blackboard.FindKey( keyName );
    TBlackboardKeyType keyType = BLACKBOARDKEYTYPE_OBJECT;
    if ( GUCEF_NULL != key )
        keyType = key->GetKeyType();
    else if ( hasValue )
        keyType = value->GetValue().IsBoolean() ? BLACKBOARDKEYTYPE_BOOL : ( value->GetValue().IsFloat() ? BLACKBOARDKEYTYPE_FLOAT : ( value->GetValue().IsInteger() ? BLACKBOARDKEYTYPE_INT : BLACKBOARDKEYTYPE_STRING ) );

    CBlackboardCondition condition( keyName, operation );
    const bool isEquality = BLACKBOARDOPERATION_EQUAL == operation || BLACKBOARDOPERATION_NOT_EQUAL == operation;
    switch ( keyType )
    {
        case BLACKBOARDKEYTYPE_BOOL: condition.SetIntValue( source.GetFlag( field, false ) ? 1 : 0 ); break;
        case BLACKBOARDKEYTYPE_INT:
        case BLACKBOARDKEYTYPE_ENUM: condition.SetIntValue( source.GetInteger( field, 0 ) ); break;
        case BLACKBOARDKEYTYPE_FLOAT: condition.SetFloatValue( source.GetNumber( field, 0.0f ) ); break;
        case BLACKBOARDKEYTYPE_STRING:
        case BLACKBOARDKEYTYPE_NAME:
        case BLACKBOARDKEYTYPE_CLASS:
        {
            if ( !isEquality )
                return false;
            condition.SetStringValue( source.GetText( field ) );
            break;
        }
        default:
        {
            // nothing but the absence of a value can be compared
            if ( !isEquality || hasValue || ( GUCEF_NULL != value && value->HasData() ) )
                return false;
            condition.SetOperation( BLACKBOARDOPERATION_EQUAL == operation ? BLACKBOARDOPERATION_NOT_SET : BLACKBOARDOPERATION_SET );
            break;
        }
    }
    decorator.SetDecoratorType( BTDECORATORTYPE_BLACKBOARD );
    decorator.SetCondition( condition );
    return true;
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveTreeImport::MakeSetValue( const CString& keyName, const CBehaveSourceNode& source, const CString& field )
{GUCEF_TRACE;

    const CBlackboardKeyDefinition* key = m_blackboard.FindKey( keyName );
    if ( GUCEF_NULL == key )
        return TBehaviorTreeNodeDefinitionNoLockPtr();

    const CString otherKey = source.GetKeyName( field );
    if ( !otherKey.IsNULLOrEmpty() )
    {
        const CBlackboardKeyDefinition* other = m_blackboard.FindKey( otherKey );
        if ( GUCEF_NULL == other || other->GetKeyType() != key->GetKeyType() )
            return TBehaviorTreeNodeDefinitionNoLockPtr();
        TBehaviorTreeNodeDefinitionNoLockPtr node = MakeNode( BTNODETYPE_EXTERNAL, source );
        node->SetClassName( CBehaveBuiltInTasks::CopyValueClass );
        node->SetParameter( "key", keyName );
        node->SetParameter( "from", otherKey );
        return node;
    }

    const CBehaveSourceField* value = source.FindField( field );
    if ( GUCEF_NULL != value && value->HasData() )
        return TBehaviorTreeNodeDefinitionNoLockPtr();
    const bool hasValue = GUCEF_NULL != value && value->HasValue();
    CString text = hasValue ? value->GetValue().AsString() : CString::Empty;
    if ( BLACKBOARDKEYTYPE_BOOL == key->GetKeyType() )
        text = CORE::BoolToString( source.GetFlag( field, false ) );
    CBlackboardValue test( key->GetKeyType() );
    const bool isValue = hasValue && test.SetFromText( text );
    if ( !isValue && hasValue && !text.IsNULLOrEmpty() )
        return TBehaviorTreeNodeDefinitionNoLockPtr();
    TBehaviorTreeNodeDefinitionNoLockPtr node = MakeNode( BTNODETYPE_EXTERNAL, source );
    node->SetClassName( isValue ? CBehaveBuiltInTasks::SetValueClass : CBehaveBuiltInTasks::ClearValueClass );
    node->SetParameter( "key", keyName );
    if ( isValue )
        node->SetParameter( "value", text );
    return node;
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveTreeImport::MakeTestTask( const CBehaveSourceNode& source, const TDecoratorVector& tests, const bool requiresAll, const bool isInverted )
{GUCEF_TRACE;

    TBehaviorTreeNodeDefinitionNoLockPtr node = MakeNode( BTNODETYPE_EXTERNAL, source );
    node->SetClassName( CBehaveBuiltInTasks::FinishClass );
    node->SetParameter( "result", "succeeded" );
    return Guard( node, tests, requiresAll, isInverted );
}

/*-------------------------------------------------------------------------*/

void
CBehaveTreeImport::CountExternal( const CString& className )
{GUCEF_TRACE;

    ++m_externalClassCounts[ className ];
}

/*-------------------------------------------------------------------------*/

void
CBehaveTreeImport::SetPlace( const TBehaviorTreeNodeDefinitionNoLockPtr& node, const Float32 x, const Float32 y )
{GUCEF_TRACE;

    if ( node.IsNULL() )
        return;
    CBehaveViewNode& place = m_places[ node.GetPointer() ];
    place.SetX( x );
    place.SetY( y );
}

/*-------------------------------------------------------------------------*/

void
CBehaveTreeImport::AddComment( const TBehaviorTreeNodeDefinitionNoLockPtr& node, const CString& text )
{GUCEF_TRACE;

    if ( node.IsNULL() || text.IsNULLOrEmpty() )
        return;
    CString& comment = m_comments[ node.GetPointer() ];
    if ( !comment.IsNULLOrEmpty() )
        comment += "\n";
    comment += text;
}

/*-------------------------------------------------------------------------*/

void
CBehaveTreeImport::AddKey( const CBlackboardKeyDefinition& key )
{GUCEF_TRACE;

    if ( key.GetName().IsNULLOrEmpty() )
        return;
    const CBlackboardKeyDefinition* existing = m_blackboard.FindKey( key.GetName() );
    if ( GUCEF_NULL == existing )
        m_blackboard.AddKey( key );
    else if ( existing->GetKeyType() != key.GetKeyType() )
        AddNote( "The blackboard key " + key.GetName() + " has the types " + CBehaveEnumNames::ToString( existing->GetKeyType() ) + " and " + CBehaveEnumNames::ToString( key.GetKeyType() ) + ": the first is kept" );
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveTreeImport::Guard( const TBehaviorTreeNodeDefinitionNoLockPtr& node, const TDecoratorVector& tests, const bool requiresAll, const bool isInverted )
{GUCEF_TRACE;

    if ( node.IsNULL() || tests.empty() )
        return node;

    TBehaviorTreeNodeDefinitionNoLockPtr result( node );
    if ( 1 == tests.size() || ( requiresAll && !isInverted ) )
    {
        for ( size_t i=tests.size(); i>0; --i )
        {
            CBehaviorTreeDecoratorDefinition test( tests[ i-1 ] );
            if ( isInverted )
                test.SetConditionInverted( !test.IsConditionInverted() );
            result = CBehaviorTreeNodeDefinition::Decorate( result, test );
        }
        return result;
    }

    if ( !node->GetDecorators().empty() )
    {
        result = CBehaviorTreeNodeDefinition::Make( BTNODETYPE_SEQUENCE, node->GetName() );
        result->AddChild( node );
    }
    if ( isInverted )
        result->AddDecoratorOp( CBehaviorTreeDecoratorOp( BTDECORATORLOGIC_NOT, 1 ) );
    result->AddDecoratorOp( CBehaviorTreeDecoratorOp( requiresAll ? BTDECORATORLOGIC_AND : BTDECORATORLOGIC_OR, (UInt32) tests.size() ) );
    for ( size_t i=0; i<tests.size(); ++i )
    {
        result->AddDecoratorOp( CBehaviorTreeDecoratorOp( BTDECORATORLOGIC_TEST, (UInt32) i ) );
        result->AddDecorator( tests[ i ] );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

TBehaviorTreeNodeDefinitionNoLockPtr
CBehaveTreeImport::MakeFinish( const CString& name, const bool isSuccess )
{GUCEF_TRACE;

    TBehaviorTreeNodeDefinitionNoLockPtr node = CBehaviorTreeNodeDefinition::Make( BTNODETYPE_EXTERNAL, name );
    node->SetClassName( CBehaveBuiltInTasks::FinishClass );
    node->SetParameter( "result", isSuccess ? "succeeded" : "failed" );
    return node;
}

/*-------------------------------------------------------------------------*/

void
CBehaveTreeImport::AddNote( const CString& note )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_notes.size(); ++i )
        if ( m_notes[ i ] == note )
            return;
    m_notes.push_back( note );
}

/*-------------------------------------------------------------------------*/

const CString::StringVector&
CBehaveTreeImport::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/

const CBehaveTreeImport::TClassCountMap&
CBehaveTreeImport::GetExternalClassCounts( void ) const
{GUCEF_TRACE;

    return m_externalClassCounts;
}

/*-------------------------------------------------------------------------*/

const CBehaveTreeImport::TClassRoleMap&
CBehaveTreeImport::GetExternalClassRoles( void ) const
{GUCEF_TRACE;

    return m_externalClassRoles;
}

/*-------------------------------------------------------------------------*/

UInt32
CBehaveTreeImport::CountNodes( const TBehaviorTreeNodeDefinitionNoLockPtr& node )
{GUCEF_TRACE;

    if ( node.IsNULL() )
        return 0;
    UInt32 count = 1;
    for ( size_t i=0; i<node->GetChildren().size(); ++i )
        count += CountNodes( node->GetChildren()[ i ] );
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CBehaveTreeImport::GetNodeCount( void ) const
{GUCEF_TRACE;

    return CountNodes( m_tree.GetRoot() );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTreeImport::Finish( CString& problem )
{GUCEF_TRACE;

    m_viewData.AddFromTree( m_tree.GetRoot(), m_places, m_comments );
    m_places.clear();
    m_comments.clear();
    if ( !m_blackboard.GetKeys().empty() )
    {
        if ( m_blackboard.GetName().IsNULLOrEmpty() )
            m_blackboard.SetName( m_tree.GetName() );
        if ( !m_blackboard.Validate( problem ) )
            return false;
        m_tree.SetBlackboardName( m_blackboard.GetName() );
    }
    return m_tree.Validate( problem );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
