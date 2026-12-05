/*
 *  AssetWorkbenchLib: what the thread of the interface and the tasks of a photo share: cancel and progress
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "AssetWorkbenchLib_CPhotoboothControl.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothControl::CPhotoboothControl( void )
    : m_lock()
    , m_cancelled( false )
    , m_writing( false )
    , m_tilesProcessed( 0 )
    , m_filesWritten( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhotoboothControl::~CPhotoboothControl()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothControl::RequestCancel( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_writing )
        return false;
    m_cancelled = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothControl::IsCancelled( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_cancelled;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothControl::TryBeginWriting( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_cancelled )
        return false;
    m_writing = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothControl::IsWriting( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_writing;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothControl::NoteTileProcessed( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++m_tilesProcessed;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothControl::GetTilesProcessed( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_tilesProcessed;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothControl::NoteFileWritten( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++m_filesWritten;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothControl::GetFilesWritten( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_filesWritten;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
