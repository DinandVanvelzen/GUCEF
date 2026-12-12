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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefVECTORGFX_CFieldNode.h"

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

CFieldNode::CFieldNode( void )
    : m_inputs() ,
      m_pointInputs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFieldNode::~CFieldNode()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CFieldNode::GivesPoints( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< CORE::CString >&
CFieldNode::GetInputs( void ) const
{GUCEF_TRACE;

    return m_inputs;
}

/*-------------------------------------------------------------------------*/

bool
CFieldNode::IsPointInput( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_pointInputs.size() && m_pointInputs[ index ];
}

/*-------------------------------------------------------------------------*/

void
CFieldNode::AddInput( const CORE::CString& name, bool points )
{GUCEF_TRACE;

    m_inputs.push_back( name == "p" ? CORE::CString() : name );
    m_pointInputs.push_back( points );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
