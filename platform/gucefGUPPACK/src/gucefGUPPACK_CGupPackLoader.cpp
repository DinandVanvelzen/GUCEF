/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#include "gucefGUPPACK_CGupPackNativeFileAccess.h"
#define GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#include "gucefGUPPACK_CGupPackFileVolumeOpener.h"
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#include "gucefGUPPACK_CGupPackPolicyRegistry.h"
#define GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "gucefGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

#include "gucefGUPPACK_CGupPackLoader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackLoader::CGupPackLoader( void )
    : m_fileAccess( CGupPackNativeFileAccess::Make() )
    , m_haveBlockCacheBytes( false )
    , m_blockCacheBytes( 0 )
    , m_verifyBlocks( false )
    , m_checkContentKeys( false )
    , m_policyPath()
    , m_havePolicy( false )
    , m_policy()
    , m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackLoader::CGupPackLoader( const TGupPackFileAccessPtr& fileAccess )
    : m_fileAccess( fileAccess.IsNULL() ? CGupPackNativeFileAccess::Make() : fileAccess )
    , m_haveBlockCacheBytes( false )
    , m_blockCacheBytes( 0 )
    , m_verifyBlocks( false )
    , m_checkContentKeys( false )
    , m_policyPath()
    , m_havePolicy( false )
    , m_policy()
    , m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackLoader::~CGupPackLoader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TGupPackFileAccessPtr
CGupPackLoader::GetFileAccess( void ) const
{GUCEF_TRACE;

    return m_fileAccess;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLoader::SetBlockCacheBytes( UInt64 bytes )
{GUCEF_TRACE;

    m_haveBlockCacheBytes = true;
    m_blockCacheBytes = bytes;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLoader::SetVerifyBlocks( bool verify )
{GUCEF_TRACE;

    m_verifyBlocks = verify;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLoader::SetCheckContentKeys( bool check )
{GUCEF_TRACE;

    m_checkContentKeys = check;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLoader::SetPolicyPath( const CORE::CString& path )
{GUCEF_TRACE;

    m_policyPath = path;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackLoader::GetPolicyPath( void ) const
{GUCEF_TRACE;

    return m_policyPath;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLoader::SetPolicy( const CGupPackTrustPolicy& policy )
{GUCEF_TRACE;

    m_policy = policy;
    m_havePolicy = true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackLoader::GetErrorMessage( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

TGupPackReaderPtr
CGupPackLoader::LoadReader( CORE::IOAccessPtr access, TGupPackVolumeOpenerPtr opener )
{GUCEF_TRACE;

    m_error.Clear();
    if ( access.IsNULL() )
    {
        m_error = "There is no access to the pack";
        return TGupPackReaderPtr();
    }

    TGupPackReaderPtr reader( GUCEF_NEW CGupPackReader() );
    if ( m_haveBlockCacheBytes )
        reader->SetBlockCacheBytes( m_blockCacheBytes );
    if ( m_verifyBlocks )
        reader->SetVerifyBlocks( true );

    // the policy of the application for this path: without one a pack that is signed or protected is refused
    CGupPackTrustPolicy policy( m_policy );
    const bool havePolicy = m_havePolicy || CGupPackPolicyRegistry::Instance().FindPolicy( m_policyPath, policy );
    if ( !reader->Load( access, SGupPackLimits(), havePolicy ? &policy : GUCEF_NULL, opener ) )
    {
        m_error = reader->GetErrorMessage();
        return TGupPackReaderPtr();
    }
    if ( m_checkContentKeys && !reader->CheckContentKeys( m_error ) )
        return TGupPackReaderPtr();
    return reader;
}

/*-------------------------------------------------------------------------*/

TGupPackReaderPtr
CGupPackLoader::LoadReaderFromFile( const CORE::CString& indexFilePath )
{GUCEF_TRACE;

    m_error.Clear();
    CORE::IOAccessPtr access = m_fileAccess->OpenForRead( indexFilePath );
    if ( access.IsNULL() )
    {
        m_error = "The pack file cannot be opened: " + indexFilePath;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GupPackLoader: " << m_error );
        return TGupPackReaderPtr();
    }
    // the volumes of a pack in the split layout are files next to this one
    TGupPackVolumeOpenerPtr opener( GUCEF_NEW CGupPackFileVolumeOpener( indexFilePath, m_fileAccess ) );
    return LoadReader( access, opener );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLoader::LoadBase( CORE::IOAccessPtr access, TGupPackVolumeOpenerPtr opener, CGupPackSet& set )
{GUCEF_TRACE;

    set.Clear();
    TGupPackReaderPtr reader = LoadReader( access, opener );
    if ( reader.IsNULL() )
        return false;
    CORE::CString setError;
    if ( !set.Add( reader, setError ) )
    {
        m_error = setError;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLoader::LoadPatches( const CORE::CString& baseIndexFilePath, const CORE::CString::StringVector& patchPackNames, CGupPackSet& set )
{GUCEF_TRACE;

    m_error.Clear();
    const CORE::CString directory = CORE::StripFilename( baseIndexFilePath );
    for ( size_t i = 0; i < patchPackNames.size(); ++i )
    {
        const CORE::CString name = patchPackNames[ i ].Trim( true ).Trim( false );
        if ( name.IsNULLOrEmpty() )
            continue;

        // a name and not a path: a setting cannot make the pack set reach for files elsewhere
        if ( name.HasChar( '/' ) >= 0 || name.HasChar( '\\' ) >= 0 || name.HasChar( ':' ) >= 0 || name == ".." || name == "." )
        {
            m_error = "A patch pack is named as a file in the directory of the base: \"" + name + "\"";
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackLoader: " << m_error );
            return false;
        }
        const CORE::CString path = CORE::CombinePath( directory, name );
        CORE::IOAccessPtr access = m_fileAccess->OpenForRead( path );
        if ( access.IsNULL() )
        {
            m_error = "A patch pack cannot be opened: " + path;
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackLoader: " << m_error );
            return false;
        }
        TGupPackVolumeOpenerPtr opener( GUCEF_NEW CGupPackFileVolumeOpener( path, m_fileAccess ) );
        TGupPackReaderPtr reader = LoadReader( access, opener );
        CORE::CString setError;
        if ( reader.IsNULL() || !set.Add( reader, setError ) )
        {
            m_error = "The patch pack \"" + name + "\" is not accepted: " + ( reader.IsNULL() ? CORE::CString( "it cannot be loaded" ) : setError );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackLoader: " << m_error );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLoader::LoadSet( const CORE::CString& baseIndexFilePath, const CORE::CString::StringVector& patchPackNames, CGupPackSet& set )
{GUCEF_TRACE;

    set.Clear();
    CORE::IOAccessPtr access = m_fileAccess->OpenForRead( baseIndexFilePath );
    if ( access.IsNULL() )
    {
        m_error = "The pack file cannot be opened: " + baseIndexFilePath;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GupPackLoader: " << m_error );
        return false;
    }
    TGupPackVolumeOpenerPtr opener( GUCEF_NEW CGupPackFileVolumeOpener( baseIndexFilePath, m_fileAccess ) );
    if ( !LoadBase( access, opener, set ) || !LoadPatches( baseIndexFilePath, patchPackNames, set ) )
    {
        set.Clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
