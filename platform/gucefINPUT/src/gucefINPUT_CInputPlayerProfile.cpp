/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#include "gucefINPUT_CInputConfigSupport.h"
#define GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#endif /* GUCEF_INPUT_CINPUTCONFIGSUPPORT_H ? */

#ifndef GUCEF_INPUT_CGAMEPADMAPPING_H
#include "gucefINPUT_CGamepadMapping.h"
#define GUCEF_INPUT_CGAMEPADMAPPING_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPING_H ? */

#ifndef GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#include "gucefINPUT_CGamepadMappingDatabase.h"
#define GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H ? */

#include "gucefINPUT_CInputPlayerProfile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

enum EPressKind
{
    PRESSKIND_PRESS = 0 ,
    PRESSKIND_TAP       ,
    PRESSKIND_HOLD      ,
    PRESSKIND_DOUBLE
};

/*-------------------------------------------------------------------------*/

EPressKind
GetPressKind( const CInputMapping& mapping )
{GUCEF_TRACE;

    for ( size_t i=0; i<mapping.triggers.size(); ++i )
    {
        const CInputTriggerDefinition& trigger = mapping.triggers[ i ];
        if ( INPUTTRIGGERKIND_BLOCKER == trigger.kind )
            continue;
        switch ( trigger.type )
        {
            case INPUTTRIGGER_HOLD:
            case INPUTTRIGGER_HOLD_AND_RELEASE: return PRESSKIND_HOLD;
            case INPUTTRIGGER_TAP: return PRESSKIND_TAP;
            case INPUTTRIGGER_DOUBLE_PRESS: return PRESSKIND_DOUBLE;
            default: break;
        }
    }
    return PRESSKIND_PRESS;
}

/*-------------------------------------------------------------------------*/

/** The chord actions of the mapping, sorted and joined, empty without a chord */
CString
GetChordKey( const CInputMapping& mapping )
{GUCEF_TRACE;

    CString::StringSet chords;
    for ( size_t i=0; i<mapping.triggers.size(); ++i )
    {
        const CInputTriggerDefinition& trigger = mapping.triggers[ i ];
        if ( INPUTTRIGGER_CHORD_ACTION == trigger.type && INPUTTRIGGERKIND_BLOCKER != trigger.kind )
            chords.insert( trigger.chordAction );
    }
    CString key;
    for ( CString::StringSet::const_iterator i = chords.begin(); i != chords.end(); ++i )
        key += (*i) + '\n';
    return key;
}

/*-------------------------------------------------------------------------*/

bool
IsSameControl( const CInputControlPath& a, const CInputControlPath& b )
{GUCEF_TRACE;

    if ( a == b )
        return true;
    return a.GetBasePathText() == b.GetBasePathText() && ( !a.IsComponent() || !b.IsComponent() );
}

/*-------------------------------------------------------------------------*/

bool
HasChordBlocker( const CInputMapping& mapping, const CString& chordAction )
{GUCEF_TRACE;

    for ( size_t i=0; i<mapping.triggers.size(); ++i )
    {
        const CInputTriggerDefinition& trigger = mapping.triggers[ i ];
        if ( INPUTTRIGGER_CHORD_ACTION == trigger.type && INPUTTRIGGERKIND_BLOCKER == trigger.kind && trigger.chordAction == chordAction )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
AddChordBlockers( CInputMappingContext& context )
{GUCEF_TRACE;

    const size_t count = context.mappings.size();
    for ( size_t c=0; c<count; ++c )
    {
        const CInputMapping& chorded = context.mappings[ c ];
        for ( size_t t=0; t<chorded.triggers.size(); ++t )
        {
            const CInputTriggerDefinition& trigger = chorded.triggers[ t ];
            if ( INPUTTRIGGER_CHORD_ACTION != trigger.type || INPUTTRIGGERKIND_BLOCKER == trigger.kind || trigger.chordAction.IsNULLOrEmpty() )
                continue;

            const CString chordAction = trigger.chordAction;
            const CInputControlPath control = chorded.control;
            for ( size_t b=0; b<count; ++b )
            {
                CInputMapping& bare = context.mappings[ b ];
                if ( b == c || !IsSameControl( bare.control, control ) || !GetChordKey( bare ).IsNULLOrEmpty() ||
                     bare.actionName == chordAction || HasChordBlocker( bare, chordAction ) )
                    continue;

                CInputTriggerDefinition blocker( INPUTTRIGGER_CHORD_ACTION );
                blocker.kind = INPUTTRIGGERKIND_BLOCKER;
                blocker.chordAction = chordAction;
                bare.triggers.push_back( blocker );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
IsStickControl( const CInputControlPath& control, UInt32& stick )
{GUCEF_TRACE;

    const CString& base = control.GetBasePathText();
    if ( base == "gamepad/leftStick" )
    {
        stick = 0;
        return true;
    }
    if ( base == "gamepad/rightStick" )
    {
        stick = 1;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
IsTriggerControl( const CInputControlPath& control )
{GUCEF_TRACE;

    const CString& base = control.GetBasePathText();
    return base == "gamepad/leftTrigger" || base == "gamepad/rightTrigger";
}

/*-------------------------------------------------------------------------*/

void
CollectSlotIndices( const CInputMappingContext& context, const CString& mappableName, const CString& deviceClass, GUCEF::vector< size_t >& indices )
{GUCEF_TRACE;

    indices.clear();
    for ( size_t i=0; i<context.mappings.size(); ++i )
    {
        const CInputMapping& mapping = context.mappings[ i ];
        if ( mapping.mappableName == mappableName && mapping.control.GetDevice() == deviceClass )
            indices.push_back( i );
    }
}

/*-------------------------------------------------------------------------*/

const CInputMapping*
FindAnyMappingOf( const CInputMappingContext& context, const CString& mappableName )
{GUCEF_TRACE;

    for ( size_t i=0; i<context.mappings.size(); ++i )
        if ( context.mappings[ i ].mappableName == mappableName )
            return &context.mappings[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CInputMappingContext*
FindContextIn( CInputPlayerProfile::TContextVector& contexts, const CString& name )
{GUCEF_TRACE;

    for ( size_t i=0; i<contexts.size(); ++i )
        if ( contexts[ i ].name == name )
            return &contexts[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
ApplyFamilyContext( const CInputMappingContext& familyContext, CInputMappingContext& context )
{GUCEF_TRACE;

    for ( size_t f=0; f<familyContext.mappings.size(); ++f )
    {
        const CInputMapping& familyMapping = familyContext.mappings[ f ];
        if ( familyMapping.mappableName.IsNULLOrEmpty() )
            continue;
        const CString& device = familyMapping.control.GetDevice();
        for ( size_t i=context.mappings.size(); i>0; --i )
        {
            const CInputMapping& mapping = context.mappings[ i-1 ];
            if ( mapping.mappableName == familyMapping.mappableName && mapping.control.GetDevice() == device )
                context.mappings.erase( context.mappings.begin() + ( i-1 ) );
        }
    }
    for ( size_t f=0; f<familyContext.mappings.size(); ++f )
        context.mappings.push_back( familyContext.mappings[ f ] );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CInputPlayerProfile::FormatName = "gupinputprofile";
const CString CInputPlayerProfile::FileExtension = ".gupinputprofile";
const CString CInputPlayerProfile::DefaultCodecName = "json";
const UInt32 CInputPlayerProfile::FormatVersion = 1;
const CString CInputPlayerProfile::GlobalContextName = "global";
const CString CInputPlayerProfile::DefaultAcceptAction = "ui.accept";
const CString CInputPlayerProfile::DefaultCancelAction = "ui.cancel";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputPlayerProfile::CInputPlayerProfile( void )
    : CORE::CIConfigurable()
    , m_bindingSetName()
    , m_defaults()
    , m_family( GAMEPADFAMILY_GENERIC )
    , m_settings()
    , m_acceptAction( DefaultAcceptAction )
    , m_cancelAction( DefaultCancelAction )
    , m_activeTogether()
    , m_overrides()
    , m_gamepadMappings()
    , m_filePath()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputPlayerProfile::~CInputPlayerProfile()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::SetBindingSetName( const CString& name )
{GUCEF_TRACE;

    m_bindingSetName = name;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputPlayerProfile::GetBindingSetName( void ) const
{GUCEF_TRACE;

    return m_bindingSetName;
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::SetDefaults( const CInputBindingSet& defaults )
{GUCEF_TRACE;

    m_defaults = defaults;
}

/*-------------------------------------------------------------------------*/

const CInputBindingSet&
CInputPlayerProfile::GetDefaults( void ) const
{GUCEF_TRACE;

    return m_defaults;
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::SetGamepadFamily( const EGamepadFamily family )
{GUCEF_TRACE;

    m_family = family;
}

/*-------------------------------------------------------------------------*/

EGamepadFamily
CInputPlayerProfile::GetGamepadFamily( void ) const
{GUCEF_TRACE;

    return m_family;
}

/*-------------------------------------------------------------------------*/

CInputPlayerSettings&
CInputPlayerProfile::GetSettings( void )
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

const CInputPlayerSettings&
CInputPlayerProfile::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::SetAcceptCancelActions( const CString& acceptAction, const CString& cancelAction )
{GUCEF_TRACE;

    m_acceptAction = acceptAction;
    m_cancelAction = cancelAction;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputPlayerProfile::GetAcceptAction( void ) const
{GUCEF_TRACE;

    return m_acceptAction;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputPlayerProfile::GetCancelAction( void ) const
{GUCEF_TRACE;

    return m_cancelAction;
}

/*-------------------------------------------------------------------------*/

CString
CInputPlayerProfile::MakePairKey( const CString& contextA, const CString& contextB )
{GUCEF_TRACE;

    if ( contextA < contextB )
        return contextA + '\n' + contextB;
    return contextB + '\n' + contextA;
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::SetContextsActiveTogether( const CString& contextA, const CString& contextB, const bool together )
{GUCEF_TRACE;

    if ( together )
        m_activeTogether.insert( MakePairKey( contextA, contextB ) );
    else
        m_activeTogether.erase( MakePairKey( contextA, contextB ) );
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::AreContextsActiveTogether( const CString& contextA, const CString& contextB ) const
{GUCEF_TRACE;

    if ( contextA == contextB || contextA == GlobalContextName || contextB == GlobalContextName )
        return true;
    return m_activeTogether.find( MakePairKey( contextA, contextB ) ) != m_activeTogether.end();
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::ValidateOverride( const CInputBindingOverride& bindingOverride, CString& problem ) const
{GUCEF_TRACE;

    if ( !bindingOverride.IsUnbound() && bindingOverride.GetControl().GetDevice() != bindingOverride.GetDeviceClass() )
    {
        problem = "the control \"" + bindingOverride.GetControl().GetPath() + "\" is not of the device \"" + bindingOverride.GetDeviceClass() + "\"";
        return false;
    }
    if ( m_defaults.GetContexts().empty() )
        return true;

    const CInputMappingContext* context = m_defaults.FindContext( bindingOverride.GetContextName() );
    if ( GUCEF_NULL == context )
    {
        problem = "the context \"" + bindingOverride.GetContextName() + "\" is not in the binding set";
        return false;
    }
    const CInputMapping* mapping = FindAnyMappingOf( *context, bindingOverride.GetMappableName() );
    if ( GUCEF_NULL == mapping )
    {
        problem = "the context \"" + bindingOverride.GetContextName() + "\" has no mapping named \"" + bindingOverride.GetMappableName() + "\"";
        return false;
    }
    const CInputActionDefinition* action = m_defaults.FindAction( mapping->actionName );
    if ( GUCEF_NULL != action && !action->isRemappable )
    {
        problem = "the action \"" + action->name + "\" cannot be rebound";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::SetBinding( const CString& contextName       ,
                                 const CString& mappableName      ,
                                 const CString& deviceClass       ,
                                 const UInt32 slot                ,
                                 const CInputControlPath& control )
{GUCEF_TRACE;

    const CInputBindingOverride bindingOverride( contextName, mappableName, deviceClass, slot, control );
    CString problem;
    if ( !ValidateOverride( bindingOverride, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputPlayerProfile: cannot bind \"" << mappableName << "\": " << problem );
        return false;
    }
    for ( size_t i=0; i<m_overrides.size(); ++i )
    {
        if ( m_overrides[ i ].IsSameSlot( bindingOverride ) )
        {
            m_overrides[ i ] = bindingOverride;
            return true;
        }
    }
    m_overrides.push_back( bindingOverride );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::ClearBinding( const CString& contextName, const CString& mappableName, const CString& deviceClass, const UInt32 slot )
{GUCEF_TRACE;

    return SetBinding( contextName, mappableName, deviceClass, slot, CInputControlPath() );
}

/*-------------------------------------------------------------------------*/

const CInputBindingOverride*
CInputPlayerProfile::FindBinding( const CString& contextName, const CString& mappableName, const CString& deviceClass, const UInt32 slot ) const
{GUCEF_TRACE;

    const CInputBindingOverride key( contextName, mappableName, deviceClass, slot, CInputControlPath() );
    for ( size_t i=0; i<m_overrides.size(); ++i )
        if ( m_overrides[ i ].IsSameSlot( key ) )
            return &m_overrides[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CInputPlayerProfile::TBindingOverrideVector&
CInputPlayerProfile::GetBindings( void ) const
{GUCEF_TRACE;

    return m_overrides;
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::GetEffectiveControl( const CString& contextName       ,
                                          const CString& mappableName      ,
                                          const CString& deviceClass       ,
                                          const UInt32 slot                ,
                                          CInputControlPath& control       ) const
{GUCEF_TRACE;

    TContextVector contexts;
    BuildContexts( contexts );
    const CInputMappingContext* context = FindContextIn( contexts, contextName );
    if ( GUCEF_NULL == context )
        return false;
    GUCEF::vector< size_t > indices;
    CollectSlotIndices( *context, mappableName, deviceClass, indices );
    if ( slot >= indices.size() )
        return false;
    control = context->mappings[ indices[ slot ] ].control;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::AddGamepadMapping( const CString& mappingLine )
{GUCEF_TRACE;

    CGamepadMapping mapping;
    CString problem;
    if ( !mapping.Parse( mappingLine, &problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputPlayerProfile: the gamepad mapping line cannot be read: " << problem );
        return false;
    }
    RemoveGamepadMapping( mapping.GetGuid() );
    m_gamepadMappings.push_back( mappingLine );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::RemoveGamepadMapping( const CString& guid )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_gamepadMappings.size(); ++i )
    {
        CGamepadMapping mapping;
        if ( mapping.Parse( m_gamepadMappings[ i ] ) && mapping.GetGuid().Equals( guid, false ) )
        {
            m_gamepadMappings.erase( m_gamepadMappings.begin() + i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CInputPlayerProfile::TStringVector&
CInputPlayerProfile::GetGamepadMappings( void ) const
{GUCEF_TRACE;

    return m_gamepadMappings;
}

/*-------------------------------------------------------------------------*/

UInt32
CInputPlayerProfile::ApplyGamepadMappings( CGamepadMappingDatabase& database ) const
{GUCEF_TRACE;

    UInt32 added = 0;
    for ( size_t i=0; i<m_gamepadMappings.size(); ++i )
        if ( database.AddMappingLine( m_gamepadMappings[ i ] ) )
            ++added;
    return added;
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::RemoveOverridesIf( const CString* contextName, const CString* mappableName, const CString* deviceClass, const UInt32* slot )
{GUCEF_TRACE;

    for ( size_t i=m_overrides.size(); i>0; --i )
    {
        const CInputBindingOverride& o = m_overrides[ i-1 ];
        if ( ( GUCEF_NULL == contextName || o.GetContextName() == *contextName ) &&
             ( GUCEF_NULL == mappableName || o.GetMappableName() == *mappableName ) &&
             ( GUCEF_NULL == deviceClass || o.GetDeviceClass() == *deviceClass ) &&
             ( GUCEF_NULL == slot || o.GetSlot() == *slot ) )
        {
            m_overrides.erase( m_overrides.begin() + ( i-1 ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::ResetBinding( const CString& contextName, const CString& mappableName, const CString& deviceClass, const UInt32 slot )
{GUCEF_TRACE;

    RemoveOverridesIf( &contextName, &mappableName, &deviceClass, &slot );
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::ResetMappable( const CString& contextName, const CString& mappableName )
{GUCEF_TRACE;

    RemoveOverridesIf( &contextName, &mappableName, GUCEF_NULL, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::ResetAction( const CString& actionName )
{GUCEF_TRACE;

    const TContextVector& contexts = m_defaults.GetContexts();
    for ( size_t c=0; c<contexts.size(); ++c )
    {
        const CInputMappingContext& context = contexts[ c ];
        for ( size_t m=0; m<context.mappings.size(); ++m )
        {
            const CInputMapping& mapping = context.mappings[ m ];
            if ( mapping.actionName != actionName || mapping.mappableName.IsNULLOrEmpty() )
                continue;

            // a family context changes the mappings of its base context
            CString contextName = context.name;
            Int32 at = contextName.HasChar( '@' );
            if ( at > 0 )
                contextName = contextName.SubstrToIndex( (UInt32) at, true );
            RemoveOverridesIf( &contextName, &mapping.mappableName, GUCEF_NULL, GUCEF_NULL );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::ResetContext( const CString& contextName )
{GUCEF_TRACE;

    RemoveOverridesIf( &contextName, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::ResetDeviceClass( const CString& deviceClass )
{GUCEF_TRACE;

    RemoveOverridesIf( GUCEF_NULL, GUCEF_NULL, &deviceClass, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::ResetBindings( void )
{GUCEF_TRACE;

    m_overrides.clear();
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::ResetSettings( void )
{GUCEF_TRACE;

    m_settings.Reset();
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::ResetGamepadMappings( void )
{GUCEF_TRACE;

    m_gamepadMappings.clear();
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::ResetAll( void )
{GUCEF_TRACE;

    ResetBindings();
    ResetSettings();
    ResetGamepadMappings();
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::ApplyPlayerValues( const CInputControlPath& control                   ,
                                        CInputActionDefinition::TModifierVector& modifiers ,
                                        CInputActionDefinition::TTriggerVector& triggers   ) const
{GUCEF_TRACE;

    UInt32 stick = 0;
    if ( IsStickControl( control, stick ) )
    {
        const CStickResponse& response = m_settings.GetStickResponse( stick );
        for ( size_t i=0; i<modifiers.size(); ++i )
        {
            CInputModifierDefinition& modifier = modifiers[ i ];
            if ( INPUTMODIFIER_STICK_RESPONSE != modifier.type && INPUTMODIFIER_DEADZONE != modifier.type )
                continue;
            if ( response.GetInnerDeadZone() != CStickResponse::DefaultInnerDeadZone )
                modifier.lowerThreshold = response.GetInnerDeadZone();
            if ( response.GetOuterDeadZone() != CStickResponse::DefaultOuterDeadZone )
                modifier.upperThreshold = response.GetOuterDeadZone();
        }
    }
    const bool isTrigger = IsTriggerControl( control );
    if ( isTrigger )
    {
        const CTriggerResponse& response = m_settings.GetTriggerResponse();
        for ( size_t i=0; i<modifiers.size(); ++i )
        {
            CInputModifierDefinition& modifier = modifiers[ i ];
            if ( INPUTMODIFIER_DEADZONE != modifier.type )
                continue;
            if ( response.GetInnerDeadZone() != CTriggerResponse::DefaultInnerDeadZone )
                modifier.lowerThreshold = response.GetInnerDeadZone();
            if ( response.GetOuterDeadZone() != CTriggerResponse::DefaultOuterDeadZone )
                modifier.upperThreshold = response.GetOuterDeadZone();
        }
    }

    for ( size_t i=0; i<triggers.size(); ++i )
    {
        CInputTriggerDefinition& trigger = triggers[ i ];
        if ( INPUTTRIGGERKIND_BLOCKER == trigger.kind || trigger.DependsOnOtherActions() )
            continue;

        if ( isTrigger )
        {
            const CTriggerResponse& response = m_settings.GetTriggerResponse();
            if ( response.GetPressThreshold() != CTriggerResponse::DefaultPressThreshold )
                trigger.actuationThreshold = response.GetPressThreshold();
            if ( response.GetReleaseThreshold() != CTriggerResponse::DefaultReleaseThreshold )
                trigger.releaseThreshold = response.GetReleaseThreshold();
        }

        switch ( trigger.type )
        {
            case INPUTTRIGGER_HOLD:
            case INPUTTRIGGER_HOLD_AND_RELEASE:
            {
                if ( trigger.holdTimeFromPlayer )
                {
                    trigger.holdTimeThreshold *= m_settings.GetHoldSeconds();
                    if ( INPUTTRIGGER_HOLD == trigger.type && m_settings.GetPressTwiceInsteadOfHold() )
                    {
                        trigger.pressTwiceInsteadOfHold = true;
                        trigger.pressTwiceTime = m_settings.GetPressTwiceWindowInMilliseconds() / 1000.0f;
                    }
                }
                break;
            }
            case INPUTTRIGGER_TAP:
            {
                if ( m_settings.GetTapInMilliseconds() != CInputPlayerSettings::DefaultTapInMilliseconds )
                    trigger.tapReleaseTimeThreshold = m_settings.GetTapInMilliseconds() / 1000.0f;
                break;
            }
            case INPUTTRIGGER_DOUBLE_PRESS:
            {
                if ( m_settings.GetDoublePressInMilliseconds() != CInputPlayerSettings::DefaultDoublePressInMilliseconds )
                    trigger.doublePressTime = m_settings.GetDoublePressInMilliseconds() / 1000.0f;
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::BuildContextsFrom( const CInputBindingSet& defaults           ,
                                        const EGamepadFamily family                ,
                                        const TBindingOverrideVector& overrides    ,
                                        TContextVector& outContexts                ) const
{GUCEF_TRACE;

    outContexts.clear();
    const CString familySuffix = CString( "@" ) + GamepadFamilyToString( family );
    const TContextVector& contexts = defaults.GetContexts();
    for ( size_t c=0; c<contexts.size(); ++c )
    {
        if ( contexts[ c ].name.HasChar( '@' ) >= 0 )
            continue;
        outContexts.push_back( contexts[ c ] );
        const CInputMappingContext* familyContext = defaults.FindContext( contexts[ c ].name + familySuffix );
        if ( GUCEF_NULL != familyContext )
            ApplyFamilyContext( *familyContext, outContexts.back() );
    }

    // the slots of the player: removals are marked first so the slot numbers stay those of the defaults
    GUCEF::vector< TFlagVector > removed( outContexts.size() );
    for ( size_t c=0; c<outContexts.size(); ++c )
        removed[ c ].resize( outContexts[ c ].mappings.size(), 0 );

    GUCEF::vector< size_t > indices;
    for ( size_t o=0; o<overrides.size(); ++o )
    {
        const CInputBindingOverride& bindingOverride = overrides[ o ];
        size_t contextIndex = outContexts.size();
        for ( size_t c=0; c<outContexts.size(); ++c )
        {
            if ( outContexts[ c ].name == bindingOverride.GetContextName() )
            {
                contextIndex = c;
                break;
            }
        }
        if ( contextIndex == outContexts.size() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InputPlayerProfile: the binding of \"" << bindingOverride.GetMappableName() << "\" is dropped, the binding set has no context \"" << bindingOverride.GetContextName() << "\"" );
            continue;
        }

        CInputMappingContext& context = outContexts[ contextIndex ];
        CollectSlotIndices( context, bindingOverride.GetMappableName(), bindingOverride.GetDeviceClass(), indices );
        const UInt32 slot = bindingOverride.GetSlot();
        if ( slot < indices.size() )
        {
            if ( bindingOverride.IsUnbound() )
                removed[ contextIndex ][ indices[ slot ] ] = 1;
            else
                context.mappings[ indices[ slot ] ].control = bindingOverride.GetControl();
            continue;
        }
        if ( bindingOverride.IsUnbound() )
            continue;

        const CInputMapping* source = indices.empty() ? FindAnyMappingOf( context, bindingOverride.GetMappableName() ) : &context.mappings[ indices[ 0 ] ];
        if ( GUCEF_NULL == source )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InputPlayerProfile: the binding of \"" << bindingOverride.GetMappableName() << "\" is dropped, the context \"" << bindingOverride.GetContextName() << "\" has no such mapping" );
            continue;
        }
        CInputMapping added = *source;
        if ( added.control.GetDevice() != bindingOverride.GetDeviceClass() || added.control.GetValueDimension() != bindingOverride.GetControl().GetValueDimension() )
            added.modifiers.clear();
        added.control = bindingOverride.GetControl();
        context.mappings.push_back( added );
        removed[ contextIndex ].push_back( 0 );
    }

    const CInputControlPath southButton( "gamepad/buttonSouth" );
    const CInputControlPath eastButton( "gamepad/buttonEast" );
    for ( size_t c=0; c<outContexts.size(); ++c )
    {
        CInputMappingContext& context = outContexts[ c ];
        for ( size_t m=context.mappings.size(); m>0; --m )
            if ( 0 != removed[ c ][ m-1 ] )
                context.mappings.erase( context.mappings.begin() + ( m-1 ) );

        for ( size_t m=0; m<context.mappings.size(); ++m )
        {
            CInputMapping& mapping = context.mappings[ m ];
            if ( m_settings.GetSwapAcceptCancel() )
            {
                if ( mapping.actionName == m_acceptAction && mapping.control == southButton )
                    mapping.control = eastButton;
                else
                if ( mapping.actionName == m_cancelAction && mapping.control == eastButton )
                    mapping.control = southButton;
            }
            ApplyPlayerValues( mapping.control, mapping.modifiers, mapping.triggers );
        }
        AddChordBlockers( context );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::BuildContexts( TContextVector& outContexts ) const
{GUCEF_TRACE;

    BuildContextsFrom( m_defaults, m_family, m_overrides, outContexts );
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::BuildContexts( const CInputBindingSet& defaults, const EGamepadFamily family, TContextVector& outContexts ) const
{GUCEF_TRACE;

    BuildContextsFrom( defaults, family, m_overrides, outContexts );
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerProfile::BuildActions( const CInputBindingSet& defaults, TActionVector& outActions ) const
{GUCEF_TRACE;

    outActions = defaults.GetActions();
    const CInputControlPath noControl;
    for ( size_t i=0; i<outActions.size(); ++i )
        ApplyPlayerValues( noControl, outActions[ i ].modifiers, outActions[ i ].triggers );
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::BuildBindingSet( CInputBindingSet& outBindingSet ) const
{GUCEF_TRACE;

    TActionVector actions;
    TContextVector contexts;
    BuildActions( m_defaults, actions );
    BuildContexts( contexts );

    outBindingSet.Clear();
    for ( size_t i=0; i<actions.size(); ++i )
        outBindingSet.AddAction( actions[ i ] );
    for ( size_t i=0; i<contexts.size(); ++i )
        outBindingSet.AddContext( contexts[ i ] );

    CString problem;
    if ( !outBindingSet.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputPlayerProfile: the built binding set is not valid: " << problem );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::IsOverriddenByPriority( const CInputMappingContext& contextA, const CInputMapping& mappingA,
                                             const CInputMappingContext& contextB, const CInputMapping& mappingB ) const
{GUCEF_TRACE;

    if ( contextA.priority == contextB.priority )
        return false;
    const CInputMapping& higher = contextA.priority > contextB.priority ? mappingA : mappingB;
    const CInputActionDefinition* action = m_defaults.FindAction( higher.actionName );
    return GUCEF_NULL == action || action->consumeInput;
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::IsConflict( const CInputMappingContext& contextA, const CInputMapping& mappingA,
                                 const CInputMappingContext& contextB, const CInputMapping& mappingB ) const
{GUCEF_TRACE;

    if ( mappingA.actionName == mappingB.actionName || !mappingA.control.IsValid() || !mappingB.control.IsValid() )
        return false;
    if ( !IsSameControl( mappingA.control, mappingB.control ) )
        return false;
    if ( !AreContextsActiveTogether( contextA.name, contextB.name ) )
        return false;
    if ( GetChordKey( mappingA ) != GetChordKey( mappingB ) )
        return false;

    const EPressKind kindA = GetPressKind( mappingA );
    const EPressKind kindB = GetPressKind( mappingB );
    if ( ( PRESSKIND_TAP == kindA && PRESSKIND_HOLD == kindB ) || ( PRESSKIND_HOLD == kindA && PRESSKIND_TAP == kindB ) )
        return false;

    if ( contextA.name != contextB.name && IsOverriddenByPriority( contextA, mappingA, contextB, mappingB ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CInputPlayerProfile::FindConflictsIn( const TContextVector& contexts, const CInputMappingContext& context, const CInputMapping& mapping,
                                      const CInputMapping* self, TBindingConflictVector& outConflicts ) const
{GUCEF_TRACE;

    UInt32 found = 0;
    for ( size_t c=0; c<contexts.size(); ++c )
    {
        const CInputMappingContext& other = contexts[ c ];
        for ( size_t m=0; m<other.mappings.size(); ++m )
        {
            const CInputMapping& otherMapping = other.mappings[ m ];
            if ( &otherMapping == self || !IsConflict( context, mapping, other, otherMapping ) )
                continue;
            outConflicts.push_back( CInputBindingConflict( context.name, mapping.actionName, mapping.control,
                                                           other.name, otherMapping.actionName, otherMapping.control ) );
            ++found;
        }
    }
    return found;
}

/*-------------------------------------------------------------------------*/

UInt32
CInputPlayerProfile::FindConflicts( const CString& contextName, const CInputMapping& mapping, TBindingConflictVector& outConflicts ) const
{GUCEF_TRACE;

    TContextVector contexts;
    BuildContexts( contexts );

    CInputMappingContext context( contextName );
    const CInputMappingContext* builtContext = FindContextIn( contexts, contextName );
    if ( GUCEF_NULL != builtContext )
        context.priority = builtContext->priority;
    return FindConflictsIn( contexts, context, mapping, GUCEF_NULL, outConflicts );
}

/*-------------------------------------------------------------------------*/

UInt32
CInputPlayerProfile::FindAllConflictsIn( const TContextVector& contexts, TBindingConflictVector& outConflicts ) const
{GUCEF_TRACE;

    UInt32 found = 0;
    for ( size_t c=0; c<contexts.size(); ++c )
    {
        const CInputMappingContext& context = contexts[ c ];
        for ( size_t m=0; m<context.mappings.size(); ++m )
        {
            const CInputMapping& mapping = context.mappings[ m ];
            for ( size_t oc=c; oc<contexts.size(); ++oc )
            {
                const CInputMappingContext& other = contexts[ oc ];
                for ( size_t om=( oc == c ? m+1 : 0 ); om<other.mappings.size(); ++om )
                {
                    const CInputMapping& otherMapping = other.mappings[ om ];
                    if ( !IsConflict( context, mapping, other, otherMapping ) )
                        continue;
                    outConflicts.push_back( CInputBindingConflict( context.name, mapping.actionName, mapping.control,
                                                                   other.name, otherMapping.actionName, otherMapping.control ) );
                    ++found;
                }
            }
        }
    }
    return found;
}

/*-------------------------------------------------------------------------*/

UInt32
CInputPlayerProfile::FindAllConflicts( TBindingConflictVector& outConflicts ) const
{GUCEF_TRACE;

    TContextVector contexts;
    BuildContexts( contexts );
    return FindAllConflictsIn( contexts, outConflicts );
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::LoadConfig( const CORE::CDataNode& config, TStringVector& errors )
{GUCEF_TRACE;

    const CORE::CDataNode* document = &config;
    if ( !config.IsAttribute( "format" ) && GUCEF_NULL == config.FindChild( "bindings" ) && GUCEF_NULL == config.FindChild( "settings" ) &&
         1 == config.GetNrOfDirectChildNodes() )
    {
        document = config.GetFirstChild();
    }

    const CString format = CInputConfigSupport::ReadString( *document, "format", FormatName );
    if ( format != FormatName )
    {
        errors.push_back( "the document has the format \"" + format + "\" instead of \"" + FormatName + "\"" );
        return false;
    }
    const UInt32 version = CInputConfigSupport::ReadUInt32( *document, "version", FormatVersion );
    if ( version > FormatVersion )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InputPlayerProfile: the document has version " << version << ", this reader knows version " << FormatVersion << ", members it does not know are ignored" );
    }

    const size_t errorCount = errors.size();
    CInputPlayerProfile parsed;
    parsed.m_defaults = m_defaults;
    parsed.m_family = m_family;
    parsed.m_acceptAction = m_acceptAction;
    parsed.m_cancelAction = m_cancelAction;
    parsed.m_activeTogether = m_activeTogether;
    parsed.m_bindingSetName = CInputConfigSupport::ReadString( *document, "bindingSet", m_bindingSetName );
    if ( !m_bindingSetName.IsNULLOrEmpty() && parsed.m_bindingSetName != m_bindingSetName )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "InputPlayerProfile: the profile is for the binding set \"" << parsed.m_bindingSetName << "\", the binding set in use is \"" << m_bindingSetName << "\"" );
    }

    const CORE::CDataNode* settingsNode = document->FindChild( "settings" );
    if ( GUCEF_NULL != settingsNode )
        parsed.m_settings.LoadConfig( *settingsNode );

    const CORE::CDataNode* bindingsNode = document->FindChild( "bindings" );
    if ( GUCEF_NULL != bindingsNode )
    {
        for ( CORE::CDataNode::const_iterator i = bindingsNode->ConstBegin(); i != bindingsNode->ConstEnd(); ++i )
        {
            CInputBindingOverride bindingOverride;
            CString problem;
            if ( !bindingOverride.Deserialize( *(*i), problem ) )
            {
                errors.push_back( problem );
                continue;
            }
            if ( !m_defaults.GetContexts().empty() )
            {
                const CInputMappingContext* context = m_defaults.FindContext( bindingOverride.GetContextName() );
                if ( GUCEF_NULL == context )
                {
                    errors.push_back( "the context \"" + bindingOverride.GetContextName() + "\" of the binding of \"" +
                                      bindingOverride.GetMappableName() + "\" is not in the binding set" );
                    continue;
                }
                if ( GUCEF_NULL == FindAnyMappingOf( *context, bindingOverride.GetMappableName() ) )
                {
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InputPlayerProfile: the binding of \"" << bindingOverride.GetMappableName() << "\" in \"" << bindingOverride.GetContextName() << "\" is dropped, the binding set has no such mapping" );
                    continue;
                }
                if ( !parsed.ValidateOverride( bindingOverride, problem ) )
                {
                    errors.push_back( problem );
                    continue;
                }
            }
            bool replaced = false;
            for ( size_t o=0; o<parsed.m_overrides.size() && !replaced; ++o )
            {
                if ( parsed.m_overrides[ o ].IsSameSlot( bindingOverride ) )
                {
                    parsed.m_overrides[ o ] = bindingOverride;
                    replaced = true;
                }
            }
            if ( !replaced )
                parsed.m_overrides.push_back( bindingOverride );
        }
    }

    TStringVector lines;
    document->GetValuesOfChildByName( "gamepadMappings", lines );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        CGamepadMapping mapping;
        CString problem;
        if ( !mapping.Parse( lines[ i ], &problem ) )
        {
            errors.push_back( "gamepad mapping " + CORE::UInt32ToString( (UInt32) i ) + ": " + problem );
            continue;
        }
        parsed.RemoveGamepadMapping( mapping.GetGuid() );
        parsed.m_gamepadMappings.push_back( lines[ i ] );
    }

    if ( errors.size() == errorCount )
    {
        TContextVector contexts;
        parsed.BuildContexts( contexts );
        TBindingConflictVector conflicts;
        parsed.FindAllConflictsIn( contexts, conflicts );

        // only conflicts that the player's changes make are errors, those of the defaults are the application's
        TContextVector defaultContexts;
        CInputPlayerProfile defaultsOnly;
        defaultsOnly.m_defaults = m_defaults;
        defaultsOnly.m_family = m_family;
        defaultsOnly.m_activeTogether = m_activeTogether;
        defaultsOnly.BuildContexts( defaultContexts );
        TBindingConflictVector defaultConflicts;
        defaultsOnly.FindAllConflictsIn( defaultContexts, defaultConflicts );

        for ( size_t i=0; i<conflicts.size(); ++i )
        {
            const CString text = conflicts[ i ].ToString();
            bool isOfDefaults = false;
            for ( size_t d=0; d<defaultConflicts.size() && !isOfDefaults; ++d )
                isOfDefaults = defaultConflicts[ d ].ToString() == text;
            if ( !isOfDefaults )
                errors.push_back( "conflict: " + text );
        }
    }

    if ( errors.size() != errorCount )
    {
        for ( size_t i=errorCount; i<errors.size(); ++i )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputPlayerProfile: " << errors[ i ] );
        }
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputPlayerProfile: the profile is not applied, the profile in use stays as it was" );
        return false;
    }

    m_bindingSetName = parsed.m_bindingSetName;
    m_settings = parsed.m_settings;
    m_overrides = parsed.m_overrides;
    m_gamepadMappings = parsed.m_gamepadMappings;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    TStringVector errors;
    return LoadConfig( config, errors );
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    if ( !config.SetAttribute( "format", FormatName ) || !config.SetAttribute( "version", FormatVersion ) )
        return false;
    if ( !m_bindingSetName.IsNULLOrEmpty() && !config.SetAttribute( "bindingSet", m_bindingSetName ) )
        return false;

    CORE::CDataNode* settingsNode = config.AddChild( "settings", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == settingsNode )
        return false;
    m_settings.SaveConfig( *settingsNode );

    CORE::CDataNode* bindingsNode = config.AddChild( "bindings", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == bindingsNode )
        return false;
    for ( size_t i=0; i<m_overrides.size(); ++i )
    {
        CORE::CDataNode* node = bindingsNode->AddChild( "binding", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !m_overrides[ i ].Serialize( *node ) )
            return false;
    }

    if ( !m_gamepadMappings.empty() )
        return config.SetValuesOfChildByName( "gamepadMappings", m_gamepadMappings );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::GetCodec( const CString& name, CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec )
{GUCEF_TRACE;

    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( name.Lowercase(), codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::LoadFromBuffer( const CORE::CDynamicBuffer& data, const CString& codecName, TStringVector& errors )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !GetCodec( codecName, codec ) )
    {
        errors.push_back( "no data store codec \"" + codecName + "\" is registered" );
        return false;
    }
    CORE::CDynamicBufferAccess access( data );
    CORE::CDataNode document;
    if ( !codec->BuildDataTree( &document, &access ) )
    {
        errors.push_back( "the document cannot be read with the codec \"" + codecName + "\"" );
        return false;
    }
    return LoadConfig( document, errors );
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::SaveToBuffer( CORE::CDynamicBuffer& data, const CString& codecName ) const
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !GetCodec( codecName, codec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputPlayerProfile: no data store codec \"" << codecName << "\" is registered" );
        return false;
    }
    CORE::CDataNode document;
    if ( !SaveConfig( document ) )
        return false;
    CORE::CDynamicBufferAccess access( data );
    return codec->StoreDataTree( &document, &access );
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::LoadFromFile( const CString& path, TStringVector& errors )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CInputBindingSet::GetCodecForFileName( path, codec ) )
    {
        errors.push_back( "no data store codec is registered for the extension of \"" + path + "\"" );
        return false;
    }
    CORE::CDataNode document;
    if ( !codec->BuildDataTree( &document, path ) )
    {
        errors.push_back( "cannot read the document \"" + path + "\"" );
        return false;
    }
    if ( !LoadConfig( document, errors ) )
        return false;
    m_filePath = path;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::SaveToFile( const CString& path ) const
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CInputBindingSet::GetCodecForFileName( path, codec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputPlayerProfile: no data store codec is registered for the extension of \"" << path << "\"" );
        return false;
    }
    CORE::CDataNode document;
    if ( !SaveConfig( document ) )
        return false;
    return codec->StoreDataTree( &document, path );
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerProfile::ReloadFromFile( TStringVector& errors )
{GUCEF_TRACE;

    if ( m_filePath.IsNULLOrEmpty() )
    {
        errors.push_back( "the profile was not read from a file" );
        return false;
    }
    const CString path = m_filePath;
    return LoadFromFile( path, errors );
}

/*-------------------------------------------------------------------------*/

const CString&
CInputPlayerProfile::GetFilePath( void ) const
{GUCEF_TRACE;

    return m_filePath;
}

/*-------------------------------------------------------------------------*/

CString
CInputPlayerProfile::MakeFileName( const CString& name, const CString& codecName )
{GUCEF_TRACE;

    return name + FileExtension + '.' + codecName;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputPlayerProfile::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString typeName = "GUCEF::INPUT::CInputPlayerProfile";
    return typeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
