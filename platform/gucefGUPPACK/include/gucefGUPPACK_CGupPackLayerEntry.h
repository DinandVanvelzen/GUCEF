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

#ifndef GUCEF_GUPPACK_CGUPPACKLAYERENTRY_H
#define GUCEF_GUPPACK_CGUPPACKLAYERENTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

/**
 *  One path of the merged tree of a chain of layers: a file or an empty directory, with where its content lives.
 *  Layer 0 is the base pack, layer 1 the first delta pack above it. For a file of the base pack the index is its entry in
 *  the pack, for a file of a delta pack it is the instruction.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackLayerEntry
{
    public:

    CGupPackLayerEntry( void );

    ~CGupPackLayerEntry();

    /** the canonical path */
    const CORE::CString& GetPath( void ) const;
    void SetPath( const CORE::CString& value );

    /** an empty directory; directories that hold files are not entries of their own */
    bool GetDirectory( void ) const;
    void SetDirectory( bool value );

    /** the layer that gives the content of the file */
    UInt32 GetLayer( void ) const;
    void SetLayer( UInt32 value );

    /** the entry of the base pack, or the instruction of the delta pack, that gives the content */
    UInt32 GetIndex( void ) const;
    void SetIndex( UInt32 value );

    /** the size of the content in bytes */
    UInt64 GetSize( void ) const;
    void SetSize( UInt64 value );

    /** whether the modification time is known */
    bool GetHasModificationTime( void ) const;
    void SetHasModificationTime( bool value );

    /** milliseconds since the Unix epoch, UTC */
    UInt64 GetModificationTimeMs( void ) const;
    void SetModificationTimeMs( UInt64 value );

    private:

    CORE::CString m_path;
    bool m_directory;
    UInt32 m_layer;
    UInt32 m_index;
    UInt64 m_size;
    bool m_hasModificationTime;
    UInt64 m_modificationTimeMs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKLAYERENTRY_H ? */
