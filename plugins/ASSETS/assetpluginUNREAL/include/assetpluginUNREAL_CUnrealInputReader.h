/*
 *  assetpluginUNREAL: Enhanced Input actions and mapping contexts as input bindings of gucefINPUT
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CINPUTBINDINGSET_H
#include "gucefINPUT_CInputBindingSet.h"
#define GUCEF_INPUT_CINPUTBINDINGSET_H
#endif /* GUCEF_INPUT_CINPUTBINDINGSET_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the assets of the Enhanced Input plugin of Unreal into the classes of gucefINPUT:
 *
 *  - InputAction: ValueType, bConsumeInput, bTriggerWhenPaused, bReserveAllMappings, AccumulationBehavior, ActionDescription and
 *    the instanced Triggers and Modifiers (sub objects of the package);
 *  - InputMappingContext: the Mappings of the context (or DefaultKeyMappings.Mappings of UE 5.3 and later) with Action, Key,
 *    the Triggers and Modifiers of the mapping and the options of a mapping that a player can rebind. The key becomes a control
 *    path through CUnrealInputKeyTable. The actions that the mappings name are read from their packages and added to the
 *    binding set, so the set is complete and valid by itself (CInputBindingSet::Validate()); an action that is not in the pack
 *    is added as an action without modifiers and triggers whose value type follows the dimension of the controls that name it.
 *
 *  Modifiers: DeadZone, Negate, Scalar, SwizzleAxis, Smooth, ScaleByDeltaTime, ResponseCurveExponential, ResponseCurveUser,
 *  FOVScaling, ToWorldSpace. Triggers: Down, Pressed, Released, Hold, HoldAndRelease, Tap, Pulse, ChordAction, ChordBlocker, Combo.
 *  The values that the editor does not store are the defaults of the classes of the engine, which are the defaults of the
 *  definitions of gucefINPUT. A modifier or trigger class that is none of these is left out and the notes name it.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealInputReader
{
    public:

    /** The package holds the assets, the resolver finds the packages of the actions that a context names */
    CUnrealInputReader( CUnrealPackage& package, const CUnrealObjectPathResolver& resolver );

    ~CUnrealInputReader();

    /**
     *  Reads the InputAction export. The actions that its chord and combo triggers name are added to 'actions' (not the action itself).
     */
    bool ReadAction( UInt32 exportIndex, INPUT::CInputActionDefinition& action, INPUT::CInputBindingSet& actions );

    /**
     *  Reads the InputMappingContext export. Every action that a mapping or a trigger names is added to 'actions'.
     */
    bool ReadContext( UInt32 exportIndex, INPUT::CInputMappingContext& context, INPUT::CInputBindingSet& actions );

    const CORE::CString& GetError( void ) const;

    /** What was left out or changed on the way, once per case */
    const CORE::CString::StringVector& GetNotes( void ) const;

    /** The packages of the actions that were read */
    const ASSETCONVERTER::CAssetReference::TReferenceVector& GetReferences( void ) const;

    /** The number of mappings whose key has no rule in CUnrealInputKeyTable (kept as "unreal/<key>") */
    UInt32 GetUnknownKeyCount( void ) const;

    /** The number of mappings whose key maps to a path that is outside the vocabulary that gucefINPUT binds to a device (the xr keys, ...) */
    UInt32 GetDevicelessKeyCount( void ) const;

    private:

    CUnrealInputReader( const CUnrealInputReader& src );              /**< not implemented */
    CUnrealInputReader& operator=( const CUnrealInputReader& src );   /**< not implemented */

    /** The tagged properties of an export; false when they cannot be read */
    bool ReadProperties( UInt32 exportIndex, const CORE::CString& className, CORE::CDataNode& root );

    /** The sub objects named by an array of object references, as modifiers; the notes name what is left out */
    void ReadModifiers( const CORE::CDataNode* list, INPUT::CInputActionDefinition::TModifierVector& modifiers );

    void ReadTriggers( const CORE::CDataNode* list, INPUT::CInputActionDefinition::TTriggerVector& triggers, INPUT::CInputBindingSet& actions );

    bool ReadModifier( const CORE::CString& className, const CORE::CDataNode& properties, INPUT::CInputModifierDefinition& modifier );

    bool ReadTrigger( const CORE::CString& className, const CORE::CDataNode& properties, INPUT::CInputTriggerDefinition& trigger, INPUT::CInputBindingSet& actions );

    void ReadCurve( const CORE::CDataNode& properties, const char* name, INPUT::CInputModifierDefinition::TCurvePoints& points );

    void ReadMapping( const CORE::CDataNode& mapping, INPUT::CInputMappingContext& context, INPUT::CInputBindingSet& actions );

    /** The name of the action that a reference property names; the action is added to 'actions' when it is not there yet */
    CORE::CString UseAction( const CORE::CDataNode* reference, INPUT::CInputBindingSet& actions );

    void AddNote( const CORE::CString& note );

    void AddReference( const CORE::CString& vfsPath, const CORE::CString& original );

    private:

    CUnrealPackage* m_package;
    const CUnrealObjectPathResolver* m_resolver;
    CORE::CString m_error;
    CORE::CString::StringVector m_notes;
    ASSETCONVERTER::CAssetReference::TReferenceVector m_references;
    CORE::CString::StringSet m_reportedKeys;
    CORE::CString::StringSet m_stubs;       /**< the names of the actions that are not in the pack */
    UInt32 m_unknownKeys;
    UInt32 m_devicelessKeys;
    UInt32 m_depth;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTREADER_H ? */
