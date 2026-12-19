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

#ifndef GUCEF_INPUT_CINPUTPLAYERPROFILE_H
#define GUCEF_INPUT_CINPUTPLAYERPROFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_INPUT_CINPUTBINDINGSET_H
#include "gucefINPUT_CInputBindingSet.h"
#define GUCEF_INPUT_CINPUTBINDINGSET_H
#endif /* GUCEF_INPUT_CINPUTBINDINGSET_H ? */

#ifndef GUCEF_INPUT_CINPUTBINDINGOVERRIDE_H
#include "gucefINPUT_CInputBindingOverride.h"
#define GUCEF_INPUT_CINPUTBINDINGOVERRIDE_H
#endif /* GUCEF_INPUT_CINPUTBINDINGOVERRIDE_H ? */

#ifndef GUCEF_INPUT_CINPUTBINDINGCONFLICT_H
#include "gucefINPUT_CInputBindingConflict.h"
#define GUCEF_INPUT_CINPUTBINDINGCONFLICT_H
#endif /* GUCEF_INPUT_CINPUTBINDINGCONFLICT_H ? */

#ifndef GUCEF_INPUT_CINPUTPLAYERSETTINGS_H
#include "gucefINPUT_CInputPlayerSettings.h"
#define GUCEF_INPUT_CINPUTPLAYERSETTINGS_H
#endif /* GUCEF_INPUT_CINPUTPLAYERSETTINGS_H ? */

#ifndef GUCEF_INPUT_GAMEPADTYPES_H
#include "gucefINPUT_GamepadTypes.h"
#define GUCEF_INPUT_GAMEPADTYPES_H
#endif /* GUCEF_INPUT_GAMEPADTYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CGamepadMappingDatabase;

/**
 *  What one player changed of the input of an application: the bindings per context, mappable name, device class and
 *  slot, the player settings and the player's own gamepad mapping lines. The defaults stay in the binding set of the
 *  application; BuildContexts() and BuildActions() make what the evaluator gets from the defaults and the changes:
 *
 *  - the contexts named "<context>@<family>" replace, for a pad of that family, the mappings of the same mappable name
 *    and device class of the context, and are not passed on themselves;
 *  - the overrides of the player set or remove the control of a slot;
 *  - with the swap setting the mappings of the accept and cancel actions on the south and east face buttons are swapped;
 *  - hold triggers with holdTimeFromPlayer get the player's hold seconds and press-twice setting, taps and double
 *    presses the player's times when they differ from the defaults, stick and trigger mappings the player's dead zones
 *    and thresholds when they differ from the defaults;
 *  - a mapping without a chord gets a blocker for every chord on the same control in its context.
 *
 *  Files are "<name>.gupinputprofile.<codec>", the last extension selects the codec. A file is applied completely or
 *  not at all: unknown contexts, malformed control paths or mapping lines and conflicts are errors; overrides for
 *  mappable names the defaults do not have are dropped with a log line.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputPlayerProfile : public CORE::CIConfigurable
{
    public:

    typedef GUCEF::vector< CInputBindingOverride >  TBindingOverrideVector;
    typedef GUCEF::vector< CInputBindingConflict >  TBindingConflictVector;
    typedef CString::StringVector                   TStringVector;
    typedef CInputBindingSet::TContextVector        TContextVector;
    typedef CInputBindingSet::TActionVector         TActionVector;

    static const CString FormatName;            /**< "gupinputprofile" */
    static const CString FileExtension;         /**< ".gupinputprofile", followed by the extension of the codec */
    static const CString DefaultCodecName;      /**< "json" */
    static const UInt32 FormatVersion;          /**< 1 */
    static const CString GlobalContextName;     /**< "global": active together with every context */
    static const CString DefaultAcceptAction;   /**< "ui.accept" */
    static const CString DefaultCancelAction;   /**< "ui.cancel" */

    CInputPlayerProfile( void );
    virtual ~CInputPlayerProfile();

    /** The name of the binding set the profile is for, written to the file */
    void SetBindingSetName( const CString& name );
    const CString& GetBindingSetName( void ) const;

    /** The binding set of the application the changes apply to */
    void SetDefaults( const CInputBindingSet& defaults );
    const CInputBindingSet& GetDefaults( void ) const;

    /** The family of the pad of the player, selects the "<context>@<family>" contexts */
    void SetGamepadFamily( const EGamepadFamily family );
    EGamepadFamily GetGamepadFamily( void ) const;

    CInputPlayerSettings& GetSettings( void );
    const CInputPlayerSettings& GetSettings( void ) const;

    /** The actions the swap setting swaps: accept on the south face button, cancel on the east one */
    void SetAcceptCancelActions( const CString& acceptAction, const CString& cancelAction );
    const CString& GetAcceptAction( void ) const;
    const CString& GetCancelAction( void ) const;

    /** Declares two contexts as active at the same time, for the conflict check; a context is always active with itself and with "global" */
    void SetContextsActiveTogether( const CString& contextA, const CString& contextB, const bool together = true );
    bool AreContextsActiveTogether( const CString& contextA, const CString& contextB ) const;

    /**
     *  Sets the control of a slot, an invalid path removes the control of the slot
     *  @return false when the defaults have no mapping of the mappable name in the context, or the control is of another device class
     */
    bool SetBinding( const CString& contextName, const CString& mappableName, const CString& deviceClass, const UInt32 slot, const CInputControlPath& control );

    /** Removes the control of a slot */
    bool ClearBinding( const CString& contextName, const CString& mappableName, const CString& deviceClass, const UInt32 slot );

    const CInputBindingOverride* FindBinding( const CString& contextName, const CString& mappableName, const CString& deviceClass, const UInt32 slot ) const;
    const TBindingOverrideVector& GetBindings( void ) const;

    /**
     *  The control a slot has after the changes
     *  @return false when the slot has no control
     */
    bool GetEffectiveControl( const CString& contextName, const CString& mappableName, const CString& deviceClass, const UInt32 slot, CInputControlPath& control ) const;

    /** Adds a gamepad mapping line of the player, a line for the same GUID is replaced; false for a malformed line */
    bool AddGamepadMapping( const CString& mappingLine );
    bool RemoveGamepadMapping( const CString& guid );
    const TStringVector& GetGamepadMappings( void ) const;

    /** Adds the player's gamepad mapping lines to the database, returns how many were added */
    UInt32 ApplyGamepadMappings( CGamepadMappingDatabase& database ) const;

    void ResetBinding( const CString& contextName, const CString& mappableName, const CString& deviceClass, const UInt32 slot );
    void ResetMappable( const CString& contextName, const CString& mappableName );
    /** Removes the changes of every mappable name that the defaults map to the action */
    void ResetAction( const CString& actionName );
    void ResetContext( const CString& contextName );
    void ResetDeviceClass( const CString& deviceClass );
    void ResetBindings( void );
    void ResetSettings( void );
    void ResetGamepadMappings( void );
    /** The bindings, the settings and the gamepad mappings */
    void ResetAll( void );

    /** The contexts for the evaluator, from the defaults and family set on the profile */
    void BuildContexts( TContextVector& outContexts ) const;

    /** The contexts for the evaluator from the given defaults and family */
    void BuildContexts( const CInputBindingSet& defaults, const EGamepadFamily family, TContextVector& outContexts ) const;

    /** The action definitions of the defaults with the player's hold, tap and double press values */
    void BuildActions( const CInputBindingSet& defaults, TActionVector& outActions ) const;

    /** The actions and contexts for the evaluator from the defaults and family set on the profile */
    bool BuildBindingSet( CInputBindingSet& outBindingSet ) const;

    /**
     *  The conflicts of a mapping in a context with the contexts built from the defaults and the changes
     *  @return the number of conflicts added
     */
    UInt32 FindConflicts( const CString& contextName, const CInputMapping& mapping, TBindingConflictVector& outConflicts ) const;

    /** Every conflict of the contexts built from the defaults and the changes, each pair once */
    UInt32 FindAllConflicts( TBindingConflictVector& outConflicts ) const;

    /** Reads the profile completely or leaves it as it was; the errors are listed */
    bool LoadConfig( const CORE::CDataNode& config, TStringVector& errors );

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Reads a profile from a buffer in the named codec */
    bool LoadFromBuffer( const CORE::CDynamicBuffer& data, const CString& codecName, TStringVector& errors );
    /** Writes the profile to a buffer in the named codec */
    bool SaveToBuffer( CORE::CDynamicBuffer& data, const CString& codecName ) const;

    /** Reads a profile file with the codec selected by the last extension of the file name and remembers the path */
    bool LoadFromFile( const CString& path, TStringVector& errors );
    /** Writes a profile file with the codec selected by the last extension of the file name */
    bool SaveToFile( const CString& path ) const;
    /** Reads the file last read or written again */
    bool ReloadFromFile( TStringVector& errors );
    const CString& GetFilePath( void ) const;

    /** The file name of a profile named so in the given codec, "<name>.gupinputprofile.<codec>" */
    static CString MakeFileName( const CString& name, const CString& codecName = DefaultCodecName );

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::vector< UInt8 > TFlagVector;
    typedef GUCEF::set< CString > TStringSet;

    void BuildContextsFrom( const CInputBindingSet& defaults, const EGamepadFamily family, const TBindingOverrideVector& overrides,
                            TContextVector& outContexts ) const;
    void ApplyPlayerValues( const CInputControlPath& control, CInputActionDefinition::TModifierVector& modifiers,
                            CInputActionDefinition::TTriggerVector& triggers ) const;
    bool ValidateOverride( const CInputBindingOverride& bindingOverride, CString& problem ) const;
    bool IsOverriddenByPriority( const CInputMappingContext& contextA, const CInputMapping& mappingA,
                                 const CInputMappingContext& contextB, const CInputMapping& mappingB ) const;
    bool IsConflict( const CInputMappingContext& contextA, const CInputMapping& mappingA,
                     const CInputMappingContext& contextB, const CInputMapping& mappingB ) const;
    UInt32 FindConflictsIn( const TContextVector& contexts, const CInputMappingContext& context, const CInputMapping& mapping,
                            const CInputMapping* self, TBindingConflictVector& outConflicts ) const;
    UInt32 FindAllConflictsIn( const TContextVector& contexts, TBindingConflictVector& outConflicts ) const;
    void RemoveOverridesIf( const CString* contextName, const CString* mappableName, const CString* deviceClass, const UInt32* slot );
    static bool GetCodec( const CString& name, CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec );
    static CString MakePairKey( const CString& contextA, const CString& contextB );

    CString m_bindingSetName;
    CInputBindingSet m_defaults;
    EGamepadFamily m_family;
    CInputPlayerSettings m_settings;
    CString m_acceptAction;
    CString m_cancelAction;
    TStringSet m_activeTogether;
    TBindingOverrideVector m_overrides;
    TStringVector m_gamepadMappings;
    CString m_filePath;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTPLAYERPROFILE_H ? */
