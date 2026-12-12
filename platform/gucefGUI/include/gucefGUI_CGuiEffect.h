/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CGUIEFFECT_H
#define GUCEF_GUI_CGUIEFFECT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_GUI_CEFFECTPARAMETERS_H
#include "gucefGUI_CEffectParameters.h"
#define GUCEF_GUI_CEFFECTPARAMETERS_H
#endif /* GUCEF_GUI_CEFFECTPARAMETERS_H ? */

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A GPU effect: a fragment program that fills a rectangle of a draw surface, with textures and numbers of the application.
 *  It is the way to draw what is computed per pixel every frame (a procedural sphere, a gradient that moves) without making a
 *  picture on the CPU. Drivers that draw with a GPU compile it; a driver without one may use the CPU version of the effect when
 *  the application gives one (CICpuEffect).
 *
 *  The source is the body of a fragment program in GLSL ES 3.00 style (it compiles as GLSL 3.30 as well) that defines
 *      vec4 Effect( vec2 uv )
 *  which returns the colour at 'uv' (0,0 the top left, 1,1 the bottom right of the rectangle) with the colour channels multiplied
 *  by alpha. The driver declares the samplers and uniforms of the description by their names and adds these inputs:
 *      vec2 gucef_Size         the size of the rectangle in pixels of the frame (logical pixels times the render scale)
 *      float gucef_Scale       the render scale: pixels of the frame per logical pixel
 *  The result is multiplied by the alpha of the tint of the draw (the opacity). Use 'highp' maths for directions and hashes: on
 *  phones 'mediump' may be 16 bits. textureLod(), fwidth() and integer maths are available.
 *
 *  Read and written as a data node:
 *      { "name": "...", "source": "...", "samplers": [ { "name": "map", "type": "cube" } ], "uniforms": [ { "name": "rotation", "type": "mat3", "count": 1 } ] }
 *  with sampler types "2d" and "cube" and uniform types "float", "vec2", "vec3", "vec4" and "mat3".
 */
class GUCEF_GUI_PUBLIC_CPP CGuiEffect
{
    public:

    enum ESamplerType
    {
        SAMPLER_2D      = 0 ,
        SAMPLER_CUBE    = 1
    };

    enum EUniformType
    {
        UNIFORM_FLOAT   = 1 ,   /**< the values are the numbers per element of the type */
        UNIFORM_VEC2    = 2 ,
        UNIFORM_VEC3    = 3 ,
        UNIFORM_VEC4    = 4 ,
        UNIFORM_MAT3    = 9     /**< 9 numbers, column after column */
    };

    /** A sampler of the effect: its GLSL name and type */
    class GUCEF_GUI_PUBLIC_CPP CSampler
    {
        public:

        CSampler( void );

        CSampler( const CString& name, ESamplerType type );

        const CString& GetName( void ) const;

        ESamplerType GetType( void ) const;

        private:

        CString m_name;
        ESamplerType m_type;
    };
    typedef GUCEF::vector< CSampler > TSamplerVector;

    /** A uniform of the effect: its GLSL name and type, its elements and where its numbers start in CEffectParameters::GetValues() */
    class GUCEF_GUI_PUBLIC_CPP CUniform
    {
        public:

        CUniform( void );

        CUniform( const CString& name, EUniformType type, UInt32 count, UInt32 offset );

        const CString& GetName( void ) const;

        EUniformType GetType( void ) const;

        /** Elements: 1 for a single value, more for an array */
        UInt32 GetCount( void ) const;

        /** Where its numbers start in CEffectParameters::GetValues() */
        UInt32 GetOffset( void ) const;

        private:

        CString m_name;
        EUniformType m_type;
        UInt32 m_count;
        UInt32 m_offset;
    };
    typedef GUCEF::vector< CUniform > TUniformVector;

    CGuiEffect( void );

    void Clear( void );

    void SetName( const CString& name );

    const CString& GetName( void ) const;

    void SetSource( const CString& source );

    const CString& GetSource( void ) const;

    /** Adds a sampler; false when the name is taken or not a valid GLSL name */
    bool AddSampler( const CString& name, ESamplerType type );

    /** Adds a uniform of 'count' elements; false when the name is taken or not a valid GLSL name */
    bool AddUniform( const CString& name, EUniformType type, UInt32 count = 1 );

    const TSamplerVector& GetSamplers( void ) const;

    const TUniformVector& GetUniforms( void ) const;

    /** The index of the sampler or uniform of the name, -1 when there is none */
    Int32 FindSampler( const CString& name ) const;
    Int32 FindUniform( const CString& name ) const;

    /** How many numbers CEffectParameters::GetValues() holds for this effect */
    UInt32 GetValueCount( void ) const;

    /** Parameters of the right sizes: no textures, all numbers 0 */
    void MakeParameters( CEffectParameters& parameters ) const;

    /** Sets the texture of a sampler in 'parameters'; false for an unknown sampler */
    bool SetTexture( CEffectParameters& parameters, const CString& sampler, const CString& textureAlias ) const;

    /** Sets 'count' numbers of a uniform from its start; false for an unknown uniform or more numbers than it holds */
    bool SetUniform( CEffectParameters& parameters, const CString& uniform, const Float32* values, UInt32 count ) const;

    bool SetUniform( CEffectParameters& parameters, const CString& uniform, Float32 value ) const;

    /** Whether the description can be used: a name, a source and parameters that have the sizes of the description */
    bool IsValid( void ) const;

    bool IsValid( const CEffectParameters& parameters ) const;

    bool SaveConfig( CORE::CDataNode& node ) const;

    bool LoadConfig( const CORE::CDataNode& node );

    /**
     *  For drivers: the GLSL of the effect without version line and main(): the declarations of the samplers, the uniforms and the
     *  standard inputs (gucef_Size, gucef_Scale) followed by the source. A driver puts its version line and precision before it and
     *  a main() that calls Effect() after it
     */
    CString GetGlslBody( void ) const;

    /** The GLSL type name of a uniform type */
    static const char* GetGlslTypeName( EUniformType type );

    /** The numbers one element of a uniform type takes */
    static UInt32 GetValuesPerElement( EUniformType type );

    private:

    static bool IsValidName( const CString& name );

    CString m_name;
    CString m_source;
    TSamplerVector m_samplers;
    TUniformVector m_uniforms;
    UInt32 m_valueCount;
};


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CGUIEFFECT_H ? */
