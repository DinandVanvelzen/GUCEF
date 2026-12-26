/*
 *  AssetConverterLib: asks several sources for the secrets of a build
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#include "AssetConverterLib_CPackBuildKeyRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H ? */

#include "AssetConverterLib_CPackBuildKeyChain.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildKeyChain::CPackBuildKeyChain( void )
    : CIPackBuildKeySource()
    , m_sources()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildKeyChain::~CPackBuildKeyChain()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPackBuildKeyChain::AddSource( const TIPackBuildKeySourcePtr& source )
{GUCEF_TRACE;

    if ( !source.IsNULL() )
        m_sources.push_back( source );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildKeyChain::GetName( void ) const
{GUCEF_TRACE;

    return "chain";
}

/*-------------------------------------------------------------------------*/

EPackKeyAnswer
CPackBuildKeyChain::GetSecret( const CPackBuildKeyRequest& request, CORE::CSecureBuffer& secret, CORE::CString& reason )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sources.size(); ++i )
    {
        const EPackKeyAnswer answer = m_sources[ i ]->GetSecret( request, secret, reason );
        if ( PACKKEYANSWER_UNKNOWN != answer )
            return answer;
    }
    reason = "No key source has the key \"" + request.GetName() + "\"";
    return PACKKEYANSWER_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildKeyChain::CanSign( const CPackBuildKeyRequest& request )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sources.size(); ++i )
        if ( m_sources[ i ]->CanSign( request ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

EPackKeyAnswer
CPackBuildKeyChain::Sign( const CPackBuildKeyRequest& request, const UInt8* input, UInt32 inputSize, UInt8* signature64, UInt8* publicKey32, CORE::CString& reason )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sources.size(); ++i )
        if ( m_sources[ i ]->CanSign( request ) )
            return m_sources[ i ]->Sign( request, input, inputSize, signature64, publicKey32, reason );
    reason = "No key source signs with the key \"" + request.GetName() + "\"";
    return PACKKEYANSWER_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

EPackKeyAnswer
CPackBuildKeyChain::StoreSecret( const CPackBuildKeyRequest& request, const CORE::CSecureBuffer& secret, bool isDevelopment, CORE::CString& reason )
{GUCEF_TRACE;

    // a key that another source has would hide the new one
    for ( size_t i=0; i<m_sources.size(); ++i )
    {
        CORE::CSecureBuffer present;
        CORE::CString ignored;
        if ( PACKKEYANSWER_UNKNOWN == m_sources[ i ]->GetSecret( request, present, ignored ) && !m_sources[ i ]->CanSign( request ) )
            continue;
        reason = "There is a key \"" + request.GetName() + "\" already";
        return PACKKEYANSWER_REFUSED;
    }
    for ( size_t i=0; i<m_sources.size(); ++i )
    {
        const EPackKeyAnswer answer = m_sources[ i ]->StoreSecret( request, secret, isDevelopment, reason );
        if ( PACKKEYANSWER_UNKNOWN != answer )
            return answer;
    }
    reason = "No key source keeps new keys";
    return PACKKEYANSWER_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildKeyChain::IsDevelopmentKey( const CPackBuildKeyRequest& request )
{GUCEF_TRACE;

    // the source that answers is the one that counts
    for ( size_t i=0; i<m_sources.size(); ++i )
    {
        CORE::CSecureBuffer present;
        CORE::CString ignored;
        if ( m_sources[ i ]->IsDevelopmentKey( request ) )
            return true;
        if ( PACKKEYANSWER_UNKNOWN != m_sources[ i ]->GetSecret( request, present, ignored ) || m_sources[ i ]->CanSign( request ) )
            return false;
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
