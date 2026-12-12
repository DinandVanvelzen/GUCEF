/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_VECTORGFX_CFIELDNODEKINDREGISTRY_H
#define GUCEF_VECTORGFX_CFIELDNODEKINDREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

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

class CFieldNode;

/**
 *  The kinds of node a field graph can hold, by name, with the function that makes a node of the kind. The built-in kinds are there from
 *  the start; a library or a plugin adds its own. Owned by CGfxGlobal, thread safe.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CFieldNodeKindRegistry
{
    public:

    typedef CFieldNode* ( *TNodeCreator )( void );
    typedef GUCEF::vector< CORE::CString > TStringVector;

    CFieldNodeKindRegistry( void );

    /** Adds a kind; false when there is no creator or the kind is there already */
    bool Register( const CORE::CString& kind, TNodeCreator creator );

    /** A new node of the kind, owned by the caller; NULL for a kind that is not known */
    CFieldNode* Create( const CORE::CString& kind ) const;

    void GetKinds( TStringVector& kinds ) const;

    private:

    typedef GUCEF::map< CORE::CString, TNodeCreator > TKindMap;

    CFieldNodeKindRegistry( const CFieldNodeKindRegistry& src );
    CFieldNodeKindRegistry& operator=( const CFieldNodeKindRegistry& src );

    MT::CMutex m_lock;
    TKindMap m_kinds;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CFIELDNODEKINDREGISTRY_H ? */
