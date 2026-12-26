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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "AssetConverterLib_EPackTypes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/** In the order of EPackItemStatus */
static const char* const PackItemStatusNames[ PACKITEMSTATUS_COUNT ] =
{
    "open",
    "linked",
    "ready",
    "changed",
    "unavailable",
    "blocked"
};

/*-------------------------------------------------------------------------*/

const char*
PackItemStatusToString( EPackItemStatus value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) PACKITEMSTATUS_COUNT ? PackItemStatusNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
PackItemStatusFromString( const CORE::CString& text, EPackItemStatus& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) PACKITEMSTATUS_COUNT; ++i )
    {
        if ( text == PackItemStatusNames[ i ] )
        {
            value = (EPackItemStatus) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EPackAssetStage */
static const char* const PackAssetStageNames[ PACKASSETSTAGE_COUNT ] =
{
    "original",
    "intermediate",
    "cooked"
};

/*-------------------------------------------------------------------------*/

const char*
PackAssetStageToString( EPackAssetStage value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) PACKASSETSTAGE_COUNT ? PackAssetStageNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
PackAssetStageFromString( const CORE::CString& text, EPackAssetStage& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) PACKASSETSTAGE_COUNT; ++i )
    {
        if ( text == PackAssetStageNames[ i ] )
        {
            value = (EPackAssetStage) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EPackMountKind */
static const char* const PackMountKindNames[ PACKMOUNTKIND_COUNT ] =
{
    "assetStore",
    "folder"
};

/*-------------------------------------------------------------------------*/

const char*
PackMountKindToString( EPackMountKind value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) PACKMOUNTKIND_COUNT ? PackMountKindNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
PackMountKindFromString( const CORE::CString& text, EPackMountKind& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) PACKMOUNTKIND_COUNT; ++i )
    {
        if ( text == PackMountKindNames[ i ] )
        {
            value = (EPackMountKind) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EPackProtection */
static const char* const PackProtectionNames[ PACKPROTECTION_COUNT ] =
{
    "open",
    "signed",
    "protected",
    "protectedHidden"
};

/*-------------------------------------------------------------------------*/

const char*
PackProtectionToString( EPackProtection value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) PACKPROTECTION_COUNT ? PackProtectionNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
PackProtectionFromString( const CORE::CString& text, EPackProtection& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) PACKPROTECTION_COUNT; ++i )
    {
        if ( text == PackProtectionNames[ i ] )
        {
            value = (EPackProtection) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EPackBuildStepState */
static const char* const PackBuildStepStateNames[ PACKBUILDSTEPSTATE_COUNT ] =
{
    "exists",
    "willRun",
    "stale",
    "running",
    "done",
    "failed",
    "skipped",
    "missingSource",
    "blocked"
};

/*-------------------------------------------------------------------------*/

const char*
PackBuildStepStateToString( EPackBuildStepState value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) PACKBUILDSTEPSTATE_COUNT ? PackBuildStepStateNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
PackBuildStepStateFromString( const CORE::CString& text, EPackBuildStepState& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) PACKBUILDSTEPSTATE_COUNT; ++i )
    {
        if ( text == PackBuildStepStateNames[ i ] )
        {
            value = (EPackBuildStepState) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EPackProblemSeverity */
static const char* const PackProblemSeverityNames[ PACKPROBLEMSEVERITY_COUNT ] =
{
    "note",
    "warning",
    "error"
};

/*-------------------------------------------------------------------------*/

const char*
PackProblemSeverityToString( EPackProblemSeverity value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) PACKPROBLEMSEVERITY_COUNT ? PackProblemSeverityNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
PackProblemSeverityFromString( const CORE::CString& text, EPackProblemSeverity& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) PACKPROBLEMSEVERITY_COUNT; ++i )
    {
        if ( text == PackProblemSeverityNames[ i ] )
        {
            value = (EPackProblemSeverity) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EPackMissingAction */
static const char* const PackMissingActionNames[ PACKMISSINGACTION_COUNT ] =
{
    "error",
    "removeEntry"
};

/*-------------------------------------------------------------------------*/

const char*
PackMissingActionToString( EPackMissingAction value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) PACKMISSINGACTION_COUNT ? PackMissingActionNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
PackMissingActionFromString( const CORE::CString& text, EPackMissingAction& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) PACKMISSINGACTION_COUNT; ++i )
    {
        if ( text == PackMissingActionNames[ i ] )
        {
            value = (EPackMissingAction) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EPackSourceAvailability */
static const char* const PackSourceAvailabilityNames[ PACKSOURCEAVAILABILITY_COUNT ] =
{
    "available",
    "fetchable",
    "changed",
    "unavailable"
};

/*-------------------------------------------------------------------------*/

const char*
PackSourceAvailabilityToString( EPackSourceAvailability value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) PACKSOURCEAVAILABILITY_COUNT ? PackSourceAvailabilityNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
PackSourceAvailabilityFromString( const CORE::CString& text, EPackSourceAvailability& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) PACKSOURCEAVAILABILITY_COUNT; ++i )
    {
        if ( text == PackSourceAvailabilityNames[ i ] )
        {
            value = (EPackSourceAvailability) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EPlatformValueSource */
static const char* const PlatformValueSourceNames[ PLATFORMVALUESOURCE_COUNT ] =
{
    "estimate",
    "source",
    "measured"
};

/*-------------------------------------------------------------------------*/

const char*
PlatformValueSourceToString( EPlatformValueSource value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) PLATFORMVALUESOURCE_COUNT ? PlatformValueSourceNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
PlatformValueSourceFromString( const CORE::CString& text, EPlatformValueSource& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) PLATFORMVALUESOURCE_COUNT; ++i )
    {
        if ( text == PlatformValueSourceNames[ i ] )
        {
            value = (EPlatformValueSource) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EPackValueLayer */
static const char* const PackValueLayerNames[ PACKVALUELAYER_COUNT ] =
{
    "profileBase",
    "profile",
    "variant",
    "pack",
    "item",
    "step"
};

/*-------------------------------------------------------------------------*/

const char*
PackValueLayerToString( EPackValueLayer value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) PACKVALUELAYER_COUNT ? PackValueLayerNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
PackValueLayerFromString( const CORE::CString& text, EPackValueLayer& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) PACKVALUELAYER_COUNT; ++i )
    {
        if ( text == PackValueLayerNames[ i ] )
        {
            value = (EPackValueLayer) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EPackKeyPurpose */
static const char* const PackKeyPurposeNames[ PACKKEYPURPOSE_COUNT ] =
{
    "signing",
    "content"
};

/*-------------------------------------------------------------------------*/

const char*
PackKeyPurposeToString( EPackKeyPurpose value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) PACKKEYPURPOSE_COUNT ? PackKeyPurposeNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
PackKeyPurposeFromString( const CORE::CString& text, EPackKeyPurpose& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) PACKKEYPURPOSE_COUNT; ++i )
    {
        if ( text == PackKeyPurposeNames[ i ] )
        {
            value = (EPackKeyPurpose) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EPackKeyAnswer */
static const char* const PackKeyAnswerNames[ PACKKEYANSWER_COUNT ] =
{
    "found",
    "unknown",
    "refused",
    "invalid",
    "locked"
};

/*-------------------------------------------------------------------------*/

const char*
PackKeyAnswerToString( EPackKeyAnswer value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) PACKKEYANSWER_COUNT ? PackKeyAnswerNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
PackKeyAnswerFromString( const CORE::CString& text, EPackKeyAnswer& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) PACKKEYANSWER_COUNT; ++i )
    {
        if ( text == PackKeyAnswerNames[ i ] )
        {
            value = (EPackKeyAnswer) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EPackTableImportMode */
static const char* const PackTableImportModeNames[ PACKTABLEIMPORTMODE_COUNT ] =
{
    "merge",
    "replace"
};

/*-------------------------------------------------------------------------*/

const char*
PackTableImportModeToString( EPackTableImportMode value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) PACKTABLEIMPORTMODE_COUNT ? PackTableImportModeNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
PackTableImportModeFromString( const CORE::CString& text, EPackTableImportMode& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) PACKTABLEIMPORTMODE_COUNT; ++i )
    {
        if ( text == PackTableImportModeNames[ i ] )
        {
            value = (EPackTableImportMode) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
