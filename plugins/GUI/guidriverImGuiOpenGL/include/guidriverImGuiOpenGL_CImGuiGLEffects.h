/*
 *  guidriverImGuiOpenGL: gucefGUI driver ImGui: Dear ImGui drawn with OpenGL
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

#ifndef GUIDRIVERIMGUIGL_CIMGUIGLEFFECTS_H
#define GUIDRIVERIMGUIGL_CIMGUIGLEFFECTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUIDRIVERIMGUI_CIMGUICONTEXT_H
#include "guidriverImGui_CImGuiContext.h"
#define GUIDRIVERIMGUI_CIMGUICONTEXT_H
#endif /* GUIDRIVERIMGUI_CIMGUICONTEXT_H ? */

#ifndef GUIDRIVERIMGUIGL_CIMGUIGLFUNCTIONS_H
#include "guidriverImGuiOpenGL_CImGuiGLFunctions.h"
#define GUIDRIVERIMGUIGL_CIMGUIGLFUNCTIONS_H
#endif /* GUIDRIVERIMGUIGL_CIMGUIGLFUNCTIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERIMGUIGL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Draws the GPU effects of the GUI (GUI::CGuiEffect) for the OpenGL contexts of the driver: compiles the program of an effect (one
 *  source for OpenGL 3.3 and OpenGL ES 3.0 / WebGL 2, the version line is that of the context), uploads the textures of the context
 *  (2D and cube maps, with their levels of detail) and draws the rectangle of an effect as a strip of 4 vertices that the vertex
 *  program makes from the rectangle, in the middle of the commands of Dear ImGui. Nothing of the backend of Dear ImGui is changed:
 *  the draw callback of the painter calls Draw(), and Dear ImGui sets its own state up again after it (DrawCallback_ResetRenderState).
 *
 *  The entry points that the effects need beyond those of CImGuiGLFunctions are loaded here, through the function of the window
 *  (desktop) or linked (OpenGL ES, the web). The GL context of the window must be current for every call.
 */
class GUIDRIVERIMGUIGL_PUBLIC_CPP CImGuiGLEffects
{
    public:

    CImGuiGLEffects( void );

    ~CImGuiGLEffects();

    /** Loads the entry points; false when the GL does not have what the effects need (the reason is logged). 'glslVersion' is the version line of the context */
    bool Initialise( CImGuiGLFunctions::TGetProcAddress getProcAddress, const CORE::CString& glslVersion );

    bool IsAvailable( void ) const;

    /** What the context says about its effects, for CGUIContext::SetGpuEffectsSupported() */
    CORE::CString GetNote( void ) const;

    /**
     *  Draws the effect over the rectangle of 'draw', in the coordinates of the draw data, cut to the clip rectangle of the command. Draws nothing
     *  when the effect is not available or a texture of it is not there
     */
    void Draw( GUI::CGUIContext& context, const GUIDRIVERIMGUI::CImGuiContext::CEffectDraw& draw, const ::ImDrawData& drawData, const ::ImDrawCmd& command );

    /** Deletes the programs and textures of effects and textures that are not in the context any more */
    void CollectUnused( GUI::CGUIContext& context );

    /** Deletes all the GL objects it made */
    void Release( void );

    private:

    CImGuiGLEffects( const CImGuiGLEffects& src );
    CImGuiGLEffects& operator=( const CImGuiGLEffects& src );

    struct SGL;

    /** The program of an effect, made from its description */
    class CProgram
    {
        public:

        typedef GUCEF::vector< int > TIntVector;

        CProgram( void );

        /** The GL name of the program, 0 when it failed */
        void SetProgram( unsigned int program );

        unsigned int GetProgram( void ) const;

        /** Of the effect it was made from */
        void SetRevision( UInt32 revision );

        UInt32 GetRevision( void ) const;

        /** The location of the uniform, -1 when the program does not have it */
        void SetRectLocation( int rectLocation );

        int GetRectLocation( void ) const;

        void SetOpacityLocation( int opacityLocation );

        int GetOpacityLocation( void ) const;

        void SetSizeLocation( int sizeLocation );

        int GetSizeLocation( void ) const;

        void SetScaleLocation( int scaleLocation );

        int GetScaleLocation( void ) const;

        /** Per sampler of the effect */
        void SetSamplerLocations( const TIntVector& samplerLocations );

        const TIntVector& GetSamplerLocations( void ) const;

        TIntVector& GetSamplerLocations( void );

        /** Per uniform of the effect */
        void SetUniformLocations( const TIntVector& uniformLocations );

        const TIntVector& GetUniformLocations( void ) const;

        TIntVector& GetUniformLocations( void );

        private:

        unsigned int m_program;
        UInt32 m_revision;
        int m_rectLocation;
        int m_opacityLocation;
        int m_sizeLocation;
        int m_scaleLocation;
        TIntVector m_samplerLocations;
        TIntVector m_uniformLocations;
    };

    /** A texture of the context, uploaded */
    class CTexture
    {
        public:

        CTexture( void );

        /** The GL name of the texture */
        void SetTexture( unsigned int texture );

        unsigned int GetTexture( void ) const;

        /** GL_TEXTURE_2D or GL_TEXTURE_CUBE_MAP */
        void SetTarget( unsigned int target );

        unsigned int GetTarget( void ) const;

        /** Of the texture of the context it was uploaded from */
        void SetRevision( UInt32 revision );

        UInt32 GetRevision( void ) const;

        private:

        unsigned int m_texture;
        unsigned int m_target;
        UInt32 m_revision;
    };

    typedef GUCEF::map< CORE::CString, CProgram > TProgramMap;
    typedef GUCEF::map< CORE::CString, CTexture > TTextureMap;

    const CProgram* UseProgram( GUI::CGUIContext& context, const CORE::CString& name );
    const CTexture* UseTexture( GUI::CGUIContext& context, const CORE::CString& alias );
    void DeleteProgram( CProgram& program );
    unsigned int CompileStage( unsigned int type, const CORE::CString& source, CORE::CString& error );

    private:

    SGL* m_gl;
    bool m_available;
    bool m_openGlEs;
    CORE::CString m_glslVersion;
    unsigned int m_vertexArray;
    TProgramMap m_programs;
    TTextureMap m_textures;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERIMGUIGL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVERIMGUIGL_CIMGUIGLEFFECTS_H ? */
