/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#include <stdlib.h>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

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

#ifndef GUCEF_PRODMAN_CPRODMANGLOBAL_H
#include "gucefPRODMAN_CProdManGlobal.h"
#define GUCEF_PRODMAN_CPRODMANGLOBAL_H
#endif /* GUCEF_PRODMAN_CPRODMANGLOBAL_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTACTIONFORM_H
#include "gucefPRODMANGUI_CProductActionForm.h"
#define GUCEF_PRODMANGUI_CPRODUCTACTIONFORM_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTACTIONFORM_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H
#include "gucefPRODMANGUI_CProductStatusBarForm.h"
#define GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTLISTFORM_H
#include "gucefPRODMANGUI_CProductListForm.h"
#define GUCEF_PRODMANGUI_CPRODUCTLISTFORM_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTLISTFORM_H ? */

#ifndef GUCEF_PRODMANGUI_CUPDATEBANNERFORM_H
#include "gucefPRODMANGUI_CUpdateBannerForm.h"
#define GUCEF_PRODMANGUI_CUPDATEBANNERFORM_H
#endif /* GUCEF_PRODMANGUI_CUPDATEBANNERFORM_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTTEXTS_H
#include "gucefPRODMANGUI_CProductTexts.h"
#define GUCEF_PRODMANGUI_CPRODUCTTEXTS_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTTEXTS_H ? */

#include "gucefPRODMANGUI_CPRODMANGuiGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

MT::CMutex CPRODMANGuiGlobal::g_dataLock;
CPRODMANGuiGlobal* CPRODMANGuiGlobal::g_instance = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPRODMANGuiGlobal::CPRODMANGuiGlobal( void )
    : m_texts( GUCEF_NULL )
{GUCEF_TRACE;

    m_texts = GUCEF_NEW CProductTexts();

}

/*-------------------------------------------------------------------------*/

void
CPRODMANGuiGlobal::Initialize( void )
{GUCEF_TRACE;

    // The modules we depend on
    CORE::CCoreGlobal::Instance();
    GUI::CGuiGlobal::Instance();
    PRODMAN::CProdManGlobal::Instance();

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefPRODMANGUI Global systems initializing" );

    CProductActionForm::RegisterEvents();
    CProductStatusBarForm::RegisterEvents();
    CProductListForm::RegisterEvents();
    CUpdateBannerForm::RegisterEvents();

    CORE::CCoreGlobal::Instance()->GetPluginControl().ListModuleForLinkBack( "gucefPRODMANGUI" );
}

/*-------------------------------------------------------------------------*/

CPRODMANGuiGlobal::~CPRODMANGuiGlobal()
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefPRODMANGUI Global systems shutting down" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnlistModuleForLinkBack( "gucefPRODMANGUI" );

    GUCEF_DELETE m_texts;
    m_texts = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CProductTexts&
CPRODMANGuiGlobal::GetTexts( void )
{GUCEF_TRACE;

    return *m_texts;
}

/*-------------------------------------------------------------------------*/

const CProductTexts&
CPRODMANGuiGlobal::GetTexts( void ) const
{GUCEF_TRACE;

    return *m_texts;
}

/*-------------------------------------------------------------------------*/

CPRODMANGuiGlobal*
CPRODMANGuiGlobal::Instance( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_instance )
    {
        MT::CScopeMutex lock( g_dataLock );
        if ( GUCEF_NULL == g_instance )
        {
            g_instance = GUCEF_NEW CPRODMANGuiGlobal();
            if ( GUCEF_NULL != g_instance )
            {
                g_instance->Initialize();
                atexit( CPRODMANGuiGlobal::Deinstance );
            }
        }
    }
    return g_instance;
}

/*-------------------------------------------------------------------------*/

void
CPRODMANGuiGlobal::Deinstance( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_dataLock );
    GUCEF_DELETE g_instance;
    g_instance = GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
