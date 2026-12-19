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

#include <OgrePrerequisites.h>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINADAPTER_H
#include "pluginglueOGRENEXT_COgreNextPluginAdapter.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINADAPTER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINADAPTER_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#include "pluginglueOGRENEXT_COgreNextPluginManager.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef GUCEF::map< CORE::CString, Ogre::Plugin* >  TStaticPluginMap;

static MT::CMutex& StaticPluginLock( void )
{
    static MT::CMutex lock;
    return lock;
}

static TStaticPluginMap& StaticPlugins( void )
{
    static TStaticPluginMap plugins;
    return plugins;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextPluginManager::COgreNextPluginManager( void )
    : CORE::CPluginManager()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextPluginManager::~COgreNextPluginManager()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextPluginManager::GetPluginType( void ) const
{GUCEF_TRACE;

    return "OgreNextPlugin";
}

/*-------------------------------------------------------------------------*/

CORE::TPluginPtr
COgreNextPluginManager::RegisterPlugin( void* modulePtr                         ,
                                    CORE::TPluginMetaDataPtr pluginMetaData )
{GUCEF_TRACE;

    COgreNextPluginAdapter* plugin = GUCEF_NEW COgreNextPluginAdapter();
    if ( plugin->Link( modulePtr, pluginMetaData ) )
    {
        return CORE::TPluginPtr( plugin );
    }
    GUCEF_DELETE plugin;
    return CORE::TPluginPtr();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPluginManager::UnregisterPlugin( CORE::TPluginPtr plugin )
{GUCEF_TRACE;

    if ( plugin.IsNULL() )
        return true;

    TOgreNextPluginAdapterPtr ogrePlugin = plugin.StaticCast< COgreNextPluginAdapter >();
    if ( !ogrePlugin.IsNULL() )
        return ogrePlugin->Unlink();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPluginManager::RegisterStaticOgreNextPlugin( const CORE::CString& pluginName, Ogre::Plugin* plugin )
{GUCEF_TRACE;

    if ( pluginName.IsNULLOrEmpty() || GUCEF_NULL == plugin )
        return false;

    MT::CScopeMutex lock( StaticPluginLock() );
    return StaticPlugins().insert( TStaticPluginMap::value_type( pluginName, plugin ) ).second;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPluginManager::UnregisterStaticOgreNextPlugin( const CORE::CString& pluginName )
{GUCEF_TRACE;

    MT::CScopeMutex lock( StaticPluginLock() );
    return 0 != StaticPlugins().erase( pluginName );
}

/*-------------------------------------------------------------------------*/

Ogre::Plugin*
COgreNextPluginManager::GetStaticOgreNextPlugin( const CORE::CString& pluginName )
{GUCEF_TRACE;

    MT::CScopeMutex lock( StaticPluginLock() );
    TStaticPluginMap::const_iterator i = StaticPlugins().find( pluginName );
    return i == StaticPlugins().end() ? GUCEF_NULL : (*i).second;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextPluginManager::GetOgreNextPluginNameOfModule( const CORE::CString& moduleFilename )
{GUCEF_TRACE;

    Ogre::String name = CORE::ExtractFilename( moduleFilename ).C_String();
    const size_t dot = name.find( '.' );
    if ( Ogre::String::npos != dot )
        name.erase( dot );
    if ( name.size() > 3 && 0 == name.compare( 0, 3, "lib" ) )
        name.erase( 0, 3 );
    if ( name.size() > 2 && 0 == name.compare( name.size() - 2, 2, "_d" ) )
        name.erase( name.size() - 2 );
    return name.c_str();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPluginManager::RegisterLinkedOgreNextPlugin( const CORE::CString& moduleFilename, Ogre::Plugin* plugin )
{GUCEF_TRACE;

    if ( moduleFilename.IsNULLOrEmpty() || GUCEF_NULL == plugin )
        return false;
    if ( GUCEF_NULL == CORE::RegisterStaticModule( moduleFilename ) )
        return false;
    return RegisterStaticOgreNextPlugin( GetOgreNextPluginNameOfModule( moduleFilename ), plugin );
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
