/*
 *  assetpluginUNITY_TestApp: Synthetic SerializedFiles for the tests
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYSERIALIZEDFILE_H
#define GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYSERIALIZEDFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Bytes of a synthetic SerializedFile, little endian unless told otherwise */
class CTestBytes
{
    public:

    GUCEF::vector< GUCEF::UInt8 > bytes;

    void Unsigned( GUCEF::UInt64 value, GUCEF::UInt32 count, bool bigEndian = false );
    void Text( const char* text );                          /**< the characters and a zero */
    void String( const char* text );                        /**< length, characters, aligned to 4 */
    void Float( GUCEF::Float32 value );
    void Align( void );                                     /**< to 4 bytes */
    void Zeros( GUCEF::UInt32 count );
    void Append( const char* characters, size_t count );
    void Append( const CTestBytes& other );
};

/** A node of a type tree: level, flags (1: array), type, name, byte size (-1: variable) and meta flags (0x4000 or 0x8000: align) */
class STestNode
{
    public:

    GUCEF::UInt8 level;
    GUCEF::UInt8 flags;
    const char* type;
    const char* name;
    GUCEF::Int32 byteSize;
    GUCEF::Int32 metaFlags;
};

/**
 *  Builds a SerializedFile of format 22 with type trees: types, external files and objects whose bytes the test made.
 *  The types of the objects are the indices AddType() returns, the files of PPtr values the indices AddExternal() returns.
 */
class CTestSerializedFileBuilder
{
    public:

    CTestSerializedFileBuilder( void );

    /** A type with its type tree; the first node is the root */
    GUCEF::UInt32 AddType( GUCEF::Int32 classId, bool isStripped, const STestNode* nodes, GUCEF::UInt32 nodeCount );

    /** An external file named by the 32 hexadecimal digits of the GUID text a CUnityReference has; the 1 based index of the file in a PPtr */
    GUCEF::UInt32 AddExternal( const char* guidText, GUCEF::Int32 type );

    /** An object of the type with its serialized bytes */
    void AddObject( GUCEF::Int64 pathId, GUCEF::UInt32 typeIndex, const CTestBytes& data );

    /** The bytes of the file */
    GUCEF::vector< GUCEF::UInt8 > Build( void ) const;

    private:

    CTestBytes m_types;
    GUCEF::UInt32 m_typeCount;
    CTestBytes m_externals;
    GUCEF::UInt32 m_externalCount;
    GUCEF::vector< GUCEF::Int64 > m_pathIds;
    GUCEF::vector< GUCEF::UInt32 > m_typeIndices;
    GUCEF::vector< CTestBytes > m_objects;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A SerializedFile of format 22 with a GameObject and a stripped Transform */
GUCEF::vector< GUCEF::UInt8 > MakeTestSerializedFile( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYSERIALIZEDFILE_H ? */
