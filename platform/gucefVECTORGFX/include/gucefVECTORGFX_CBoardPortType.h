/*
 *  gucefVECTORGFX: a type of the ports of a board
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

#ifndef GUCEF_VECTORGFX_CBOARDPORTTYPE_H
#define GUCEF_VECTORGFX_CBOARDPORTTYPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/** a type of the ports of a board */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardPortType
{
    public:

    CBoardPortType( void );

    const CORE::CString& GetId( void ) const { return m_id; }
    void SetId( const CORE::CString& value ) { m_id = value; }

    const CORE::CString& GetName( void ) const { return m_name; }
    void SetName( const CORE::CString& value ) { m_name = value; }

    const CORE::CString& GetColour( void ) const { return m_colour; }
    void SetColour( const CORE::CString& value ) { m_colour = value; }

    /** "circle", "square", "triangle", "diamond" */
    const CORE::CString& GetShape( void ) const { return m_shape; }
    void SetShape( const CORE::CString& value ) { m_shape = value; }

    /** The connections of an output have an order that means something */
    bool IsOrdered( void ) const { return m_ordered; }
    void SetIsOrdered( bool value ) { m_ordered = value; }

    /** Where the number of an ordered connection stands */
    bool IsOrderLabelNearSource( void ) const { return m_orderLabelNearSource; }
    void SetIsOrderLabelNearSource( bool value ) { m_orderLabelNearSource = value; }

    /** Types of outputs that fit an input of this one, beside its own */
    const CORE::CString::StringVector& GetAcceptsTypes( void ) const { return m_acceptsTypes; }
    CORE::CString::StringVector& GetAcceptsTypes( void ) { return m_acceptsTypes; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_id;
    CORE::CString m_name;
    CORE::CString m_colour;
    CORE::CString m_shape;
    bool m_ordered;
    bool m_orderLabelNearSource;
    CORE::CString::StringVector m_acceptsTypes;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CBoardPortType > TBoardPortTypeVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDPORTTYPE_H ? */
