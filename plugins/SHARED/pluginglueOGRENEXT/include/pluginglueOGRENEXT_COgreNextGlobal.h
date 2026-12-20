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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#ifndef GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H
#include "gucefCORE_CIThreadCurrentContextOwner.h"
#define GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H
#endif /* GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextLogAdapter;
class COgreNextPluginManager;
class COgreNextRootSetup;
class COgreNextThreadCurrentContextOwner;

/*-------------------------------------------------------------------------*/

/**
 *  Singular singleton providing access to the global systems of the OgreNext support library.
 *
 *  The owner of the thread-current context of the line is made and registered with the arbiter of gucefCORE first, then
 *  the handler of the OgreNext asserts that logs through GUCEF is installed, then the log adapter is made, so the
 *  OgreNext log manager exists before the Root, then the root setup (which makes the Root) and the plugin manager. They
 *  are taken down in the opposite order, so the OgreNext plugins that are loaded through the plugin manager are
 *  uninstalled while the Root and its log still exist, and the owner is unregistered after the Root is gone.
 *
 *  The line lock of the OgreNext line is a part of this class. OgreNext is built without thread support: its managers
 *  take no locks. The lock is recursive. It is held for each frame and by every entry into the line outside a frame
 *  (COgreNextRenderContextScope), and by the threads that work on the managers of the Root (COgreNextLineLockScope).
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextGlobal
{
    public:

    static COgreNextGlobal* Instance( void );

    COgreNextLogAdapter& GetLogAdapter( void );

    COgreNextRootSetup& GetRootSetup( void );

    COgreNextPluginManager& GetPluginManager( void );

    /** The owner of the thread-current context of the OgreNext line, registered with the arbiter of gucefCORE for as long as the library is loaded */
    COgreNextThreadCurrentContextOwner& GetThreadCurrentContextOwner( void );

    /** The owner of the thread-current context, null when the support library is not loaded; never makes the library load */
    static CORE::CIThreadCurrentContextOwner* GetThreadCurrentContextOwnerIfLoaded( void );

    /**
     *  The line lock of the OgreNext line: a recursive mutex of this module that exists whether or not the support
     *  library is loaded. Take it with COgreNextLineLockScope
     */
    static MT::CMutex& GetLineLock( void );

    /** How many asserts of OgreNext failed in the process while the handler of this library was the one in use; 0 in a build without the asserts */
    static UInt32 GetFailedAssertCount( void );

    /** Destroys the singleton and with it the Root that the root setup made, called when the library is unloaded */
    static void Deinstance( void );

    private:

    COgreNextGlobal( void );
    ~COgreNextGlobal();
    COgreNextGlobal( const COgreNextGlobal& src );              /**< not implemented */
    COgreNextGlobal& operator=( const COgreNextGlobal& src );   /**< not implemented */

    void Initialize( void );

    private:

    COgreNextThreadCurrentContextOwner* m_threadCurrentContextOwner;
    COgreNextLogAdapter* m_logAdapter;
    COgreNextRootSetup* m_rootSetup;
    COgreNextPluginManager* m_pluginManager;
    bool m_assertHandlerSet;            /**< whether the handler of the OgreNext asserts of this library is the one in use */

    static COgreNextGlobal* g_instance;
    static MT::CMutex g_dataLock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */
