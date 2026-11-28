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

#include "gucefPRODMAN_CContentFeedRegistry.h"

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

const CORE::CString CContentFeedRegistry::PackFeedId = "pack";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CContentFeedRegistry::CContentFeedRegistry( void )
    : CTProviderRegistry< CIContentFeed >( PackFeedId )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentFeedRegistry::~CContentFeedRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CContentFeedRegistry::SetActiveFeed( const CORE::CString& feedId )
{GUCEF_TRACE;

    return SetActiveProvider( feedId );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CContentFeedRegistry::GetActiveFeedId( void ) const
{GUCEF_TRACE;

    return GetActiveProviderId();
}

/*-------------------------------------------------------------------------*/

CContentFeedPtr
CContentFeedRegistry::GetActiveFeed( void ) const
{GUCEF_TRACE;

    return GetActiveProvider();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
