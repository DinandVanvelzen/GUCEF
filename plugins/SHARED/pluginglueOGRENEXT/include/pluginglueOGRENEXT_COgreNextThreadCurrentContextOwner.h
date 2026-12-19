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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADCURRENTCONTEXTOWNER_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADCURRENTCONTEXTOWNER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H
#include "gucefCORE_CIThreadCurrentContextOwner.h"
#define GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H
#endif /* GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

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

/**
 *  The owner of the thread-current context of the OgreNext line. The OgreNext Root keeps one cached
 *  context of its render system current; the owner hands it over through the pair that the render system offers for
 *  the start of extra threads: preExtraThreadsStarted() releases the cached context on the calling thread and
 *  postExtraThreadsStarted() makes it current again. Both do nothing before the first context exists, when there is
 *  no Root or render system, and on render systems that have no thread-current context.
 *
 *  The support library makes one, registers it with the arbiter of gucefCORE when it loads, and unregisters it after
 *  the Root is destroyed.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextThreadCurrentContextOwner : public CORE::CIThreadCurrentContextOwner
{
    public:

    COgreNextThreadCurrentContextOwner( void );

    virtual ~COgreNextThreadCurrentContextOwner() GUCEF_VIRTUAL_OVERRIDE;

    virtual void ReleaseThreadCurrentContext( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void RestoreThreadCurrentContext( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetThreadCurrentContextOwnerName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextThreadCurrentContextOwner( const COgreNextThreadCurrentContextOwner& src );            /**< not implemented */
    COgreNextThreadCurrentContextOwner& operator=( const COgreNextThreadCurrentContextOwner& src ); /**< not implemented */

    private:

    CORE::CString m_name;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADCURRENTCONTEXTOWNER_H ? */
