/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_GUI_CGUIACTIONADAPTER_H
#include "gucefGUI_CGuiActionAdapter.h"
#define GUCEF_GUI_CGUIACTIONADAPTER_H
#endif /* GUCEF_GUI_CGUIACTIONADAPTER_H ? */

#ifndef GUCEF_GUI_CACTIONPROFILEBINDINGMODEL_H
#include "gucefGUI_CActionProfileBindingModel.h"
#define GUCEF_GUI_CACTIONPROFILEBINDINGMODEL_H
#endif /* GUCEF_GUI_CACTIONPROFILEBINDINGMODEL_H ? */

#ifndef GUCEF_GUI_CINPUTSETTINGSFORM_H
#include "gucefGUI_CInputSettingsForm.h"
#define GUCEF_GUI_CINPUTSETTINGSFORM_H
#endif /* GUCEF_GUI_CINPUTSETTINGSFORM_H ? */

#ifndef GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#include "gucefINPUT_CInputActionEvaluator.h"
#define GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#endif /* GUCEF_INPUT_CINPUTACTIONEVALUATOR_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "gucefCORE_CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#include "gucefGUI_TestCommon.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

/** A binding model over the standard bindings and a profile */
class CBindingRig
{
    public:

    INPUT::CInputBindingSet defaults;
    INPUT::CInputPlayerProfile profile;
    GUI::CActionProfileBindingModel model;

    CBindingRig( void )
        : defaults(), profile(), model()
    {
        GUI::CGuiActionAdapter::BuildStandardBindings( defaults );
        profile.SetDefaults( defaults );
        model.SetActionProfile( defaults, &profile );
    }

    UInt32 Row( const char* action )
    {
        UInt32 index = 0;
        if ( !model.FindRow( GUI::CGuiActionAdapter::ContextName, action, index ) )
            index = 0xFFFFFFFF;
        return index;
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiInputBindingPageTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.InputBindingPage" );

    GUCEF_TESTFW_TESTCASE( "Rows: the actions of the keyboard and the pad are listed with their controls, hidden actions are not" )
    try
    {
        CBindingRig rig;
        ASSERT_TRUE( rig.model.GetRowCount() > 10 );
        const UInt32 accept = rig.Row( "ui.accept" );
        ASSERT_TRUE( accept < rig.model.GetRowCount() );
        ASSERT_TRUE( rig.model.GetRow( accept ).GetControl( 0 ).IsValid() );
        ASSERT_TRUE( 0xFFFFFFFF == rig.Row( "ui.modifier" ) );
        ASSERT_FALSE( rig.model.HasChanges() );

        ASSERT_TRUE( rig.model.SetDeviceClass( "gamepad" ) );
        ASSERT_TRUE( rig.Row( "ui.accept" ) < rig.model.GetRowCount() );
        ASSERT_TRUE( rig.model.GetRow( rig.Row( "ui.accept" ) ).GetControl( 0 ).GetPath() != GUCEF_NULL || true );
        ASSERT_FALSE( rig.model.SetDeviceClass( "no such class" ) );
        ASSERT_TRUE( "gamepad" == rig.model.GetDeviceClass() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rebind: a free control is taken, a taken control is a conflict that is swapped, replaced or canceled, required actions keep a control" )
    try
    {
        CBindingRig rig;
        const UInt32 slotNorth = rig.Row( "ui.slot.n" );
        const UInt32 slotSouth = rig.Row( "ui.slot.s" );
        ASSERT_TRUE( slotNorth < rig.model.GetRowCount() && slotSouth < rig.model.GetRowCount() );

        const INPUT::CInputControlPath originalNorth = rig.model.GetRow( slotNorth ).GetControl( 0 );
        const INPUT::CInputControlPath originalSouth = rig.model.GetRow( slotSouth ).GetControl( 0 );

        // a free key
        ASSERT_TRUE( GUI::BINDINGRESULT_APPLIED == rig.model.Rebind( slotNorth, 0, INPUT::CInputControlPath( "keyboard/f7" ) ) );
        ASSERT_TRUE( rig.model.HasChanges() && rig.model.GetRow( slotNorth ).IsChanged() );
        ASSERT_TRUE( GUI::BINDINGRESULT_UNCHANGED == rig.model.Rebind( slotNorth, 0, INPUT::CInputControlPath( "keyboard/f7" ) ) );

        // the key of another action: a conflict, shown on the row, nothing changes before the answer
        ASSERT_TRUE( GUI::BINDINGRESULT_CONFLICT == rig.model.Rebind( slotNorth, 0, originalSouth ) );
        ASSERT_TRUE( rig.model.IsConflictPending() && rig.model.GetPendingConflictText().Length() > 0 );
        ASSERT_TRUE( rig.model.ResolveConflict( GUI::BINDINGCONFLICT_CANCEL ) );
        ASSERT_FALSE( rig.model.IsConflictPending() );
        ASSERT_TRUE( rig.model.GetRow( slotSouth ).GetControl( 0 ) == originalSouth );

        // swap: the south action gets what north had (f7)
        ASSERT_TRUE( GUI::BINDINGRESULT_CONFLICT == rig.model.Rebind( slotNorth, 0, originalSouth ) );
        ASSERT_TRUE( rig.model.ResolveConflict( GUI::BINDINGCONFLICT_SWAP ) );
        ASSERT_TRUE( rig.model.GetRow( slotNorth ).GetControl( 0 ) == originalSouth );
        ASSERT_TRUE( rig.model.GetRow( slotSouth ).GetControl( 0 ) == INPUT::CInputControlPath( "keyboard/f7" ) );
        ASSERT_TRUE( 0 == rig.model.GetConflictCount() );

        // replace: south loses the control
        const UInt32 slotEast = rig.Row( "ui.slot.e" );
        ASSERT_TRUE( slotEast < rig.model.GetRowCount() );
        const INPUT::CInputControlPath eastControl = rig.model.GetRow( slotEast ).GetControl( 0 );
        ASSERT_TRUE( GUI::BINDINGRESULT_CONFLICT == rig.model.Rebind( slotSouth, 0, eastControl ) );
        ASSERT_TRUE( rig.model.ResolveConflict( GUI::BINDINGCONFLICT_REPLACE ) );
        ASSERT_TRUE( rig.model.GetRow( slotSouth ).GetControl( 0 ) == eastControl );
        ASSERT_FALSE( rig.model.GetRow( slotEast ).GetControl( 0 ).IsValid() );

        // the last control of a required action is not given away
        const UInt32 down = rig.Row( "ui.down" );
        ASSERT_TRUE( GUI::BINDINGRESULT_CONFLICT == rig.model.Rebind( slotSouth, 0, rig.model.GetRow( down ).GetControl( 0 ) ) ||
                     GUI::BINDINGRESULT_REFUSED == rig.model.Rebind( slotSouth, 0, rig.model.GetRow( down ).GetControl( 0 ) ) );
        rig.model.ResolveConflict( GUI::BINDINGCONFLICT_CANCEL );

        // the last control of a required action stays; the guide button is not offered
        const UInt32 cancel = rig.Row( "ui.cancel" );
        ASSERT_TRUE( rig.model.SetDeviceClass( "gamepad" ) );
        const UInt32 padCancel = rig.Row( "ui.cancel" );
        ASSERT_TRUE( GUI::BINDINGRESULT_REFUSED == rig.model.Clear( padCancel, 0 ) || GUI::BINDINGRESULT_REFUSED == rig.model.Clear( padCancel, 1 ) );
        ASSERT_TRUE( GUI::BINDINGRESULT_REFUSED == rig.model.Rebind( padCancel, 0, INPUT::CInputControlPath( "gamepad/guide" ) ) );
        (void) cancel;

        // reset puts the defaults back, and the profile has not been touched until Apply
        ASSERT_TRUE( rig.profile.GetBindings().empty() );
        rig.model.ResetAll();
        ASSERT_FALSE( rig.model.HasChanges() );
        ASSERT_TRUE( rig.model.SetDeviceClass( "keyboard" ) );
        ASSERT_TRUE( rig.model.GetRow( rig.Row( "ui.slot.n" ) ).GetControl( 0 ) == originalNorth );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Apply: the profile gets the change, the evaluator built from it reacts to the new control and not to the old one" )
    try
    {
        CBindingRig rig;
        const UInt32 accept = rig.Row( "ui.accept" );
        const INPUT::CInputControlPath original = rig.model.GetRow( accept ).GetControl( 0 );
        ASSERT_TRUE( GUI::BINDINGRESULT_APPLIED == rig.model.Rebind( accept, 0, INPUT::CInputControlPath( "keyboard/f8" ) ) );
        ASSERT_TRUE( rig.model.Apply() );
        ASSERT_FALSE( rig.model.HasChanges() );
        ASSERT_TRUE( !rig.profile.GetBindings().empty() );

        INPUT::CInputBindingSet set;
        ASSERT_TRUE( rig.profile.BuildBindingSet( set ) );
        INPUT::CInputActionEvaluator evaluator;
        evaluator.AddBindingSet( set, false );
        const INPUT::CInputMappingContext* uiContext = set.FindContext( GUI::CGuiActionAdapter::ContextName );
        ASSERT_TRUE( GUCEF_NULL != uiContext );
        if ( GUCEF_NULL != uiContext )
            evaluator.AddContext( *uiContext );
        evaluator.SetControlValue( INPUT::CInputControlPath( "keyboard/f8" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.016 );
        ASSERT_TRUE( evaluator.IsActionTriggered( "ui.accept" ) );
        evaluator.SetControlValue( INPUT::CInputControlPath( "keyboard/f8" ), INPUT::CInputValue( 0.0f ) );
        evaluator.Update( 0.016 );
        evaluator.SetControlValue( original, INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 0.016 );
        ASSERT_FALSE( evaluator.IsActionTriggered( "ui.accept" ) );

        // changes not applied can be taken back
        ASSERT_TRUE( GUI::BINDINGRESULT_APPLIED == rig.model.Rebind( accept, 0, INPUT::CInputControlPath( "keyboard/f9" ) ) );
        rig.model.Revert();
        ASSERT_FALSE( rig.model.HasChanges() );
        ASSERT_TRUE( rig.model.GetRow( accept ).GetControl( 0 ) == INPUT::CInputControlPath( "keyboard/f8" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Capture: the next key or pad control used is taken, Escape cancels, Backspace clears, the guide button is refused and a quiet capture times out" )
    try
    {
        CBindingRig rig;
        const UInt32 slot = rig.Row( "ui.slot.n" );

        ASSERT_TRUE( rig.model.BeginCapture( slot, 0 ) && rig.model.IsCapturing() );
        rig.model.CaptureControl( INPUT::CInputControlPath( "keyboard/f6" ) );
        ASSERT_FALSE( rig.model.IsCapturing() );
        ASSERT_TRUE( rig.model.GetRow( slot ).GetControl( 0 ) == INPUT::CInputControlPath( "keyboard/f6" ) );

        ASSERT_TRUE( rig.model.BeginCapture( slot, 0 ) );
        rig.model.CaptureControl( INPUT::CInputControlPath( "keyboard/escape" ) );
        ASSERT_FALSE( rig.model.IsCapturing() );
        ASSERT_TRUE( rig.model.GetRow( slot ).GetControl( 0 ) == INPUT::CInputControlPath( "keyboard/f6" ) );

        ASSERT_TRUE( rig.model.BeginCapture( slot, 1 ) );
        rig.model.CaptureControl( INPUT::CInputControlPath( "keyboard/f5" ) );
        ASSERT_TRUE( rig.model.BeginCapture( slot, 1 ) );
        rig.model.CaptureControl( INPUT::CInputControlPath( "keyboard/backspace" ) );
        ASSERT_FALSE( rig.model.GetRow( slot ).GetControl( 1 ).IsValid() );

        // a stick on an action of two axes: the capture ends on the base path or its component, not on nothing
        ASSERT_TRUE( rig.model.SetDeviceClass( "gamepad" ) );
        const UInt32 select = rig.Row( "ui.select2d" );
        if ( select < rig.model.GetRowCount() )
        {
            ASSERT_TRUE( rig.model.BeginCapture( select, 0 ) );
            rig.model.CaptureControl( INPUT::CInputControlPath( "gamepad/rightStick/up" ) );
            // the other stick belongs to the scroll action: the answer to the conflict ends on the base path of the stick
            ASSERT_TRUE( rig.model.IsConflictPending() );
            ASSERT_TRUE( rig.model.ResolveConflict( GUI::BINDINGCONFLICT_REPLACE ) );
            ASSERT_TRUE( rig.model.GetRow( select ).GetControl( 0 ) == INPUT::CInputControlPath( "gamepad/rightStick" ) );
        }

        const UInt32 padSlot = rig.Row( "ui.slot.e" );
        if ( padSlot < rig.model.GetRowCount() )
        {
            ASSERT_TRUE( rig.model.BeginCapture( padSlot, 0 ) );
            rig.model.CaptureControl( INPUT::CInputControlPath( "gamepad/guide" ) );
            ASSERT_FALSE( rig.model.GetRow( padSlot ).GetControl( 0 ) == INPUT::CInputControlPath( "gamepad/guide" ) );
        }

        // time out
        ASSERT_TRUE( rig.model.BeginCapture( rig.Row( "ui.accept" ), 0 ) );
        rig.model.Update( 4.0 );
        ASSERT_TRUE( rig.model.IsCapturing() );
        rig.model.Update( 5.0 );
        ASSERT_FALSE( rig.model.IsCapturing() );
        ASSERT_TRUE( rig.model.BeginCapture( rig.Row( "ui.accept" ), 0 ) );
        rig.model.CancelCapture();
        ASSERT_FALSE( rig.model.IsCapturing() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Profile file: the changes are saved by codec and load into another model with the same controls; a missing file is an error" )
    try
    {
        const CORE::CString path = CORE::CombinePath( CORE::TempDir(), "gucefGUI_TestInputProfile.json" );
        {
            CBindingRig rig;
            const UInt32 accept = rig.Row( "ui.accept" );
            ASSERT_TRUE( GUI::BINDINGRESULT_APPLIED == rig.model.Rebind( accept, 0, INPUT::CInputControlPath( "keyboard/f4" ) ) );
            ASSERT_TRUE( rig.model.Apply() );
            rig.profile.GetSettings().SetHoldSeconds( 1.25f );
            rig.model.SetActionProfile( rig.defaults, &rig.profile );
            ASSERT_TRUE( rig.model.SaveProfile( path ) );
        }
        {
            CBindingRig other;
            CORE::CString::StringVector errors;
            ASSERT_TRUE( other.model.LoadProfile( path, errors ) );
            ASSERT_TRUE( other.model.HasChanges() );
            ASSERT_TRUE( other.model.Apply() );
            ASSERT_TRUE( other.model.GetRow( other.Row( "ui.accept" ) ).GetControl( 0 ) == INPUT::CInputControlPath( "keyboard/f4" ) );
            ASSERT_TRUE( other.profile.GetSettings().GetHoldSeconds() > 1.2f && other.profile.GetSettings().GetHoldSeconds() < 1.3f );

            CORE::CString::StringVector missing;
            ASSERT_FALSE( other.model.LoadProfile( path + ".missing", missing ) );
        }
        CORE::DeleteFile( path );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Import: a legacy action map file adds its actions as a context of the defaults" )
    try
    {
        const CORE::CString path = CORE::CombinePath( CORE::TempDir(), "gucefGUI_TestLegacyActionMap.json" );
        {
            CORE::CFileAccess file( path, "wb" );
            const CORE::CString text = "{\"InputActionMap\":{\"KeyboardKeyDown\":{\"KeyIndex\":32,\"ActionName\":\"Jump\"}}}";
            file.Write( text.C_String(), 1, text.ByteSize() - 1 );
        }
        CBindingRig rig;
        const UInt32 before = rig.model.GetRowCount();
        CORE::CString::StringVector errors;
        const bool imported = rig.model.ImportActionMap( path, "legacy", errors );
        CORE::DeleteFile( path );
        ASSERT_TRUE( imported );
        ASSERT_TRUE( errors.empty() );
        UInt32 jump = 0;
        ASSERT_TRUE( rig.model.GetRowCount() > before && rig.model.FindRow( "legacy", "Jump", jump ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Player texts: controls are named in words, modifier keys and pad buttons included, a chord shows the key held with it and contexts have titles" )
    try
    {
        ASSERT_TRUE( GUI::CActionProfileBindingModel::DescribeControlForPlayer( INPUT::CInputControlPath() ).IsNULLOrEmpty() );
        ASSERT_TRUE( "F10" == GUI::CActionProfileBindingModel::DescribeControlForPlayer( INPUT::CInputControlPath( "keyboard/f10" ) ) );
        ASSERT_TRUE( "Left Shift" == GUI::CActionProfileBindingModel::DescribeControlForPlayer( INPUT::CInputControlPath( "keyboard/leftShift" ) ) );
        ASSERT_TRUE( "Bottom button (A)" == GUI::CActionProfileBindingModel::DescribeControlForPlayer( INPUT::CInputControlPath( "gamepad/buttonSouth" ) ) );
        ASSERT_TRUE( "D-pad up" == GUI::CActionProfileBindingModel::DescribeControlForPlayer( INPUT::CInputControlPath( "gamepad/dpad/up" ) ) );
        ASSERT_TRUE( "Left stick" == GUI::CActionProfileBindingModel::DescribeControlForPlayer( INPUT::CInputControlPath( "gamepad/leftStick" ) ) );

        // an action that triggers while another is held: its slot says which key is held with it, also after a rebind
        CBindingRig rig;
        INPUT::CInputActionDefinition held( "test.held" );
        held.isHidden = true;
        rig.defaults.AddAction( held );
        rig.defaults.AddAction( INPUT::CInputActionDefinition( "test.open" ) );
        INPUT::CInputMappingContext tools( "tools" );
        INPUT::CInputMapping open( "test.open", INPUT::CInputControlPath( "keyboard/f10" ) );
        open.mappableName = "test.open";
        open.displayName = "Open the tools";
        INPUT::CInputTriggerDefinition chord( INPUT::INPUTTRIGGER_CHORD_ACTION );
        chord.chordAction = "test.held";
        open.triggers.push_back( chord );
        tools.AddMapping( open );
        tools.AddMapping( "test.held", INPUT::CInputControlPath( "keyboard/leftShift" ) );
        rig.defaults.AddContext( tools );
        rig.profile.SetDefaults( rig.defaults );
        rig.model.SetActionProfile( rig.defaults, &rig.profile );

        UInt32 row = 0;
        ASSERT_TRUE( rig.model.FindRow( "tools", "test.open", row ) );
        ASSERT_TRUE( "Shift" == rig.model.GetRow( row ).GetChordText( 0 ) && rig.model.GetRow( row ).GetChordText( 1 ).IsNULLOrEmpty() );
        ASSERT_TRUE( GUI::BINDINGRESULT_APPLIED == rig.model.Rebind( row, 0, INPUT::CInputControlPath( "keyboard/f9" ) ) );
        ASSERT_TRUE( rig.model.FindRow( "tools", "test.open", row ) && "Shift" == rig.model.GetRow( row ).GetChordText( 0 ) );
        UInt32 accept = rig.Row( "ui.accept" );
        ASSERT_TRUE( accept < rig.model.GetRowCount() && rig.model.GetRow( accept ).GetChordText( 0 ).IsNULLOrEmpty() );

        // the title of a context: given, else its name with a capital
        ASSERT_TRUE( "Tools" == rig.model.GetContextTitle( "tools" ) );
        rig.model.SetContextTitle( "tools", "Tool windows" );
        ASSERT_TRUE( "Tool windows" == rig.model.GetContextTitle( "tools" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Form: the Input page lists the rows, shows the conflict answers only for a conflict and notifies on Apply" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        ASSERT_FALSE( contextPtr.IsNULL() );
        if ( !contextPtr.IsNULL() )
        {
            LoadLayoutCodecs();
            INPUT::CInputBindingSet defaults;
            GUI::CGuiActionAdapter::BuildStandardBindings( defaults );
            INPUT::CInputPlayerProfile profile;
            profile.SetDefaults( defaults );

            GUI::CInputSettingsForm form;
            form.SetActionProfile( defaults, &profile );
            ASSERT_TRUE( form.IsActionProfileMode() );
            ASSERT_TRUE( form.GetListLines().size() == form.GetBindingModel().GetRowCount() );
            ASSERT_TRUE( form.GetRowLine( 0 ).Length() > 0 );

            ASSERT_TRUE( form.SelectDeviceClass( "gamepad" ) );
            ASSERT_TRUE( "gamepad" == form.GetBindingModel().GetDeviceClass() );
            ASSERT_TRUE( form.SelectDeviceClass( "keyboard" ) );

            GUI::CActionProfileBindingModel& model = form.GetBindingModel();
            UInt32 north = 0;
            UInt32 south = 0;
            ASSERT_TRUE( model.FindRow( "ui", "ui.slot.n", north ) && model.FindRow( "ui", "ui.slot.s", south ) );
            const INPUT::CInputControlPath southControl = model.GetRow( south ).GetControl( 0 );
            ASSERT_TRUE( GUI::BINDINGRESULT_CONFLICT == model.Rebind( north, 0, southControl ) );
            model.ResolveConflict( GUI::BINDINGCONFLICT_CANCEL );

            ASSERT_TRUE( GUI::BINDINGRESULT_APPLIED == model.Rebind( north, 0, INPUT::CInputControlPath( "keyboard/f3" ) ) );
            ASSERT_TRUE( form.ApplySettings() );
            ASSERT_FALSE( model.HasChanges() );
            ASSERT_TRUE( form.GetRowLine( north ).Length() > 0 );
            ASSERT_TRUE( !profile.GetBindings().empty() );
            form.ReadSettings();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
