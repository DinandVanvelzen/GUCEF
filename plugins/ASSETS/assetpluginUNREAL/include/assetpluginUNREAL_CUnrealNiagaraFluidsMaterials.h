/*
 *  assetpluginUNREAL: The NiagaraFluids volume materials a gas is drawn with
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAFLUIDSMATERIALS_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAFLUIDSMATERIALS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETGASSIMULATION_H
#include "AssetConverterLib_CAssetGasSimulation.h"
#define ASSETCONVERTERLIB_CASSETGASSIMULATION_H
#endif /* ASSETCONVERTERLIB_CASSETGASSIMULATION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/
namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The material of the volume box of a NiagaraFluids gas is engine content: its parameters are not in a pack. The table
 *  holds the instances whose ramp is documented here; a gas drawn with another material keeps the defaults of the gas
 *  definition and the converter reports that.
 *
 *  MI_RayMarch_Fire_Ramps: the fire ramp of the template (VERIFY-G7: the parameters of the instance are engine content
 *  that no pack holds; the ramp is the one the gas definition documents for fire).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealNiagaraFluidsMaterials
{
    public:

    /** Sets the temperature ramp of the gas for the volume material (an object name or path); false when the material is not in the table */
    static bool Apply( const CORE::CString& material, ASSETCONVERTER::CAssetGasSimulation& gas );

    /** The names of the materials in the table */
    static const char* const* GetKnownMaterials( void );

    private:
    CUnrealNiagaraFluidsMaterials( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/
}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAFLUIDSMATERIALS_H ? */
