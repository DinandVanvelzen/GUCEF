/*
 *  gucefBEHAVETREE_TestApp: tests of the gucefBEHAVETREE module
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MATH_H
#include "gucefMATH.h"
#define GUCEF_MATH_H
#endif /* GUCEF_MATH_H ? */

#ifndef GUCEFBEHAVETREE_H
#include "gucefBEHAVETREE.h"
#define GUCEFBEHAVETREE_H
#endif /* GUCEFBEHAVETREE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */


#include "TestBehaveBlackboard.h"
#include "TestBehaveSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF
{

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A definition that uses every key type */
static BEHAVETREE::CBlackboardDefinition
BuildDefinition( void )
{GUCEF_TRACE;

    BEHAVETREE::CBlackboardDefinition definition( "wolf" );
    definition.SetParentName( "creature" );

    BEHAVETREE::CBlackboardKeyDefinition target( "Target", BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT );
    target.SetBaseClass( "Pawn" );
    definition.AddKey( target );
    definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Home", BEHAVETREE::BLACKBOARDKEYTYPE_VECTOR ) );
    BEHAVETREE::CBlackboardKeyDefinition state( "State", BEHAVETREE::BLACKBOARDKEYTYPE_ENUM );
    state.SetEnumName( "E_State" );
    definition.AddKey( state );
    definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Count", BEHAVETREE::BLACKBOARDKEYTYPE_INT ) );
    definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Speed", BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT ) );
    BEHAVETREE::CBlackboardKeyDefinition alert( "Alert", BEHAVETREE::BLACKBOARDKEYTYPE_BOOL );
    alert.SetInstanceSynced( true );
    definition.AddKey( alert );
    definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Label", BEHAVETREE::BLACKBOARDKEYTYPE_STRING ) );
    definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Tag", BEHAVETREE::BLACKBOARDKEYTYPE_NAME ) );
    BEHAVETREE::CBlackboardKeyDefinition classKey( "ClassKey", BEHAVETREE::BLACKBOARDKEYTYPE_CLASS );
    classKey.SetBaseClass( "Item" );
    definition.AddKey( classKey );
    definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Facing", BEHAVETREE::BLACKBOARDKEYTYPE_ROTATOR ) );
    return definition;
}

/*-------------------------------------------------------------------------*/

/** Writes the definition to a file with the codec of the extension and reads it back into another definition */
static bool
RoundTripThroughFile( const BEHAVETREE::CBlackboardDefinition& definition, const CORE::CString& path, BEHAVETREE::CBlackboardDefinition& result )
{GUCEF_TRACE;

    CORE::DeleteFile( path );
    if ( !definition.SaveToFile( path ) || !CORE::FileExists( path ) )
        return false;
    const bool isLoaded = result.LoadFromFile( path );
    CORE::DeleteFile( path );
    return isLoaded;
}

/*-------------------------------------------------------------------------*/

/** Records the key change events of a blackboard as "<key>:<is set>" entries */
class CKeyChangeRecorder : public CORE::CObserver
{
    public:

    CORE::CString::StringVector events;

    CKeyChangeRecorder( void ) : CORE::CObserver(), events() {}

    virtual ~CKeyChangeRecorder() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUCEF_NULL == eventData || BEHAVETREE::CBlackboard::KeyChangedEvent != eventId )
            return;
        const BEHAVETREE::CBlackboardKeyChangedEventData* data = static_cast< const BEHAVETREE::CBlackboardKeyChangedEventData* >( eventData );
        events.push_back( data->GetKeyName() + ( data->IsSet() ? ":1" : ":0" ) );
    }

    /** The events since the last call as one text, entries separated by a space, and forgets them */
    CORE::CString Take( void )
    {
        CORE::CString text;
        for ( size_t i=0; i<events.size(); ++i )
        {
            if ( i > 0 )
                text += ' ';
            text += events[ i ];
        }
        events.clear();
        return text;
    }
};

/*-------------------------------------------------------------------------*/

void
PerformBehaveBlackboardTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefBEHAVETREE.Blackboard" );

    GUCEF_TESTFW_TESTCASE( "Blackboard: a key starts with its initial value" )
    try
    {
        BEHAVETREE::CBlackboardDefinition definition( "initial" );
        const BEHAVETREE::TBlackboardKeyType types[] = { BEHAVETREE::BLACKBOARDKEYTYPE_INT, BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT, BEHAVETREE::BLACKBOARDKEYTYPE_BOOL, BEHAVETREE::BLACKBOARDKEYTYPE_STRING, BEHAVETREE::BLACKBOARDKEYTYPE_VECTOR, BEHAVETREE::BLACKBOARDKEYTYPE_ROTATOR, BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT };
        const char* const names[] = { "i", "f", "b", "s", "v", "r", "o" };
        const char* const values[] = { "-7", "2.5", "true", " text ", "1 2 3", "90,0,0", "12" };
        for ( UInt32 i=0; i<7; ++i )
        {
            BEHAVETREE::CBlackboardKeyDefinition key( names[ i ], types[ i ] );
            key.SetInitialValue( values[ i ] );
            definition.AddKey( key );
        }
        BEHAVETREE::CBlackboardKeyDefinition wrong( "wrong", BEHAVETREE::BLACKBOARDKEYTYPE_INT );
        wrong.SetInitialValue( "many" );
        definition.AddKey( wrong );
        CORE::CDataNode document;
        ASSERT_TRUE( definition.SaveConfig( document ) );
        BEHAVETREE::CBlackboardDefinition loaded;
        ASSERT_TRUE( loaded.LoadConfig( document ) );
        ASSERT_TRUE( loaded == definition );
        BEHAVETREE::CBlackboard blackboard( loaded );
        Int32 intValue = 0;
        Float32 floatValue = 0.0f;
        bool boolValue = false;
        CORE::CString text;
        UInt64 objectId = 0;
        MATH::TFloat32Vector3D vector;
        ASSERT_TRUE( blackboard.GetInt( "i", intValue ) && -7 == intValue );
        ASSERT_TRUE( blackboard.GetFloat( "f", floatValue ) && IsNear( 2.5f, floatValue ) );
        ASSERT_TRUE( blackboard.GetBool( "b", boolValue ) && boolValue );
        ASSERT_TRUE( blackboard.GetString( "s", text ) && text == " text " );
        ASSERT_TRUE( blackboard.GetVector( "v", vector ) && IsNear( 3.0f, vector.z ) );
        ASSERT_TRUE( blackboard.GetObject( "o", objectId ) && 12 == objectId );
        ASSERT_TRUE( IsNear( 90.0f, blackboard.GetValue( "r" )->GetRotator().first.GetDegrees() ) );
        ASSERT_FALSE( blackboard.IsSet( "wrong" ) );
        BEHAVETREE::CBlackboardValue copy( BEHAVETREE::BLACKBOARDKEYTYPE_VECTOR );
        ASSERT_TRUE( copy.SetFromText( blackboard.GetValue( "v" )->ToText() ) );
        ASSERT_TRUE( copy == *blackboard.GetValue( "v" ) );
        ASSERT_FALSE( copy.SetFromText( "1,2" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: keys are added, replaced by name and found" )
    try
    {
        BEHAVETREE::CBlackboardDefinition definition( "wolf" );
        ASSERT_TRUE( definition.GetName() == "wolf" );
        definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Target", BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT ) );
        definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Speed", BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT ) );
        ASSERT_TRUE( 2 == definition.GetKeys().size() );

        definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Speed", BEHAVETREE::BLACKBOARDKEYTYPE_INT ) );
        ASSERT_TRUE( 2 == definition.GetKeys().size() );
        const BEHAVETREE::CBlackboardKeyDefinition* speed = definition.FindKey( "Speed" );
        ASSERT_TRUE( GUCEF_NULL != speed );
        ASSERT_TRUE( BEHAVETREE::BLACKBOARDKEYTYPE_INT == speed->GetKeyType() );

        UInt32 index = 99;
        ASSERT_TRUE( definition.FindKeyIndex( "Target", index ) );
        ASSERT_TRUE( 0 == index );
        ASSERT_FALSE( definition.FindKeyIndex( "Nothing", index ) );
        ASSERT_TRUE( GUCEF_NULL == definition.FindKey( "Nothing" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: the keys of the parent come first and the keys of the child replace them" )
    try
    {
        BEHAVETREE::CBlackboardDefinition parent( "creature" );
        parent.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Health", BEHAVETREE::BLACKBOARDKEYTYPE_INT ) );
        parent.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Target", BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT ) );

        BEHAVETREE::CBlackboardDefinition child( "wolf" );
        child.SetParentName( "creature" );
        child.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Target", BEHAVETREE::BLACKBOARDKEYTYPE_VECTOR ) );
        child.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Howl", BEHAVETREE::BLACKBOARDKEYTYPE_BOOL ) );
        child.MergeParent( parent );

        ASSERT_TRUE( 3 == child.GetKeys().size() );
        ASSERT_TRUE( child.GetKeys()[ 0 ].GetName() == "Health" );
        ASSERT_TRUE( child.GetKeys()[ 1 ].GetName() == "Target" );
        ASSERT_TRUE( BEHAVETREE::BLACKBOARDKEYTYPE_VECTOR == child.GetKeys()[ 1 ].GetKeyType() );
        ASSERT_TRUE( child.GetKeys()[ 2 ].GetName() == "Howl" );
        ASSERT_TRUE( child.GetParentName() == "creature" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: a key without a name is refused when the definition is written" )
    try
    {
        BEHAVETREE::CBlackboardDefinition definition( "wolf" );
        definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "", BEHAVETREE::BLACKBOARDKEYTYPE_INT ) );
        CORE::CString problem;
        ASSERT_FALSE( definition.Validate( problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
        CORE::CDataNode tree;
        ASSERT_FALSE( definition.SaveConfig( tree ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: every member of a definition survives a data node round trip" )
    try
    {
        const BEHAVETREE::CBlackboardDefinition definition = BuildDefinition();
        CORE::CDataNode tree;
        ASSERT_TRUE( definition.SaveConfig( tree ) );
        BEHAVETREE::CBlackboardDefinition loaded;
        ASSERT_TRUE( loaded.LoadConfig( tree ) );
        ASSERT_TRUE( definition == loaded );
        ASSERT_TRUE( loaded.FindKey( "Target" )->GetBaseClass() == "Pawn" );
        ASSERT_TRUE( loaded.FindKey( "State" )->GetEnumName() == "E_State" );
        ASSERT_TRUE( loaded.FindKey( "Alert" )->IsInstanceSynced() );
        ASSERT_FALSE( loaded.FindKey( "Count" )->IsInstanceSynced() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: a document that cannot be read leaves the definition as it was" )
    try
    {
        const BEHAVETREE::CBlackboardDefinition original = BuildDefinition();
        BEHAVETREE::CBlackboardDefinition definition = original;

        CORE::CDataNode wrongFormat;
        wrongFormat.SetAttribute( "format", "gupinput" );
        ASSERT_FALSE( definition.LoadConfig( wrongFormat ) );
        ASSERT_TRUE( original == definition );

        CORE::CDataNode unknownType( "document" );
        unknownType.SetAttribute( "format", "gupbb" );
        CORE::CDataNode* keys = unknownType.AddChild( "keys", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* key = keys->AddChild( "key", GUCEF_DATATYPE_OBJECT );
        key->SetAttribute( "name", "Broken" );
        key->SetAttribute( "type", "quaternion" );
        ASSERT_FALSE( definition.LoadConfig( unknownType ) );
        ASSERT_TRUE( original == definition );

        CORE::CDataNode duplicate( "document" );
        duplicate.SetAttribute( "format", "gupbb" );
        keys = duplicate.AddChild( "keys", GUCEF_DATATYPE_ARRAY );
        for ( int i=0; i<2; ++i )
        {
            key = keys->AddChild( "key", GUCEF_DATATYPE_OBJECT );
            key->SetAttribute( "name", "Same" );
            key->SetAttribute( "type", "int" );
        }
        ASSERT_FALSE( definition.LoadConfig( duplicate ) );
        ASSERT_TRUE( original == definition );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: a newer version is read and the members it does not know are ignored" )
    try
    {
        CORE::CDataNode tree( "document" );
        tree.SetAttribute( "format", "gupbb" );
        tree.SetAttribute( "version", (UInt32) 7 );
        tree.SetAttribute( "somethingNew", "value" );
        CORE::CDataNode* keys = tree.AddChild( "keys", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* key = keys->AddChild( "key", GUCEF_DATATYPE_OBJECT );
        key->SetAttribute( "name", "Goal" );
        key->SetAttribute( "type", "vector" );
        key->SetAttribute( "somethingElse", "value" );
        BEHAVETREE::CBlackboardDefinition definition;
        ASSERT_TRUE( definition.LoadConfig( tree ) );
        ASSERT_TRUE( 1 == definition.GetKeys().size() );
        ASSERT_TRUE( BEHAVETREE::BLACKBOARDKEYTYPE_VECTOR == definition.GetKeys()[ 0 ].GetKeyType() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition file: named <name>.gupbb.<codec>, the last extension selects the codec" )
    try
    {
        ASSERT_TRUE( "wolf.gupbb.json" == BEHAVETREE::CBlackboardDefinition::MakeFileName( "wolf" ) );
        ASSERT_TRUE( "wolf.gupbb.dnc" == BEHAVETREE::CBlackboardDefinition::MakeFileName( "wolf", "dnc" ) );
        CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
        ASSERT_TRUE( BEHAVETREE::CBehaveDocumentFile::GetCodecForFileName( "wolf.gupbb.dnc", codec ) );
        ASSERT_TRUE( BEHAVETREE::CBehaveDocumentFile::GetCodecForFileName( "dir/Wolf.GUPBB.DNC", codec ) );
        ASSERT_FALSE( BEHAVETREE::CBehaveDocumentFile::GetCodecForFileName( "wolf.gupbb.nosuchcodec", codec ) );
        ASSERT_FALSE( BEHAVETREE::CBehaveDocumentFile::GetCodecForFileName( "wolf", codec ) );
        BEHAVETREE::CBlackboardDefinition definition;
        ASSERT_FALSE( definition.LoadFromFile( TempFileName( "gucefBEHAVETREE_test_missing.gupbb.dnc" ) ) );
        ASSERT_FALSE( definition.LoadFromFile( TempFileName( "gucefBEHAVETREE_test_missing.gupbb.nosuchcodec" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition file: round trip through the binary data node codec" )
    try
    {
        const BEHAVETREE::CBlackboardDefinition definition = BuildDefinition();
        BEHAVETREE::CBlackboardDefinition loaded;
        ASSERT_TRUE( RoundTripThroughFile( definition, TempFileName( BEHAVETREE::CBlackboardDefinition::MakeFileName( "gucefBEHAVETREE_test_bb", "dnc" ) ), loaded ) );
        ASSERT_TRUE( definition == loaded );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition file: round trip through the json text form" )
    try
    {
        ASSERT_TRUE( EnsureJsonCodec() );
        const BEHAVETREE::CBlackboardDefinition definition = BuildDefinition();
        BEHAVETREE::CBlackboardDefinition loaded;
        ASSERT_TRUE( RoundTripThroughFile( definition, TempFileName( BEHAVETREE::CBlackboardDefinition::MakeFileName( "gucefBEHAVETREE_test_bb" ) ), loaded ) );
        ASSERT_TRUE( definition == loaded );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Value: the type is fixed, a new value is not set and compares by type, state and content" )
    try
    {
        BEHAVETREE::CBlackboardValue value( BEHAVETREE::BLACKBOARDKEYTYPE_INT );
        ASSERT_TRUE( BEHAVETREE::BLACKBOARDKEYTYPE_INT == value.GetKeyType() );
        ASSERT_FALSE( value.IsSet() );
        ASSERT_TRUE( value == BEHAVETREE::CBlackboardValue( BEHAVETREE::BLACKBOARDKEYTYPE_INT ) );
        ASSERT_TRUE( value != BEHAVETREE::CBlackboardValue( BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT ) );

        value.SetInt( 5 );
        ASSERT_TRUE( value.IsSet() );
        ASSERT_TRUE( 5 == value.GetInt() );
        BEHAVETREE::CBlackboardValue other( BEHAVETREE::BLACKBOARDKEYTYPE_INT );
        other.SetInt( 6 );
        ASSERT_TRUE( value != other );
        other.SetInt( 5 );
        ASSERT_TRUE( value == other );
        value.Clear();
        ASSERT_FALSE( value.IsSet() );
        ASSERT_TRUE( BEHAVETREE::BLACKBOARDKEYTYPE_INT == value.GetKeyType() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Blackboard: a value is not set until written and every type reads back" )
    try
    {
        BEHAVETREE::CBlackboard blackboard( BuildDefinition() );
        ASSERT_TRUE( 10 == blackboard.GetKeyCount() );
        for ( UInt32 i=0; i<blackboard.GetKeyCount(); ++i )
            ASSERT_FALSE( blackboard.GetValue( i )->IsSet() );

        Int32 intValue = 0; Float32 floatValue = 0.0f; bool boolValue = false; CORE::CString text; UInt64 objectId = 0;
        MATH::TFloat32Vector3D vector; BEHAVETREE::CBlackboardValue::TRotator rotator;
        ASSERT_FALSE( blackboard.GetInt( "Count", intValue ) );

        ASSERT_TRUE( blackboard.SetInt( "Count", 4 ) );
        ASSERT_TRUE( blackboard.SetInt( "State", 2 ) );
        ASSERT_TRUE( blackboard.SetFloat( "Speed", 2.5f ) );
        ASSERT_TRUE( blackboard.SetBool( "Alert", true ) );
        ASSERT_TRUE( blackboard.SetString( "Label", "alpha" ) );
        ASSERT_TRUE( blackboard.SetString( "Tag", "tag1" ) );
        ASSERT_TRUE( blackboard.SetString( "ClassKey", "Item_C" ) );
        ASSERT_TRUE( blackboard.SetObject( "Target", 77 ) );
        ASSERT_TRUE( blackboard.SetVector( "Home", MATH::TFloat32Vector3D( 1.0f, 2.0f, 3.0f ) ) );
        rotator.first = MATH::TFloat32Radian( 0.5f );
        ASSERT_TRUE( blackboard.SetRotator( "Facing", rotator ) );

        ASSERT_TRUE( blackboard.GetInt( "Count", intValue ) && 4 == intValue );
        ASSERT_TRUE( blackboard.GetInt( "State", intValue ) && 2 == intValue );
        ASSERT_TRUE( blackboard.GetFloat( "Speed", floatValue ) && IsNear( 2.5f, floatValue ) );
        ASSERT_TRUE( blackboard.GetBool( "Alert", boolValue ) && boolValue );
        ASSERT_TRUE( blackboard.GetString( "Label", text ) && "alpha" == text );
        ASSERT_TRUE( blackboard.GetString( "Tag", text ) && "tag1" == text );
        ASSERT_TRUE( blackboard.GetString( "ClassKey", text ) && "Item_C" == text );
        ASSERT_TRUE( blackboard.GetObject( "Target", objectId ) && 77 == objectId );
        ASSERT_TRUE( blackboard.GetVector( "Home", vector ) && MATH::TFloat32Vector3D( 1.0f, 2.0f, 3.0f ) == vector );
        BEHAVETREE::CBlackboardValue::TRotator readRotator;
        ASSERT_TRUE( blackboard.GetRotator( "Facing", readRotator ) && IsNear( 0.5f, readRotator.first.GetValue() ) );

        ASSERT_TRUE( blackboard.IsSet( "Count" ) );
        ASSERT_TRUE( blackboard.ClearValue( "Count" ) );
        ASSERT_FALSE( blackboard.IsSet( "Count" ) );
        ASSERT_FALSE( blackboard.GetInt( "Count", intValue ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Blackboard: a key that does not exist or a value of another type is refused" )
    try
    {
        BEHAVETREE::CBlackboard blackboard( BuildDefinition() );
        ASSERT_FALSE( blackboard.SetInt( "Nothing", 1 ) );
        ASSERT_FALSE( blackboard.SetFloat( "Count", 1.0f ) );
        ASSERT_FALSE( blackboard.SetInt( "Speed", 1 ) );
        ASSERT_FALSE( blackboard.SetString( "Count", "text" ) );
        ASSERT_FALSE( blackboard.SetObject( "Home", 1 ) );
        ASSERT_FALSE( blackboard.SetValue( "Count", BEHAVETREE::CBlackboardValue( BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT ) ) );
        ASSERT_FALSE( blackboard.IsSet( "Count" ) );
        ASSERT_FALSE( blackboard.ClearValue( "Nothing" ) );
        Float32 floatValue = 0.0f;
        ASSERT_FALSE( blackboard.GetFloat( "Count", floatValue ) );
        ASSERT_TRUE( GUCEF_NULL == blackboard.GetValue( "Nothing" ) );
        ASSERT_TRUE( GUCEF_NULL == blackboard.GetValue( 999 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Blackboard: the change counter and the event follow the changes, not the writes" )
    try
    {
        BEHAVETREE::CBlackboard blackboard( BuildDefinition() );
        CKeyChangeRecorder recorder;
        recorder.SubscribeTo( &blackboard );

        UInt32 index = 0;
        ASSERT_TRUE( blackboard.FindKeyIndex( "Count", index ) );
        ASSERT_TRUE( 0 == blackboard.GetChangeCounter( index ) );
        ASSERT_TRUE( blackboard.SetInt( "Count", 3 ) );
        ASSERT_TRUE( 1 == blackboard.GetChangeCounter( index ) );
        ASSERT_TRUE( blackboard.SetInt( "Count", 3 ) );
        ASSERT_TRUE( 1 == blackboard.GetChangeCounter( index ) );
        ASSERT_TRUE( blackboard.SetInt( "Count", 4 ) );
        ASSERT_TRUE( 2 == blackboard.GetChangeCounter( index ) );
        ASSERT_TRUE( blackboard.ClearValue( "Count" ) );
        ASSERT_TRUE( 3 == blackboard.GetChangeCounter( index ) );
        ASSERT_TRUE( blackboard.ClearValue( "Count" ) );
        ASSERT_TRUE( 3 == blackboard.GetChangeCounter( index ) );
        ASSERT_TRUE( blackboard.SetBool( "Alert", true ) );

        ASSERT_TRUE( "Count:1 Count:1 Count:0 Alert:1" == recorder.Take() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Condition: set and not set, a bool key is set when it is true" )
    try
    {
        BEHAVETREE::CBlackboard blackboard( BuildDefinition() );
        const BEHAVETREE::CBlackboardCondition isSet( "Target", BEHAVETREE::BLACKBOARDOPERATION_SET );
        const BEHAVETREE::CBlackboardCondition isNotSet( "Target", BEHAVETREE::BLACKBOARDOPERATION_NOT_SET );
        ASSERT_FALSE( isSet.Evaluate( blackboard ) );
        ASSERT_TRUE( isNotSet.Evaluate( blackboard ) );
        blackboard.SetObject( "Target", 5 );
        ASSERT_TRUE( isSet.Evaluate( blackboard ) );
        ASSERT_FALSE( isNotSet.Evaluate( blackboard ) );

        const BEHAVETREE::CBlackboardCondition alert( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET );
        blackboard.SetBool( "Alert", false );
        ASSERT_FALSE( alert.Evaluate( blackboard ) );
        blackboard.SetBool( "Alert", true );
        ASSERT_TRUE( alert.Evaluate( blackboard ) );

        ASSERT_FALSE( BEHAVETREE::CBlackboardCondition( "NoSuchKey", BEHAVETREE::BLACKBOARDOPERATION_SET ).Evaluate( blackboard ) );
        ASSERT_FALSE( BEHAVETREE::CBlackboardCondition( "NoSuchKey", BEHAVETREE::BLACKBOARDOPERATION_NOT_SET ).Evaluate( blackboard ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Condition: comparisons of numbers, enums, bools and texts" )
    try
    {
        BEHAVETREE::CBlackboard blackboard( BuildDefinition() );
        blackboard.SetInt( "Count", 5 );
        blackboard.SetInt( "State", 2 );
        blackboard.SetFloat( "Speed", 1.5f );
        blackboard.SetBool( "Alert", true );
        blackboard.SetString( "Label", "alpha beta" );

        BEHAVETREE::CBlackboardCondition count( "Count", BEHAVETREE::BLACKBOARDOPERATION_EQUAL );
        count.SetIntValue( 5 );
        ASSERT_TRUE( count.Evaluate( blackboard ) );
        count.SetOperation( BEHAVETREE::BLACKBOARDOPERATION_NOT_EQUAL );
        ASSERT_FALSE( count.Evaluate( blackboard ) );
        count.SetOperation( BEHAVETREE::BLACKBOARDOPERATION_LESS );
        ASSERT_FALSE( count.Evaluate( blackboard ) );
        count.SetOperation( BEHAVETREE::BLACKBOARDOPERATION_LESS_OR_EQUAL );
        ASSERT_TRUE( count.Evaluate( blackboard ) );
        count.SetOperation( BEHAVETREE::BLACKBOARDOPERATION_GREATER );
        ASSERT_FALSE( count.Evaluate( blackboard ) );
        count.SetOperation( BEHAVETREE::BLACKBOARDOPERATION_GREATER_OR_EQUAL );
        ASSERT_TRUE( count.Evaluate( blackboard ) );
        count.SetIntValue( 4 );
        count.SetOperation( BEHAVETREE::BLACKBOARDOPERATION_GREATER );
        ASSERT_TRUE( count.Evaluate( blackboard ) );

        BEHAVETREE::CBlackboardCondition state( "State", BEHAVETREE::BLACKBOARDOPERATION_EQUAL );
        state.SetIntValue( 2 );
        ASSERT_TRUE( state.Evaluate( blackboard ) );

        BEHAVETREE::CBlackboardCondition speed( "Speed", BEHAVETREE::BLACKBOARDOPERATION_GREATER );
        speed.SetFloatValue( 1.0f );
        ASSERT_TRUE( speed.Evaluate( blackboard ) );
        speed.SetFloatValue( 2.0f );
        ASSERT_FALSE( speed.Evaluate( blackboard ) );

        BEHAVETREE::CBlackboardCondition alert( "Alert", BEHAVETREE::BLACKBOARDOPERATION_EQUAL );
        alert.SetIntValue( 1 );
        ASSERT_TRUE( alert.Evaluate( blackboard ) );

        BEHAVETREE::CBlackboardCondition label( "Label", BEHAVETREE::BLACKBOARDOPERATION_EQUAL );
        label.SetStringValue( "alpha beta" );
        ASSERT_TRUE( label.Evaluate( blackboard ) );
        label.SetOperation( BEHAVETREE::BLACKBOARDOPERATION_CONTAINS );
        label.SetStringValue( "beta" );
        ASSERT_TRUE( label.Evaluate( blackboard ) );
        label.SetOperation( BEHAVETREE::BLACKBOARDOPERATION_NOT_CONTAINS );
        ASSERT_FALSE( label.Evaluate( blackboard ) );
        label.SetStringValue( "gamma" );
        ASSERT_TRUE( label.Evaluate( blackboard ) );
        label.SetOperation( BEHAVETREE::BLACKBOARDOPERATION_LESS );
        ASSERT_FALSE( label.Evaluate( blackboard ) );

        blackboard.ClearValue( "Count" );
        count.SetOperation( BEHAVETREE::BLACKBOARDOPERATION_NOT_EQUAL );
        ASSERT_FALSE( count.Evaluate( blackboard ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Condition: every member survives a data node round trip and a wrong operation is refused" )
    try
    {
        BEHAVETREE::CBlackboardCondition condition( "Count", BEHAVETREE::BLACKBOARDOPERATION_GREATER_OR_EQUAL );
        condition.SetIntValue( 3 );
        condition.SetFloatValue( 0.5f );
        condition.SetStringValue( "text" );
        CORE::CDataNode node( "condition" );
        ASSERT_TRUE( condition.Serialize( node ) );
        BEHAVETREE::CBlackboardCondition loaded;
        ASSERT_TRUE( loaded.Deserialize( node ) );
        ASSERT_TRUE( condition == loaded );

        CORE::CDataNode broken( "condition" );
        broken.SetAttribute( "operation", "nearly" );
        ASSERT_FALSE( loaded.Deserialize( broken ) );
        ASSERT_TRUE( condition == loaded );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/


void
PerformBehaveBlackboardTests( void )
{
    GUCEF::PerformBehaveBlackboardTests();
}
