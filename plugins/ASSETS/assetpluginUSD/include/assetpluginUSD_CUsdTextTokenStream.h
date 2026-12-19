/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKENSTREAM_H
#define GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKENSTREAM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKENIZER_H
#include "assetpluginUSD_CUsdTextTokenizer.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKENIZER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKENIZER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The tokens of a usda file with a few tokens of look ahead, and the error state of the read: the first error is
 *  kept, with the line it was found on. After an error every Peek gives the end token.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdTextTokenStream
{
    public:

    /** The deepest nesting of lists, dictionaries and prims that is read */
    static const UInt32 MaxNesting = 256;

    explicit CUsdTextTokenStream( CUsdTextTokenizer& tokenizer );

    /** The token 'ahead' places from the current one (0 to 3) */
    const CUsdTextToken& Peek( UInt32 ahead = 0 );

    /** Moves past the current token */
    void Take( void );

    /** Moves past the current token when it is this punctuation; says whether it was */
    bool AcceptPunctuation( char character );

    /** Moves past the punctuation, or fails */
    bool ExpectPunctuation( char character );

    /** Moves past an identifier with this text, or fails */
    bool ExpectIdentifier( const char* text );

    /** Takes any identifier into 'text', or fails */
    bool TakeIdentifier( CORE::CString& text );

    /** Takes a string into 'text', or fails */
    bool TakeString( CORE::CString& text );

    /** Takes a number into 'text', or fails */
    bool TakeNumber( CORE::CString& text );

    /** Keeps the first error, with the line of the current token; always false */
    bool Fail( const CORE::CString& message );

    bool HasFailed( void ) const;

    const CORE::CString& GetError( void ) const;

    /** Counts one level of nesting; fails when it is too deep */
    bool EnterNesting( void );

    void LeaveNesting( void );

    private:

    CUsdTextTokenStream( const CUsdTextTokenStream& src );              /**< not implemented */
    CUsdTextTokenStream& operator=( const CUsdTextTokenStream& src );   /**< not implemented */

    bool Fill( UInt32 count );

    private:

    CUsdTextTokenizer& m_tokenizer;
    CUsdTextToken m_look[ 4 ];
    UInt32 m_lookCount;
    CUsdTextToken m_end;
    bool m_failed;
    CORE::CString m_error;
    UInt32 m_nesting;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKENSTREAM_H ? */
