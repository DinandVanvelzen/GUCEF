/*
 *  gucefGUPPACK: the key providers of an application, by name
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

#ifndef GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H
#define GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_GUPPACK_MACROS_H
#include "gucefGUPPACK_macros.h"
#define GUCEF_GUPPACK_MACROS_H
#endif /* GUCEF_GUPPACK_MACROS_H ? */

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

class IGupPackKeyProvider;

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< std::pair< CORE::CString, IGupPackKeyProvider* > > TGupPackKeyProviderVector;

/**
 *  The key providers of an application, by name. The settings of a mount name a provider and never hold a key: the
 *  application registers the provider under the name before it mounts packs. Of two registrations of a name the last one
 *  is used; removing it gives the one before it back. A provider is not owned and outlives its registration and the packs
 *  that are mounted with it. Safe to use from several threads.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackKeyProviderRegistry
{
    public:

    CGupPackKeyProviderRegistry( void );

    ~CGupPackKeyProviderRegistry();

    /** The registry of the library global */
    static CGupPackKeyProviderRegistry& Instance( void );

    void Register( const CORE::CString& name, IGupPackKeyProvider* provider );

    bool Unregister( const CORE::CString& name, IGupPackKeyProvider* provider );

    /** NULL for a name that nobody registered */
    IGupPackKeyProvider* Find( const CORE::CString& name ) const;

    void Clear( void );

    private:

    CGupPackKeyProviderRegistry( const CGupPackKeyProviderRegistry& src );              /**< not implemented */
    CGupPackKeyProviderRegistry& operator=( const CGupPackKeyProviderRegistry& src );   /**< not implemented */

    mutable MT::CMutex m_lock;
    TGupPackKeyProviderVector m_entries;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H ? */
