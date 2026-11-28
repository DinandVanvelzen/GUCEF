/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H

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

#ifndef GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H
#include "gucefPATCHER_CReleaseValidationReport.h"
#define GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H
#endif /* GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The rules the release documents share: the form of paths, identifiers, digests and numbers, and the strict reading
 *  of fields from a data node. Documents come from the network, so every reader here refuses what it does not fully
 *  understand instead of guessing: a number is decimal digits only, a digest is lower case hex of the exact length,
 *  a variable such as $TEMPDIR$ in a value is text, never resolved.
 *
 *  Paths are relative, '/' separated, UTF-8, and compared byte for byte (ComparePaths), so an order of paths is the
 *  same on every platform.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleaseDocumentRules
{
    public:

    static const UInt32 MaxPathBytes = 1024;
    static const UInt32 MaxSegmentBytes = 255;
    static const UInt32 MaxIdentifierBytes = 128;
    static const UInt32 MaxTextBytes = 256;
    static const UInt32 DigestHexDigits = 64;           /**< SHA-256 */

    /** Stops for absurd documents, far beyond any real product: refused before they cost memory or time */
    static const UInt32 MaxFiles = 1000000;
    static const UInt32 MaxComponents = 1024;
    static const UInt32 MaxPlatforms = 64;
    static const UInt64 MaxTotalSize;                   /**< 64 TiB, also the largest file */

    /** The stops validation applies; the defaults are the constants above. A caller may be stricter */
    struct GUCEF_PATCHER_EXPORT_CPP SLimits
    {
        UInt32 maxFiles;
        UInt32 maxComponents;
        UInt32 maxPlatforms;
        UInt64 maxTotalSize;
        UInt64 maxFileSize;

        SLimits( void );
    };

    /** The first path segment the engine keeps for itself in an install: staging, backups and the journal */
    static const CORE::CString ReservedTopLevelSegment;

    /** The SHA-256 of no bytes */
    static const CORE::CString EmptySha256Hex;

    /** Byte order of paths, the same on every platform: strcmp of the UTF-8 */
    struct GUCEF_PATCHER_EXPORT_CPP SPathLess
    {
        bool operator()( const CORE::CString& a, const CORE::CString& b ) const;
    };
    typedef GUCEF::set< CORE::CString, SPathLess > TPathSet;

    static Int32 ComparePaths( const CORE::CString& a, const CORE::CString& b );

    /** 1 to maxBytes characters of [A-Za-z0-9._-] */
    static bool IsIdentifier( const CORE::CString& text, UInt32 maxBytes = MaxIdentifierBytes );

    /** Valid UTF-8 without control characters, at most maxBytes */
    static bool IsDisplayText( const CORE::CString& text, UInt32 maxBytes, bool allowEmpty );

    /** The rule a relative path breaks, ISSUE_NONE for a path that is allowed */
    static CReleaseValidationReport::TIssueCode CheckRelativePath( const CORE::CString& path );

    /** Whether Windows can store every segment of a valid relative path (no <>"|?*, trailing dot or space, device name) */
    static bool IsPortablePath( const CORE::CString& path );

    /** The path as a case insensitive file system sees it, for collision checks */
    static CORE::CString FoldCase( const CORE::CString& path );

    /** The directory part of a path, empty for a path without '/' */
    static CORE::CString GetParentPath( const CORE::CString& path );

    /** Decimal digits only, no sign, no spaces, no overflow */
    static bool ParseDecimalUInt64( const CORE::CString& text, UInt64& value );

    /** Adds without passing the limit; false (and total unchanged) when the sum would */
    static bool AddWithLimit( UInt64& total, UInt64 amount, UInt64 limit );

    /**
     *  Reads a number written as decimal text (or a JSON integer). An absent field gives the default when it is not
     *  required; anything that is not a whole number in range is refused
     */
    static bool ReadUInt64( const CORE::CDataNode& node, const CORE::CString& name, bool required, UInt64 defaultValue, UInt64& value );

    /** Reads true / false (a boolean or the words); an absent field gives the default; anything else is refused */
    static bool ReadBool( const CORE::CDataNode& node, const CORE::CString& name, bool defaultValue, bool& value );

    /** Reads text as it is: no variables resolved. An absent field gives empty text */
    static CORE::CString ReadString( const CORE::CDataNode& node, const CORE::CString& name );

    /** Writes a number as decimal text, which every data store codec keeps exact */
    static void WriteUInt64( CORE::CDataNode& node, const CORE::CString& name, UInt64 value );

    /** Writes the map as a child object of the given name with one attribute per entry; nothing for an empty map */
    static void WriteStringMap( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString::StringMap& values );

    /** Reads a map written by WriteStringMap(): the attributes and the valued children of the child of the given name */
    static bool ReadStringMap( const CORE::CDataNode& node, const CORE::CString& name, UInt32 maxEntries, CORE::CString::StringMap& values );

    /** The attribute map rules: at most maxEntries, names identifiers of at most 64 bytes, values display text */
    static bool AreValidAttributes( const CORE::CString::StringMap& attributes, UInt32 maxEntries );

    private:

    CReleaseDocumentRules( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */
