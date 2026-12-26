/*
 *  AssetConverterLib: resolves pack configurations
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H
#define ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackBuildCompressionRule;
class CPackBuildConfiguration;
class CPackProject;
class CPackProjectPack;
class CPlatformProfile;

/*-------------------------------------------------------------------------*/

/**
 *  Resolves the configuration of an output: preset, then "defaults"/"pack" of the profile, then the configuration of the
 *  pack, then "pack" of the overrides of the variant. Compression rules add up, the others replace. A pack that names no
 *  preset is protected. The presets are "open", "signed",
 *  "protected-default" and "protected-hidden".
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildConfigurationResolver
{
    public:

    static void GetPresetNames( CORE::CString::StringVector& names );

    /** False when a problem was added */
    static bool Resolve( const CPackProject& project, const CPackProjectPack& pack, const CORE::CString& target, const CORE::CString& variant, const CPlatformProfile& profile, CPackBuildConfiguration& configuration, TPackProjectProblemVector& problems );

    /** The rule that applies: the last one whose types and paths both match; NULL for the default codec */
    static const CPackBuildCompressionRule* FindRule( const CPackBuildConfiguration& configuration, const CORE::CString& itemType, const CORE::CString& packPath );

    private:

    CPackBuildConfigurationResolver( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H ? */
