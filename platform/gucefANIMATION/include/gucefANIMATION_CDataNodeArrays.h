/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CDATANODEARRAYS_H
#define GUCEF_ANIMATION_CDATANODEARRAYS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The arrays of the data node documents of the definitions (.guprig, .gupcloth, .guphair): a list of numbers is one attribute
 *  of the node that holds base64 text of the little-endian values ("base64-le"), so a document is the same in a text codec
 *  (json, xml) and in a binary one. An empty list is an absent attribute. A string list is an array node of values. A scalar
 *  float is a list of one.
 *
 *  The Get functions leave 'problem' with the name of the attribute that is not base64 of whole values of the type.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CDataNodeArrays
{
    public:

    typedef GUCEF::vector< UInt8 > TUInt8Vector;
    typedef GUCEF::vector< UInt16 > TUInt16Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;

    /** The value of the "encoding" attribute of a document */
    static const char* const Encoding;

    /** Whether 'count' values of 'bytesPerValue' bytes fit the 32 bit size of an encoded list */
    static bool IsEncodable( size_t count, size_t bytesPerValue );

    /** The base64 text of the values; empty text for an empty list */
    static CORE::CString EncodeUInt8s( const TUInt8Vector& values );
    static CORE::CString EncodeUInt16s( const TUInt16Vector& values );
    static CORE::CString EncodeUInt32s( const TUInt32Vector& values );
    static CORE::CString EncodeFloats( const TFloat32Vector& values );
    static CORE::CString EncodeFloat( Float32 value );

    /** The values of base64 text; false for text that is not base64 or does not hold whole values */
    static bool DecodeUInt8s( const CORE::CString& text, TUInt8Vector& values );
    static bool DecodeUInt16s( const CORE::CString& text, TUInt16Vector& values );
    static bool DecodeUInt32s( const CORE::CString& text, TUInt32Vector& values );
    static bool DecodeFloats( const CORE::CString& text, TFloat32Vector& values );

    /** Sets the attribute 'name' of the node; nothing for an empty list */
    static void PutUInt8s( CORE::CDataNode& node, const char* name, const TUInt8Vector& values );
    static void PutUInt16s( CORE::CDataNode& node, const char* name, const TUInt16Vector& values );
    static void PutUInt32s( CORE::CDataNode& node, const char* name, const TUInt32Vector& values );
    static void PutFloats( CORE::CDataNode& node, const char* name, const TFloat32Vector& values );
    static void PutFloat( CORE::CDataNode& node, const char* name, Float32 value );

    /** Adds the child 'name', an array node with an entry per string */
    static void PutStrings( CORE::CDataNode& node, const char* name, const CORE::CString::StringVector& values );

    /** Reads the attribute 'name'; an absent attribute is an empty list */
    static bool GetUInt8s( const CORE::CDataNode& node, const char* name, TUInt8Vector& values, CORE::CString& problem );
    static bool GetUInt16s( const CORE::CDataNode& node, const char* name, TUInt16Vector& values, CORE::CString& problem );
    static bool GetUInt32s( const CORE::CDataNode& node, const char* name, TUInt32Vector& values, CORE::CString& problem );
    static bool GetFloats( const CORE::CDataNode& node, const char* name, TFloat32Vector& values, CORE::CString& problem );

    /** Reads a scalar float; an absent attribute leaves 'value' as it is */
    static bool GetFloat( const CORE::CDataNode& node, const char* name, Float32& value, CORE::CString& problem );

    /** Reads the child 'name' as a string list; no such child is an empty list */
    static void GetStrings( const CORE::CDataNode& node, const char* name, CORE::CString::StringVector& values );

    /** Whether the "encoding" attribute of the document names Encoding (an absent one does); 'problem' names the other encoding */
    static bool CheckEncoding( const CORE::CDataNode& node, CORE::CString& problem );

    private:

    CDataNodeArrays( void );                                        /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CDATANODEARRAYS_H ? */
