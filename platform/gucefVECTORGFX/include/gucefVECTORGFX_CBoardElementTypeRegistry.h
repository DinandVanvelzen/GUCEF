/*
 *  gucefVECTORGFX: the element types of a board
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

#ifndef GUCEF_VECTORGFX_CBOARDELEMENTTYPEREGISTRY_H
#define GUCEF_VECTORGFX_CBOARDELEMENTTYPEREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H
#include "gucefVECTORGFX_CBoardElementType.h"
#define GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H
#endif /* GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H ? */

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

/** The element types of a document, above a common registry: a look up asks this one first. The last registration of an id is the one used. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardElementTypeRegistry
{
    public:

    CBoardElementTypeRegistry( void );

    ~CBoardElementTypeRegistry();

    /** Shapes, note, text, frame, group, connector and layer */
    void RegisterBuiltIns( void );

    /** Not owned */
    void SetCommon( const CBoardElementTypeRegistry* common );

    void Register( const CBoardElementType& type );

    const CBoardElementType* Find( const CORE::CString& id ) const;

    /** For a palette: types that fit all words by name, category or keyword */
    void Search( const CORE::CString& words, CORE::CString::StringVector& ids ) const;

    private:

    const CBoardElementTypeRegistry* m_common;
    TBoardElementTypeVector m_types;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDELEMENTTYPEREGISTRY_H ? */
