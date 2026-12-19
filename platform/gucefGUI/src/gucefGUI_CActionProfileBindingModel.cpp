/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H
#include "gucefINPUT_CInputControllerBridge.h"
#define GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H ? */

#ifndef GUCEF_INPUT_CINPUTACTIONMAPIMPORTER_H
#include "gucefINPUT_CInputActionMapImporter.h"
#define GUCEF_INPUT_CINPUTACTIONMAPIMPORTER_H
#endif /* GUCEF_INPUT_CINPUTACTIONMAPIMPORTER_H ? */

#ifndef GUCEF_INPUT_CINPUTBINDINGCONFLICT_H
#include "gucefINPUT_CInputBindingConflict.h"
#define GUCEF_INPUT_CINPUTBINDINGCONFLICT_H
#endif /* GUCEF_INPUT_CINPUTBINDINGCONFLICT_H ? */

#ifndef GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H
#include "gucefGUI_CKeyboardShortcutMap.h"
#define GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H
#endif /* GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H ? */

#include "gucefGUI_CActionProfileBindingModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CActionProfileBindingModel::ChangedEvent = "GUCEF::GUI::CActionProfileBindingModel::ChangedEvent";

const Float32 CActionProfileBindingModel::CaptureTimeoutSeconds = 8.0f;

static const char* const DeviceClassNames[ 4 ] = { "keyboard", "mouse", "gamepad", "touch" };

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A component of a stick and the stick itself (an action of two axes) are one physical control read in two ways. The
 *  two actions of such a pair do not take the control from each other: the host that follows the stick decides.
 */
static bool
IsOverlapOfOneStick( const INPUT::CInputBindingConflict& conflict )
{GUCEF_TRACE;

    if ( conflict.GetControl() == conflict.GetOtherControl() )
        return false;
    if ( conflict.GetContextName() != conflict.GetOtherContextName() )
        return false;
    return ( conflict.GetControl().IsComponent() && conflict.GetControl().GetBasePath() == conflict.GetOtherControl() ) ||
           ( conflict.GetOtherControl().IsComponent() && conflict.GetOtherControl().GetBasePath() == conflict.GetControl() );
}

/*-------------------------------------------------------------------------*/

/** The text with its first letter as a capital */
static CString
WithCapital( const CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() )
        return text;
    return text.SubstrToIndex( 1, true ).Uppercase() + text.CutChars( 1, true );
}

/*-------------------------------------------------------------------------*/

/** The word of a modifier key, either of the pair ("Shift" for both shift keys), empty for another key */
static CString
ModifierKeyWord( INPUT::KeyCode key )
{GUCEF_TRACE;

    switch ( key )
    {
        case INPUT::KEYCODE_LSHIFT:
        case INPUT::KEYCODE_RSHIFT: return "Shift";
        case INPUT::KEYCODE_LCONTROL:
        case INPUT::KEYCODE_RCONTROL: return "Ctrl";
        case INPUT::KEYCODE_LMENU:
        case INPUT::KEYCODE_RMENU: return "Alt";
        case INPUT::KEYCODE_LWIN:
        case INPUT::KEYCODE_RWIN: return "Meta";
        default: return CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  The control that has to be held for a mapping with a chord trigger, as the person reads it ("Shift"): the first control of the
 *  chord action on the device class, a modifier key by its word for either key. Empty when the mapping has no chord.
 */
static CString
ChordTextOf( const INPUT::CInputBindingSet& defaults, const INPUT::CInputMapping& mapping, const CString& deviceClass )
{GUCEF_TRACE;

    for ( size_t t=0; t<mapping.triggers.size(); ++t )
    {
        const INPUT::CInputTriggerDefinition& trigger = mapping.triggers[ t ];
        if ( INPUT::INPUTTRIGGER_CHORD_ACTION != trigger.type || trigger.chordAction.IsNULLOrEmpty() )
            continue;
        const INPUT::CInputBindingSet::TContextVector& contexts = defaults.GetContexts();
        for ( size_t c=0; c<contexts.size(); ++c )
        {
            for ( size_t m=0; m<contexts[ c ].mappings.size(); ++m )
            {
                const INPUT::CInputMapping& chord = contexts[ c ].mappings[ m ];
                if ( chord.actionName != trigger.chordAction || chord.control.GetDevice() != deviceClass )
                    continue;
                INPUT::KeyCode key = INPUT::KEYCODE_UNASSIGNED;
                if ( chord.control.ToKeyCode( key ) && !ModifierKeyWord( key ).IsNULLOrEmpty() )
                    return ModifierKeyWord( key );
                return CActionProfileBindingModel::DescribeControlForPlayer( chord.control );
            }
        }
    }
    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::RegisterEvents( void )
{GUCEF_TRACE;

    ChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CActionProfileBindingModel::CActionProfileBindingModel( void )
    : CORE::CNotifier()
    , INPUT::CIInputControlListener()
    , m_pending()
    , m_profile( GUCEF_NULL )
    , m_captureSource( GUCEF_NULL )
    , m_rows()
    , m_requiredActions()
    , m_deviceClass( "keyboard" )
    , m_status()
    , m_conflictCount( 0 )
    , m_changed( false )
    , m_alwaysChanged( false )
    , m_capturing( false )
    , m_captureRow( 0 )
    , m_captureSlot( 0 )
    , m_captureElapsed( 0.0 )
    , m_conflictPending( false )
    , m_conflictRow( 0 )
    , m_conflictSlot( 0 )
    , m_conflictOtherRow( 0 )
    , m_conflictOtherSlot( 0 )
    , m_conflictControl()
    , m_conflictText()
{GUCEF_TRACE;

    RegisterEvents();
    m_requiredActions.push_back( "ui.accept" );
    m_requiredActions.push_back( "ui.cancel" );
    m_requiredActions.push_back( "ui.up" );
    m_requiredActions.push_back( "ui.down" );
    m_requiredActions.push_back( "ui.left" );
    m_requiredActions.push_back( "ui.right" );
}

/*-------------------------------------------------------------------------*/

CActionProfileBindingModel::~CActionProfileBindingModel()
{GUCEF_TRACE;

    EndCapture();
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::SetActionProfile( const INPUT::CInputBindingSet& defaults, INPUT::CInputPlayerProfile* profile )
{GUCEF_TRACE;

    EndCapture();
    m_conflictPending = false;
    m_profile = profile;
    if ( GUCEF_NULL != profile )
        m_pending = *profile;
    m_pending.SetDefaults( defaults );
    m_changed = false;
    m_alwaysChanged = false;
    m_status.Clear();
    RebuildRows();
    Changed();
}

/*-------------------------------------------------------------------------*/

UInt32
CActionProfileBindingModel::GetDeviceClassCount( void )
{GUCEF_TRACE;

    return 4;
}

/*-------------------------------------------------------------------------*/

const CString&
CActionProfileBindingModel::GetDeviceClassName( UInt32 index )
{GUCEF_TRACE;

    static CString names[ 4 ];
    if ( names[ 0 ].IsNULLOrEmpty() )
        for ( UInt32 i=0; i<4; ++i )
            names[ i ] = DeviceClassNames[ i ];
    return names[ index < 4 ? index : 0 ];
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::SetDeviceClass( const CString& deviceClass )
{GUCEF_TRACE;

    bool known = false;
    for ( UInt32 i=0; i<4; ++i )
        known = known || deviceClass == DeviceClassNames[ i ];
    if ( !known )
        return false;
    if ( deviceClass != m_deviceClass )
    {
        EndCapture();
        m_conflictPending = false;
        m_deviceClass = deviceClass;
        RebuildRows();
        Changed();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CString&
CActionProfileBindingModel::GetDeviceClass( void ) const
{GUCEF_TRACE;

    return m_deviceClass;
}

/*-------------------------------------------------------------------------*/

UInt32
CActionProfileBindingModel::GetRowCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_rows.size();
}

/*-------------------------------------------------------------------------*/

const CActionBindingRow&
CActionProfileBindingModel::GetRow( UInt32 index ) const
{GUCEF_TRACE;

    static const CActionBindingRow emptyRow;
    return index < (UInt32) m_rows.size() ? m_rows[ index ] : emptyRow;
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::FindRow( const CString& contextName, const CString& mappableName, UInt32& index ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_rows.size(); ++i )
    {
        if ( m_rows[ i ].GetContextName() == contextName && m_rows[ i ].GetMappableName() == mappableName )
        {
            index = i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CString
CActionProfileBindingModel::DescribeControl( const INPUT::CInputControlPath& control )
{GUCEF_TRACE;

    if ( !control.IsValid() )
        return INPUT::CInputBindingOverride::UnboundText;
    INPUT::KeyCode key = INPUT::KEYCODE_UNASSIGNED;
    if ( control.ToKeyCode( key ) )
        return CKeyboardShortcutMap::DescribeKey( key );
    CString text = control.GetControl();
    return text.ReplaceChar( '/', ' ' );
}

/*-------------------------------------------------------------------------*/

CString
CActionProfileBindingModel::DescribeControlForPlayer( const INPUT::CInputControlPath& control )
{GUCEF_TRACE;

    if ( !control.IsValid() )
        return CString::Empty;
    INPUT::KeyCode key = INPUT::KEYCODE_UNASSIGNED;
    if ( control.ToKeyCode( key ) )
    {
        const CString modifier = ModifierKeyWord( key );
        if ( modifier.IsNULLOrEmpty() )
            return CKeyboardShortcutMap::DescribeKey( key );
        const bool left = INPUT::KEYCODE_LSHIFT == key || INPUT::KEYCODE_LCONTROL == key || INPUT::KEYCODE_LMENU == key || INPUT::KEYCODE_LWIN == key;
        return ( left ? "Left " : "Right " ) + modifier;
    }

    // the face buttons by where they are, with the letters most pads print on them
    static const char* const named[][ 2 ] = { { "buttonSouth", "Bottom button (A)" }, { "buttonEast", "Right button (B)" },
                                               { "buttonWest", "Left button (X)" }, { "buttonNorth", "Top button (Y)" },
                                               { "leftShoulder", "Left bumper" }, { "rightShoulder", "Right bumper" },
                                               { "leftStickPress", "Left stick press" }, { "rightStickPress", "Right stick press" },
                                               { "dpad", "D-pad" }, { "select", "View" }, { "start", "Menu" }, { "back", "View" } };
    CString text;
    const CString path = control.GetControl();
    CString::StringVector parts = path.ParseElements( '/', false );
    for ( UInt32 p=0; p<(UInt32) parts.size(); ++p )
    {
        CString word;
        for ( UInt32 n=0; n<(UInt32)( sizeof( named ) / sizeof( named[ 0 ] ) ) && word.IsNULLOrEmpty(); ++n )
            if ( parts[ p ] == named[ n ][ 0 ] )
                word = named[ n ][ 1 ];
        if ( word.IsNULLOrEmpty() )
        {
            // camel case as words: leftStick is "left stick"
            const char* c = parts[ p ].C_String();
            for ( ; GUCEF_NULL != c && '\0' != *c; ++c )
            {
                if ( *c >= 'A' && *c <= 'Z' )
                {
                    word += ' ';
                    word += (char) ( *c - 'A' + 'a' );
                }
                else
                    word += *c;
            }
        }
        if ( !text.IsNULLOrEmpty() )
            text += ' ';
        text += word;
    }
    return WithCapital( text );
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::SetContextTitle( const CString& contextName, const CString& title )
{GUCEF_TRACE;

    if ( title.IsNULLOrEmpty() )
        m_contextTitles.erase( contextName );
    else
        m_contextTitles[ contextName ] = title;
}

/*-------------------------------------------------------------------------*/

CString
CActionProfileBindingModel::GetContextTitle( const CString& contextName ) const
{GUCEF_TRACE;

    GUCEF::map< CString, CString >::const_iterator i = m_contextTitles.find( contextName );
    if ( i != m_contextTitles.end() )
        return (*i).second;
    return WithCapital( contextName );
}

/*-------------------------------------------------------------------------*/

UInt32
CActionProfileBindingModel::GetCaptureRow( void ) const
{GUCEF_TRACE;

    return m_captureRow;
}

/*-------------------------------------------------------------------------*/

UInt32
CActionProfileBindingModel::GetCaptureSlot( void ) const
{GUCEF_TRACE;

    return m_captureSlot;
}

/*-------------------------------------------------------------------------*/

CString
CActionProfileBindingModel::GetRowText( UInt32 index ) const
{GUCEF_TRACE;

    if ( index >= (UInt32) m_rows.size() )
        return CString::Empty;
    const CActionBindingRow& row = m_rows[ index ];
    CString text = row.HasConflict() ? CString( "! " ) : CString( "  " );
    text += row.IsConsequential() ? CString( "* " ) : CString( "" );
    text += row.GetDisplayName().IsNULLOrEmpty() ? row.GetMappableName() : row.GetDisplayName();
    for ( UInt32 s=0; s<CActionBindingRow::SlotCount; ++s )
        text += "    " + DescribeControl( row.GetControl( s ) );
    return text;
}

/*-------------------------------------------------------------------------*/

CString
CActionProfileBindingModel::TitleOf( const CString& contextName, const CString& actionName ) const
{GUCEF_TRACE;

    const INPUT::CInputMappingContext* context = m_pending.GetDefaults().FindContext( contextName );
    if ( GUCEF_NULL != context )
    {
        for ( size_t m=0; m<context->mappings.size(); ++m )
            if ( context->mappings[ m ].actionName == actionName && !context->mappings[ m ].displayName.IsNULLOrEmpty() )
                return context->mappings[ m ].displayName;
    }
    return actionName;
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::RebuildRows( void )
{GUCEF_TRACE;

    m_rows.clear();
    const INPUT::CInputBindingSet& defaults = m_pending.GetDefaults();

    INPUT::CInputPlayerProfile::TBindingConflictVector conflicts;
    m_pending.FindAllConflicts( conflicts );
    m_conflictCount = 0;
    for ( size_t k=0; k<conflicts.size(); ++k )
    {
        if ( !IsOverlapOfOneStick( conflicts[ k ] ) )
            ++m_conflictCount;
    }

    const INPUT::CInputBindingSet::TContextVector& contexts = defaults.GetContexts();
    for ( size_t c=0; c<contexts.size(); ++c )
    {
        const INPUT::CInputMappingContext& context = contexts[ c ];
        if ( context.name.HasChar( '@' ) >= 0 )
            continue;

        GUCEF::set< CString > seen;
        for ( size_t m=0; m<context.mappings.size(); ++m )
        {
            const INPUT::CInputMapping& mapping = context.mappings[ m ];
            if ( mapping.mappableName.IsNULLOrEmpty() || seen.find( mapping.mappableName ) != seen.end() )
                continue;
            seen.insert( mapping.mappableName );

            const INPUT::CInputActionDefinition* action = defaults.FindAction( mapping.actionName );
            if ( GUCEF_NULL != action && action->isHidden )
                continue;

            // the default controls of the mappable on this device class, in slot order, with the keys held with them
            GUCEF::vector< INPUT::CInputControlPath > defaultControls;
            GUCEF::vector< CString > chordTexts;
            for ( size_t d=0; d<context.mappings.size(); ++d )
            {
                if ( context.mappings[ d ].mappableName == mapping.mappableName && context.mappings[ d ].control.GetDevice() == m_deviceClass )
                {
                    defaultControls.push_back( context.mappings[ d ].control );
                    chordTexts.push_back( ChordTextOf( defaults, context.mappings[ d ], m_deviceClass ) );
                }
            }

            // a one dimensional action can be given a control of any class that has controls to press
            const bool pressable = ( GUCEF_NULL == action || INPUT::INPUTVALUETYPE_BOOL == action->valueType ) && m_deviceClass != "touch";
            if ( defaultControls.empty() && !pressable )
                continue;

            CActionBindingRow row;
            row.SetContextName( context.name );
            row.SetMappableName( mapping.mappableName );
            row.SetActionName( mapping.actionName );
            row.SetDisplayName( mapping.displayName.IsNULLOrEmpty() ? mapping.mappableName : mapping.displayName );
            row.SetRemappable( GUCEF_NULL == action || action->isRemappable );
            row.SetConsequential( GUCEF_NULL != action && action->isConsequential );
            row.SetRequired( IsRequiredAction( mapping.actionName ) && ( m_deviceClass == "keyboard" || m_deviceClass == "gamepad" ) );

            bool changed = false;
            for ( UInt32 s=0; s<CActionBindingRow::SlotCount; ++s )
            {
                INPUT::CInputControlPath control;
                if ( s < (UInt32) defaultControls.size() )
                {
                    control = defaultControls[ s ];
                    row.SetChordText( s, chordTexts[ s ] );
                }
                const INPUT::CInputBindingOverride* bindingOverride = m_pending.FindBinding( context.name, mapping.mappableName, m_deviceClass, s );
                if ( GUCEF_NULL != bindingOverride )
                {
                    control = bindingOverride->GetControl();
                    changed = true;
                }
                row.SetControl( s, control );
            }
            row.SetChanged( changed );

            // a slot conflicts when another action in a context that is on at the same time has its control
            for ( size_t k=0; k<conflicts.size(); ++k )
            {
                const INPUT::CInputBindingConflict& conflict = conflicts[ k ];
                if ( IsOverlapOfOneStick( conflict ) )
                    continue;
                for ( UInt32 s=0; s<CActionBindingRow::SlotCount; ++s )
                {
                    if ( !row.GetControl( s ).IsValid() )
                        continue;
                    if ( conflict.GetContextName() == context.name && conflict.GetActionName() == mapping.actionName && conflict.GetControl() == row.GetControl( s ) )
                        row.SetConflictText( s, "Also used by " + TitleOf( conflict.GetOtherContextName(), conflict.GetOtherActionName() ) );
                    else
                    if ( conflict.GetOtherContextName() == context.name && conflict.GetOtherActionName() == mapping.actionName && conflict.GetOtherControl() == row.GetControl( s ) )
                        row.SetConflictText( s, "Also used by " + TitleOf( conflict.GetContextName(), conflict.GetActionName() ) );
                }
            }
            m_rows.push_back( row );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::Changed( void )
{GUCEF_TRACE;

    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::SetStatus( const CString& text )
{GUCEF_TRACE;

    m_status = text;
}

/*-------------------------------------------------------------------------*/

const CString&
CActionProfileBindingModel::GetStatusText( void ) const
{GUCEF_TRACE;

    return m_status;
}

/*-------------------------------------------------------------------------*/

UInt32
CActionProfileBindingModel::GetConflictCount( void ) const
{GUCEF_TRACE;

    return m_conflictCount;
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::SetRequiredActions( const TStringVector& actionNames )
{GUCEF_TRACE;

    m_requiredActions = actionNames;
    RebuildRows();
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::IsRequiredAction( const CString& actionName ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_requiredActions.size(); ++i )
        if ( m_requiredActions[ i ] == actionName )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::IsSystemControl( const INPUT::CInputControlPath& control ) const
{GUCEF_TRACE;

    return control.GetBasePathText() == "gamepad/guide";
}

/*-------------------------------------------------------------------------*/

INPUT::CInputControlPath
CActionProfileBindingModel::FitToAction( const CActionBindingRow& row, const INPUT::CInputControlPath& control ) const
{GUCEF_TRACE;

    // a stick or D-pad direction on an action of two axes means the whole control
    const INPUT::CInputActionDefinition* action = m_pending.GetDefaults().FindAction( row.GetActionName() );
    if ( GUCEF_NULL != action && INPUT::INPUTVALUETYPE_AXIS2D == action->valueType && control.IsComponent() )
        return control.GetBasePath();
    return control;
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::Commit( const INPUT::CInputPlayerProfile& trial, const CString& status, bool alwaysChanged )
{GUCEF_TRACE;

    m_pending = trial;
    m_alwaysChanged = m_alwaysChanged || alwaysChanged;
    m_changed = m_alwaysChanged;
    if ( !m_changed )
    {
        // changes that end up on the bindings of the profile are no changes
        if ( GUCEF_NULL == m_profile )
            m_changed = true;
        else
        {
            const INPUT::CInputPlayerProfile::TBindingOverrideVector& a = m_pending.GetBindings();
            const INPUT::CInputPlayerProfile::TBindingOverrideVector& b = m_profile->GetBindings();
            m_changed = a.size() != b.size();
            for ( size_t i=0; !m_changed && i<a.size(); ++i )
                m_changed = a[ i ] != b[ i ];
        }
    }
    m_conflictPending = false;
    RebuildRows();
    SetStatus( status );
    Changed();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::FindOtherRow( const INPUT::CInputBindingConflict& conflict, UInt32& rowIndex, UInt32& slot ) const
{GUCEF_TRACE;

    for ( UInt32 r=0; r<(UInt32) m_rows.size(); ++r )
    {
        const CActionBindingRow& row = m_rows[ r ];
        if ( row.GetContextName() != conflict.GetOtherContextName() || row.GetActionName() != conflict.GetOtherActionName() )
            continue;
        for ( UInt32 s=0; s<CActionBindingRow::SlotCount; ++s )
        {
            if ( row.GetControl( s ).IsValid() && row.GetControl( s ) == conflict.GetOtherControl() )
            {
                rowIndex = r;
                slot = s;
                return true;
            }
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

TBindingResult
CActionProfileBindingModel::Rebind( UInt32 rowIndex, UInt32 slot, const INPUT::CInputControlPath& control )
{GUCEF_TRACE;

    if ( rowIndex >= (UInt32) m_rows.size() || slot >= CActionBindingRow::SlotCount || !control.IsValid() )
        return BINDINGRESULT_REFUSED;
    const CActionBindingRow row = m_rows[ rowIndex ];
    m_conflictPending = false;

    if ( !row.IsRemappable() )
    {
        SetStatus( row.GetDisplayName() + " cannot be changed." );
        Changed();
        return BINDINGRESULT_REFUSED;
    }
    if ( IsSystemControl( control ) )
    {
        SetStatus( DescribeControl( control ) + " belongs to the system and cannot be bound." );
        Changed();
        return BINDINGRESULT_REFUSED;
    }
    const INPUT::CInputControlPath target = FitToAction( row, control );
    if ( row.GetControl( slot ) == target )
    {
        SetStatus( row.GetDisplayName() + " is on " + DescribeControl( target ) + " already." );
        Changed();
        return BINDINGRESULT_UNCHANGED;
    }

    INPUT::CInputPlayerProfile trial = m_pending;
    if ( !trial.SetBinding( row.GetContextName(), row.GetMappableName(), m_deviceClass, slot, target ) )
    {
        SetStatus( DescribeControl( target ) + " cannot be used for " + row.GetDisplayName() + "." );
        Changed();
        return BINDINGRESULT_REFUSED;
    }

    // the controls that the trial gives to another action as well
    INPUT::CInputPlayerProfile::TBindingConflictVector conflicts;
    trial.FindAllConflicts( conflicts );
    for ( size_t k=0; k<conflicts.size(); ++k )
    {
        const INPUT::CInputBindingConflict& found = conflicts[ k ];
        if ( IsOverlapOfOneStick( found ) )
            continue;
        INPUT::CInputBindingConflict normalized;
        if ( found.GetContextName() == row.GetContextName() && found.GetActionName() == row.GetActionName() && found.GetControl() == target )
            normalized = found;
        else
        if ( found.GetOtherContextName() == row.GetContextName() && found.GetOtherActionName() == row.GetActionName() && found.GetOtherControl() == target )
            normalized = INPUT::CInputBindingConflict( found.GetOtherContextName(), found.GetOtherActionName(), found.GetOtherControl(),
                                                       found.GetContextName(), found.GetActionName(), found.GetControl() );
        else
            continue;

        UInt32 otherRow = 0;
        UInt32 otherSlot = 0;
        if ( !FindOtherRow( normalized, otherRow, otherSlot ) )
        {
            SetStatus( DescribeControl( target ) + " is used by " + TitleOf( normalized.GetOtherContextName(), normalized.GetOtherActionName() ) + ", which cannot be changed." );
            Changed();
            return BINDINGRESULT_REFUSED;
        }
        m_conflictPending = true;
        m_conflictRow = rowIndex;
        m_conflictSlot = slot;
        m_conflictOtherRow = otherRow;
        m_conflictOtherSlot = otherSlot;
        m_conflictControl = target;
        m_conflictText = DescribeControl( target ) + " is used by " + TitleOf( normalized.GetOtherContextName(), normalized.GetOtherActionName() ) +
                         " in " + GetContextTitle( normalized.GetOtherContextName() ) + ". Swap the two, use it here only, or cancel.";
        SetStatus( m_conflictText );
        Changed();
        return BINDINGRESULT_CONFLICT;
    }

    Commit( trial, row.GetDisplayName() + " is on " + DescribeControl( target ) + ". Apply keeps it." );
    return BINDINGRESULT_APPLIED;
}

/*-------------------------------------------------------------------------*/

TBindingResult
CActionProfileBindingModel::Clear( UInt32 rowIndex, UInt32 slot )
{GUCEF_TRACE;

    if ( rowIndex >= (UInt32) m_rows.size() || slot >= CActionBindingRow::SlotCount )
        return BINDINGRESULT_REFUSED;
    const CActionBindingRow row = m_rows[ rowIndex ];
    m_conflictPending = false;
    if ( !row.IsRemappable() )
    {
        SetStatus( row.GetDisplayName() + " cannot be changed." );
        Changed();
        return BINDINGRESULT_REFUSED;
    }
    if ( !row.GetControl( slot ).IsValid() )
        return BINDINGRESULT_UNCHANGED;

    if ( row.IsRequired() )
    {
        bool otherBound = false;
        for ( UInt32 s=0; s<CActionBindingRow::SlotCount; ++s )
            otherBound = otherBound || ( s != slot && row.GetControl( s ).IsValid() );
        if ( !otherBound )
        {
            SetStatus( row.GetDisplayName() + " needs a control, or the interface cannot be used." );
            Changed();
            return BINDINGRESULT_REFUSED;
        }
    }
    INPUT::CInputPlayerProfile trial = m_pending;
    if ( !trial.ClearBinding( row.GetContextName(), row.GetMappableName(), m_deviceClass, slot ) )
    {
        SetStatus( row.GetDisplayName() + " cannot be cleared." );
        Changed();
        return BINDINGRESULT_REFUSED;
    }
    Commit( trial, row.GetDisplayName() + " has no control in this place. Apply keeps it." );
    return BINDINGRESULT_APPLIED;
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::IsConflictPending( void ) const
{GUCEF_TRACE;

    return m_conflictPending;
}

/*-------------------------------------------------------------------------*/

CString
CActionProfileBindingModel::GetPendingConflictText( void ) const
{GUCEF_TRACE;

    return m_conflictPending ? m_conflictText : CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::ResolveConflict( TBindingConflictResolution resolution )
{GUCEF_TRACE;

    if ( !m_conflictPending || m_conflictRow >= (UInt32) m_rows.size() || m_conflictOtherRow >= (UInt32) m_rows.size() )
        return false;
    const CActionBindingRow row = m_rows[ m_conflictRow ];
    const CActionBindingRow other = m_rows[ m_conflictOtherRow ];
    const UInt32 slot = m_conflictSlot;
    const UInt32 otherSlot = m_conflictOtherSlot;
    const INPUT::CInputControlPath oldControl = row.GetControl( slot );

    if ( BINDINGCONFLICT_CANCEL == resolution )
    {
        m_conflictPending = false;
        SetStatus( "The binding was not changed." );
        Changed();
        return true;
    }

    INPUT::CInputPlayerProfile trial = m_pending;
    if ( !trial.SetBinding( row.GetContextName(), row.GetMappableName(), m_deviceClass, slot, m_conflictControl ) )
        return false;

    if ( BINDINGCONFLICT_SWAP == resolution )
    {
        const bool done = oldControl.IsValid() ?
            trial.SetBinding( other.GetContextName(), other.GetMappableName(), m_deviceClass, otherSlot, oldControl ) :
            trial.ClearBinding( other.GetContextName(), other.GetMappableName(), m_deviceClass, otherSlot );
        if ( !done )
            return false;
        Commit( trial, row.GetDisplayName() + " and " + other.GetDisplayName() + " swapped controls. Apply keeps it." );
        return true;
    }

    // replace: the other action loses the control, which an action the interface needs cannot do
    if ( other.IsRequired() )
    {
        bool otherBound = false;
        for ( UInt32 s=0; s<CActionBindingRow::SlotCount; ++s )
            otherBound = otherBound || ( s != otherSlot && other.GetControl( s ).IsValid() );
        if ( !otherBound )
        {
            SetStatus( other.GetDisplayName() + " needs a control, or the interface cannot be used. Swap or cancel." );
            Changed();
            return false;
        }
    }
    if ( !trial.ClearBinding( other.GetContextName(), other.GetMappableName(), m_deviceClass, otherSlot ) )
        return false;
    Commit( trial, row.GetDisplayName() + " is on " + DescribeControl( m_conflictControl ) + "; " + other.GetDisplayName() + " has none in that place. Apply keeps it." );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::SetCaptureSource( INPUT::CInputControllerBridge* bridge )
{GUCEF_TRACE;

    EndCapture();
    m_captureSource = bridge;
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::BeginCapture( UInt32 rowIndex, UInt32 slot )
{GUCEF_TRACE;

    if ( rowIndex >= (UInt32) m_rows.size() || slot >= CActionBindingRow::SlotCount || !m_rows[ rowIndex ].IsRemappable() )
        return false;
    m_conflictPending = false;
    m_capturing = true;
    m_captureRow = rowIndex;
    m_captureSlot = slot;
    m_captureElapsed = 0.0;
    if ( GUCEF_NULL != m_captureSource )
        m_captureSource->SetControlListener( this );

    const CString& name = m_rows[ rowIndex ].GetDisplayName();
    if ( m_deviceClass == "keyboard" )
        SetStatus( "Press a key for " + name + " (Escape cancels, Backspace clears)." );
    else
    if ( m_deviceClass == "gamepad" )
        SetStatus( "Press a button or move a stick for " + name + "." );
    else
        SetStatus( "Use the control for " + name + "." );
    Changed();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::EndCapture( void )
{GUCEF_TRACE;

    m_capturing = false;
    if ( GUCEF_NULL != m_captureSource && m_captureSource->GetControlListener() == this )
        m_captureSource->SetControlListener( GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::CancelCapture( void )
{GUCEF_TRACE;

    if ( !m_capturing )
        return;
    EndCapture();
    SetStatus( "The binding was not changed." );
    Changed();
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::IsCapturing( void ) const
{GUCEF_TRACE;

    return m_capturing;
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::Update( Float64 deltaSeconds )
{GUCEF_TRACE;

    if ( !m_capturing )
        return;
    m_captureElapsed += deltaSeconds;
    if ( m_captureElapsed >= (Float64) CaptureTimeoutSeconds )
        CancelCapture();
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::CaptureControl( const INPUT::CInputControlPath& control )
{GUCEF_TRACE;

    if ( !m_capturing || control.GetDevice() != m_deviceClass )
        return;
    const UInt32 rowIndex = m_captureRow;
    const UInt32 slot = m_captureSlot;

    if ( m_deviceClass == "keyboard" )
    {
        if ( control.GetPath() == "keyboard/escape" )
        {
            CancelCapture();
            return;
        }
        if ( control.GetPath() == "keyboard/backspace" )
        {
            EndCapture();
            Clear( rowIndex, slot );
            return;
        }
    }
    if ( IsSystemControl( control ) )
    {
        SetStatus( DescribeControl( control ) + " belongs to the system and cannot be bound." );
        Changed();
        return;
    }
    EndCapture();
    Rebind( rowIndex, slot, control );
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::OnInputControlUsed( const INPUT::CInputControlPath& control )
{GUCEF_TRACE;

    CaptureControl( control );
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::ResetRow( UInt32 rowIndex )
{GUCEF_TRACE;

    if ( rowIndex >= (UInt32) m_rows.size() )
        return;
    const CActionBindingRow row = m_rows[ rowIndex ];
    INPUT::CInputPlayerProfile trial = m_pending;
    for ( UInt32 s=0; s<CActionBindingRow::SlotCount; ++s )
        trial.ResetBinding( row.GetContextName(), row.GetMappableName(), m_deviceClass, s );
    Commit( trial, row.GetDisplayName() + " is back on the controls that came with the program." );
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::ResetContext( const CString& contextName )
{GUCEF_TRACE;

    INPUT::CInputPlayerProfile trial = m_pending;
    trial.ResetContext( contextName );
    Commit( trial, "Every control of " + contextName + " is back on the one that came with the program." );
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::ResetDeviceClass( void )
{GUCEF_TRACE;

    INPUT::CInputPlayerProfile trial = m_pending;
    trial.ResetDeviceClass( m_deviceClass );
    Commit( trial, "Every " + m_deviceClass + " control is back on the one that came with the program." );
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::ResetAll( void )
{GUCEF_TRACE;

    INPUT::CInputPlayerProfile trial = m_pending;
    trial.ResetBindings();
    Commit( trial, "Every control is back on the one that came with the program." );
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::HasChanges( void ) const
{GUCEF_TRACE;

    return m_changed;
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::Apply( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_profile )
        return false;
    *m_profile = m_pending;
    m_changed = false;
    m_alwaysChanged = false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CActionProfileBindingModel::Revert( void )
{GUCEF_TRACE;

    EndCapture();
    m_conflictPending = false;
    if ( GUCEF_NULL != m_profile )
    {
        const INPUT::CInputBindingSet defaults = m_pending.GetDefaults();
        m_pending = *m_profile;
        m_pending.SetDefaults( defaults );
    }
    m_changed = false;
    m_alwaysChanged = false;
    RebuildRows();
    Changed();
}

/*-------------------------------------------------------------------------*/

const INPUT::CInputPlayerProfile&
CActionProfileBindingModel::GetPendingProfile( void ) const
{GUCEF_TRACE;

    return m_pending;
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::SaveProfile( const CString& path )
{GUCEF_TRACE;

    if ( !m_pending.SaveToFile( path ) )
    {
        SetStatus( "The profile cannot be written to " + path + "." );
        Changed();
        return false;
    }
    SetStatus( "The profile is saved in " + path + "." );
    Changed();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::LoadProfile( const CString& path, TStringVector& errors )
{GUCEF_TRACE;

    INPUT::CInputPlayerProfile trial = m_pending;
    if ( !trial.LoadFromFile( path, errors ) )
    {
        SetStatus( "The profile in " + path + " cannot be used" + ( errors.empty() ? CString( "." ) : ": " + errors[ 0 ] ) );
        Changed();
        return false;
    }
    Commit( trial, "The profile of " + path + " is loaded. Apply keeps it.", true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CActionProfileBindingModel::ImportActionMap( const CString& path, const CString& contextName, TStringVector& errors )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    CORE::CDataNode document;
    if ( contextName.IsNULLOrEmpty() || !INPUT::CInputBindingSet::GetCodecForFileName( path, codec ) || !codec->BuildDataTree( &document, path ) )
    {
        errors.push_back( "the file " + path + " cannot be read" );
        SetStatus( "The file " + path + " cannot be read." );
        Changed();
        return false;
    }

    INPUT::CInputMappingContext context( contextName, 0 );
    INPUT::CInputBindingSet::TActionVector actions = m_pending.GetDefaults().GetActions();
    if ( !INPUT::CInputActionMapImporter::Import( document, context, actions, errors ) )
    {
        SetStatus( "The file " + path + " holds no input action map." );
        Changed();
        return false;
    }

    INPUT::CInputBindingSet defaults = m_pending.GetDefaults();
    for ( size_t a=0; a<actions.size(); ++a )
        if ( GUCEF_NULL == defaults.FindAction( actions[ a ].name ) )
            defaults.AddAction( actions[ a ] );
    defaults.AddContext( context );

    INPUT::CInputPlayerProfile trial = m_pending;
    trial.SetDefaults( defaults );
    Commit( trial, "The actions of " + path + " are added as " + contextName + ". Apply keeps them.", true );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
