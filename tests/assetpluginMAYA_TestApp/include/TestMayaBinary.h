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
 *  Builds the bytes of a Maya binary file, an IFF file with big endian numbers: forms ("FOR4" with four byte sizes, or
 *  "FOR8" with eight byte sizes and sixteen byte chunk headers) with chunks inside. The helpers write the chunks that the
 *  importer decodes: header strings, node creation, selection, connections and attribute values.
 */
class CTestMayaBinary
{
    public:

    /** 'wordSize' is 4 for FOR4 files and 8 for FOR8 files */
    explicit CTestMayaBinary( GUCEF::UInt32 wordSize );

    void BeginForm( const char* type );

    void EndForm( void );

    void Chunk( const char* tag, const GUCEF::vector< GUCEF::UInt8 >& data );

    /** A chunk of up to three strings, each followed by a zero byte */
    void Text( const char* tag, const GUCEF::CORE::CString& first, const GUCEF::CORE::CString& second = GUCEF::CORE::CString::Empty, const GUCEF::CORE::CString& third = GUCEF::CORE::CString::Empty, GUCEF::UInt32 count = 1 );

    void Create( const GUCEF::CORE::CString& type, const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& parent = GUCEF::CORE::CString::Empty );

    void Select( const GUCEF::CORE::CString& name );

    void Connect( const GUCEF::CORE::CString& source, const GUCEF::CORE::CString& destination );

    /** An attribute with numbers: the type decides how they are stored ("double3": doubles, "float3": floats, "long": 32 bit integers, "doubleArray": a count and doubles) */
    void AttributeNumbers( const GUCEF::CORE::CString& plug, const GUCEF::CORE::CString& type, const GUCEF::vector< GUCEF::Float64 >& values );

    void AttributeString( const GUCEF::CORE::CString& plug, const GUCEF::CORE::CString& text );

    /** An attribute of a type with a layout that the importer does not decode: a few bytes of data */
    void AttributeOpaque( const GUCEF::CORE::CString& plug, const GUCEF::CORE::CString& type, GUCEF::UInt32 size );

    const GUCEF::vector< GUCEF::UInt8 >& GetBytes( void ) const;

    bool WriteToFile( const GUCEF::CORE::CString& relativePath ) const;

    /** Writes bytes as a file below the work folder */
    static bool WriteBytes( const GUCEF::CORE::CString& relativePath, const GUCEF::vector< GUCEF::UInt8 >& bytes );

    private:

    void PutTag( const char* tag );

    void PutNumber( GUCEF::UInt64 value, GUCEF::UInt32 width );

    void Pad( void );

    GUCEF::UInt32 m_word;
    GUCEF::vector< GUCEF::UInt8 > m_bytes;
    GUCEF::vector< size_t > m_forms;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAYA_TESTAPP_TESTMAYABINARY_H ? */
