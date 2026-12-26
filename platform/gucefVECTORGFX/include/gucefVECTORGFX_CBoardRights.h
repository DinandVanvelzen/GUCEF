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

#ifndef GUCEF_VECTORGFX_CBOARDRIGHTS_H
#define GUCEF_VECTORGFX_CBOARDRIGHTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** what may be done on a board */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardRights
{
    public:

    CBoardRights( void );

    bool CanMove( void ) const { return m_canMove; }
    void SetCanMove( bool value ) { m_canMove = value; }

    bool CanCreate( void ) const { return m_canCreate; }
    void SetCanCreate( bool value ) { m_canCreate = value; }

    bool CanEdit( void ) const { return m_canEdit; }
    void SetCanEdit( bool value ) { m_canEdit = value; }

    bool CanConnect( void ) const { return m_canConnect; }
    void SetCanConnect( bool value ) { m_canConnect = value; }

    bool CanDelete( void ) const { return m_canDelete; }
    void SetCanDelete( bool value ) { m_canDelete = value; }

    /** The order of connections */
    bool CanReorder( void ) const { return m_canReorder; }
    void SetCanReorder( bool value ) { m_canReorder = value; }

    static CBoardRights MakeReadOnly( void );

    private:

    bool m_canMove;
    bool m_canCreate;
    bool m_canEdit;
    bool m_canConnect;
    bool m_canDelete;
    bool m_canReorder;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDRIGHTS_H ? */
