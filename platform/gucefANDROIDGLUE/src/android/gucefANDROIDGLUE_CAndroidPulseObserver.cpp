/*
 *  gucefANDROIDGLUE: GUCEF module that runs GUCEF applications in an Android activity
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

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H
#include "gucefANDROIDGLUE_CAndroidAppContext.h"
#define GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H
#endif /* GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H ? */

#include "gucefANDROIDGLUE_CAndroidPulseObserver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANDROIDGLUE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAndroidPulseObserver::CAndroidPulseObserver( CAndroidAppContext* context )
    : CORE::CObserver()
    , m_context( context )
    , m_started( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAndroidPulseObserver::~CAndroidPulseObserver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAndroidPulseObserver::Start( void )
{GUCEF_TRACE;

    if ( m_started )
        return;
    m_started = true;
    CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    SubscribeTo( pulseGenerator.GetPointerAlways(), CORE::CPulseGenerator::PulseEvent );
}

/*-------------------------------------------------------------------------*/

void
CAndroidPulseObserver::OnNotify( CORE::CNotifier* notifier   ,
                                              const CORE::CEvent& eventId ,
                                              CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CORE::CPulseGenerator::PulseEvent == eventId )
        m_context->ProcessInput();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ANDROIDGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
