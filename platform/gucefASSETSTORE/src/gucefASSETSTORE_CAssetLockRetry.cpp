/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#include "gucefMT_CScopeMutex.h"
#include "gucefMT_dvmtoswrap.h"
#include "gucefCORE_Logging.h"
#include "dvcppstringutils.h"
#include "gucefASSETSTORE_CAssetLockRetry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetLockRetry::CAssetLockRetry( const CAssetStorageScanSettings& settings, const CORE::CString& logSubject, const CORE::CString& noun, const CIAssetConversionObserver* cancel )
    : m_settings( settings )
    , m_logSubject( logSubject )
    , m_noun( noun )
    , m_message()
    , m_cancel( cancel )
    , m_retry( 0 )
    , m_delayMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetLockRetry::~CAssetLockRetry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetLockRetry::IsCancelRequested( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_cancel && m_cancel->IsCancelRequested();
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetLockRetry::NoteTimeout( void )
{GUCEF_TRACE;

    if ( IsCancelRequested() )
    {
        m_message = "The " + m_noun + " was cancelled while it waited for a busy lock";
        return ASSETSTORE_STATUS_CANCELLED;
    }
    const CORE::CString waited = m_settings.lockWaitMs > 0 ? CORE::ToString( m_settings.lockWaitMs ) + " ms" : CORE::CString( "its wait" );
    if ( m_retry >= m_settings.lockRetries )
    {
        m_message = "A lock stayed busy for longer than " + waited + " in each of " + CORE::ToString( m_retry + 1 ) + " runs of the " + m_noun +
                    ": another part of the program held it (stalled or deadlocked)";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, m_logSubject << ": " << m_message << "; it is not run again" );
        return ASSETSTORE_STATUS_FAILED;
    }
    ++m_retry;
    const UInt32 maxDelayMs = m_settings.lockRetryDelayMs > 60000 ? m_settings.lockRetryDelayMs : 60000;
    m_delayMs = m_settings.lockRetryDelayMs;
    for ( UInt32 d=1; d<m_retry && m_delayMs < maxDelayMs; ++d )
        m_delayMs = m_delayMs > maxDelayMs / 2 ? maxDelayMs : m_delayMs * 2;
    m_message = "A lock stayed busy for longer than " + waited + ": the " + m_noun + " runs again in " + CORE::ToString( m_delayMs ) + " ms, retry " +
                CORE::ToString( m_retry ) + " of " + CORE::ToString( m_settings.lockRetries );
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, m_logSubject << ": " << m_message );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetLockRetry::Pause( void )
{GUCEF_TRACE;

    for ( UInt32 paused=0; paused<m_delayMs && !IsCancelRequested(); paused+=10 )
        MT::ThreadDelay( 10 );
    if ( !IsCancelRequested() )
        return ASSETSTORE_STATUS_OK;
    m_message = "The " + m_noun + " was cancelled while it waited for a busy lock";
    return ASSETSTORE_STATUS_CANCELLED;
}

/*-------------------------------------------------------------------------*/

void
CAssetLockRetry::NoteCompleted( void ) const
{GUCEF_TRACE;

    if ( m_retry > 0 )
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_IMPORTANT, m_logSubject << ": completed after " << m_retry << " run(s) again for a busy lock" );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetLockRetry::GetMessage( void ) const
{GUCEF_TRACE;

    return m_message;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
