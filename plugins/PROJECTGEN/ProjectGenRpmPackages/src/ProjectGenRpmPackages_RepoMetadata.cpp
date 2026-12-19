/*
 *  ProjectGenRpmPackages: ProjectGen plugin which provides packages from RPM package feeds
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>
#include <string>
#include <vector>
#include <cstring>
#include <cctype>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_PROJECTGEN_DATATYPES_H
#include "gucefProjectGen_DataTypes.h"
#define GUCEF_PROJECTGEN_DATATYPES_H
#endif /* GUCEF_PROJECTGEN_DATATYPES_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#include "ProjectGenRpmPackages_RepoMetadata.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace RPMPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const GUCEF_MODULE_PROVIDES_PREFIX = "gucef-module(";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The name of an element without its namespace prefix: rpm:entry gives entry */
static CORE::CString
LocalName( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CORE::CString& name = node.GetName();
    CORE::Int32 colon = name.HasChar( ':' );
    if ( colon >= 0 )
        return name.SubstrFromRange( (CORE::UInt32) colon+1, name.Length() );
    return name;
}

/*-------------------------------------------------------------------------*/

static bool
LoadXml( const CORE::CString& path, CORE::CDataNode& document )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec = GetXmlDStoreCodec();
    if ( codec.IsNULL() || !codec->BuildDataTree( &document, path ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "RpmPackageProvider: Unable to read the XML file " + path );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The root element with the name given: the document node itself or its child */
static const CORE::CDataNode*
FindRoot( const CORE::CDataNode& document, const CORE::CString& name )
{GUCEF_TRACE;

    if ( LocalName( document ) == name )
        return &document;

    CORE::CDataNode::const_iterator i = document.ConstBegin();
    while ( i != document.ConstEnd() )
    {
        if ( LocalName( *(*i) ) == name )
            return (*i);
        ++i;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

static const CORE::CDataNode*
FindChildByLocalName( const CORE::CDataNode& parent, const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CDataNode::const_iterator i = parent.ConstBegin();
    while ( i != parent.ConstEnd() )
    {
        if ( LocalName( *(*i) ) == name )
            return (*i);
        ++i;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Attribute( const CORE::CDataNode& node, const CORE::CString& name )
{GUCEF_TRACE;

    return node.GetAttributeValue( name ).AsString().Trim( true ).Trim( false );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Text( const CORE::CDataNode& node )
{GUCEF_TRACE;

    return node.GetValue().AsString().Trim( true ).Trim( false );
}

/*-------------------------------------------------------------------------*/

/** "sha256" and a digest give "sha256:<digest>" */
static CORE::CString
MakeChecksum( const CORE::CString& type, const CORE::CString& digest )
{GUCEF_TRACE;

    if ( type.IsNULLOrEmpty() || digest.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    return type.Lowercase() + ":" + digest.Lowercase();
}

/*-------------------------------------------------------------------------*/

/** The names of the entries of a requires or provides list, without the rpm internals (rpmlib(...)) and file paths */
static void
ReadEntries( const CORE::CDataNode& list, bool isRequires, CORE::CStringSet& names )
{GUCEF_TRACE;

    CORE::CDataNode::const_iterator i = list.ConstBegin();
    while ( i != list.ConstEnd() )
    {
        const CORE::CDataNode& entry = *(*i);
        ++i;
        if ( LocalName( entry ) != "entry" )
            continue;

        CORE::CString name = Attribute( entry, "name" );
        if ( name.IsNULLOrEmpty() )
            continue;
        if ( isRequires && ( name.StartsWith( "rpmlib(" ) || name.StartsWith( "/" ) ) )
            continue;
        names.insert( name );
    }
}

/*-------------------------------------------------------------------------*/

/** rpmvercmp of two version or release strings */
static int
CompareSegments( const char* one, const char* two )
{GUCEF_TRACE;

    if ( 0 == strcmp( one, two ) )
        return 0;

    while ( *one || *two )
    {
        while ( *one && !isalnum( (unsigned char) *one ) && *one != '~' && *one != '^' ) ++one;
        while ( *two && !isalnum( (unsigned char) *two ) && *two != '~' && *two != '^' ) ++two;

        // tilde sorts before everything, even the end of the string
        if ( *one == '~' || *two == '~' )
        {
            if ( *one != '~' ) return 1;
            if ( *two != '~' ) return -1;
            ++one; ++two;
            continue;
        }

        // caret sorts after the end of the string but before anything else
        if ( *one == '^' || *two == '^' )
        {
            if ( !*one ) return -1;
            if ( !*two ) return 1;
            if ( *one != '^' ) return 1;
            if ( *two != '^' ) return -1;
            ++one; ++two;
            continue;
        }

        if ( !( *one && *two ) )
            break;

        const char* end1 = one;
        const char* end2 = two;
        bool isNumeric = false;
        if ( isdigit( (unsigned char) *end1 ) )
        {
            while ( *end1 && isdigit( (unsigned char) *end1 ) ) ++end1;
            while ( *end2 && isdigit( (unsigned char) *end2 ) ) ++end2;
            isNumeric = true;
        }
        else
        {
            while ( *end1 && isalpha( (unsigned char) *end1 ) ) ++end1;
            while ( *end2 && isalpha( (unsigned char) *end2 ) ) ++end2;
        }

        // the segments are of different kinds: a numeric one is newer
        if ( one == end1 ) return -1;
        if ( two == end2 ) return isNumeric ? 1 : -1;

        if ( isNumeric )
        {
            while ( *one == '0' ) ++one;
            while ( *two == '0' ) ++two;
            size_t length1 = (size_t) ( end1 - one );
            size_t length2 = (size_t) ( end2 - two );
            if ( length1 > length2 ) return 1;
            if ( length2 > length1 ) return -1;
        }

        size_t length = (size_t) ( end1 - one );
        if ( (size_t) ( end2 - two ) < length )
            length = (size_t) ( end2 - two );
        int result = strncmp( one, two, length );
        if ( 0 != result )
            return result < 0 ? -1 : 1;

        one = end1;
        two = end2;
    }

    if ( !*one && !*two )
        return 0;
    return *one ? 1 : -1;
}

/*-------------------------------------------------------------------------*/

/** Splits [epoch:]version-release. A missing epoch is 0 */
static void
SplitEvr( const CORE::CString& evr, CORE::CString& epoch, CORE::CString& version, CORE::CString& release )
{GUCEF_TRACE;

    CORE::CString rest = evr;
    epoch = "0";
    CORE::Int32 colon = rest.HasChar( ':' );
    if ( colon > 0 )
    {
        epoch = rest.SubstrFromRange( 0, (CORE::UInt32) colon );
        rest = rest.SubstrFromRange( (CORE::UInt32) colon+1, rest.Length() );
    }
    CORE::Int32 dash = rest.HasChar( '-', false );
    if ( dash > 0 )
    {
        version = rest.SubstrFromRange( 0, (CORE::UInt32) dash );
        release = rest.SubstrFromRange( (CORE::UInt32) dash+1, rest.Length() );
    }
    else
    {
        version = rest;
        release.Clear();
    }
}

/*-------------------------------------------------------------------------*/

int
CompareVersions( const CORE::CString& a, const CORE::CString& b )
{GUCEF_TRACE;

    CORE::CString epochA, versionA, releaseA, epochB, versionB, releaseB;
    SplitEvr( a, epochA, versionA, releaseA );
    SplitEvr( b, epochB, versionB, releaseB );

    int result = CompareSegments( epochA.C_String(), epochB.C_String() );
    if ( 0 == result )
        result = CompareSegments( versionA.C_String(), versionB.C_String() );
    if ( 0 == result )
        result = CompareSegments( releaseA.C_String(), releaseB.C_String() );
    return result;
}

/*-------------------------------------------------------------------------*/

std::vector< CPackageRecord >
SelectNewest( const std::vector< CPackageRecord >& packages )
{GUCEF_TRACE;

    std::vector< CPackageRecord > result;
    std::map< CORE::CString, size_t > indexOfName;

    std::vector< CPackageRecord >::const_iterator i = packages.begin();
    while ( i != packages.end() )
    {
        std::map< CORE::CString, size_t >::iterator existing = indexOfName.find( (*i).name );
        if ( existing == indexOfName.end() )
        {
            indexOfName[ (*i).name ] = result.size();
            result.push_back( *i );
        }
        else
        if ( CompareVersions( (*i).version, result[ (*existing).second ].version ) > 0 )
        {
            result[ (*existing).second ] = *i;
        }
        ++i;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

bool
ReadRepomd( const CORE::CString& repomdPath ,
            const CORE::CString& dataType   ,
            SRepoDataFile& dataFile         )
{GUCEF_TRACE;

    CORE::CDataNode document;
    if ( !LoadXml( repomdPath, document ) )
        return false;

    const CORE::CDataNode* root = FindRoot( document, "repomd" );
    if ( GUCEF_NULL == root )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "RpmPackageProvider: " + repomdPath + " is not a repomd.xml" );
        return false;
    }

    CORE::CDataNode::const_iterator i = root->ConstBegin();
    while ( i != root->ConstEnd() )
    {
        const CORE::CDataNode& data = *(*i);
        ++i;
        if ( LocalName( data ) != "data" || Attribute( data, "type" ) != dataType )
            continue;

        const CORE::CDataNode* location = FindChildByLocalName( data, "location" );
        if ( GUCEF_NULL == location || Attribute( *location, "href" ).IsNULLOrEmpty() )
            continue;

        dataFile.type = dataType;
        dataFile.location = Attribute( *location, "href" );
        dataFile.checksum.Clear();
        const CORE::CDataNode* checksum = FindChildByLocalName( data, "checksum" );
        if ( GUCEF_NULL != checksum )
            dataFile.checksum = MakeChecksum( Attribute( *checksum, "type" ), Text( *checksum ) );
        return true;
    }

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "RpmPackageProvider: " + repomdPath + " lists no data file of type " + dataType );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
ReadPrimary( const CORE::CString& primaryPath        ,
             const CORE::CString& architecture       ,
             std::vector< CPackageRecord >& packages )
{GUCEF_TRACE;

    CORE::CDataNode document;
    if ( !LoadXml( primaryPath, document ) )
        return false;

    const CORE::CDataNode* root = FindRoot( document, "metadata" );
    if ( GUCEF_NULL == root )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "RpmPackageProvider: " + primaryPath + " is not a primary.xml" );
        return false;
    }

    CORE::CDataNode::const_iterator i = root->ConstBegin();
    while ( i != root->ConstEnd() )
    {
        const CORE::CDataNode& node = *(*i);
        ++i;
        if ( LocalName( node ) != "package" )
            continue;

        CORE::CString arch;
        const CORE::CDataNode* child = FindChildByLocalName( node, "arch" );
        if ( GUCEF_NULL != child )
            arch = Text( *child );
        if ( arch == "src" || arch == "nosrc" )
            continue;
        if ( arch != "noarch" && arch != architecture )
            continue;

        CPackageRecord package;
        child = FindChildByLocalName( node, "name" );
        if ( GUCEF_NULL != child )
            package.name = Text( *child );

        child = FindChildByLocalName( node, "version" );
        if ( GUCEF_NULL != child )
        {
            CORE::CString epoch = Attribute( *child, "epoch" );
            package.version = Attribute( *child, "ver" ) + "-" + Attribute( *child, "rel" );
            if ( !epoch.IsNULLOrEmpty() && epoch != "0" )
                package.version = epoch + ":" + package.version;
        }

        child = FindChildByLocalName( node, "location" );
        if ( GUCEF_NULL != child )
        {
            // a repository can say where its packages are, relative to the repository
            CORE::CString base = Attribute( *child, "base" );
            package.location = Attribute( *child, "href" );
            if ( !base.IsNULLOrEmpty() )
                package.location = ( base.EndsWith( "/" ) ? base : base + "/" ) + package.location;
        }

        child = FindChildByLocalName( node, "checksum" );
        if ( GUCEF_NULL != child )
            package.checksum = MakeChecksum( Attribute( *child, "type" ), Text( *child ) );

        const CORE::CDataNode* format = FindChildByLocalName( node, "format" );
        if ( GUCEF_NULL != format )
        {
            const CORE::CDataNode* requiresNode = FindChildByLocalName( *format, "requires" );
            if ( GUCEF_NULL != requiresNode )
                ReadEntries( *requiresNode, true, package.dependencies );

            const CORE::CDataNode* provides = FindChildByLocalName( *format, "provides" );
            if ( GUCEF_NULL != provides )
            {
                CORE::CStringSet names;
                ReadEntries( *provides, false, names );
                const size_t prefixLength = strlen( GUCEF_MODULE_PROVIDES_PREFIX );
                CORE::CStringSet::const_iterator n = names.begin();
                while ( n != names.end() )
                {
                    if ( (*n).StartsWith( GUCEF_MODULE_PROVIDES_PREFIX ) && (*n).EndsWith( ")" ) )
                        package.modules.insert( (*n).SubstrFromRange( (CORE::UInt32) prefixLength, (*n).Length()-1 ) );
                    else
                    if ( (*n) != package.name )
                        package.provides.insert( *n );
                    ++n;
                }
            }
        }

        if ( package.name.IsNULLOrEmpty() || package.version.IsNULLOrEmpty() || package.location.IsNULLOrEmpty() )
            continue;
        packages.push_back( package );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A field of a cpio newc header: 8 hex digits */
static bool
ParseCpioHex( const char* text, CORE::UInt32& value )
{GUCEF_TRACE;

    value = 0;
    for ( int i=0; i<8; ++i )
    {
        const char c = text[ i ];
        CORE::UInt32 digit = 0;
        if ( c >= '0' && c <= '9' )
            digit = (CORE::UInt32) ( c - '0' );
        else
        if ( c >= 'a' && c <= 'f' )
            digit = (CORE::UInt32) ( c - 'a' + 10 );
        else
        if ( c >= 'A' && c <= 'F' )
            digit = (CORE::UInt32) ( c - 'A' + 10 );
        else
            return false;
        value = ( value << 4 ) | digit;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The parts of a relative path, "." left out. False for a path that goes above where it starts */
static bool
ResolveRelativeParts( const std::string& path, std::vector< std::string >& parts )
{GUCEF_TRACE;

    size_t from = 0;
    while ( from <= path.size() )
    {
        size_t slash = path.find( '/', from );
        if ( slash == std::string::npos )
            slash = path.size();
        const std::string part = path.substr( from, slash - from );
        if ( part == ".." )
        {
            if ( parts.empty() )
                return false;
            parts.pop_back();
        }
        else
        if ( !part.empty() && part != "." )
            parts.push_back( part );
        from = slash + 1;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CheckCpioArchive( const CORE::CString& cpioPath, CORE::CString& problem )
{GUCEF_TRACE;

    static const CORE::UInt32 maxPathBytes = 4096;
    static const CORE::UInt32 typeMask = 0170000;
    static const CORE::UInt32 typeDir = 0040000;
    static const CORE::UInt32 typeFile = 0100000;
    static const CORE::UInt32 typeLink = 0120000;

    CORE::CFileAccess file( cpioPath, "rb" );
    if ( !file.Opened() )
    {
        problem = "the payload cannot be read";
        return false;
    }
    const CORE::UInt64 size = file.GetSize();

    std::vector< CORE::CString > names;
    std::vector< std::pair< std::string, std::string > > links;
    CORE::UInt64 position = 0;
    bool trailer = false;
    while ( !trailer )
    {
        char header[ 110 ];
        if ( 110 != file.Read( header, 1, 110 ) )
        {
            problem = "the payload ends before its last entry";
            return false;
        }
        position += 110;
        if ( 0 != memcmp( header, "070701", 6 ) && 0 != memcmp( header, "070702", 6 ) )
        {
            problem = "the payload is not a cpio archive of the newc format";
            return false;
        }
        CORE::UInt32 mode = 0, fileSize = 0, nameSize = 0;
        if ( !ParseCpioHex( header + 14, mode ) || !ParseCpioHex( header + 54, fileSize ) || !ParseCpioHex( header + 94, nameSize ) ||
             0 == nameSize || nameSize > maxPathBytes )
        {
            problem = "the payload has an entry header that is not valid";
            return false;
        }
        std::vector< char > nameBytes( nameSize );
        if ( nameSize != file.Read( &nameBytes[ 0 ], 1, nameSize ) || '\0' != nameBytes[ nameSize-1 ] )
        {
            problem = "the payload has an entry name that is not valid";
            return false;
        }
        const std::string name( &nameBytes[ 0 ], nameSize-1 );
        if ( name.size() != strlen( name.c_str() ) )
        {
            problem = "the payload has an entry name with a zero byte";
            return false;
        }
        position += nameSize;
        position += ( 4 - ( position % 4 ) ) % 4;
        if ( name == "TRAILER!!!" )
        {
            trailer = true;
            break;
        }

        const CORE::UInt32 type = mode & typeMask;
        std::string target;
        if ( typeLink == type )
        {
            if ( 0 == fileSize || fileSize > maxPathBytes || 0 != file.Setpos( position ) )
            {
                problem = "the payload has a link that is not valid: \"" + CORE::CString( name ) + "\"";
                return false;
            }
            std::vector< char > targetBytes( fileSize );
            if ( fileSize != file.Read( &targetBytes[ 0 ], 1, fileSize ) )
            {
                problem = "the payload ends in the link \"" + CORE::CString( name ) + "\"";
                return false;
            }
            target.assign( &targetBytes[ 0 ], fileSize );
            if ( target.size() != strlen( target.c_str() ) )
            {
                problem = "the payload has a link with a zero byte in its target: \"" + CORE::CString( name ) + "\"";
                return false;
            }
        }
        else
        if ( typeDir == type )
        {
            if ( 0 != fileSize )
            {
                problem = "the payload has a dir with content: \"" + CORE::CString( name ) + "\"";
                return false;
            }
        }
        else
        if ( typeFile != type )
        {
            // devices, pipes and sockets are not what a package for a build holds
            problem = "the payload has an entry that is not a file, dir or link: \"" + CORE::CString( name ) + "\"";
            return false;
        }
        position += fileSize;
        position += ( 4 - ( position % 4 ) ) % 4;
        if ( position > size || 0 != file.Setpos( position ) )
        {
            problem = "the payload ends in the entry \"" + CORE::CString( name ) + "\"";
            return false;
        }

        names.push_back( CORE::CString( typeDir == type ? name + "/" : name ) );
        if ( typeLink == type )
            links.push_back( std::make_pair( name, target ) );
    }

    if ( !CIPackageProvider::ValidateArchiveMemberNames( names, problem ) )
        return false;

    // a link has to point into the tree it is unpacked in: relative, and not above its root
    for ( size_t i=0; i<links.size(); ++i )
    {
        const std::string& linkName = links[ i ].first;
        const std::string& target = links[ i ].second;
        if ( target.empty() || '/' == target[ 0 ] || '\\' == target[ 0 ] || target.find( '\\' ) != std::string::npos )
        {
            problem = "the link \"" + CORE::CString( linkName ) + "\" points outside the package: \"" + CORE::CString( target ) + "\"";
            return false;
        }
        std::vector< std::string > parts;
        const size_t slash = linkName.rfind( '/' );
        if ( !ResolveRelativeParts( slash == std::string::npos ? std::string() : linkName.substr( 0, slash ), parts ) ||
             !ResolveRelativeParts( target, parts ) )
        {
            problem = "the link \"" + CORE::CString( linkName ) + "\" points outside the package: \"" + CORE::CString( target ) + "\"";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace RPMPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
