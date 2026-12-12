/*
 *  assetpluginUNREAL: The distributions of Cascade particle modules as particle curves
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDISTRIBUTION_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDISTRIBUTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPARTICLECURVE_H
#include "AssetConverterLib_CAssetParticleCurve.h"
#define ASSETCONVERTERLIB_CASSETPARTICLECURVE_H
#endif /* ASSETCONVERTERLIB_CASSETPARTICLECURVE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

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
 *  Reads a distribution (the RawDistribution property of a Cascade module, a Distribution export of the same package, or its Table) into
 *  a CAssetParticleCurve: constant, uniform (random between), constant curve and uniform curve, in float and vector forms. The
 *  properties of the referenced distribution export are read through the cache that is passed in.
 *
 *  STUB: filled in by the sub work package WS3h. Until then ReadFloat() and ReadVector() return false and set the note "not implemented".
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealDistribution
{
    public:

    /**
     *  Reads the float distribution at the path of the owner; note receives what was approximated. False with an empty note
     *  when the owner does not hold the property (the caller keeps the default of the module), false with a note when the
     *  distribution cannot be read.
     */
    static bool ReadFloat( CUnrealPackage& package, CUnrealExportPropertyCache& cache, const CUnrealObjectProperties& owner, const CORE::CString& rawDistributionPath, ASSETCONVERTER::CAssetParticleCurve& out, CORE::CString& note );

    /** Reads the vector distribution at the path of the owner into the curves of x, y and z */
    static bool ReadVector( CUnrealPackage& package, CUnrealExportPropertyCache& cache, const CUnrealObjectProperties& owner, const CORE::CString& rawDistributionPath, ASSETCONVERTER::CAssetParticleCurve out[ 3 ], CORE::CString& note );

    private:
    CUnrealDistribution( void );    /**< only static members */
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDISTRIBUTION_H ? */
