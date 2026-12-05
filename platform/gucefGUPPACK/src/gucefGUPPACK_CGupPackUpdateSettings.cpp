/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#include "gucefGUPPACK_CGupPackUpdateSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackUpdateSettings::CGupPackUpdateSettings( void )
    : m_fileAccess()
    , m_policy()
    , m_useWorkers( true )
    , m_observer( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackUpdateSettings::~CGupPackUpdateSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const TGupPackFileAccessPtr&
CGupPackUpdateSettings::GetFileAccess( void ) const
{GUCEF_TRACE;

    return m_fileAccess;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateSettings::SetFileAccess( const TGupPackFileAccessPtr& value )
{GUCEF_TRACE;

    m_fileAccess = value;
}

/*-------------------------------------------------------------------------*/

const CGupPackTrustPolicy&
CGupPackUpdateSettings::GetPolicy( void ) const
{GUCEF_TRACE;

    return m_policy;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateSettings::SetPolicy( const CGupPackTrustPolicy& value )
{GUCEF_TRACE;

    m_policy = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateSettings::GetUseWorkers( void ) const
{GUCEF_TRACE;

    return m_useWorkers;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateSettings::SetUseWorkers( bool value )
{GUCEF_TRACE;

    m_useWorkers = value;
}

/*-------------------------------------------------------------------------*/

IGupPackUpdateObserver*
CGupPackUpdateSettings::GetObserver( void ) const
{GUCEF_TRACE;

    return m_observer;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateSettings::SetObserver( IGupPackUpdateObserver* value )
{GUCEF_TRACE;

    m_observer = value;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
