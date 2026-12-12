/*
 *  AssetConverterLib: the data node values of the look, sky, decal and volume classes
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

#ifndef ASSETCONVERTERLIB_CASSETVALUECODEC_H
#define ASSETCONVERTERLIB_CASSETVALUECODEC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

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

/**
 *  Writes and reads the values of the classes that serialise only what differs from their defaults (CAssetLookSettings,
 *  CAssetSky, CAssetDecal, CAssetCloudLayer, ...). A value that equals its default is not written, and a value that is
 *  not there reads as its default, so the sidecar of an asset without such data does not change. Scalars are attributes,
 *  lists of floats are child nodes with a list of values.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetValueCodec
{
    public:

    /** Writes the attribute when the value differs from the default; true when it was written */
    static bool WriteFloat( CORE::CDataNode& node, const char* name, Float32 value, Float32 defaultValue );
    static bool WriteInt32( CORE::CDataNode& node, const char* name, Int32 value, Int32 defaultValue );
    static bool WriteUInt32( CORE::CDataNode& node, const char* name, UInt32 value, UInt32 defaultValue );
    static bool WriteBool( CORE::CDataNode& node, const char* name, bool value, bool defaultValue );
    static bool WriteString( CORE::CDataNode& node, const char* name, const CORE::CString& value, const CORE::CString& defaultValue );

    static Float32 ReadFloat( const CORE::CDataNode& node, const char* name, Float32 defaultValue );
    static Int32 ReadInt32( const CORE::CDataNode& node, const char* name, Int32 defaultValue );
    static UInt32 ReadUInt32( const CORE::CDataNode& node, const char* name, UInt32 defaultValue );
    static bool ReadBool( const CORE::CDataNode& node, const char* name, bool defaultValue );
    static CORE::CString ReadString( const CORE::CDataNode& node, const char* name, const CORE::CString& defaultValue );

    /** Writes the list when one of the 'count' values differs from the defaults; true when it was written */
    static bool WriteFloats( CORE::CDataNode& node, const char* name, const Float32* values, const Float32* defaults, UInt32 count );

    /** Reads the list; the values that are not there get the defaults */
    static void ReadFloats( const CORE::CDataNode& node, const char* name, Float32* values, const Float32* defaults, UInt32 count );

    /** Writes a list of floats of any length as the values of a child node, whatever the values; nothing when the list is empty (true when written) */
    static bool WriteFloatList( CORE::CDataNode& node, const char* name, const Float32* values, size_t count );

    /** Reads what WriteFloatList() writes; 'values' is empty when the node has no such list */
    static void ReadFloatList( const CORE::CDataNode& node, const char* name, GUCEF::vector< Float32 >& values );

    /** Writes a list of integers as the values of a child node; nothing when the list is empty (true when written) */
    static bool WriteUInt32s( CORE::CDataNode& node, const char* name, const GUCEF::vector< UInt32 >& values );
    static bool WriteInt32s( CORE::CDataNode& node, const char* name, const GUCEF::vector< Int32 >& values );
    static bool WriteStrings( CORE::CDataNode& node, const char* name, const CORE::CString::StringVector& values );

    /** Reads what the Write functions write; 'values' is empty when the node has no such list */
    static void ReadUInt32s( const CORE::CDataNode& node, const char* name, GUCEF::vector< UInt32 >& values );
    static void ReadInt32s( const CORE::CDataNode& node, const char* name, GUCEF::vector< Int32 >& values );
    static void ReadStrings( const CORE::CDataNode& node, const char* name, CORE::CString::StringVector& values );

    /** Whether the node holds nothing: no attributes and no children */
    static bool IsEmptyNode( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETVALUECODEC_H ? */
