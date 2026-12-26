/*
 *  AssetConverterLib: a reference that an index file holds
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A reference as a codec finds it: the bytes of its value in the file, so that a replacement changes these and no other byte. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildReference
{
    public:

    CPackBuildReference( void );

    /** Decoded */
    const CORE::CString& GetValue( void ) const { return m_value; }
    void SetValue( const CORE::CString& value ) { m_value = value; }

    /** Where it stands, for people: a JSON pointer, a path of elements, or line and column */
    const CORE::CString& GetPlace( void ) const { return m_place; }
    void SetPlace( const CORE::CString& value ) { m_place = value; }

    /** Of the value in the file, in bytes; with its quotes in JSON and CSV, between them in XML */
    UInt32 GetOffset( void ) const { return m_offset; }
    void SetOffset( UInt32 value ) { m_offset = value; }

    /** In bytes */
    UInt32 GetLength( void ) const { return m_length; }
    void SetLength( UInt32 value ) { m_length = value; }

    /** Of the entry that holds the value; its separators are for CIPackBuildReferenceCodec::MakeRemoveEdits() */
    UInt32 GetEntryOffset( void ) const { return m_entryOffset; }
    void SetEntryOffset( UInt32 value ) { m_entryOffset = value; }

    /** 0 when the format has no entries that can be removed */
    UInt32 GetEntryLength( void ) const { return m_entryLength; }
    void SetEntryLength( UInt32 value ) { m_entryLength = value; }

    /** The index of the CPackProjectIndexReference that selected it */
    UInt32 GetDeclaration( void ) const { return m_declaration; }
    void SetDeclaration( UInt32 value ) { m_declaration = value; }

    private:

    CORE::CString m_value;
    CORE::CString m_place;
    UInt32 m_offset;
    UInt32 m_length;
    UInt32 m_entryOffset;
    UInt32 m_entryLength;
    UInt32 m_declaration;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackBuildReference > TPackBuildReferenceVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H ? */
