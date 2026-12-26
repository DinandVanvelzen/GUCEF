/*
 *  gucefVECTORGFX: what may be done on a board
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

#include "gucefVECTORGFX_CBoardRights.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBoardRights::CBoardRights( void )
    : m_canMove( true )
    , m_canCreate( true )
    , m_canEdit( true )
    , m_canConnect( true )
    , m_canDelete( true )
    , m_canReorder( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardRights
CBoardRights::MakeReadOnly( void )
{GUCEF_TRACE;

    CBoardRights rights;
    rights.m_canMove = false;
    rights.m_canCreate = false;
    rights.m_canEdit = false;
    rights.m_canConnect = false;
    rights.m_canDelete = false;
    rights.m_canReorder = false;
    return rights;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
