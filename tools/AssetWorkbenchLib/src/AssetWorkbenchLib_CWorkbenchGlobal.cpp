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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CNULLSTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchLib_CNullStageResourceLocations.h"
#define ASSETWORKBENCHLIB_CNULLSTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHLIB_CNULLSTAGERESOURCELOCATIONS_H ? */

#ifndef ASSETWORKBENCHLIB_CNULLSTAGEIMAGEDECODER_H
#include "AssetWorkbenchLib_CNullStageImageDecoder.h"
#define ASSETWORKBENCHLIB_CNULLSTAGEIMAGEDECODER_H
#endif /* ASSETWORKBENCHLIB_CNULLSTAGEIMAGEDECODER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H ? */

#include "AssetWorkbenchLib_CWorkbenchGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static CWorkbenchGlobal* g_instance = GUCEF_NULL;
static bool g_unloaded = false;     /**< set when the library unloaded: the global is not created again until it loads */

/*-------------------------------------------------------------------------*/

CWorkbenchGlobal*
CWorkbenchGlobal::Instance( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_instance )
    {
        if ( g_unloaded )
            return GUCEF_NULL;

        // the modules this one depends on first: the converter library makes the globals of the core, VFS, image, audio, math, geometry and animation modules
        ASSETCONVERTER::CAssetConverterGlobal::Instance();
        GUI::CGuiGlobal::Instance();

        g_instance = GUCEF_NEW CWorkbenchGlobal();
        g_instance->Initialize();
    }
    return g_instance;
}

/*-------------------------------------------------------------------------*/

CWorkbenchGlobal*
CWorkbenchGlobal::InstanceIfCreated( void )
{GUCEF_TRACE;

    return g_instance;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGlobal::AllowCreation( void )
{GUCEF_TRACE;

    g_unloaded = false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGlobal::Deinstance( void )
{GUCEF_TRACE;

    g_unloaded = true;
    CWorkbenchGlobal* global = g_instance;
    g_instance = GUCEF_NULL;
    GUCEF_DELETE global;
}

/*-------------------------------------------------------------------------*/

CWorkbenchGlobal::CWorkbenchGlobal( void )
    : m_stageBackendRegistry( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGlobal::Initialize( void )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Initializing AssetWorkbenchLib global systems" );

    m_stageBackendRegistry = GUCEF_NEW CWorkbenchStageBackendRegistry();

    CORE::CCoreGlobal::Instance()->GetPluginControl().ListModuleForLinkBack( "AssetWorkbenchLib" );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetWorkbenchLib global systems initialized" );
}

/*-------------------------------------------------------------------------*/

CWorkbenchGlobal::~CWorkbenchGlobal()
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Shutting down AssetWorkbenchLib global systems" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnlistModuleForLinkBack( "AssetWorkbenchLib" );

    // reverse order of creation
    GUCEF_DELETE m_stageBackendRegistry;
    m_stageBackendRegistry = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CWorkbenchStageBackendRegistry&
CWorkbenchGlobal::GetStageBackendRegistry( void )
{GUCEF_TRACE;

    return *m_stageBackendRegistry;
}

/*-------------------------------------------------------------------------*/

CIStageResourceLocations&
CWorkbenchGlobal::GetDefaultResourceLocations( void )
{GUCEF_TRACE;

    CWorkbenchGlobal* global = InstanceIfCreated();
    if ( GUCEF_NULL == global || GUCEF_NULL == global->m_stageBackendRegistry )
        return CNullStageResourceLocations::GetInstance();
    return global->m_stageBackendRegistry->GetDefaultResourceLocations();
}

/*-------------------------------------------------------------------------*/

CIStageImageDecoder&
CWorkbenchGlobal::GetDefaultImageDecoder( void )
{GUCEF_TRACE;

    CWorkbenchGlobal* global = InstanceIfCreated();
    if ( GUCEF_NULL == global || GUCEF_NULL == global->m_stageBackendRegistry )
        return CNullStageImageDecoder::GetInstance();
    return global->m_stageBackendRegistry->GetDefaultImageDecoder();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
