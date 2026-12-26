/*
 *  AssetConverterLib: reads and writes the files of pack projects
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H
#include "AssetConverterLib_CPackProjectSchema.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H ? */

#include "AssetConverterLib_CPackProjectStorage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

namespace {

void
AddFileProblem( TPackProjectProblemVector& problems, const CORE::CString& code, const CORE::CString& text, const CORE::CString& place = CORE::CString::Empty )
{GUCEF_TRACE;

    CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, code, text );
    problem.SetPlace( place );
    problems.push_back( problem );
}

/*-------------------------------------------------------------------------*/

bool
IsSecretName( const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString plain = name.Lowercase();
    plain = plain.ReplaceSubstr( "_", "" );
    plain = plain.ReplaceSubstr( "-", "" );

    static const char* const whole[] = { "seed", "signingseed", "privateseed", "signingkey", "encryptionkey", "contentkey", "masterkey",
                                         "keyfile", "keypath", "keymaterial", "keyhex", "keybytes", "keybase64", "apikey", "token",
                                         "accesstoken", "credential", "credentials" };
    for ( UInt32 i=0; i<sizeof( whole ) / sizeof( whole[ 0 ] ); ++i )
        if ( plain == whole[ i ] )
            return true;

    static const char* const endings[] = { "privatekey", "secretkey", "secret", "password", "passphrase" };
    for ( UInt32 i=0; i<sizeof( endings ) / sizeof( endings[ 0 ] ); ++i )
    {
        const CORE::CString ending = endings[ i ];
        if ( plain.ByteSize() >= ending.ByteSize() && 0 == strcmp( plain.C_String() + plain.ByteSize() - ending.ByteSize(), ending.C_String() ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Whether a text is what a key or the path of one looks like and not the name of one */
bool
IsKeyNotName( const CORE::CString& value )
{GUCEF_TRACE;

    if ( value.HasSubstr( "/", true ) >= 0 || value.HasSubstr( "\\", true ) >= 0 )
        return true;
    if ( 64 != value.Length() )
        return false;
    for ( const char* c=value.C_String(); '\0' != *c; ++c )
        if ( !( ( *c >= '0' && *c <= '9' ) || ( *c >= 'a' && *c <= 'f' ) || ( *c >= 'A' && *c <= 'F' ) ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsSecretMember( const CORE::CString& name, const CORE::CString& value, const CORE::CString& parent, const CORE::CString& grandParent )
{GUCEF_TRACE;

    if ( IsSecretName( name ) )
        return true;
    // the places of a configuration that name a key
    if ( grandParent != "security" || ( parent != "signing" && parent != "content" ) )
        return false;
    if ( name == "file" || name == "path" )
        return true;
    return name == "key" && IsKeyNotName( value );
}

/*-------------------------------------------------------------------------*/

bool
FindSecret( const CORE::CDataNode& node, const CORE::CString& path, const CORE::CString& name, const CORE::CString& parent, CORE::CString& place )
{GUCEF_TRACE;

    // the members of these objects are ids that a person chose, not names of the format
    const bool namesAreIds = ( name == "diagrams" && path == "/diagrams" ) || name == "outputs" || name == "roots" || name == "also";

    CORE::CDataNode::TAttributeMap::const_iterator a = node.AttributeBegin();
    while ( a != node.AttributeEnd() )
    {
        if ( !namesAreIds && IsSecretMember( (*a).first, (*a).second.AsString(), name, parent ) )
        {
            place = path + "/" + (*a).first;
            return true;
        }
        ++a;
    }
    UInt32 index = 0;
    CORE::CDataNode::const_iterator c = node.ConstBegin();
    while ( c != node.ConstEnd() )
    {
        const CORE::CDataNode& child = *(*c);
        const bool isElement = GUCEF_DATATYPE_ARRAY == node.GetNodeType();
        const CORE::CString childPath = path + "/" + ( isElement ? CORE::UInt32ToString( index ) : child.GetName() );
        if ( !namesAreIds && !isElement && IsSecretMember( child.GetName(), child.HasValue() ? child.GetValue().AsString() : CORE::CString::Empty, name, parent ) )
        {
            place = childPath;
            return true;
        }
        // an element of an array stands for the member that holds the array
        if ( FindSecret( child, childPath, isElement ? name : child.GetName(), isElement ? parent : name, place ) )
            return true;
        ++c;
        ++index;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** The checks that a document passes before it is a project; 'document' gets the tree */
bool
CheckDocument( const CORE::CDataNode& document, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    if ( CPackProject::ReadText( document, "format" ) != CPackProject::FormatName )
    {
        AddFileProblem( problems, CPackProjectProblem::CodeSchema, "This is not a pack project: the member \"format\" is not \"" + CPackProject::FormatName + "\"", "/format" );
        return false;
    }
    const CORE::CString version = CPackProject::ReadText( document, "formatVersion" );
    if ( version != CORE::UInt32ToString( CPackProject::FormatVersion ) )
    {
        AddFileProblem( problems, CPackProjectProblem::CodeVersion, "The format version \"" + version + "\" is not known to this version, which reads version " + CORE::UInt32ToString( CPackProject::FormatVersion ), "/formatVersion" );
        return false;
    }
    CORE::CString place;
    if ( CPackProjectStorage::FindSecretMember( document, place ) )
    {
        AddFileProblem( problems, CPackProjectProblem::CodeSecretMember, "A project names keys and never holds a key or the path of one", place );
        return false;
    }
    return CPackProjectSchema::Validate( CPackProjectSchema::GetProjectSchema(), document, problems );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CPackProjectStorage::Load( const CORE::CString& vfsPath, CPackProject& project, CORE::CString& revision, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    revision.Clear();
    CORE::CDynamicBuffer buffer;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( buffer, vfsPath ) )
    {
        AddFileProblem( problems, CPackProjectProblem::CodeUnreadable, "Cannot read the file " + vfsPath );
        return false;
    }
    revision = CContentHash::HashBuffer( buffer.GetConstBufferPtr(), buffer.GetDataSize() );

    const char* bytes = static_cast< const char* >( buffer.GetConstBufferPtr() );
    UInt32 size = buffer.GetDataSize();
    if ( size >= 3 && 0 == memcmp( bytes, "\xEF\xBB\xBF", 3 ) )
    {
        bytes += 3;
        size -= 3;
    }
    GUCEF::vector< char > text( bytes, bytes + size );
    text.push_back( '\0' );
    return Parse( CORE::CString( &text[ 0 ], (UInt32) text.size(), true ), project, problems );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectStorage::Parse( const CORE::CString& text, CPackProject& project, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    CORE::CDataNode document;
    if ( !CCanonicalJson::Parse( text, document ) )
    {
        AddFileProblem( problems, CPackProjectProblem::CodeUnreadable, "The text is not JSON" );
        return false;
    }
    if ( !CheckDocument( document, problems ) )
        return false;
    CPackProject loaded;
    CORE::CDataNodeSerializableSettings settings;
    if ( !loaded.Deserialize( document, settings ) )
    {
        AddFileProblem( problems, CPackProjectProblem::CodeSchema, "The document holds a value that this version does not know" );
        return false;
    }
    project = loaded;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectStorage::ToText( const CPackProject& project )
{GUCEF_TRACE;

    CORE::CDataNode document;
    CORE::CDataNodeSerializableSettings settings;
    if ( !project.Serialize( document, settings ) )
        return CORE::CString::Empty;
    return CCanonicalJson::ToJson( document );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectStorage::Save( const CORE::CString& vfsPath, const CPackProject& project, const CORE::CString& expectedRevision, CORE::CString& revision, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( vfs.FileExists( vfsPath ) )
    {
        CORE::CDynamicBuffer current;
        if ( !vfs.LoadFile( current, vfsPath ) )
        {
            AddFileProblem( problems, CPackProjectProblem::CodeUnreadable, "Cannot read the file " + vfsPath );
            return false;
        }
        if ( expectedRevision.IsNULLOrEmpty() || CContentHash::HashBuffer( current.GetConstBufferPtr(), current.GetDataSize() ) != expectedRevision )
        {
            AddFileProblem( problems, CPackProjectProblem::CodeRevision, expectedRevision.IsNULLOrEmpty() ? "There is a file already: " + vfsPath : "The file changed since it was loaded: " + vfsPath );
            return false;
        }
    }
    else
    if ( !expectedRevision.IsNULLOrEmpty() )
    {
        AddFileProblem( problems, CPackProjectProblem::CodeRevision, "The file is gone since it was loaded: " + vfsPath );
        return false;
    }

    CORE::CDataNode document;
    CORE::CDataNodeSerializableSettings settings;
    if ( !project.Serialize( document, settings ) )
    {
        AddFileProblem( problems, CPackProjectProblem::CodeOutput, "The project cannot be written as a document" );
        return false;
    }
    // a file that cannot be loaded again is never written
    if ( !CheckDocument( document, problems ) )
        return false;

    CORE::CDynamicBuffer buffer( 4096, true );
    CCanonicalJson::ToJson( document, buffer );
    if ( !vfs.StoreAsFileAtomically( vfsPath, buffer, !expectedRevision.IsNULLOrEmpty() ) )
    {
        AddFileProblem( problems, CPackProjectProblem::CodeOutput, "Cannot write the file " + vfsPath );
        return false;
    }
    revision = CContentHash::HashBuffer( buffer.GetConstBufferPtr(), buffer.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectStorage::FindSecretMember( const CORE::CDataNode& document, CORE::CString& place )
{GUCEF_TRACE;

    place.Clear();
    return FindSecret( document, CORE::CString::Empty, CORE::CString::Empty, CORE::CString::Empty, place );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectStorage::GetFullDiskPath( const CORE::CString& diskFolder )
{GUCEF_TRACE;

    // the words of a path are resolved here, as only some of them are gone after CORE::RelativePath()
    CORE::CString path = CORE::ResolveVars( diskFolder );
    if ( !CORE::IsAbsolutePath( path.ReplaceChar( '/', '\\' ) ) )     // the test knows a drive letter only with this separator
        path = CORE::CurrentWorkingDir() + "/" + path;
    path = path.ReplaceChar( '\\', '/' );

    const CORE::CString::StringVector parts = path.ParseElements( '/', false );
    CORE::CString::StringVector kept;
    for ( size_t i=0; i<parts.size(); ++i )
    {
        if ( parts[ i ].IsNULLOrEmpty() || "." == parts[ i ] )
            continue;
        if ( ".." != parts[ i ] )
            kept.push_back( parts[ i ] );
        else
        if ( !kept.empty() )
            kept.pop_back();
    }

    // the '/' of a root and the "//" of a network path stay
    CORE::CString result = path.StartsWith( "//" ) ? "//" : ( path.StartsWith( "/" ) ? "/" : "" );
    for ( size_t i=0; i<kept.size(); ++i )
    {
        if ( i > 0 )
            result += "/";
        result += kept[ i ];
    }
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectStorage::GetFolderMountPoint( const CORE::CString& diskFolder )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = GetFullDiskPath( diskFolder ).ParseElements( '/', false );
    const CORE::CString name = parts.empty() ? CORE::CString::Empty : parts.back().RemoveChar( ':' );
    return "pack-projects/" + ( name.IsNULLOrEmpty() ? CORE::CString( "project" ) : name );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectStorage::GetSourceMountPoint( const CORE::CString& projectVfsFolder, const CORE::CString& mountName )
{GUCEF_TRACE;

    return projectVfsFolder + "." + mountName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
