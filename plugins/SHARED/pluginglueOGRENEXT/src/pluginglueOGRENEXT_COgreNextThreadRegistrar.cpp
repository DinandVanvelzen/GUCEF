/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRENEXT_COgreNextThreadRegistrar.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString COgreNextThreadRegistrar::ThreadNamePrefix = "OgreNext:thread#";

/*-------------------------------------------------------------------------*/

COgreNextThreadRegistrar::COgreNextThreadRegistrar( void )
    : Ogre::ThreadListener()
    , m_installed( false )
    , m_activeThreadCount( 0 )
    , m_totalThreadCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextThreadRegistrar::~COgreNextThreadRegistrar()
{GUCEF_TRACE;

    Uninstall();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextThreadRegistrar::Install( void )
{GUCEF_TRACE;

    if ( m_installed.Load() )
        return true;

    Ogre::ThreadListener* current = Ogre::Threads::GetThreadListener();
    if ( GUCEF_NULL != current )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextThreadRegistrar: The threads of OgreNext have a listener already, they are not registered with the task manager" );
        return false;
    }

    Ogre::Threads::SetThreadListener( this );
    m_installed.Store( true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextThreadRegistrar::Uninstall( void )
{GUCEF_TRACE;

    if ( !m_installed.Load() )
        return;

    if ( Ogre::Threads::GetThreadListener() == this )
        Ogre::Threads::SetThreadListener( GUCEF_NULL );
    m_installed.Store( false );

    const UInt32 remaining = m_activeThreadCount.Load();
    if ( 0 != remaining )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextThreadRegistrar: " << remaining << " threads of OgreNext are still registered with the task manager" );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextThreadRegistrar::IsInstalled( void ) const
{GUCEF_TRACE;

    return m_installed.Load();
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextThreadRegistrar::GetThreadName( size_t threadIdx )
{GUCEF_TRACE;

    return ThreadNamePrefix + CORE::UInt64ToString( (UInt64) threadIdx );
}

/*-------------------------------------------------------------------------*/

void
COgreNextThreadRegistrar::threadStarted( size_t threadIdx )
{GUCEF_TRACE;

    if ( CORE::CCoreGlobal::Instance()->GetTaskManager().RegisterExternalThread( GetThreadName( threadIdx ) ) )
    {
        ++m_activeThreadCount;
        ++m_totalThreadCount;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextThreadRegistrar::threadStopping( size_t threadIdx )
{GUCEF_TRACE;

    if ( CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterExternalThread() )
        --m_activeThreadCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextThreadRegistrar::GetActiveThreadCount( void ) const
{GUCEF_TRACE;

    return m_activeThreadCount.Load();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextThreadRegistrar::GetTotalThreadCount( void ) const
{GUCEF_TRACE;

    return m_totalThreadCount.Load();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
