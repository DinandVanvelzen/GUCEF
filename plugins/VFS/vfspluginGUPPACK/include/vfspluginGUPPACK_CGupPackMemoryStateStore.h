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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMEMORYSTATESTORE_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMEMORYSTATESTORE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKSTATESTORE_H
#include "vfspluginGUPPACK_IGupPackStateStore.h"
#define GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKSTATESTORE_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKSTATESTORE_H ? */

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

/** A state store that keeps the records in memory for the life of the process: for tests, and for applications that keep their own record elsewhere */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackMemoryStateStore : public IGupPackStateStore
{
    public:

    CGupPackMemoryStateStore( void );
    virtual ~CGupPackMemoryStateStore() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetHighWater( const UInt8* key16, UInt64& value ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool RaiseHighWater( const UInt8* key16, UInt64 value ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGupPackMemoryStateStore( const CGupPackMemoryStateStore& src );
    CGupPackMemoryStateStore& operator=( const CGupPackMemoryStateStore& src );

    typedef GUCEF::map< CORE::CString, UInt64 > TRecordMap;

    MT::CMutex m_lock;
    TRecordMap m_records;           /**< the key as a string of 16 bytes in hexadecimal */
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

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMEMORYSTATESTORE_H ? */
