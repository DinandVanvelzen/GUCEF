/*
 *  assetpluginUNREAL: A Cascade particle system as the source states it: its emitters and their modules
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADE_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  A ParticleSystem export (Cascade) of an editor package: per emitter the exports of its required and spawn modules, its type data
 *  and the modules of the first level of detail in the order of the emitter. A module is the class name and export index; the
 *  properties are read from the export when the module is converted.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealCascade
{
    public:

    class SModule
    {
        public:

        CORE::CString className;            /**< for example ParticleModuleLifetime */
        Int32 exportIndex;
        bool enabled;
        bool spawn;                         /**< the module acts when a particle is spawned */
        bool update;                        /**< the module acts every frame */

        SModule( void );
    };

    typedef GUCEF::vector< SModule > TModuleVector;

    class SEmitter
    {
        public:

        CORE::CString name;
        Int32 exportIndex;                  /**< the emitter export, for example ParticleSpriteEmitter */
        bool enabled;
        Int32 requiredExport;               /**< the ParticleModuleRequired of the first level, -1 when none */
        Int32 spawnExport;                  /**< the ParticleModuleSpawn of the first level, -1 when none */
        CORE::CString typeDataClass;        /**< the class of the type data module, empty for a sprite emitter */
        Int32 typeDataExport;
        TModuleVector modules;

        SEmitter( void );
    };

    typedef GUCEF::vector< SEmitter > TEmitterVector;

    CORE::CString name;
    TEmitterVector emitters;
    Float64 warmupTime;                     /**< seconds */
    Float64 delay;                          /**< seconds before the system starts */
    Float64 updateFps;                      /**< the rate of the fixed time step, 0 when the system has none */
    bool hasFixedBounds;
    Float64 fixedBoundsMin[ 3 ];
    Float64 fixedBoundsMax[ 3 ];

    CUnrealCascade( void );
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADE_H ? */
