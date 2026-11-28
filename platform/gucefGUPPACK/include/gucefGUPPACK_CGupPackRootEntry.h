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

#ifndef GUCEF_GUPPACK_CGUPPACKROOTENTRY_H
#define GUCEF_GUPPACK_CGUPPACKROOTENTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/**
 *  One entry of a root as a root source reports it: a file or a directory with its size and the modification time.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackRootEntry
{
    public:

    CGupPackRootEntry( void );
    CGupPackRootEntry( const CGupPackRootEntry& src );
    CGupPackRootEntry& operator=( const CGupPackRootEntry& src );
    ~CGupPackRootEntry();

    /** the canonical path: no leading slash, "/" as the separator */
    const CORE::CString& GetPath( void ) const;
    void SetPath( const CORE::CString& value );

    bool GetDirectory( void ) const;
    void SetDirectory( bool value );

    /** the bytes of the content, 0 for a directory */
    UInt64 GetSize( void ) const;
    void SetSize( UInt64 value );

    /** milliseconds since the Unix epoch, UTC; 0 = not known. This is what a pack records */
    UInt64 GetModificationTimeMs( void ) const;
    void SetModificationTimeMs( UInt64 value );

    /** bit 0 read only, bit 1 executable; informative, a pack does not record them */
    UInt32 GetAttributes( void ) const;
    void SetAttributes( UInt32 value );

    private:

    CORE::CString m_path;
    bool m_directory;
    UInt64 m_size;
    UInt64 m_modificationTimeMs;
    UInt32 m_attributes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKROOTENTRY_H ? */
