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

#include "gucefVECTORGFX_CSphereGpuProgram.h"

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

CSphereGpuProgram::CSphereGpuProgram( void )
    : m_source(  )
    , m_samplers(  )
    , m_uniforms(  )
    , m_valueCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSphereGpuProgram::SetSource( const CORE::CString& source )
{GUCEF_TRACE;

    m_source = source;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSphereGpuProgram::GetSource( void ) const
{GUCEF_TRACE;

    return m_source;
}

/*-------------------------------------------------------------------------*/

CORE::CString&
CSphereGpuProgram::GetSource( void )
{GUCEF_TRACE;

    return m_source;
}

/*-------------------------------------------------------------------------*/

void
CSphereGpuProgram::SetSamplers( const TStringVector& samplers )
{GUCEF_TRACE;

    m_samplers = samplers;
}

/*-------------------------------------------------------------------------*/

const CSphereGpuProgram::TStringVector&
CSphereGpuProgram::GetSamplers( void ) const
{GUCEF_TRACE;

    return m_samplers;
}

/*-------------------------------------------------------------------------*/

CSphereGpuProgram::TStringVector&
CSphereGpuProgram::GetSamplers( void )
{GUCEF_TRACE;

    return m_samplers;
}

/*-------------------------------------------------------------------------*/

void
CSphereGpuProgram::SetUniforms( const TUniformVector& uniforms )
{GUCEF_TRACE;

    m_uniforms = uniforms;
}

/*-------------------------------------------------------------------------*/

const CSphereGpuProgram::TUniformVector&
CSphereGpuProgram::GetUniforms( void ) const
{GUCEF_TRACE;

    return m_uniforms;
}

/*-------------------------------------------------------------------------*/

CSphereGpuProgram::TUniformVector&
CSphereGpuProgram::GetUniforms( void )
{GUCEF_TRACE;

    return m_uniforms;
}

/*-------------------------------------------------------------------------*/

void
CSphereGpuProgram::SetValueCount( UInt32 valueCount )
{GUCEF_TRACE;

    m_valueCount = valueCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereGpuProgram::GetValueCount( void ) const
{GUCEF_TRACE;

    return m_valueCount;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
