/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNSESSIONLIFETIME_H
#define GUCEF_DRN_CDRNSESSIONLIFETIME_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CSEMAPHORE_H
#include "gucefMT_CSemaphore.h"
#define GUCEF_MT_CSEMAPHORE_H
#endif /* GUCEF_MT_CSEMAPHORE_H ? */

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CDRNSession;

/**
 *  How long a session is there, for what keeps a pointer to it while work runs on other threads, such as the calls of a
 *  CDRNNamespaceClient on a pool. The session shares the object (CDRNSession::GetLifetime()), so it is there after the
 *  session is gone. A user holds the session between a Hold() that gave it and the Release() that follows. The session
 *  ends the lifetime when it is destroyed: no Hold() gives it from then on, and the destruction goes on once every hold
 *  is released. Thread safe.
 */
class GUCEF_DRN_EXPORT_CPP CDRNSessionLifetime
{
    public:

    explicit CDRNSessionLifetime( CDRNSession& session );

    ~CDRNSessionLifetime();

    /** The session, which stays until Release() is called; NULL when it is being destroyed or gone (nothing to release) */
    CDRNSession* Hold( void );

    /** Gives back one hold */
    void Release( void );

    /**
     *  For the session: no hold is given from here on, returns once all holds are released. Called once, not by a
     *  thread that holds the session
     */
    void End( void );

    private:

    CDRNSessionLifetime( const CDRNSessionLifetime& src );                 /**< not implemented */
    CDRNSessionLifetime& operator=( const CDRNSessionLifetime& src );      /**< not implemented */

    MT::CMutex m_lock;
    MT::CSemaphore m_released;      /**< posted by the Release() of the last hold once End() waits for it */
    CDRNSession* m_session;
    UInt32 m_holds;
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CDRNSessionLifetime, MT::CMutex > CDRNSessionLifetimePtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNSESSIONLIFETIME_H ? */
