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

#include "gucefVECTORGFX_CSphereGpuUniform.h"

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

CSphereGpuUniform::CSphereGpuUniform( void )
    : m_name(  )
    , m_valuesPerElement( 1 )
    , m_elementCount( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSphereGpuUniform::SetName( const CORE::CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSphereGpuUniform::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CSphereGpuUniform::SetValuesPerElement( UInt32 valuesPerElement )
{GUCEF_TRACE;

    m_valuesPerElement = valuesPerElement;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereGpuUniform::GetValuesPerElement( void ) const
{GUCEF_TRACE;

    return m_valuesPerElement;
}

/*-------------------------------------------------------------------------*/

void
CSphereGpuUniform::SetElementCount( UInt32 elementCount )
{GUCEF_TRACE;

    m_elementCount = elementCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereGpuUniform::GetElementCount( void ) const
{GUCEF_TRACE;

    return m_elementCount;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
