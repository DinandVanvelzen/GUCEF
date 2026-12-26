/*
 *  gucefVECTORGFX: the folded nodes of a board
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

#ifndef GUCEF_VECTORGFX_CBOARDFOLDING_H
#define GUCEF_VECTORGFX_CBOARDFOLDING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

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

class CSceneDocument;

/*-------------------------------------------------------------------------*/

/**
 *  Which nodes are folded, and what that hides: everything that can be reached below a folded node and by no other
 *  visible path. It is view state: the document and the places of the elements do not change.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardFolding
{
    public:

    CBoardFolding( void );

    ~CBoardFolding();

    void SetFolded( UInt64 id, bool folded );

    bool IsFolded( UInt64 id ) const;

    const GUCEF::set< UInt64 >& GetFolded( void ) const;

    /** Rises with every change */
    UInt64 GetRevision( void ) const;

    void GetHidden( const CSceneDocument& document, GUCEF::set< UInt64 >& hiddenIds ) const;

    UInt32 GetHiddenCountBelow( const CSceneDocument& document, UInt64 id ) const;

    private:

    GUCEF::set< UInt64 > m_folded;
    UInt64 m_revision;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDFOLDING_H ? */
