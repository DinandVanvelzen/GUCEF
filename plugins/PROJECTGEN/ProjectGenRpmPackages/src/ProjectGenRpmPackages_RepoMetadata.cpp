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

bool
CheckCpioArchive( const CORE::CString& cpioPath, CORE::CString& problem )
{GUCEF_TRACE;

    VFS::CArchive::TArchiveEntryInfoVector entries;
    if ( !CIPackageProvider::ListArchiveEntries( cpioPath, "cpio", entries ) )
    {
        problem = "the payload is not a readable cpio archive";
        return false;
    }
    if ( entries.empty() )
    {
        problem = "the payload is not a cpio archive of the newc format";
        return false;
    }
    return CIPackageProvider::ValidateArchiveEntries( entries, CIPackageProvider::SYMLINK_POLICY_RELATIVE_IN_TREE, problem );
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
