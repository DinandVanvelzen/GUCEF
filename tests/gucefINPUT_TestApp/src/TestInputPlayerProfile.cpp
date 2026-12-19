/*
 *  gucefINPUT_TestApp: GUCEF test application for the INPUT module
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

#ifndef GUCEFINPUT_H
#include "gucefINPUT.h"
#define GUCEFINPUT_H
#endif /* GUCEFINPUT_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestInputPlayerProfile.h"
#include "TestInputSupport.h"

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

static INPUT::CInputControlPath
Control( const char* text )
{GUCEF_TRACE;

    return INPUT::CInputControlPath( text );
}

/*-------------------------------------------------------------------------*/

static INPUT::CInputMapping
Mapping( const char* action, const char* control, const char* mappable )
{GUCEF_TRACE;

    INPUT::CInputMapping mapping( action, Control( control ) );
    mapping.mappableName = mappable;
    return mapping;
}

/*-------------------------------------------------------------------------*/

/** The binding set of a small test application: a menu context and a play context with a family variant */
static INPUT::CInputBindingSet
BuildDefaults( void )
{GUCEF_TRACE;

    INPUT::CInputBindingSet set;
    const char* const boolActions[] = { "ui.accept", "ui.cancel", "test.jump", "test.reload", "test.special", "test.shift", "test.fire" };
    for ( size_t i=0; i<sizeof( boolActions ) / sizeof( boolActions[ 0 ] ); ++i )
        set.AddAction( INPUT::CInputActionDefinition( boolActions[ i ] ) );
    INPUT::CInputActionDefinition menu( "test.menu" );
    menu.isRemappable = false;
    set.AddAction( menu );
    set.AddAction( INPUT::CInputActionDefinition( "test.move", INPUT::INPUTVALUETYPE_AXIS2D ) );

    INPUT::CInputMappingContext ui( "ui", 10 );
    ui.AddMapping( Mapping( "ui.accept", "gamepad/buttonSouth", "ui.accept" ) );
    ui.AddMapping( Mapping( "ui.accept", "keyboard/enter", "ui.accept" ) );
    ui.AddMapping( Mapping( "ui.cancel", "gamepad/buttonEast", "ui.cancel" ) );
    ui.AddMapping( Mapping( "ui.cancel", "keyboard/escape", "ui.cancel" ) );
    set.AddContext( ui );

    INPUT::CInputMappingContext play( "play", 0 );
    play.AddMapping( Mapping( "test.jump", "gamepad/buttonSouth", "jump" ) );
    play.AddMapping( Mapping( "test.jump", "keyboard/space", "jump" ) );
    play.AddMapping( Mapping( "test.reload", "gamepad/buttonWest", "reload" ) );
    INPUT::CInputMapping special = Mapping( "test.special", "gamepad/buttonWest", "special" );
    INPUT::CInputTriggerDefinition chord( INPUT::INPUTTRIGGER_CHORD_ACTION );
    chord.chordAction = "test.shift";
    special.triggers.push_back( chord );
    play.AddMapping( special );
    play.AddMapping( Mapping( "test.shift", "gamepad/leftShoulder", "shift" ) );
    INPUT::CInputMapping fire = Mapping( "test.fire", "gamepad/rightTrigger", "fire" );
    INPUT::CInputTriggerDefinition hold( INPUT::INPUTTRIGGER_HOLD );
    hold.holdTimeThreshold = 1.0f;
    hold.holdTimeFromPlayer = true;
    fire.triggers.push_back( hold );
    play.AddMapping( fire );
    INPUT::CInputMapping move = Mapping( "test.move", "gamepad/leftStick", "move" );
    move.modifiers.push_back( INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_STICK_RESPONSE ) );
    play.AddMapping( move );
    play.AddMapping( Mapping( "test.menu", "gamepad/start", "menu" ) );
    set.AddContext( play );

    INPUT::CInputMappingContext family( "play@nintendo-style", 0 );
    family.AddMapping( Mapping( "test.jump", "gamepad/buttonEast", "jump" ) );
    set.AddContext( family );
    return set;
}

/*-------------------------------------------------------------------------*/

static const INPUT::CInputMappingContext*
FindBuilt( const INPUT::CInputPlayerProfile::TContextVector& contexts, const char* name )
{GUCEF_TRACE;

    for ( size_t i=0; i<contexts.size(); ++i )
        if ( contexts[ i ].name == name )
            return &contexts[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The number of mappings of the action on the control in the context */
static UInt32
CountMappings( const INPUT::CInputMappingContext* context, const char* action, const char* control )
{GUCEF_TRACE;

    UInt32 count = 0;
    if ( GUCEF_NULL == context )
        return 0;
    for ( size_t i=0; i<context->mappings.size(); ++i )
        if ( context->mappings[ i ].actionName == action && context->mappings[ i ].control == Control( control ) )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

static const INPUT::CInputMapping*
FindMappingIn( const INPUT::CInputMappingContext* context, const char* action )
{GUCEF_TRACE;

    if ( GUCEF_NULL == context )
        return GUCEF_NULL;
    for ( size_t i=0; i<context->mappings.size(); ++i )
        if ( context->mappings[ i ].actionName == action )
            return &context->mappings[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

static bool
HasJsonCodec( void )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) && !codec.IsNULL() )
        return true;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true ) ||
        pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true );
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformInputPlayerProfileTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefINPUT.PlayerProfile" );

    const INPUT::CInputBindingSet defaults = BuildDefaults();

    GUCEF_TESTFW_TESTCASE( "Build: the defaults pass through, family contexts stay out, chords block the bare mapping" )
    try
    {
        INPUT::CInputPlayerProfile profile;
        profile.SetDefaults( defaults );
        INPUT::CInputPlayerProfile::TContextVector contexts;
        profile.BuildContexts( contexts );
        ASSERT_TRUE( 2 == contexts.size() );
        ASSERT_TRUE( GUCEF_NULL == FindBuilt( contexts, "play@nintendo-style" ) );
        const INPUT::CInputMappingContext* play = FindBuilt( contexts, "play" );
        ASSERT_TRUE( 1 == CountMappings( play, "test.jump", "gamepad/buttonSouth" ) );

        const INPUT::CInputMapping* reload = FindMappingIn( play, "test.reload" );
        ASSERT_TRUE( GUCEF_NULL != reload && 1 == reload->triggers.size() );
        ASSERT_TRUE( INPUT::INPUTTRIGGER_CHORD_ACTION == reload->triggers[ 0 ].type );
        ASSERT_TRUE( INPUT::INPUTTRIGGERKIND_BLOCKER == reload->triggers[ 0 ].kind );
        ASSERT_TRUE( "test.shift" == reload->triggers[ 0 ].chordAction );
        // the chorded mapping itself gets no blocker
        ASSERT_TRUE( 1 == FindMappingIn( play, "test.special" )->triggers.size() );

        // the built contexts drive an evaluator: the chord fires the special action and not the reload
        INPUT::CInputBindingSet built;
        ASSERT_TRUE( profile.BuildBindingSet( built ) );
        INPUT::CInputActionEvaluator evaluator;
        evaluator.AddBindingSet( built, true );
        evaluator.RemoveContext( "ui" );
        evaluator.SetControlValue( Control( "gamepad/leftShoulder" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.016 );
        evaluator.SetControlValue( Control( "gamepad/buttonWest" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.016 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "test.special" ) );
        ASSERT_FALSE( evaluator.IsActionTriggered( "test.reload" ) );
        evaluator.SetControlValue( Control( "gamepad/leftShoulder" ), INPUT::CInputValue( 0.0f ) );
        evaluator.SetControlValue( Control( "gamepad/buttonWest" ), INPUT::CInputValue( 0.0f ) );
        evaluator.Update( 0.016 );
        evaluator.SetControlValue( Control( "gamepad/buttonWest" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.016 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "test.reload" ) );
        ASSERT_FALSE( evaluator.IsActionTriggered( "test.special" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Family: the mappings of a family context replace those of the same mappable name and device" )
    try
    {
        INPUT::CInputPlayerProfile profile;
        profile.SetDefaults( defaults );
        profile.SetGamepadFamily( INPUT::GAMEPADFAMILY_NINTENDO_STYLE );
        INPUT::CInputPlayerProfile::TContextVector contexts;
        profile.BuildContexts( contexts );
        const INPUT::CInputMappingContext* play = FindBuilt( contexts, "play" );
        ASSERT_TRUE( 0 == CountMappings( play, "test.jump", "gamepad/buttonSouth" ) );
        ASSERT_TRUE( 1 == CountMappings( play, "test.jump", "gamepad/buttonEast" ) );
        ASSERT_TRUE( 1 == CountMappings( play, "test.jump", "keyboard/space" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rebinding: slots are set, added and cleared; invalid changes are refused" )
    try
    {
        INPUT::CInputPlayerProfile profile;
        profile.SetDefaults( defaults );
        ASSERT_TRUE( profile.SetBinding( "play", "jump", "keyboard", INPUT::CInputBindingOverride::PrimarySlot, Control( "keyboard/j" ) ) );
        ASSERT_TRUE( profile.SetBinding( "play", "jump", "keyboard", INPUT::CInputBindingOverride::SecondarySlot, Control( "keyboard/k" ) ) );
        ASSERT_TRUE( profile.ClearBinding( "play", "jump", "gamepad", INPUT::CInputBindingOverride::PrimarySlot ) );
        ASSERT_TRUE( 3 == profile.GetBindings().size() );

        INPUT::CInputPlayerProfile::TContextVector contexts;
        profile.BuildContexts( contexts );
        const INPUT::CInputMappingContext* play = FindBuilt( contexts, "play" );
        ASSERT_TRUE( 0 == CountMappings( play, "test.jump", "keyboard/space" ) );
        ASSERT_TRUE( 1 == CountMappings( play, "test.jump", "keyboard/j" ) );
        ASSERT_TRUE( 1 == CountMappings( play, "test.jump", "keyboard/k" ) );
        ASSERT_TRUE( 0 == CountMappings( play, "test.jump", "gamepad/buttonSouth" ) );

        INPUT::CInputControlPath control;
        ASSERT_TRUE( profile.GetEffectiveControl( "play", "jump", "keyboard", 1, control ) && control == Control( "keyboard/k" ) );
        ASSERT_FALSE( profile.GetEffectiveControl( "play", "jump", "gamepad", 0, control ) );

        ASSERT_FALSE( profile.SetBinding( "nocontext", "jump", "keyboard", 0, Control( "keyboard/j" ) ) );
        ASSERT_FALSE( profile.SetBinding( "play", "nomappable", "keyboard", 0, Control( "keyboard/j" ) ) );
        ASSERT_FALSE( profile.SetBinding( "play", "menu", "gamepad", 0, Control( "gamepad/select" ) ) );
        ASSERT_FALSE( profile.SetBinding( "play", "jump", "keyboard", 0, Control( "gamepad/buttonNorth" ) ) );

        // reset levels
        profile.ResetBinding( "play", "jump", "keyboard", 1 );
        ASSERT_TRUE( 2 == profile.GetBindings().size() );
        profile.ResetDeviceClass( "gamepad" );
        ASSERT_TRUE( 1 == profile.GetBindings().size() );
        profile.ResetAction( "test.jump" );
        ASSERT_TRUE( profile.GetBindings().empty() );
        profile.SetBinding( "ui", "ui.accept", "keyboard", 0, Control( "keyboard/a" ) );
        profile.ResetContext( "ui" );
        ASSERT_TRUE( profile.GetBindings().empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Conflicts: same control and chord in contexts that are active together, overrides by priority excepted" )
    try
    {
        INPUT::CInputPlayerProfile profile;
        profile.SetDefaults( defaults );
        INPUT::CInputPlayerProfile::TBindingConflictVector conflicts;
        ASSERT_TRUE( 0 == profile.FindAllConflicts( conflicts ) );

        // a context of higher priority whose action consumes its input overrides, it does not conflict
        profile.SetContextsActiveTogether( "ui", "play" );
        ASSERT_TRUE( profile.AreContextsActiveTogether( "play", "ui" ) );
        ASSERT_TRUE( 0 == profile.FindAllConflicts( conflicts ) );

        // jump on the button of reload: both bare presses in one context
        ASSERT_TRUE( profile.SetBinding( "play", "jump", "gamepad", 0, Control( "gamepad/buttonWest" ) ) );
        ASSERT_TRUE( 1 == profile.FindAllConflicts( conflicts ) );
        ASSERT_TRUE( ( conflicts[ 0 ].GetActionName() == "test.jump" && conflicts[ 0 ].GetOtherActionName() == "test.reload" ) ||
                     ( conflicts[ 0 ].GetActionName() == "test.reload" && conflicts[ 0 ].GetOtherActionName() == "test.jump" ) );
        ASSERT_FALSE( conflicts[ 0 ].ToString().IsNULLOrEmpty() );

        // a candidate mapping is checked before it is made
        conflicts.clear();
        ASSERT_TRUE( 1 == profile.FindConflicts( "play", Mapping( "test.fire", "gamepad/leftShoulder", "fire" ), conflicts ) );
        conflicts.clear();
        ASSERT_TRUE( 0 == profile.FindConflicts( "play", Mapping( "test.move", "gamepad/rightStick", "move" ), conflicts ) );
        // a tap and a hold of one control do not conflict
        INPUT::CInputMapping tapOnFire = Mapping( "test.reload", "gamepad/rightTrigger", "reload" );
        tapOnFire.triggers.push_back( INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_TAP ) );
        ASSERT_TRUE( 0 == profile.FindConflicts( "play", tapOnFire, conflicts ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: hold seconds, press twice, dead zones and the swap of accept and cancel go into the contexts" )
    try
    {
        INPUT::CInputPlayerProfile profile;
        profile.SetDefaults( defaults );
        profile.GetSettings().SetHoldSeconds( 0.8f );
        profile.GetSettings().SetPressTwiceInsteadOfHold( true );
        profile.GetSettings().GetStickResponse( 0 ).SetInnerDeadZone( 0.2f );
        profile.GetSettings().SetSwapAcceptCancel( true );

        INPUT::CInputPlayerProfile::TContextVector contexts;
        profile.BuildContexts( contexts );
        const INPUT::CInputMapping* fire = FindMappingIn( FindBuilt( contexts, "play" ), "test.fire" );
        ASSERT_TRUE( GUCEF_NULL != fire && Near( 0.8f, fire->triggers[ 0 ].holdTimeThreshold ) );
        ASSERT_TRUE( fire->triggers[ 0 ].pressTwiceInsteadOfHold );
        ASSERT_TRUE( Near( 1.5f, fire->triggers[ 0 ].pressTwiceTime ) );
        const INPUT::CInputMapping* move = FindMappingIn( FindBuilt( contexts, "play" ), "test.move" );
        ASSERT_TRUE( GUCEF_NULL != move && Near( 0.2f, move->modifiers[ 0 ].lowerThreshold ) );
        ASSERT_TRUE( Near( 0.95f, move->modifiers[ 0 ].upperThreshold ) );

        const INPUT::CInputMappingContext* ui = FindBuilt( contexts, "ui" );
        ASSERT_TRUE( 1 == CountMappings( ui, "ui.accept", "gamepad/buttonEast" ) );
        ASSERT_TRUE( 1 == CountMappings( ui, "ui.cancel", "gamepad/buttonSouth" ) );
        ASSERT_TRUE( 1 == CountMappings( ui, "ui.accept", "keyboard/enter" ) );
        // the swap is for the accept and cancel actions only
        ASSERT_TRUE( 1 == CountMappings( FindBuilt( contexts, "play" ), "test.jump", "gamepad/buttonSouth" ) );

        profile.ResetSettings();
        profile.BuildContexts( contexts );
        ASSERT_TRUE( 1 == CountMappings( FindBuilt( contexts, "ui" ), "ui.accept", "gamepad/buttonSouth" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Persistence: a profile round trips through a codec, a bad profile is not applied" )
    try
    {
        INPUT::CInputPlayerProfile profile;
        profile.SetBindingSetName( "controls" );
        profile.SetDefaults( defaults );
        profile.GetSettings().SetHoldSeconds( 0.9f );
        profile.GetSettings().SetSwapAcceptCancel( true );
        ASSERT_TRUE( profile.SetBinding( "play", "jump", "keyboard", 0, Control( "keyboard/j" ) ) );
        ASSERT_TRUE( profile.ClearBinding( "play", "jump", "gamepad", 0 ) );
        ASSERT_TRUE( profile.AddGamepadMapping( "03000000341200000900000000000000,Test pad,a:b0,b:b1,platform:Linux," ) );
        ASSERT_FALSE( profile.AddGamepadMapping( "not a mapping" ) );

        CORE::CDataNode node;
        ASSERT_TRUE( profile.SaveConfig( node ) );
        INPUT::CInputPlayerProfile read;
        read.SetDefaults( defaults );
        INPUT::CInputPlayerProfile::TStringVector errors;
        ASSERT_TRUE( read.LoadConfig( node, errors ) );
        ASSERT_TRUE( errors.empty() );
        ASSERT_TRUE( read.GetBindingSetName() == "controls" );
        ASSERT_TRUE( 2 == read.GetBindings().size() );
        ASSERT_TRUE( read.GetBindings()[ 0 ] == profile.GetBindings()[ 0 ] );
        ASSERT_TRUE( read.GetBindings()[ 1 ].IsUnbound() );
        ASSERT_TRUE( Near( 0.9f, read.GetSettings().GetHoldSeconds() ) );
        ASSERT_TRUE( read.GetSettings().GetSwapAcceptCancel() );
        ASSERT_TRUE( 1 == read.GetGamepadMappings().size() );

        // through the built-in codec as a buffer
        CORE::CDynamicBuffer buffer;
        ASSERT_TRUE( profile.SaveToBuffer( buffer, "dnc" ) );
        INPUT::CInputPlayerProfile fromBuffer;
        fromBuffer.SetDefaults( defaults );
        ASSERT_TRUE( fromBuffer.LoadFromBuffer( buffer, "dnc", errors ) );
        ASSERT_TRUE( 2 == fromBuffer.GetBindings().size() );

        // a conflict that the file makes: nothing of the file is applied
        INPUT::CInputPlayerProfile conflicting;
        conflicting.SetDefaults( defaults );
        conflicting.SetBinding( "play", "jump", "gamepad", 0, Control( "gamepad/buttonWest" ) );
        CORE::CDataNode conflictNode;
        ASSERT_TRUE( conflicting.SaveConfig( conflictNode ) );
        errors.clear();
        ASSERT_FALSE( read.LoadConfig( conflictNode, errors ) );
        ASSERT_TRUE( 1 == errors.size() );
        ASSERT_TRUE( 2 == read.GetBindings().size() );
        ASSERT_TRUE( Near( 0.9f, read.GetSettings().GetHoldSeconds() ) );

        // an unknown context is an error, an unknown mappable name is dropped
        CORE::CDataNode bad;
        bad.SetName( "profile" );
        bad.SetAttribute( "format", "gupinputprofile" );
        CORE::CDataNode* bindings = bad.AddChild( "bindings", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* binding = bindings->AddChild( "binding", GUCEF_DATATYPE_OBJECT );
        INPUT::CInputBindingOverride( "play", "gone", "keyboard", 0, Control( "keyboard/g" ) ).Serialize( *binding );
        errors.clear();
        ASSERT_TRUE( read.LoadConfig( bad, errors ) );
        ASSERT_TRUE( read.GetBindings().empty() );
        binding = bindings->AddChild( "binding", GUCEF_DATATYPE_OBJECT );
        INPUT::CInputBindingOverride( "nocontext", "jump", "keyboard", 0, Control( "keyboard/g" ) ).Serialize( *binding );
        errors.clear();
        ASSERT_FALSE( read.LoadConfig( bad, errors ) );
        ASSERT_TRUE( 1 == errors.size() );

        ASSERT_TRUE( "controls.gupinputprofile.json" == INPUT::CInputPlayerProfile::MakeFileName( "controls" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Persistence: the JSON text form is read from memory when the JSON codec is available" )
    try
    {
        if ( !HasJsonCodec() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestInputPlayerProfile: no codec is registered for json, the case is skipped" );
        }
        else
        {
            const char* text =
                "{ \"format\": \"gupinputprofile\", \"version\": 1, \"bindingSet\": \"controls\",\n"
                "  \"settings\": { \"holdSeconds\": 0.7, \"swapAcceptCancel\": true },\n"
                "  \"bindings\": [ { \"context\": \"ui\", \"mappable\": \"ui.accept\", \"device\": \"keyboard\", \"slot\": \"secondary\", \"control\": \"keyboard/space\" },\n"
                "                { \"context\": \"play\", \"mappable\": \"jump\", \"device\": \"gamepad\", \"slot\": \"primary\", \"control\": \"none\" } ],\n"
                "  \"gamepadMappings\": [ \"03000000341200000a00000000000000,Test pad,a:b0,platform:Linux,\" ] }\n";
            CORE::CDynamicBuffer buffer( text, (UInt32) strlen( text ) );
            INPUT::CInputPlayerProfile profile;
            profile.SetDefaults( defaults );
            INPUT::CInputPlayerProfile::TStringVector errors;
            ASSERT_TRUE( profile.LoadFromBuffer( buffer, "json", errors ) );
            ASSERT_TRUE( Near( 0.7f, profile.GetSettings().GetHoldSeconds() ) );
            ASSERT_TRUE( profile.GetSettings().GetSwapAcceptCancel() );
            ASSERT_TRUE( 2 == profile.GetBindings().size() );
            ASSERT_TRUE( INPUT::CInputBindingOverride::SecondarySlot == profile.GetBindings()[ 0 ].GetSlot() );
            ASSERT_TRUE( profile.GetBindings()[ 1 ].IsUnbound() );
            ASSERT_TRUE( 1 == profile.GetGamepadMappings().size() );

            // and it writes the members that differ from their defaults
            CORE::CDynamicBuffer written;
            ASSERT_TRUE( profile.SaveToBuffer( written, "json" ) );
            const CORE::CString writtenText = CORE::ToString( written );
            ASSERT_TRUE( writtenText.HasSubstr( "holdSeconds" ) >= 0 );
            ASSERT_TRUE( writtenText.HasSubstr( "tapMs" ) < 0 );
            INPUT::CInputPlayerProfile again;
            again.SetDefaults( defaults );
            ASSERT_TRUE( again.LoadFromBuffer( written, "json", errors ) );
            ASSERT_TRUE( 2 == again.GetBindings().size() && 1 == again.GetGamepadMappings().size() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Import: the configuration of an input action map becomes mappings and actions" )
    try
    {
        CORE::CDataNode map( "InputActionMap" );
        map.SetAttribute( "KeyboardKeyMapCount", "2" );
        CORE::CDataNode* down = map.AddChild( "KeyboardKeyDown" );
        down->SetAttribute( "KeyIndex", CORE::Int32ToString( (Int32) INPUT::KEYCODE_SPACE ) );
        down->SetAttribute( "ActionIndex", "1" );
        down->SetAttribute( "ActionName", "jump" );
        CORE::CDataNode* up = map.AddChild( "KeyboardKeyUp" );
        up->SetAttribute( "KeyIndex", CORE::Int32ToString( (Int32) INPUT::KEYCODE_SPACE ) );
        up->SetAttribute( "ActionIndex", "2" );
        CORE::CDataNode* mouse = map.AddChild( "MouseButtonDown" );
        mouse->SetAttribute( "ButtonIndex", "0" );
        mouse->SetAttribute( "ActionName", "fire" );
        map.AddChild( "DeviceBoolOn" );

        INPUT::CInputMappingContext context( "imported" );
        INPUT::CInputBindingSet::TActionVector actions;
        INPUT::CInputActionMapImporter::TStringVector errors;
        ASSERT_TRUE( INPUT::CInputActionMapImporter::Import( map, context, actions, errors ) );
        ASSERT_TRUE( 3 == context.mappings.size() );
        ASSERT_TRUE( 3 == actions.size() );
        ASSERT_TRUE( 1 == errors.size() );
        ASSERT_TRUE( context.mappings[ 0 ].actionName == "jump" && context.mappings[ 0 ].control == Control( "keyboard/space" ) );
        ASSERT_TRUE( INPUT::INPUTTRIGGER_PRESSED == context.mappings[ 0 ].triggers[ 0 ].type );
        ASSERT_TRUE( context.mappings[ 1 ].actionName == "action2" );
        ASSERT_TRUE( INPUT::INPUTTRIGGER_RELEASED == context.mappings[ 1 ].triggers[ 0 ].type );
        ASSERT_TRUE( context.mappings[ 2 ].control == Control( "mouse/leftButton" ) );
        ASSERT_TRUE( "jump" == context.mappings[ 0 ].mappableName );

        CORE::CDataNode other( "Something" );
        ASSERT_FALSE( INPUT::CInputActionMapImporter::Import( other, context, actions, errors ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

void
PerformInputPlayerProfileTests( void )
{GUCEF_TRACE;

    GUCEF::PerformInputPlayerProfileTests();
}
