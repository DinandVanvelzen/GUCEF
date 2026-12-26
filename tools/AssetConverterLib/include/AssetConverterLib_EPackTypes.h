/*
 *  AssetConverterLib: the enumerations of the pack projects and pack builds, with their texts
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

#ifndef ASSETCONVERTERLIB_EPACKTYPES_H
#define ASSETCONVERTERLIB_EPACKTYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What an item of a pack project needs before it can be built  */
enum EPackItemStatus
{
    PACKITEMSTATUS_OPEN = 0 ,   /**< "open": no source is chosen */
    PACKITEMSTATUS_LINKED ,   /**< "linked": the source is traced, steps are still to run */
    PACKITEMSTATUS_READY ,   /**< "ready": every result exists for every variant */
    PACKITEMSTATUS_CHANGED ,   /**< "changed": the original differs from the recorded digest */
    PACKITEMSTATUS_UNAVAILABLE ,   /**< "unavailable": the source is not on this machine and cannot be fetched */
    PACKITEMSTATUS_BLOCKED ,   /**< "blocked": a codec or a cooker is missing */

    PACKITEMSTATUS_COUNT
};
typedef enum EPackItemStatus TPackItemStatus;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
ASSETCONVERTERLIB_PUBLIC_CPP const char* PackItemStatusToString( EPackItemStatus value );

/** The value of a text; false, with nothing changed, for a text that no value has */
ASSETCONVERTERLIB_PUBLIC_CPP bool PackItemStatusFromString( const CORE::CString& text, EPackItemStatus& value );

/*-------------------------------------------------------------------------*/

/** The form of an asset that a link picks  */
enum EPackAssetStage
{
    PACKASSETSTAGE_ORIGINAL = 0 ,   /**< "original": the file as it came */
    PACKASSETSTAGE_INTERMEDIATE ,   /**< "intermediate": the engine neutral form that the converter made */
    PACKASSETSTAGE_COOKED ,   /**< "cooked": the files made for one engine */

    PACKASSETSTAGE_COUNT
};
typedef enum EPackAssetStage TPackAssetStage;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
ASSETCONVERTERLIB_PUBLIC_CPP const char* PackAssetStageToString( EPackAssetStage value );

/** The value of a text; false, with nothing changed, for a text that no value has */
ASSETCONVERTERLIB_PUBLIC_CPP bool PackAssetStageFromString( const CORE::CString& text, EPackAssetStage& value );

/*-------------------------------------------------------------------------*/

/** What a mount of a pack project stands for  */
enum EPackMountKind
{
    PACKMOUNTKIND_ASSET_STORE = 0 ,   /**< "assetStore": an asset store */
    PACKMOUNTKIND_FOLDER ,   /**< "folder": a folder */

    PACKMOUNTKIND_COUNT
};
typedef enum EPackMountKind TPackMountKind;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
ASSETCONVERTERLIB_PUBLIC_CPP const char* PackMountKindToString( EPackMountKind value );

/** The value of a text; false, with nothing changed, for a text that no value has */
ASSETCONVERTERLIB_PUBLIC_CPP bool PackMountKindFromString( const CORE::CString& text, EPackMountKind& value );

/*-------------------------------------------------------------------------*/

/** How an output is protected, from the least to the most  */
enum EPackProtection
{
    PACKPROTECTION_OPEN = 0 ,   /**< "open": no signature and no encryption */
    PACKPROTECTION_SIGNED ,   /**< "signed": changes are detected */
    PACKPROTECTION_PROTECTED ,   /**< "protected": signed and encrypted */
    PACKPROTECTION_PROTECTED_HIDDEN ,   /**< "protectedHidden": signed and encrypted, and the list of files cannot be read */

    PACKPROTECTION_COUNT
};
typedef enum EPackProtection TPackProtection;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
ASSETCONVERTERLIB_PUBLIC_CPP const char* PackProtectionToString( EPackProtection value );

/** The value of a text; false, with nothing changed, for a text that no value has */
ASSETCONVERTERLIB_PUBLIC_CPP bool PackProtectionFromString( const CORE::CString& text, EPackProtection& value );

/*-------------------------------------------------------------------------*/

/** The state of a step of a plan or a running build  */
enum EPackBuildStepState
{
    PACKBUILDSTEPSTATE_EXISTS = 0 ,   /**< "exists": the result is there */
    PACKBUILDSTEPSTATE_WILL_RUN ,   /**< "willRun": the step runs in the build */
    PACKBUILDSTEPSTATE_STALE ,   /**< "stale": there is a result that no longer fits */
    PACKBUILDSTEPSTATE_RUNNING ,   /**< "running": the step runs */
    PACKBUILDSTEPSTATE_DONE ,   /**< "done": the step ran in this build */
    PACKBUILDSTEPSTATE_FAILED ,   /**< "failed": the step failed */
    PACKBUILDSTEPSTATE_SKIPPED ,   /**< "skipped": a step that this one needs failed */
    PACKBUILDSTEPSTATE_MISSING_SOURCE ,   /**< "missingSource": there is no source */
    PACKBUILDSTEPSTATE_BLOCKED ,   /**< "blocked": a codec or a cooker is missing */

    PACKBUILDSTEPSTATE_COUNT
};
typedef enum EPackBuildStepState TPackBuildStepState;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
ASSETCONVERTERLIB_PUBLIC_CPP const char* PackBuildStepStateToString( EPackBuildStepState value );

/** The value of a text; false, with nothing changed, for a text that no value has */
ASSETCONVERTERLIB_PUBLIC_CPP bool PackBuildStepStateFromString( const CORE::CString& text, EPackBuildStepState& value );

/*-------------------------------------------------------------------------*/

/** How grave a problem is  */
enum EPackProblemSeverity
{
    PACKPROBLEMSEVERITY_NOTE = 0 ,   /**< "note": information */
    PACKPROBLEMSEVERITY_WARNING ,   /**< "warning": the output is made */
    PACKPROBLEMSEVERITY_ERROR ,   /**< "error": the output is not made */

    PACKPROBLEMSEVERITY_COUNT
};
typedef enum EPackProblemSeverity TPackProblemSeverity;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
ASSETCONVERTERLIB_PUBLIC_CPP const char* PackProblemSeverityToString( EPackProblemSeverity value );

/** The value of a text; false, with nothing changed, for a text that no value has */
ASSETCONVERTERLIB_PUBLIC_CPP bool PackProblemSeverityFromString( const CORE::CString& text, EPackProblemSeverity& value );

/*-------------------------------------------------------------------------*/

/** What happens to a reference to an optional item that was left out  */
enum EPackMissingAction
{
    PACKMISSINGACTION_ERROR = 0 ,   /**< "error": the build stops */
    PACKMISSINGACTION_REMOVE_ENTRY ,   /**< "removeEntry": the entry with the reference is left out of the index */

    PACKMISSINGACTION_COUNT
};
typedef enum EPackMissingAction TPackMissingAction;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
ASSETCONVERTERLIB_PUBLIC_CPP const char* PackMissingActionToString( EPackMissingAction value );

/** The value of a text; false, with nothing changed, for a text that no value has */
ASSETCONVERTERLIB_PUBLIC_CPP bool PackMissingActionFromString( const CORE::CString& text, EPackMissingAction& value );

/*-------------------------------------------------------------------------*/

/** Whether the original of an item can be had  */
enum EPackSourceAvailability
{
    PACKSOURCEAVAILABILITY_AVAILABLE = 0 ,   /**< "available": it can be read */
    PACKSOURCEAVAILABILITY_FETCHABLE ,   /**< "fetchable": it can be fetched */
    PACKSOURCEAVAILABILITY_CHANGED ,   /**< "changed": it differs from the recorded digest */
    PACKSOURCEAVAILABILITY_UNAVAILABLE ,   /**< "unavailable": it cannot be had */

    PACKSOURCEAVAILABILITY_COUNT
};
typedef enum EPackSourceAvailability TPackSourceAvailability;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
ASSETCONVERTERLIB_PUBLIC_CPP const char* PackSourceAvailabilityToString( EPackSourceAvailability value );

/** The value of a text; false, with nothing changed, for a text that no value has */
ASSETCONVERTERLIB_PUBLIC_CPP bool PackSourceAvailabilityFromString( const CORE::CString& text, EPackSourceAvailability& value );

/*-------------------------------------------------------------------------*/

/** Where a value of a platform profile comes from  */
enum EPlatformValueSource
{
    PLATFORMVALUESOURCE_ESTIMATE = 0 ,   /**< "estimate": an estimate */
    PLATFORMVALUESOURCE_SOURCE ,   /**< "source": it was read in the document that "ref" names */
    PLATFORMVALUESOURCE_MEASURED ,   /**< "measured": it was measured on a device */

    PLATFORMVALUESOURCE_COUNT
};
typedef enum EPlatformValueSource TPlatformValueSource;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
ASSETCONVERTERLIB_PUBLIC_CPP const char* PlatformValueSourceToString( EPlatformValueSource value );

/** The value of a text; false, with nothing changed, for a text that no value has */
ASSETCONVERTERLIB_PUBLIC_CPP bool PlatformValueSourceFromString( const CORE::CString& text, EPlatformValueSource& value );

/*-------------------------------------------------------------------------*/

/** The layer that gave an effective value, from the general to the specific  */
enum EPackValueLayer
{
    PACKVALUELAYER_PROFILE_BASE = 0 ,   /**< "profileBase": a base of the profile */
    PACKVALUELAYER_PROFILE ,   /**< "profile": the profile */
    PACKVALUELAYER_VARIANT ,   /**< "variant": the overrides of the variant */
    PACKVALUELAYER_PACK ,   /**< "pack": the rules of the pack */
    PACKVALUELAYER_ITEM ,   /**< "item": the placement of the item */
    PACKVALUELAYER_STEP ,   /**< "step": a pinned step */

    PACKVALUELAYER_COUNT
};
typedef enum EPackValueLayer TPackValueLayer;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
ASSETCONVERTERLIB_PUBLIC_CPP const char* PackValueLayerToString( EPackValueLayer value );

/** The value of a text; false, with nothing changed, for a text that no value has */
ASSETCONVERTERLIB_PUBLIC_CPP bool PackValueLayerFromString( const CORE::CString& text, EPackValueLayer& value );

/*-------------------------------------------------------------------------*/

/** What a key is for  */
enum EPackKeyPurpose
{
    PACKKEYPURPOSE_SIGNING = 0 ,   /**< "signing": it signs an output */
    PACKKEYPURPOSE_CONTENT ,   /**< "content": it encrypts the blocks */

    PACKKEYPURPOSE_COUNT
};
typedef enum EPackKeyPurpose TPackKeyPurpose;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
ASSETCONVERTERLIB_PUBLIC_CPP const char* PackKeyPurposeToString( EPackKeyPurpose value );

/** The value of a text; false, with nothing changed, for a text that no value has */
ASSETCONVERTERLIB_PUBLIC_CPP bool PackKeyPurposeFromString( const CORE::CString& text, EPackKeyPurpose& value );

/*-------------------------------------------------------------------------*/

/** The answer of a source of keys  */
enum EPackKeyAnswer
{
    PACKKEYANSWER_FOUND = 0 ,   /**< "found": the key was given or used */
    PACKKEYANSWER_UNKNOWN ,   /**< "unknown": the source does not have the name */
    PACKKEYANSWER_REFUSED ,   /**< "refused": the file of the key may be read by others, or cannot be read */
    PACKKEYANSWER_INVALID ,   /**< "invalid": the content is no key */
    PACKKEYANSWER_LOCKED ,   /**< "locked": the source has to be unlocked first */

    PACKKEYANSWER_COUNT
};
typedef enum EPackKeyAnswer TPackKeyAnswer;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
ASSETCONVERTERLIB_PUBLIC_CPP const char* PackKeyAnswerToString( EPackKeyAnswer value );

/** The value of a text; false, with nothing changed, for a text that no value has */
ASSETCONVERTERLIB_PUBLIC_CPP bool PackKeyAnswerFromString( const CORE::CString& text, EPackKeyAnswer& value );

/*-------------------------------------------------------------------------*/

/** How a mapping table changes the items  */
enum EPackTableImportMode
{
    PACKTABLEIMPORTMODE_MERGE = 0 ,   /**< "merge": adds and updates, and removes nothing */
    PACKTABLEIMPORTMODE_REPLACE ,   /**< "replace": the table becomes the list */

    PACKTABLEIMPORTMODE_COUNT
};
typedef enum EPackTableImportMode TPackTableImportMode;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
ASSETCONVERTERLIB_PUBLIC_CPP const char* PackTableImportModeToString( EPackTableImportMode value );

/** The value of a text; false, with nothing changed, for a text that no value has */
ASSETCONVERTERLIB_PUBLIC_CPP bool PackTableImportModeFromString( const CORE::CString& text, EPackTableImportMode& value );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_EPACKTYPES_H ? */
