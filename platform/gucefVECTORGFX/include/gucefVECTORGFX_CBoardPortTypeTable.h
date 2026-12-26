/*
 *  gucefVECTORGFX: the port types of a board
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

#ifndef GUCEF_VECTORGFX_CBOARDPORTTYPETABLE_H
#define GUCEF_VECTORGFX_CBOARDPORTTYPETABLE_H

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

#ifndef GUCEF_VECTORGFX_CBOARDPORTTYPE_H
#include "gucefVECTORGFX_CBoardPortType.h"
#define GUCEF_VECTORGFX_CBOARDPORTTYPE_H
#endif /* GUCEF_VECTORGFX_CBOARDPORTTYPE_H ? */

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

/** The port types of a document, above a common table: a look up asks this table first. The last registration of an id is the one used. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardPortTypeTable
{
    public:

    CBoardPortTypeTable( void );

    ~CBoardPortTypeTable();

    /** Not owned */
    void SetCommon( const CBoardPortTypeTable* common );

    void Register( const CBoardPortType& type );

    const CBoardPortType* Find( const CORE::CString& id ) const;

    bool Fits( const CORE::CString& outputTypeId, const CORE::CString& inputTypeId ) const;

    private:

    const CBoardPortTypeTable* m_common;
    TBoardPortTypeVector m_types;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDPORTTYPETABLE_H ? */
