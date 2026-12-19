/*
 *  assetpluginMAYA_TestApp: writer of synthetic Maya binary scene files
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_TESTAPP_TESTMAYABINARY_H
#define GUCEF_ASSETPLUGIN_MAYA_TESTAPP_TESTMAYABINARY_H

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Builds the bytes of a Maya binary file, an IFF file with big endian numbers: forms ("FOR4" with four byte sizes, or "FOR8"
 *  with eight byte sizes and sixteen byte chunk headers, the type of a form is four bytes in both) with chunks inside. A scene
 *  is a form "Maya" with a form "HEAD", one form per node (the type of the form is the code of the node type, the first chunk
 *  is "CREA"), forms "SLCT" and a form "CONS" with a form "CONN". The numbers are in the internal units of Maya: radians and
 *  ticks of 1/6000 s.
 */
class CTestMayaBinary
{
    public:

    /** 'wordSize' is 4 for FOR4 files and 8 for FOR8 files */
    explicit CTestMayaBinary( GUCEF::UInt32 wordSize );

    void BeginForm( const char* type );

    void EndForm( void );

    void Chunk( const char* tag, const GUCEF::vector< GUCEF::UInt8 >& data );

    /** The form "Maya" with the header form: the version, the units of the user interface, a file information */
    void BeginScene( const GUCEF::CORE::CString& version = "2020" );

    /** A node form with its creation chunk: 'code' is the node type code ("XFRM"), the form stays open for the attributes */
    void BeginNode( const char* code, const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& parent = GUCEF::CORE::CString::Empty, bool shared = false, bool withNodeId = false );

    /** A form "SLCT" with its selection chunk: the form stays open for the attributes */
    void BeginSelect( const GUCEF::CORE::CString& name );

    /** The forms "CONS" and "CONN": the connections follow, then EndConnections() */
    void BeginConnections( void );

    void Connect( const GUCEF::CORE::CString& source, const GUCEF::CORE::CString& destination, bool nextAvailable = false );

    void EndConnections( void );

    /** A chunk "DBLE" ("DBL2", "DBL3" for two and three numbers per element): the plug name, a flag byte and doubles */
    void Doubles( const char* tag, const GUCEF::CORE::CString& plug, const GUCEF::vector< GUCEF::Float64 >& values );

    void Floats( const char* tag, const GUCEF::CORE::CString& plug, const GUCEF::vector< GUCEF::Float32 >& values );

    void String( const GUCEF::CORE::CString& plug, const GUCEF::CORE::CString& text );

    /** A chunk "MATR" with the given count of doubles */
    void Matrix( const GUCEF::CORE::CString& plug, const GUCEF::vector< GUCEF::Float64 >& values );

    /** A chunk "FLGS" that declares the number of elements of an attribute */
    void Size( const GUCEF::CORE::CString& plug, GUCEF::UInt32 size );

    /** A time attribute: a chunk "DBLE" with a 32 bit integer of ticks */
    void Ticks( const GUCEF::CORE::CString& plug, GUCEF::Int32 ticks );

    /** The keys of an animation curve in a chunk "CMPD": a time in ticks (32 bit) and a value (double) per key */
    void Keys( const GUCEF::CORE::CString& plug, const GUCEF::vector< GUCEF::Int32 >& ticks, const GUCEF::vector< GUCEF::Float64 >& values );

    /** A chunk "CMPD" of another layout: a few bytes of data */
    void Compound( const GUCEF::CORE::CString& plug, GUCEF::UInt32 size );

    /**
     *  A chunk "MESH" with the geometry of a polygon mesh: vertices (xyz), edges (start, end, hard), the edges of the faces
     *  (an id, a flag when it is reversed; the faces end where 'faceSizes' say), normals (xyz per face edge, may be empty), and
     *  one uv set (uv pairs, an id per face edge) named 'uvSetName' ('uvSets' counts the sets that the chunk claims)
     */
    void Mesh( const GUCEF::vector< GUCEF::Float32 >& vertices, const GUCEF::vector< GUCEF::UInt32 >& edges, const GUCEF::vector< GUCEF::Int32 >& faceEdges,
               const GUCEF::vector< GUCEF::UInt32 >& faceSizes, const GUCEF::vector< GUCEF::Float32 >& normals, const GUCEF::CORE::CString& uvSetName,
               const GUCEF::vector< GUCEF::Float32 >& uvs, const GUCEF::vector< GUCEF::UInt32 >& uvIds, GUCEF::UInt32 uvSets = 1 );

    const GUCEF::vector< GUCEF::UInt8 >& GetBytes( void ) const;

    bool WriteToFile( const GUCEF::CORE::CString& relativePath ) const;

    /** Writes bytes as a file below the work folder */
    static bool WriteBytes( const GUCEF::CORE::CString& relativePath, const GUCEF::vector< GUCEF::UInt8 >& bytes );

    private:

    void PutTag( const char* tag );

    void PutNumber( GUCEF::UInt64 value, GUCEF::UInt32 width );

    void Attribute( const char* tag, const GUCEF::CORE::CString& plug, GUCEF::UInt8 flags, const GUCEF::vector< GUCEF::UInt8 >& value );

    GUCEF::UInt32 m_word;
    GUCEF::vector< GUCEF::UInt8 > m_bytes;
    GUCEF::vector< size_t > m_forms;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAYA_TESTAPP_TESTMAYABINARY_H ? */
