/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#include "gucefPRODMAN_CIContentFeed.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CIContentFeed::ContentChangedEvent = "GUCEF::PRODMAN::CIContentFeed::ContentChangedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CIContentFeed::RegisterEvents( void )
{GUCEF_TRACE;

    ContentChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CIContentFeed::CIContentFeed( CORE::PulseGeneratorPtr pulseGenerator )
    : CORE::CTSGNotifier( pulseGenerator, true, false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CIContentFeed::CIContentFeed( void )
    : CORE::CTSGNotifier( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), true, false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CIContentFeed::~CIContentFeed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CIContentFeed::ContentSourceToString( TContentSource source )
{GUCEF_TRACE;

    switch ( source )
    {
        case CONTENTSOURCE_PLAIN:       return "plain";
        case CONTENTSOURCE_BUNDLED:     return "bundled";
        case CONTENTSOURCE_VERIFIED:    return "verified";
        case CONTENTSOURCE_REMOTE:      return "remote";
    }
    return "plain";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
