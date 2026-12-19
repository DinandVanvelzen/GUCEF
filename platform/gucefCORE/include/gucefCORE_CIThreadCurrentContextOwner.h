/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H
#define GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One user of the thread-current context of a thread: a graphics API that keeps a context current on the thread
 *  that renders (an OpenGL context made current with EGL, GLX or WGL). Only one such context can be current on a
 *  thread at a time, so users that share a thread hand it over through the CThreadCurrentContextArbiter: it asks
 *  the owner that is active on the thread to release its context, then asks the next owner to restore its own.
 *
 *  An owner is registered with the arbiter for as long as it exists and is unregistered before it is destroyed.
 *  Both calls act on the thread that calls them and are made on that thread only; an owner that serves several
 *  threads keeps the context it released per calling thread.
 */
class GUCEF_CORE_PUBLIC_CPP CIThreadCurrentContextOwner
{
    public:

    CIThreadCurrentContextOwner( void );

    virtual ~CIThreadCurrentContextOwner();

    /** Makes no context of this owner current on the calling thread; does nothing when it has none current */
    virtual void ReleaseThreadCurrentContext( void ) = 0;

    /** Makes current again on the calling thread what this owner released last; does nothing when there is none */
    virtual void RestoreThreadCurrentContext( void ) = 0;

    /** A short, stable name for log messages, such as "OgreNext" */
    virtual const CString& GetThreadCurrentContextOwnerName( void ) const = 0;

    private:

    CIThreadCurrentContextOwner( const CIThreadCurrentContextOwner& src );            /**< not implemented */
    CIThreadCurrentContextOwner& operator=( const CIThreadCurrentContextOwner& src ); /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H ? */
