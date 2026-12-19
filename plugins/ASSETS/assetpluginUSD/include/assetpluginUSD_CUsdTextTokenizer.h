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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKENIZER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKENIZER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKEN_H
#include "assetpluginUSD_CUsdTextToken.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKEN_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKEN_H ? */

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
 *  Splits the text of a usda file into tokens. White space, line breaks and the comments (#, // and the C style block
 *  comment) are skipped: the reader finds the end of a statement from the grammar, not from the line break. The text is
 *  not copied: it has to stay in place while the tokenizer is used.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdTextTokenizer
{
    public:

    CUsdTextTokenizer( const char* text, UInt64 size );

    /** Reads the rest of the current line, without the line break (the "#usda 1.0" header of a file) */
    CORE::CString ReadLine( void );

    /** Reads the next token; at the end of the text it gives a TYPE_END token. False for text that is not a token (see GetError()) */
    bool Next( CUsdTextToken& token );

    const CORE::CString& GetError( void ) const;

    /** The line that the tokenizer is on, counted from 1 */
    UInt32 GetLine( void ) const;

    private:

    bool Fail( const CORE::CString& message );

    bool SkipPadding( void );

    bool ReadNumber( CUsdTextToken& token );

    void ReadIdentifier( CUsdTextToken& token );

    bool ReadString( CUsdTextToken& token );

    bool ReadAssetReference( CUsdTextToken& token );

    bool ReadScenePath( CUsdTextToken& token );

    /** Resolves the escape sequence after a backslash at the current position (which is past the backslash) */
    bool ReadEscape( void );

    void Flush( CORE::CString& out );

    bool HasMore( UInt64 count ) const;

    private:

    const char* m_text;
    UInt64 m_size;
    UInt64 m_position;
    UInt32 m_line;
    CORE::CString m_error;
    GUCEF::vector< char > m_buffer;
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKENIZER_H ? */
