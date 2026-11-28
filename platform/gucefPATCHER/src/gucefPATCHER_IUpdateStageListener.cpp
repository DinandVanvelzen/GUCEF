/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#include "gucefPATCHER_IUpdateStageListener.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

IUpdateStageListener::SFileEvent::SFileEvent( void )
    : kind( FILE_SCAN_HASHED )
    , path()
    , source()
    , bytesDone( 0 )
    , bytesTotal( 0 )
    , digest()
    , detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

IUpdateStageListener::IUpdateStageListener( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

IUpdateStageListener::~IUpdateStageListener()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
IUpdateStageListener::OnStageFileEvent( const SFileEvent& fileEvent )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
IUpdateStageListener::OnStageProgress( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
IUpdateStageListener::FileEventKindToString( TFileEventKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case FILE_SCAN_HASHED:              return "scanHashed";
        case FILE_SCAN_TRUSTED:             return "scanTrusted";
        case FILE_SCAN_VANISHED:            return "scanVanished";
        case FILE_SCAN_CHANGED:             return "scanChanged";
        case FILE_SCAN_UNREADABLE:          return "scanUnreadable";
        case FILE_TRANSFER_STARTED:         return "transferStarted";
        case FILE_TRANSFER_PROGRESS:        return "transferProgress";
        case FILE_TRANSFER_VERIFIED:        return "transferVerified";
        case FILE_TRANSFER_ALREADY_STAGED:  return "transferAlreadyStaged";
        case FILE_TRANSFER_RETRY:           return "transferRetry";
        case FILE_TRANSFER_FAILED:          return "transferFailed";
        case SOURCE_DEMOTED:                return "sourceDemoted";
        default:                            return "unknown";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
