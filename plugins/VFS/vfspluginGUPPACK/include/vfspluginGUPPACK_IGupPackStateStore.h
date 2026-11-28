/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKSTATESTORE_H
#define GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKSTATESTORE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#include "vfspluginGUPPACK_macros.h"
#define GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The record that an application keeps, of the highest generation that it has accepted of every pack (spec section 7.4)
 *  and of the highest version of every release catalog. A pack or a catalog that is older than the record is refused,
 *  which stops an attacker who has an old signed pack or catalog from putting it back.
 *
 *  The storage has to be one that the user cannot freely edit, which is the application's to provide: the store is
 *  an interface so that it can live in the settings store, a credential store or on a server. The key is 16 bytes: the
 *  pack id, or a value derived from the title and channel for catalogs. Calls come from several threads.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP IGupPackStateStore
{
    public:

    virtual ~IGupPackStateStore() {}

    /** the highest value that was recorded for the key, false if there is none */
    virtual bool GetHighWater( const UInt8* key16, UInt64& value ) = 0;

    /** records the value if it is higher than the one recorded, false if the record could not be made */
    virtual bool RaiseHighWater( const UInt8* key16, UInt64 value ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKSTATESTORE_H ? */
