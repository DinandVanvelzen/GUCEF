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

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H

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

#ifndef GUCEF_PRODUCTMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODUCTMAN_MACROS_H
#endif /* GUCEF_PRODUCTMAN_MACROS_H ? */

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
 *  The rules the documents of gucefPRODMAN share (the catalogue, the content pack, the installed registry): the form of
 *  identifiers, display text, URLs, colours, language tags and versions, the stops that keep a hostile document from
 *  costing memory, and the strict reading of fields. They build on PATCHER::CReleaseDocumentRules, so a product id is
 *  the same kind of identifier as the product of a release.
 *
 *  Every string that is measured here is measured in bytes (ByteSize() minus the terminator), never in code points.
 *  Plain text, no variables are resolved when a field is read.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductDocumentRules
{
    public:

    static const UInt32 MaxTextBytes = 256;             /**< names, labels, titles */
    static const UInt32 MaxDescriptionBytes = 8192;     /**< descriptions and news bodies */
    static const UInt32 MaxUrlBytes = 2048;
    static const UInt32 MaxIdentifierBytes = 128;
    static const UInt32 MaxLanguageTagBytes = 16;
    static const UInt32 MaxVersionBytes = 64;
    static const UInt32 MaxApplicationIdBytes = 128;

    static const UInt32 MaxProducts = 4096;
    static const UInt32 MaxChannelsPerProduct = 32;
    static const UInt32 MaxComponentsPerProduct = 256;
    static const UInt32 MaxStoresPerProduct = 16;
    static const UInt32 MaxRepositoriesPerProduct = 16;
    static const UInt32 MaxPlatformsPerProduct = 64;
    static const UInt32 MaxParentDepth = 16;
    static const UInt32 MaxHeroImagesPerProduct = 32;
    static const UInt32 MaxNewsItems = 2048;
    static const UInt32 MaxLanguagesPerText = 64;
    static const UInt32 MaxFiltersPerItem = 64;
    static const UInt32 MaxRegisteredInstalls = 4096;

    /** The bytes of the UTF-8 text: Length() counts code points, which is not what is measured or stored */
    static UInt32 ByteLength( const CORE::CString& text );

    /** 1 to MaxIdentifierBytes characters of [A-Za-z0-9._-] */
    static bool IsIdentifier( const CORE::CString& text );

    /** Valid UTF-8 without control characters, at most maxBytes */
    static bool IsText( const CORE::CString& text, UInt32 maxBytes, bool allowEmpty );

    /** Valid UTF-8 at most maxBytes; line feeds, carriage returns and tabs are allowed, other control characters are not */
    static bool IsMultilineText( const CORE::CString& text, UInt32 maxBytes, bool allowEmpty );

    /** A link a person opens: http or https, no blanks or control characters, at most MaxUrlBytes. The empty text is allowed when asked */
    static bool IsWebUrl( const CORE::CString& text, bool allowEmpty );

    /** A path below a root: relative, '/' separated, no "..", no drive, no control characters (the rules of the release documents); the empty text is allowed when asked */
    static bool IsRelativePath( const CORE::CString& text, bool allowEmpty );

    /** "en", "en-US", "pt-BR": letters first, then letters, digits and dashes, at most MaxLanguageTagBytes */
    static bool IsLanguageTag( const CORE::CString& text );

    /** "#RRGGBB" or "#RRGGBBAA"; the empty text is allowed when asked */
    static bool IsColour( const CORE::CString& text, bool allowEmpty );

    /** Up to four numbers of decimal digits separated by dots ("1", "1.2", "1.2.3.4"); the empty text is allowed when asked */
    static bool IsVersion( const CORE::CString& text, bool allowEmpty );

    /**
     *  Compares two versions by their numbers, a missing number is 0 ("1.2" equals "1.2.0.0"). Text that is not a version
     *  compares as 0.
     *  @return -1, 0 or 1
     */
    static Int32 CompareVersions( const CORE::CString& a, const CORE::CString& b );

    /** "platform" or "platform-architecture" in lower case letters, digits and underscores ("linux", "windows-x64") */
    static bool IsPlatformKey( const CORE::CString& text );

    /** Whether the text is one of the values */
    static bool Contains( const CORE::CString::StringVector& values, const CORE::CString& text );

    /** Whether the list holds no value twice and every value passes IsIdentifier(); false also when it is longer than maxCount */
    static bool IsIdentifierList( const CORE::CString::StringVector& values, UInt32 maxCount );

    /** Reads a list of strings written as the values of a child node (or as comma separated text); false when it has more than maxCount elements */
    static bool ReadList( const CORE::CDataNode& node, const CORE::CString& name, UInt32 maxCount, CORE::CString::StringVector& values );

    /** Writes a list as the values of a child node; nothing for an empty list */
    static bool WriteList( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString::StringVector& values );

    /** Reads a number of 0 to maxValue; an absent field gives the default, anything else that is not a whole number in range is refused */
    static bool ReadBoundedUInt32( const CORE::CDataNode& node, const CORE::CString& name, UInt32 defaultValue, UInt32 maxValue, UInt32& value );

    /** Adds "where: what" to the list of problems */
    static void AddProblem( CORE::CString::StringVector& problems, const CORE::CString& where, const CORE::CString& what );

    /** Joins the problems for a log line or an error text, at most maxProblems of them ("... and n more") */
    static CORE::CString JoinProblems( const CORE::CString::StringVector& problems, UInt32 maxProblems = 8 );

    private:

    CProductDocumentRules( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */
