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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADREGISTRAR_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADREGISTRAR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "Threading/OgreThreads.h"

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  Announces the threads that OgreNext starts (the scene manager workers, the texture streaming thread, the multi
 *  load pool) to the task manager of gucefCORE as external threads. OgreNext calls the listener on the thread that
 *  starts and on the thread that ends, so the registration and its removal act on the right thread.
 *
 *  The listener has no say in the name of the thread beyond the index OgreNext gives it, so a thread shows as
 *  "OgreNext:thread#<index>". The prefix keeps the threads apart from those of the other Ogre line.
 *
 *  Install() sets the listener of OgreNext; it is to be called before the first thread of OgreNext starts (before the
 *  Root is made) and Uninstall() after the last one ended (after the Root is destroyed). Install() leaves a listener that
 *  someone else set in place and reports it.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextThreadRegistrar : public Ogre::ThreadListener
{
    public:

    /** The start of the name of every thread that this class registers */
    static const CORE::CString ThreadNamePrefix;

    COgreNextThreadRegistrar( void );

    virtual ~COgreNextThreadRegistrar() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes this the listener of OgreNext. False when another listener is set, which is left in place */
    bool Install( void );

    /** Takes this out as the listener of OgreNext when it is the one that is set */
    void Uninstall( void );

    bool IsInstalled( void ) const;

    virtual void threadStarted( size_t threadIdx ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void threadStopping( size_t threadIdx ) GUCEF_VIRTUAL_OVERRIDE;

    /** The name that the thread with this index is registered under */
    static CORE::CString GetThreadName( size_t threadIdx );

    /** The number of threads that were registered and not yet removed */
    UInt32 GetActiveThreadCount( void ) const;

    /** The number of threads that were registered since this object exists */
    UInt32 GetTotalThreadCount( void ) const;

    private:

    COgreNextThreadRegistrar( const COgreNextThreadRegistrar& src );              /**< not implemented */
    COgreNextThreadRegistrar& operator=( const COgreNextThreadRegistrar& src );   /**< not implemented */

    private:

    MT::CTAtomic< bool > m_installed;
    MT::CTAtomic< UInt32 > m_activeThreadCount;
    MT::CTAtomic< UInt32 > m_totalThreadCount;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADREGISTRAR_H ? */
