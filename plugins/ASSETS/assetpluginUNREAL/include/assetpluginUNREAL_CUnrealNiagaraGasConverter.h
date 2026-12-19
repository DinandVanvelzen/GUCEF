/*
 *  assetpluginUNREAL: The Grid3D gas of a NiagaraFluids emitter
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGASCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGASCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAEMITTERREADER_H
#include "assetpluginUNREAL_CUnrealNiagaraEmitterReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAEMITTERREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAEMITTERREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H
#include "assetpluginUNREAL_CUnrealNiagaraParameterStore.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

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
 *  The gas simulation of a NiagaraFluids "Grid3D Gas" emitter: an emitter with the module Grid3D_GAS_CONTROLS_SPAWN.
 *  The values come from the inputs of its modules (stored constants of the compiled scripts, pins of the function
 *  calls, or what the stack links); the grid size is the user parameter WorldSpaceSize. Lengths and accelerations are in
 *  the units of the pack: the normaliser of the scene converts them.
 *
 *  What the pack does not store is reported by name, not guessed:
 *    - no stored grid size (User.WorldSpaceSize): the gas is not converted;
 *    - inputs without a stored value keep the defaults of the gas definition (listed in one line);
 *    - the sign convention of the buoyancy and the dissipation formula of the engine modules are not documented: the
 *      values are carried unchanged and the report says which model of the runtime they drive;
 *    - the stages of the emitter are compared with the 16 stages of the template; each missing or extra one is listed;
 *    - scene collisions (static meshes, distance fields, collider velocity) are not carried.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealNiagaraGasConverter
{
    public:

    /** Whether the emitter has the module Grid3D_GAS_CONTROLS_SPAWN */
    static bool IsGasEmitter( const CUnrealNiagaraEmitterReader& emitter );

    /** A gas whose source particles are those of the emitter of this name; the particle system is known once all emitters are converted */
    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SPendingSource
    {
        UInt32 gas;                     /**< index into the gas simulations of the scene */
        CORE::CString emitterName;
    };
    typedef GUCEF::vector< SPendingSource > TPendingSourceVector;

    /** The name of the emitter whose particles feed the gas (the ParticleRead interface of the scatter module), empty for none */
    static CORE::CString FindSourceEmitter( const CUnrealNiagaraEmitterReader& emitter );

    /**
     *  Converts the gas emitter and adds a node with the gas simulation below 'parentNode'. The mesh renderer of the emitter is
     *  the volume box of the gas and makes no particle system. A source emitter is queued in 'pending'. False, with a
     *  report line, when the gas cannot be converted.
     */
    static bool AddToScene( const CUnrealNiagaraEmitterReader& emitter, const CUnrealNiagaraParameterStore& user, const CORE::CString& subject, const CORE::CString& nodeName,
                            UInt32 parentNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, TPendingSourceVector& pending );

    /** Sets the particle system of the source emitters of the queued gases; to call once every emitter of the system is converted */
    static void ResolveSources( UInt32 parentNode, const TPendingSourceVector& pending, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, const CORE::CString& subject );

    /** The names of the 16 stages of the gas template, in the order of their execution */
    static const char* const* GetTemplateStages( void );

    /**
     *  Reads the gas of the emitter. 'material' is the volume material of its mesh renderer (an object name or path, may
     *  be empty). 'sourceEmitter' receives the name of the emitter whose particles feed the gas (the ParticleRead data
     *  interface of the scatter module), empty for none. 'notes' receive the approximations and refusals to report;
     *  'refusal' says why false was returned.
     */
    static bool Convert( const CUnrealNiagaraEmitterReader& emitter, const CUnrealNiagaraParameterStore& user, const CORE::CString& material,
                         ASSETCONVERTER::CAssetGasSimulation& out, CORE::CString& sourceEmitter, CORE::CString::StringVector& notes, CORE::CString& refusal );

    private:
    CUnrealNiagaraGasConverter( void );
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGASCONVERTER_H ? */
