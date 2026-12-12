/*
 *  gucefINPUT_TestApp: GUCEF test application for the INPUT module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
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

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#include "TestInputBindingSet.h"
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A set that uses every modifier and trigger type, with non default parameters */
static INPUT::CInputBindingSet
BuildFullSet( void )
{GUCEF_TRACE;

    INPUT::CInputBindingSet set;

    INPUT::CInputActionDefinition move( "Move", INPUT::INPUTVALUETYPE_AXIS2D );
    move.description = "Moves the character";
    move.consumeInput = false;
    move.triggerWhenPaused = true;
    move.reserveAllMappings = true;
    move.accumulation = INPUT::INPUTACCUMULATION_CUMULATIVE;
    for ( int m = 0; m < (int) INPUT::INPUTMODIFIER_COUNT; ++m )
    {
        INPUT::CInputModifierDefinition modifier( (INPUT::TInputModifierType) m );
        modifier.lowerThreshold = 0.125f;
        modifier.upperThreshold = 0.875f;
        modifier.deadZoneType = INPUT::INPUTDEADZONE_UNSCALED_RADIAL;
        modifier.negateX = false;
        modifier.negateY = true;
        modifier.negateZ = false;
        modifier.scalarX = 2.0f;
        modifier.scalarY = 3.0f;
        modifier.scalarZ = 4.0f;
        modifier.swizzleOrder = INPUT::INPUTSWIZZLE_ZXY;
        modifier.smoothTime = 0.25f;
        modifier.exponentX = 2.0f;
        modifier.exponentY = 3.0f;
        modifier.exponentZ = 0.5f;
        modifier.curveX.push_back( INPUT::CInputModifierDefinition::SCurvePoint( 0.0f, 0.0f ) );
        modifier.curveX.push_back( INPUT::CInputModifierDefinition::SCurvePoint( 0.5f, 0.25f ) );
        modifier.curveX.push_back( INPUT::CInputModifierDefinition::SCurvePoint( 1.0f, 1.0f ) );
        modifier.curveY.push_back( INPUT::CInputModifierDefinition::SCurvePoint( 0.0f, 1.0f ) );
        modifier.curveY.push_back( INPUT::CInputModifierDefinition::SCurvePoint( 1.0f, 0.0f ) );
        modifier.curveZ.push_back( INPUT::CInputModifierDefinition::SCurvePoint( 0.25f, 0.75f ) );
        modifier.fovScale = 1.5f;
        modifier.fovScalingType = INPUT::INPUTFOVSCALING_UNSCALED;
        move.modifiers.push_back( modifier );
    }
    for ( int t = 0; t < (int) INPUT::INPUTTRIGGER_COUNT; ++t )
    {
        INPUT::CInputTriggerDefinition trigger( (INPUT::TInputTriggerType) t );
        trigger.kind = INPUT::INPUTTRIGGERKIND_IMPLICIT;
        trigger.actuationThreshold = 0.3f;
        trigger.holdTimeThreshold = 2.5f;
        trigger.isOneShot = true;
        trigger.tapReleaseTimeThreshold = 0.4f;
        trigger.triggerOnStart = false;
        trigger.interval = 0.75f;
        trigger.triggerLimit = 5;
        trigger.chordAction = "Sprint";
        trigger.comboSteps.push_back( INPUT::CInputTriggerDefinition::SComboStep( "Light", 0.25f ) );
        trigger.comboSteps.push_back( INPUT::CInputTriggerDefinition::SComboStep( "Heavy", 0.75f ) );
        trigger.comboCancelActions.push_back( "Dodge" );
        move.triggers.push_back( trigger );
    }
    INPUT::CInputTriggerDefinition blocker( INPUT::INPUTTRIGGER_DOWN );
    blocker.kind = INPUT::INPUTTRIGGERKIND_BLOCKER;
    move.triggers.push_back( blocker );
    set.AddAction( move );

    INPUT::CInputActionDefinition sprint( "Sprint" );
    sprint.triggers.push_back( INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_HOLD ) );
    set.AddAction( sprint );
    set.AddAction( INPUT::CInputActionDefinition( "Light" ) );
    set.AddAction( INPUT::CInputActionDefinition( "Heavy", INPUT::INPUTVALUETYPE_AXIS1D ) );
    set.AddAction( INPUT::CInputActionDefinition( "Dodge", INPUT::INPUTVALUETYPE_AXIS3D ) );

    INPUT::CInputMappingContext context( "Character", -3 );
    INPUT::CInputMapping w( "Move", INPUT::CInputControlPath( "keyboard/w" ) );
    w.modifiers.push_back( INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_SWIZZLE_AXIS ) );
    w.triggers.push_back( INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_PRESSED ) );
    w.mappableName = "MoveForward";
    w.displayName = "Move forward";
    context.AddMapping( w );
    context.AddMapping( "Sprint", INPUT::CInputControlPath( "gamepad/leftStick/up" ) );
    context.AddMapping( "Light", INPUT::CInputControlPath( "mouse/leftButton" ) );
    context.AddMapping( "Heavy", INPUT::CInputControlPath( "mouse/delta/x" ) );
    set.AddContext( context );
    set.AddContext( INPUT::CInputMappingContext( "Empty", 7 ) );
    return set;
}

/*-------------------------------------------------------------------------*/

/** A file name in the temp directory that is not used */
static CORE::CString
TempFileName( const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString path = CORE::TempDir();
    CORE::AppendToPath( path, name );
    return path;
}

/*-------------------------------------------------------------------------*/

/** Writes the set to a file with the codec of the extension and reads it back into another set */
static bool
RoundTripThroughFile( const INPUT::CInputBindingSet& set, const CORE::CString& path, INPUT::CInputBindingSet& result )
{GUCEF_TRACE;

    CORE::DeleteFile( path );
    if ( !set.SaveToFile( path ) || !CORE::FileExists( path ) )
        return false;
    const bool isLoaded = result.LoadFromFile( path );
    CORE::DeleteFile( path );
    return isLoaded;
}

/*-------------------------------------------------------------------------*/

/** Makes the codec for json available when its plugin can be loaded, this does not make a test depend on it */
static bool
TryLoadJsonCodec( void )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( INPUT::CInputBindingSet::GetCodecForFileName( "a.gupinput.json", codec ) )
        return true;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true ) ||
        pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true );
    return INPUT::CInputBindingSet::GetCodecForFileName( "a.gupinput.json", codec );
}

/*-------------------------------------------------------------------------*/

void
PerformInputBindingSetTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefINPUT.BindingSet" );

    GUCEF_TESTFW_TESTCASE( "File name: two extensions, the last one names the codec" )
    try
    {
        ASSERT_TRUE( "controls.gupinput.json" == INPUT::CInputBindingSet::MakeFileName( "controls" ) );
        ASSERT_TRUE( "controls.gupinput.dnc" == INPUT::CInputBindingSet::MakeFileName( "controls", "dnc" ) );
        ASSERT_TRUE( "gupinput" == INPUT::CInputBindingSet::FormatName );
        ASSERT_TRUE( ".gupinput" == INPUT::CInputBindingSet::FileExtension );
        ASSERT_TRUE( "json" == INPUT::CInputBindingSet::DefaultCodecName );

        CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
        // the binary data node codec is always built in
        ASSERT_TRUE( INPUT::CInputBindingSet::GetCodecForFileName( INPUT::CInputBindingSet::MakeFileName( "controls", "dnc" ), codec ) );
        ASSERT_FALSE( codec.IsNULL() );
        ASSERT_TRUE( INPUT::CInputBindingSet::GetCodecForFileName( "dir/Controls.GUPINPUT.DNC", codec ) );
        ASSERT_FALSE( INPUT::CInputBindingSet::GetCodecForFileName( "controls.gupinput.nosuchcodec", codec ) );
        ASSERT_FALSE( INPUT::CInputBindingSet::GetCodecForFileName( "controls", codec ) );
        ASSERT_FALSE( INPUT::CInputBindingSet::GetCodecForFileName( "", codec ) );

        INPUT::CInputBindingSet set;
        ASSERT_FALSE( set.SaveToFile( TempFileName( "gucefINPUT_test.gupinput.nosuchcodec" ) ) );
        ASSERT_FALSE( set.LoadFromFile( TempFileName( "gucefINPUT_test.gupinput.nosuchcodec" ) ) );
        ASSERT_FALSE( set.LoadFromFile( TempFileName( "gucefINPUT_test_missing.gupinput.dnc" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Document: every member of a set survives a data node round trip" )
    try
    {
        const INPUT::CInputBindingSet set = BuildFullSet();
        CORE::CString problem;
        ASSERT_TRUE( set.Validate( problem ) );

        CORE::CDataNode document;
        ASSERT_TRUE( set.SaveConfig( document ) );
        ASSERT_TRUE( "gupinput" == document.GetAttributeValueOrChildValueByName( "format" ).AsString() );

        INPUT::CInputBindingSet loaded;
        ASSERT_TRUE( loaded.LoadConfig( document ) );
        ASSERT_TRUE( 5 == loaded.GetActions().size() && 2 == loaded.GetContexts().size() );
        ASSERT_TRUE( set == loaded );

        const INPUT::CInputActionDefinition* move = loaded.FindAction( "Move" );
        ASSERT_TRUE( GUCEF_NULL != move );
        ASSERT_TRUE( (size_t) INPUT::INPUTMODIFIER_COUNT == move->modifiers.size() );
        ASSERT_TRUE( (size_t) INPUT::INPUTTRIGGER_COUNT + 1 == move->triggers.size() );
        ASSERT_TRUE( INPUT::INPUTVALUETYPE_AXIS2D == move->valueType && !move->consumeInput && move->triggerWhenPaused && move->reserveAllMappings );
        ASSERT_TRUE( INPUT::INPUTACCUMULATION_CUMULATIVE == move->accumulation );
        ASSERT_TRUE( "Moves the character" == move->description );
        ASSERT_TRUE( INPUT::INPUTTRIGGERKIND_BLOCKER == move->triggers.back().kind );

        const INPUT::CInputMappingContext* context = loaded.FindContext( "Character" );
        ASSERT_TRUE( GUCEF_NULL != context && -3 == context->priority && 4 == context->mappings.size() );
        ASSERT_TRUE( "MoveForward" == context->mappings[ 0 ].mappableName && "Move forward" == context->mappings[ 0 ].displayName );
        ASSERT_TRUE( "keyboard/w" == context->mappings[ 0 ].control.GetPath() );

        // a change in a member makes the sets differ
        INPUT::CInputBindingSet changed = BuildFullSet();
        INPUT::CInputActionDefinition sprint( "Sprint" );
        changed.AddAction( sprint );
        ASSERT_TRUE( changed != set );
        ASSERT_TRUE( 5 == changed.GetActions().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Document: the data node can be the document or hold it as its only child" )
    try
    {
        const INPUT::CInputBindingSet set = BuildFullSet();
        CORE::CDataNode document;
        ASSERT_TRUE( set.SaveConfig( document ) );

        CORE::CDataNode wrapper;
        CORE::CDataNode* child = wrapper.AddChild( "gupinput" );
        ASSERT_TRUE( GUCEF_NULL != child );
        ASSERT_TRUE( set.SaveConfig( *child ) );

        INPUT::CInputBindingSet loaded;
        ASSERT_TRUE( loaded.LoadConfig( wrapper ) );
        ASSERT_TRUE( set == loaded );

        // an empty set is a valid set
        INPUT::CInputBindingSet empty;
        CORE::CDataNode emptyDocument;
        ASSERT_TRUE( empty.SaveConfig( emptyDocument ) );
        INPUT::CInputBindingSet fromEmpty = BuildFullSet();
        ASSERT_TRUE( fromEmpty.LoadConfig( emptyDocument ) );
        ASSERT_TRUE( 0 == fromEmpty.GetActions().size() && 0 == fromEmpty.GetContexts().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Document: a document that cannot be read leaves the set as it was" )
    try
    {
        const INPUT::CInputBindingSet original = BuildFullSet();
        INPUT::CInputBindingSet set = original;

        // another format
        CORE::CDataNode otherFormat;
        ASSERT_TRUE( original.SaveConfig( otherFormat ) );
        ASSERT_TRUE( otherFormat.SetAttribute( "format", "somethingelse" ) );
        ASSERT_FALSE( set.LoadConfig( otherFormat ) );
        ASSERT_TRUE( set == original );

        // two actions with one name
        CORE::CDataNode duplicate;
        ASSERT_TRUE( original.SaveConfig( duplicate ) );
        CORE::CDataNode* actions = duplicate.FindChild( "actions" );
        ASSERT_TRUE( GUCEF_NULL != actions );
        CORE::CDataNode::iterator first = actions->Begin();
        CORE::CDataNode::iterator second = first;
        ++second;
        ASSERT_TRUE( second != actions->End() );
        ASSERT_TRUE( (*second)->SetAttribute( "name", (*first)->GetAttributeValueOrChildValueByName( "name" ).AsString() ) );
        ASSERT_FALSE( set.LoadConfig( duplicate ) );
        ASSERT_TRUE( set == original );

        // an action without a name
        CORE::CDataNode nameless;
        ASSERT_TRUE( original.SaveConfig( nameless ) );
        CORE::CDataNode* namelessActions = nameless.FindChild( "actions" );
        ASSERT_TRUE( GUCEF_NULL != namelessActions );
        ASSERT_TRUE( (*namelessActions->Begin())->SetAttribute( "name", "" ) );
        ASSERT_FALSE( set.LoadConfig( nameless ) );
        ASSERT_TRUE( set == original );

        // a trigger of a type that does not exist
        CORE::CDataNode badTrigger;
        ASSERT_TRUE( original.SaveConfig( badTrigger ) );
        CORE::CDataNode* badActions = badTrigger.FindChild( "actions" );
        ASSERT_TRUE( GUCEF_NULL != badActions );
        CORE::CDataNode* triggers = (*badActions->Begin())->FindChild( "triggers" );
        ASSERT_TRUE( GUCEF_NULL != triggers && triggers->GetNrOfDirectChildNodes() > 0 );
        ASSERT_TRUE( (*triggers->Begin())->SetAttribute( "type", "noSuchTrigger" ) );
        ASSERT_FALSE( set.LoadConfig( badTrigger ) );
        ASSERT_TRUE( set == original );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Document: a newer version is read and the members it does not know are ignored" )
    try
    {
        const INPUT::CInputBindingSet original = BuildFullSet();
        CORE::CDataNode document;
        ASSERT_TRUE( original.SaveConfig( document ) );
        ASSERT_TRUE( document.SetAttribute( "version", INPUT::CInputBindingSet::FormatVersion + 5 ) );
        ASSERT_TRUE( GUCEF_NULL != document.AddChild( "someFutureMember" ) );

        INPUT::CInputBindingSet loaded;
        ASSERT_TRUE( loaded.LoadConfig( document ) );
        ASSERT_TRUE( original == loaded );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Validate: names that are empty or used twice and mappings of actions that do not exist" )
    try
    {
        CORE::CString problem;

        INPUT::CInputBindingSet unknownAction;
        INPUT::CInputMappingContext context( "Character" );
        context.AddMapping( "NoSuchAction", INPUT::CInputControlPath( "keyboard/w" ) );
        unknownAction.AddContext( context );
        ASSERT_FALSE( unknownAction.Validate( problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        CORE::CDataNode document;
        ASSERT_FALSE( unknownAction.SaveConfig( document ) );

        INPUT::CInputBindingSet nameless;
        nameless.AddAction( INPUT::CInputActionDefinition( "" ) );
        ASSERT_FALSE( nameless.Validate( problem ) );

        INPUT::CInputBindingSet nonameContext;
        nonameContext.AddContext( INPUT::CInputMappingContext( "" ) );
        ASSERT_FALSE( nonameContext.Validate( problem ) );

        // adding under a name that is present replaces
        INPUT::CInputBindingSet replace;
        replace.AddAction( INPUT::CInputActionDefinition( "Jump" ) );
        replace.AddAction( INPUT::CInputActionDefinition( "Jump", INPUT::INPUTVALUETYPE_AXIS1D ) );
        ASSERT_TRUE( 1 == replace.GetActions().size() );
        ASSERT_TRUE( INPUT::INPUTVALUETYPE_AXIS1D == replace.FindAction( "Jump" )->valueType );
        replace.AddContext( INPUT::CInputMappingContext( "A", 1 ) );
        replace.AddContext( INPUT::CInputMappingContext( "A", 2 ) );
        ASSERT_TRUE( 1 == replace.GetContexts().size() && 2 == replace.FindContext( "A" )->priority );
        ASSERT_TRUE( GUCEF_NULL == replace.FindAction( "Other" ) && GUCEF_NULL == replace.FindContext( "Other" ) );
        ASSERT_TRUE( replace.Validate( problem ) );
        replace.Clear();
        ASSERT_TRUE( 0 == replace.GetActions().size() && 0 == replace.GetContexts().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "File: round trip through the binary data node codec, selected by the last extension" )
    try
    {
        const INPUT::CInputBindingSet set = BuildFullSet();
        INPUT::CInputBindingSet loaded;
        const CORE::CString path = TempFileName( INPUT::CInputBindingSet::MakeFileName( "gucefINPUT_test_roundtrip", "dnc" ) );
        ASSERT_TRUE( RoundTripThroughFile( set, path, loaded ) );
        ASSERT_TRUE( set == loaded );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "File: the codec that is registered for json writes and reads the default text form" )
    try
    {
        if ( !TryLoadJsonCodec() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestInputBindingSet: no codec is registered for json, the case is limited to the registry lookup" );
            CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
            ASSERT_FALSE( INPUT::CInputBindingSet::GetCodecForFileName( INPUT::CInputBindingSet::MakeFileName( "controls" ), codec ) );
        }
        else
        {
            const INPUT::CInputBindingSet set = BuildFullSet();
            INPUT::CInputBindingSet loaded;
            const CORE::CString path = TempFileName( INPUT::CInputBindingSet::MakeFileName( "gucefINPUT_test_roundtrip" ) );
            ASSERT_TRUE( RoundTripThroughFile( set, path, loaded ) );
            ASSERT_TRUE( set == loaded );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "File: a document from one codec loads into the same set as from another" )
    try
    {
        // the codecs that can hold a tree of nodes with attributes give the same set back, they are walked by their extension
        const char* extensions[] = { "dnc", "json" };
        const INPUT::CInputBindingSet set = BuildFullSet();
        UInt32 codecsTried = 0;
        for ( size_t i=0; i<sizeof(extensions)/sizeof(extensions[0]); ++i )
        {
            const CORE::CString name = INPUT::CInputBindingSet::MakeFileName( "gucefINPUT_test_each", extensions[ i ] );
            CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
            if ( !INPUT::CInputBindingSet::GetCodecForFileName( name, codec ) )
                continue;

            // a codec that cannot hold the document at all is not a failure of the set, the ones that can have to give the same set back
            INPUT::CInputBindingSet loaded;
            const CORE::CString path = TempFileName( name );
            if ( RoundTripThroughFile( set, path, loaded ) )
            {
                ASSERT_TRUE( set == loaded );
                ++codecsTried;
            }
        }
        ASSERT_TRUE( codecsTried >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

void
PerformInputBindingSetTests( void )
{
    GUCEF::PerformInputBindingSetTests();
}
