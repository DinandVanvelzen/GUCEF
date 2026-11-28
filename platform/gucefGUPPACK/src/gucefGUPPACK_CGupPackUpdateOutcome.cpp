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

#include "gucefGUPPACK_CGupPackUpdateOutcome.h"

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

CGupPackUpdateOutcome::CGupPackUpdateOutcome( void )
    : m_success( false )
    , m_failure( GUPPACK_UPDATE_OK )
    , m_reason()
    , m_recovery( GUPPACK_RECOVERY_NOTHING )
    , m_installedVersion()
    , m_bytesWritten( 0 )
    , m_blocksCopied( 0 )
    , m_blocksFromDelta( 0 )
    , m_filesWritten( 0 )
    , m_journalSteps( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackUpdateOutcome::~CGupPackUpdateOutcome()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateOutcome::GetSuccess( void ) const
{GUCEF_TRACE;

    return m_success;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateOutcome::SetSuccess( bool value )
{GUCEF_TRACE;

    m_success = value;
}

/*-------------------------------------------------------------------------*/

EGupPackUpdateFailure
CGupPackUpdateOutcome::GetFailure( void ) const
{GUCEF_TRACE;

    return m_failure;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateOutcome::SetFailure( EGupPackUpdateFailure value )
{GUCEF_TRACE;

    m_failure = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackUpdateOutcome::GetReason( void ) const
{GUCEF_TRACE;

    return m_reason;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateOutcome::SetReason( const CORE::CString& value )
{GUCEF_TRACE;

    m_reason = value;
}

/*-------------------------------------------------------------------------*/

EGupPackUpdateRecovery
CGupPackUpdateOutcome::GetRecovery( void ) const
{GUCEF_TRACE;

    return m_recovery;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateOutcome::SetRecovery( EGupPackUpdateRecovery value )
{GUCEF_TRACE;

    m_recovery = value;
}

/*-------------------------------------------------------------------------*/

const CGupPackVersionId&
CGupPackUpdateOutcome::GetInstalledVersion( void ) const
{GUCEF_TRACE;

    return m_installedVersion;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateOutcome::SetInstalledVersion( const CGupPackVersionId& value )
{GUCEF_TRACE;

    m_installedVersion = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackUpdateOutcome::GetBytesWritten( void ) const
{GUCEF_TRACE;

    return m_bytesWritten;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateOutcome::SetBytesWritten( UInt64 value )
{GUCEF_TRACE;

    m_bytesWritten = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackUpdateOutcome::GetBlocksCopied( void ) const
{GUCEF_TRACE;

    return m_blocksCopied;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateOutcome::SetBlocksCopied( UInt32 value )
{GUCEF_TRACE;

    m_blocksCopied = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackUpdateOutcome::GetBlocksFromDelta( void ) const
{GUCEF_TRACE;

    return m_blocksFromDelta;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateOutcome::SetBlocksFromDelta( UInt32 value )
{GUCEF_TRACE;

    m_blocksFromDelta = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackUpdateOutcome::GetFilesWritten( void ) const
{GUCEF_TRACE;

    return m_filesWritten;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateOutcome::SetFilesWritten( UInt32 value )
{GUCEF_TRACE;

    m_filesWritten = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackUpdateOutcome::GetJournalSteps( void ) const
{GUCEF_TRACE;

    return m_journalSteps;
}

/*-------------------------------------------------------------------------*/

void
CGupPackUpdateOutcome::SetJournalSteps( UInt32 value )
{GUCEF_TRACE;

    m_journalSteps = value;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
