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

#ifndef GUCEF_CORE_TESTAPP_TESTXMLREADER_H
#define GUCEF_CORE_TESTAPP_TESTXMLREADER_H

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
 *  A strict reader of well-formed XML 1.0 in UTF-8 without a document type declaration, for tests of XML codecs. It
 *  shares no code with any codec, so it can judge what they accept and write.
 *
 *  A document is turned into a canonical text which is the same for documents that hold the same data: elements with
 *  their attributes in the order of the names, their own text and their child elements in document order. Comments and
 *  processing instructions are no data. Neither is the layout of the tags, of which a tree of data nodes keeps nothing:
 *  white space with a line break in it is left out of the text of an element with child elements, and so is a text
 *  of only that.
 *  The canonical text of a tree of data nodes is made the same way, which allows for a comparison of the two.
 */
class CTestXmlReader
{
    public:

    /** Reads the bytes as one XML document. False when it is not well-formed, with the reason and its byte offset in 'result' */
    static bool GetCanonicalForm( const char* bytes, GUCEF::UInt32 byteCount, GUCEF::CORE::CString& result );

    /** The canonical text of the document the tree stands for */
    static GUCEF::CORE::CString GetCanonicalForm( const GUCEF::CORE::CDataNode& tree );

    private:

    /** Bytes in memory. A string class is not used for it since those may count or cut by character */
    typedef GUCEF::vector< char > TBytes;

    CTestXmlReader( const char* bytes, GUCEF::UInt32 byteCount );

    bool Fail( const char* reason );
    bool IsAt( const char* text ) const;
    bool Take( const char* text );
    bool SkipWhiteSpace( void );
    bool ReadDeclaration( void );
    bool ReadDeclarationItem( const char* name, GUCEF::CORE::CString& value );
    bool SkipMisc( void );
    bool SkipComment( void );
    bool SkipProcessingInstruction( void );
    bool ReadCharacter( TBytes& out );
    bool ReadReference( TBytes& out );
    bool ReadName( TBytes& name );
    bool ReadAttributes( GUCEF::vector< GUCEF::CORE::CString >& attributes, bool& isEmptyElement );
    bool ReadElement( GUCEF::CORE::CString& canonical );

    static bool IsNameCharacter( GUCEF::UInt32 codePoint, bool isFirst );
    static GUCEF::CORE::CString CanonicalBytes( const TBytes& bytes );
    static GUCEF::CORE::CString CanonicalElement( const GUCEF::CORE::CString& name                  ,
                                                  GUCEF::vector< GUCEF::CORE::CString >& attributes ,
                                                  const TBytes& text                                ,
                                                  const GUCEF::CORE::CString& children              );

    const char* m_bytes;
    GUCEF::UInt32 m_byteCount;
    GUCEF::UInt32 m_position;
    GUCEF::CORE::CString m_error;
};

}; /* namespace CORETEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_TESTAPP_TESTXMLREADER_H ? */
