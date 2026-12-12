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

#ifndef GUCEF_VECTORGFX_CSPHEREGPUPROGRAM_H
#define GUCEF_VECTORGFX_CSPHEREGPUPROGRAM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CSPHEREGPUUNIFORM_H
#include "gucefVECTORGFX_CSphereGpuUniform.h"
#define GUCEF_VECTORGFX_CSPHEREGPUUNIFORM_H
#endif /* GUCEF_VECTORGFX_CSPHEREGPUUNIFORM_H ? */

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
 *  How a GPU draws the spheres of a recipe (CSphereShader::GetGpuProgram()): the same picture as CSphereShader::Render(), from the
 *  packed maps (CSphereGpuMaps) as cube textures, with the uniforms of a draw from CSphereShader::GetGpuValues().
 *
 *  The source is GLSL in the common part of GLSL 3.30 and GLSL ES 3.00, with high precision, without a version line: the caller puts its
 *  own in front, with the declarations of the samplers (samplerCube) and the uniforms, and calls the function it defines,
 *  vec4 SphereColour( vec2 uv, vec2 size ): the premultiplied colour at 'uv' ( 0 .. 1 over the picture, y down) of a picture of 'size'
 *  device pixels, square, as the side of GetPictureSize(). A picture drawn at more device pixels has the detail of that size.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSphereGpuProgram
{
    public:

    typedef GUCEF::vector< CORE::CString > TStringVector;
    typedef GUCEF::vector< CSphereGpuUniform > TUniformVector;

    CSphereGpuProgram( void );

    /** The GLSL source */
    void SetSource( const CORE::CString& source );

    const CORE::CString& GetSource( void ) const;

    CORE::CString& GetSource( void );

    /** samplerCube, one per texture of CSphereGpuMaps, in that order */
    void SetSamplers( const TStringVector& samplers );

    const TStringVector& GetSamplers( void ) const;

    TStringVector& GetSamplers( void );

    /** In the order of the values of CSphereShader::GetGpuValues() */
    void SetUniforms( const TUniformVector& uniforms );

    const TUniformVector& GetUniforms( void ) const;

    TUniformVector& GetUniforms( void );

    /** The numbers of all uniforms */
    void SetValueCount( UInt32 valueCount );

    UInt32 GetValueCount( void ) const;

    private:

    CORE::CString m_source;
    TStringVector m_samplers;
    TUniformVector m_uniforms;
    UInt32 m_valueCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHEREGPUPROGRAM_H ? */
