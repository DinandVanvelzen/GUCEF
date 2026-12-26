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

#ifndef GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#define GUCEF_GUPPACK_CGUPPACKGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CGupPackWorkers;
class CGupPackPolicyRegistry;
class CGupPackKeyProviderRegistry;

/**
 *  The global systems of the library, created on first use after the globals of gucefCORE: the workers that make
 *  the blocks of readers and builders ready, and the registries of the policies and of the key providers of the
 *  application. They are reached through their own Instance() accessors, which forward here.
 *
 *  Deinstance() ends everything that the library holds (the worker threads end, the policies and the registrations of key
 *  providers are dropped). A host
 *  that has made use of the library calls it before it unloads the library or ends the process. A host that unloads
 *  only a plugin on top of the library stops just the workers with CGupPackWorkers::Deinstance(), which leaves the
 *  policies of the application in place.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackGlobal
{
    public:

    /** the global, created on first use */
    static CGupPackGlobal& Instance( void );

    /** destroys the global; a later call of Instance() makes a new one */
    static void Deinstance( void );

    /** the workers, made when they are first asked for */
    CGupPackWorkers& GetWorkers( void );

    /** stops and drops the workers; they are made again when they are asked for */
    void StopWorkers( void );

    CGupPackPolicyRegistry& GetPolicyRegistry( void );

    /** the key providers of the application, by name */
    CGupPackKeyProviderRegistry& GetKeyProviderRegistry( void );

    private:

    CGupPackGlobal( void );
    ~CGupPackGlobal();
    CGupPackGlobal( const CGupPackGlobal& src );
    CGupPackGlobal& operator=( const CGupPackGlobal& src );

    private:

    MT::CMutex m_lock;
    CGupPackWorkers* m_workers;
    CGupPackPolicyRegistry* m_policyRegistry;
    CGupPackKeyProviderRegistry* m_keyProviderRegistry;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKGLOBAL_H ? */
