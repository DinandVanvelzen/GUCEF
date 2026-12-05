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

#ifndef GUCEF_VECTORGFX_CDRAWINGCONDITION_H
#define GUCEF_VECTORGFX_CDRAWINGCONDITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#include "gucefVECTORGFX_CDrawingParameters.h"
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */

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


/**
 *  When something in a drawing is used: a list of clauses that must all hold. A clause names a parameter and the values it may have:
 *  "hover|pushed" (one of these) or "!disabled" (anything but these). A parameter that is not set has the value of the empty text.
 *  No clauses always holds.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CDrawingCondition
{
    public:

    CDrawingCondition( void );

    ~CDrawingCondition();

    void Clear( void );

    /** Adds a clause (or replaces the one for the parameter); 'allowed' is a list of values separated by '|', with a '!' in front for the opposite */
    void Set( const CORE::CString& parameter, const CORE::CString& allowed );

    bool IsEmpty( void ) const;

    bool Evaluate( const CDrawingParameters& parameters ) const;

    bool operator==( const CDrawingCondition& other ) const;

    /** Writes the clauses as attributes of the node: the parameter is the name, the allowed values the value */
    bool Write( CORE::CDataNode& node ) const;

    bool Read( const CORE::CDataNode& node );

    private:

    struct SClause
    {
        CORE::CString parameter;
        bool negate;
        GUCEF::vector< CORE::CString > values;
    };

    GUCEF::vector< SClause > m_clauses;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CDRAWINGCONDITION_H ? */
