/*
 *  AssetWorkbenchLib: the global systems of the library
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#define ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CModule;
class CWorkbenchStageBackendRegistry;
class CIStageResourceLocations;
class CIStageImageDecoder;

/**
 *  The global systems of the workbench library, created on first use after the globals of the modules it uses, and destroyed when
 *  the library unloads. It owns the registry of the stage backends, where the stage plugins register the backend of their
 *  cook target. The library is listed for plugin link-back, so the stage plugins that register their backend find it.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchGlobal
{
    public:

    /** The global, created on first use; NULL after the library unloaded */
    static CWorkbenchGlobal* Instance( void );

    static CWorkbenchGlobal* InstanceIfCreated( void );

    CWorkbenchStageBackendRegistry& GetStageBackendRegistry( void );

    /** The resource locations of the default stage backend of the registry; those of CNullStageResourceLocations without a backend or after the library unloaded */
    static CIStageResourceLocations& GetDefaultResourceLocations( void );

    /** The image decoder of the default stage backend of the registry; that of CNullStageImageDecoder without a backend or after the library unloaded */
    static CIStageImageDecoder& GetDefaultImageDecoder( void );

    private:

    friend class CModule;

    static void Deinstance( void );

    static void AllowCreation( void );

    CWorkbenchGlobal( void );

    ~CWorkbenchGlobal();

    void Initialize( void );

    CWorkbenchGlobal( const CWorkbenchGlobal& src );            /**< not implemented */
    CWorkbenchGlobal& operator=( const CWorkbenchGlobal& src ); /**< not implemented */

    private:

    CWorkbenchStageBackendRegistry* m_stageBackendRegistry;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H ? */
