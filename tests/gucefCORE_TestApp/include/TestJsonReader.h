/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_TESTAPP_TESTJSONREADER_H
#define GUCEF_CORE_TESTAPP_TESTJSONREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace CORETEST {

/**
 *  A strict reader of JSON (RFC 8259) for tests of JSON codecs. It shares no code with any codec nor with
 *  CJsonSyntaxValidator, so it can judge what they accept and write.
 *
 *  A document is turned into a canonical text which is the same for documents that hold the same data: no white space,
 *  the members of an object in the order of their names, numbers by value and strings by their bytes.
 *  The canonical text of a tree of data nodes is made the same way, which allows for a comparison of the two.
 */
class CTestJsonReader
{
    public:

    /** Reads the bytes as one JSON text. False when they are not strictly valid, with the reason and its byte offset in 'result' */
    static bool GetCanonicalForm( const char* bytes, GUCEF::UInt32 byteCount, GUCEF::CORE::CString& result );

    /** The canonical text of the document the tree stands for */
    static GUCEF::CORE::CString GetCanonicalForm( const GUCEF::CORE::CDataNode& tree );

    private:

    CTestJsonReader( const char* bytes, GUCEF::UInt32 byteCount );

    bool Fail( const char* reason );
    bool IsAt( char c ) const;
    bool Take( char c );
    void SkipWhiteSpace( void );
    bool ReadValue( GUCEF::CORE::CString& canonical );
    bool ReadObject( GUCEF::CORE::CString& canonical );
    bool ReadArray( GUCEF::CORE::CString& canonical );
    bool ReadNumber( GUCEF::CORE::CString& canonical );
    bool ReadString( GUCEF::CORE::CString& canonical );
    bool ReadHexQuad( GUCEF::UInt32& value );
    bool ReadDigits( void );
    bool ReadLiteral( const char* literal, GUCEF::CORE::CString& canonical );

    static GUCEF::CORE::CString CanonicalNumber( GUCEF::Float64 number );
    static GUCEF::CORE::CString CanonicalValue( const GUCEF::CORE::CVariant& value );
    static GUCEF::CORE::CString CanonicalObject( GUCEF::vector< GUCEF::CORE::CString >& members );

    const char* m_bytes;
    GUCEF::UInt32 m_byteCount;
    GUCEF::UInt32 m_position;
    GUCEF::CORE::CString m_error;
};

}; /* namespace CORETEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_TESTAPP_TESTJSONREADER_H ? */
