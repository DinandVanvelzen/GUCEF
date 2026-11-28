/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CLOCALIZEDTEXT_H
#define GUCEF_PRODMAN_CLOCALIZEDTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODMAN_MACROS_H
#endif /* GUCEF_PRODMAN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A text in several languages with a fallback (gucefPRODMAN design section 5, "per-language text with fallback"):
 *  the text per language tag ("en", "de", "pt-BR") and a default text for a language that has none.
 *
 *  Resolve() picks, in this order: the wanted language exactly, its primary subtag ("pt" for "pt-BR"), the fallback
 *  language exactly, its primary subtag, the default text, and as the last resort the text of the first language
 *  (in tag order), so a text that exists in any form is never lost. The language tag "default" is the default text.
 *
 *  The configuration form is an object of language tags and texts, or one plain text for the default:
 *  { "default": "Welcome", "en": "Welcome", "de": "Willkommen" }, or "Welcome".
 */
class GUCEF_PRODMAN_PUBLIC_CPP CLocalizedText : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString DefaultKey;          /**< "default" */

    CLocalizedText( void );

    /** A text with a default only */
    explicit CLocalizedText( const CORE::CString& defaultText );

    CLocalizedText( const CLocalizedText& src );

    virtual ~CLocalizedText();

    CLocalizedText& operator=( const CLocalizedText& src );

    bool operator==( const CLocalizedText& other ) const;

    void SetDefaultText( const CORE::CString& text );

    const CORE::CString& GetDefaultText( void ) const;

    /** Sets the text of a language; false for a tag that is not a language tag (and for "default", use SetDefaultText()) */
    bool SetText( const CORE::CString& language, const CORE::CString& text );

    /** The text of exactly this language; false when there is none */
    bool GetText( const CORE::CString& language, CORE::CString& text ) const;

    /** The language tags that have a text, in tag order */
    void GetLanguages( CORE::CString::StringVector& languages ) const;

    UInt32 GetLanguageCount( void ) const;

    /** Whether there is no text at all */
    bool IsEmpty( void ) const;

    /** The text for the language, see the class description; false (and empty text) when the text is empty */
    bool Resolve( const CORE::CString& language, const CORE::CString& fallbackLanguage, CORE::CString& text ) const;

    /** Adds what is wrong to the problems: language tags, the number of languages, and every text (at most maxBytes, line breaks only when multiline) */
    void Validate( const CORE::CString& where, UInt32 maxBytes, bool multiline, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** The part of the tag before the first dash */
    static CORE::CString GetPrimarySubtag( const CORE::CString& language );

    CORE::CString m_defaultText;
    CORE::CString::StringMap m_texts;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CLOCALIZEDTEXT_H ? */
