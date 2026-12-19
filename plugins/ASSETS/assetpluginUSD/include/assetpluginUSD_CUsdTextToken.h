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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKEN_H
#define GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKEN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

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
 *  One token of a usda text file: an identifier (with its namespace colons: "xformOp:translate"), a number (also
 *  "inf", "-inf" and "nan"), a string (quotes removed, escapes resolved), an asset reference (the text between the
 *  at signs), a scene path (the text between the angle brackets) or one punctuation character.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdTextToken
{
    public:

    enum EType
    {
        TYPE_END = 0,
        TYPE_IDENTIFIER,
        TYPE_NUMBER,
        TYPE_STRING,
        TYPE_ASSET,
        TYPE_PATH,
        TYPE_PUNCTUATION
    };

    CUsdTextToken( void );

    void Set( EType type, const CORE::CString& text, UInt32 line );

    EType GetType( void ) const;

    /** The text of the token; for punctuation the character */
    const CORE::CString& GetText( void ) const;

    /** The line of the file the token starts on, counted from 1 */
    UInt32 GetLine( void ) const;

    bool IsEnd( void ) const;

    /** True for the punctuation character 'character' */
    bool IsPunctuation( char character ) const;

    /** True for an identifier with exactly this text */
    bool IsIdentifier( const char* text ) const;

    /** A description for error messages: the kind of token and its text */
    CORE::CString Describe( void ) const;

    private:

    EType m_type;
    CORE::CString m_text;
    UInt32 m_line;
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKEN_H ? */
