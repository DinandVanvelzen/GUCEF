/*
 *  AssetConverterLib: reads the secrets of a build from files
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#include "AssetConverterLib_CPackBuildKeyRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CSECUREBUFFER_H
#include "gucefCORE_CSecureBuffer.h"
#define GUCEF_CORE_CSECUREBUFFER_H
#endif /* GUCEF_CORE_CSECUREBUFFER_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H
#include "AssetConverterLib_CPackBuildSecurityConfiguration.h"
#define ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H ? */

#include "AssetConverterLib_CPackBuildFileKeySource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 KeySize = 32;

/*-------------------------------------------------------------------------*/

/** The key in the content of a file: 64 hexadecimal digits, with white space around them or without, or 32 bytes */
static bool
ReadKey( const UInt8* content, UInt32 size, CORE::CSecureBuffer& secret )
{GUCEF_TRACE;

    UInt32 first = 0;
    UInt32 end = size;
    while ( first < end && ( ' ' == content[ first ] || ( content[ first ] >= 9 && content[ first ] <= 13 ) ) )
        ++first;
    while ( end > first && ( ' ' == content[ end-1 ] || ( content[ end-1 ] >= 9 && content[ end-1 ] <= 13 ) ) )
        --end;
    if ( end - first == 2 * KeySize )
    {
        UInt8 key[ KeySize ];
        const bool stored = CPackBuildSecurityConfiguration::ReadHex( (const char*) content + first, end - first, key, KeySize ) && secret.Assign( key, KeySize );
        CORE::SecureWipe( key, KeySize );
        return stored;
    }
    return KeySize == size && secret.Assign( content, KeySize );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildFileKeySource::CPackBuildFileKeySource( void )
    : CIPackBuildKeySource()
    , m_keyFiles()
    , m_useEnvironment( true )
    , m_keyFolder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildFileKeySource::~CPackBuildFileKeySource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPackBuildFileKeySource::AddKeyFile( const CORE::CString& name, const CORE::CString& path )
{GUCEF_TRACE;

    m_keyFiles.SetAttribute( name, path );
}

/*-------------------------------------------------------------------------*/

void
CPackBuildFileKeySource::SetUseEnvironment( bool useEnvironment )
{GUCEF_TRACE;

    m_useEnvironment = useEnvironment;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildFileKeySource::SetKeyFolder( const CORE::CString& path )
{GUCEF_TRACE;

    m_keyFolder = path;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildFileKeySource::IsFileName( const CORE::CString& name )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || '.' == *name.C_String() || name.ByteSize() > 128 )
        return false;
    for ( const char* c=name.C_String(); '\0' != *c; ++c )
        if ( !( ( *c >= 'a' && *c <= 'z' ) || ( *c >= 'A' && *c <= 'Z' ) || ( *c >= '0' && *c <= '9' ) || '-' == *c || '_' == *c || '.' == *c ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildFileKeySource::FindKeyFile( const CORE::CString& name, bool& isDevelopment ) const
{GUCEF_TRACE;

    isDevelopment = false;
    CORE::CString path;
    if ( GUCEF_NULL != m_keyFiles.GetAttribute( name ) )
        path = m_keyFiles.GetAttributeValue( name ).AsString();
    if ( path.IsNULLOrEmpty() && m_useEnvironment && !name.IsNULLOrEmpty() )
        path = CORE::GetEnv( MakeEnvironmentName( name ) );
    if ( !path.IsNULLOrEmpty() || m_keyFolder.IsNULLOrEmpty() || !IsFileName( name ) )
        return path;
    path = CORE::CombinePath( m_keyFolder, name + ".key" );
    if ( CORE::FileExists( path ) )
        return path;
    path = CORE::CombinePath( m_keyFolder, name + ".devkey" );
    isDevelopment = CORE::FileExists( path );
    return isDevelopment ? path : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

EPackKeyAnswer
CPackBuildFileKeySource::StoreSecret( const CPackBuildKeyRequest& request, const CORE::CSecureBuffer& secret, bool isDevelopment, CORE::CString& reason )
{GUCEF_TRACE;

    if ( m_keyFolder.IsNULLOrEmpty() )
    {
        reason = "There is no folder for new keys";
        return PACKKEYANSWER_UNKNOWN;
    }
    if ( !IsFileName( request.GetName() ) || KeySize != secret.GetSize() )
    {
        reason = "\"" + request.GetName() + "\" is not a name for a new key: letters, digits, '-', '_' and '.'";
        return PACKKEYANSWER_INVALID;
    }
    bool isPresentDevelopment = false;
    if ( !FindKeyFile( request.GetName(), isPresentDevelopment ).IsNULLOrEmpty() )
    {
        reason = "There is a key \"" + request.GetName() + "\" already";
        return PACKKEYANSWER_REFUSED;
    }
    CORE::CString problem;
    CORE::CString folderProblem;
    CORE::CreateDirs( CORE::StripFilename( m_keyFolder ) );
    CORE::CreateOwnerOnlyDirectory( m_keyFolder, folderProblem );   // refuses one that is there, which is as good
    if ( !CORE::CreateOwnerOnlyFile( CORE::CombinePath( m_keyFolder, request.GetName() + ( isDevelopment ? ".devkey" : ".key" ) ), secret.GetData(), secret.GetSize(), problem ) )
    {
        reason = "The key cannot be kept: " + problem;
        return PACKKEYANSWER_REFUSED;
    }
    return PACKKEYANSWER_FOUND;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildFileKeySource::IsDevelopmentKey( const CPackBuildKeyRequest& request )
{GUCEF_TRACE;

    bool isDevelopment = false;
    return !FindKeyFile( request.GetName(), isDevelopment ).IsNULLOrEmpty() && isDevelopment;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildFileKeySource::MakeEnvironmentName( const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString result( "GUCEF_PACK_KEYFILE_" );
    const char* text = name.C_String();
    const UInt32 size = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    for ( UInt32 i=0; i<size; ++i )
    {
        const char c = text[ i ];
        if ( c >= 'a' && c <= 'z' )
            result += (char) ( c - 'a' + 'A' );
        else
        if ( ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) )
            result += c;
        else
            result += '_';
    }
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildFileKeySource::GetName( void ) const
{GUCEF_TRACE;

    return "file";
}

/*-------------------------------------------------------------------------*/

EPackKeyAnswer
CPackBuildFileKeySource::GetSecret( const CPackBuildKeyRequest& request, CORE::CSecureBuffer& secret, CORE::CString& reason )
{GUCEF_TRACE;

    secret.Clear();
    bool isDevelopment = false;
    const CORE::CString path = FindKeyFile( request.GetName(), isDevelopment );
    if ( path.IsNULLOrEmpty() )
    {
        reason = "There is no key file for the key \"" + request.GetName() + "\"";
        return PACKKEYANSWER_UNKNOWN;
    }

    // a file of the user, or one that a platform mounted for the process under rules of its own
    CORE::CDynamicBuffer content( true );
    CORE::CString problem;
    bool isMissing = false;
    bool isRead = CORE::ReadOwnerOnlyFile( path, content, problem, &isMissing );
    if ( !isRead && !isMissing )
    {
        CORE::CString mountedProblem;
        isRead = CORE::ReadMountedSecretFile( path, content, mountedProblem );
    }
    if ( !isRead )
    {
        reason = "The file of the key \"" + request.GetName() + "\" cannot be used: " + ( isMissing ? "\"" + path + "\" does not exist" : problem );
        return PACKKEYANSWER_REFUSED;
    }
    if ( secret.GetCapacity() < KeySize )
        secret.SetCapacity( KeySize );
    const bool isKey = ReadKey( content.AsConstTypePtr< UInt8 >(), content.GetDataSize(), secret );
    CORE::SecureWipe( content.GetBufferPtr(), content.GetBufferSize() );
    if ( !isKey )
    {
        secret.Clear();
        reason = "The file of the key \"" + request.GetName() + "\" does not hold a key of 32 bytes or 64 hexadecimal digits";
        return PACKKEYANSWER_INVALID;
    }
    return PACKKEYANSWER_FOUND;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
