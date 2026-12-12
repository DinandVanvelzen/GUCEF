/*
 *  guidriverRmlUIOpenGL: GUI backend using RmlUi drawing with OpenGL 3.3, OpenGL ES 3 or WebGL 2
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

#ifndef GUCEF_GUIDRIVERRMLUIGL_CRMLUIOPENGLRENDERINTERFACE_H
#define GUCEF_GUIDRIVERRMLUIGL_CRMLUIOPENGLRENDERINTERFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "RmlUi_Renderer_GL3.h"

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUIDRIVERRMLUIGL_MACROS_H
#include "guidriverRmlUIOpenGL_macros.h"
#define GUCEF_GUIDRIVERRMLUIGL_MACROS_H
#endif /* GUCEF_GUIDRIVERRMLUIGL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace guidriverRmlUI { class CRmlUIEffectDraw; }
namespace GUIDRIVERRMLUIGL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The OpenGL renderer of RmlUi (RenderInterface_GL3) with GUI effects (GUI::CGuiEffect) added: the RmlUi shader
 *  "gucef-effect" (guidriverRmlUI::CRmlUIEffectDraw) is a fragment program of the effect, compiled once per effect and
 *  revision, with the textures of the context (GUI::CGUIContext::RegisterTexture()) uploaded once per revision. All other
 *  shaders and everything else are the base renderer's: RmlUi's renderer file is not changed for this; the program of the
 *  base is reset (ResetProgram()) around an effect so it binds its own again.
 *
 *  The GLSL version line is picked when the GL context is known: GLSL ES 3.00 for OpenGL ES and WebGL 2 contexts, GLSL 3.30
 *  for desktop OpenGL.
 */
class CRmlUIOpenGLRenderInterface : public RenderInterface_GL3
{
    public:

    CRmlUIOpenGLRenderInterface( void );

    virtual ~CRmlUIOpenGLRenderInterface();

    /** The context whose effects and textures are drawn; the context owns this renderer */
    void SetGuiContext( GUI::CGUIContext* context );

    /** Lets go of the GL textures and programs of what the context no longer has; call it with the GL context current, once a frame */
    void CollectUnused( void );

    /** A note for the log on how effects are drawn (the GLSL version) */
    CORE::CString GetEffectNote( void ) const;

    virtual Rml::CompiledShaderHandle CompileShader( const Rml::String& name, const Rml::Dictionary& parameters ) override;

    virtual void RenderShader( Rml::CompiledShaderHandle shader, Rml::CompiledGeometryHandle geometry, Rml::Vector2f translation,
                               Rml::TextureHandle texture ) override;

    virtual void ReleaseShader( Rml::CompiledShaderHandle shader ) override;

    private:

    /** The program of an effect, made from its description */
    class CProgram
    {
        public:

        typedef GUCEF::vector< Int32 > TInt32Vector;

        CProgram( void );

        /** The GL name, 0 when it failed */
        void SetProgram( UInt32 program );

        UInt32 GetProgram( void ) const;

        /** Of the effect it was made from */
        void SetRevision( UInt32 revision );

        UInt32 GetRevision( void ) const;

        /** The location of the uniform, -1 when the program does not have it */
        void SetTransformLocation( Int32 transformLocation );

        Int32 GetTransformLocation( void ) const;

        void SetTranslateLocation( Int32 translateLocation );

        Int32 GetTranslateLocation( void ) const;

        void SetSizeLocation( Int32 sizeLocation );

        Int32 GetSizeLocation( void ) const;

        void SetScaleLocation( Int32 scaleLocation );

        Int32 GetScaleLocation( void ) const;

        /** Per sampler of the effect */
        void SetSamplerLocations( const TInt32Vector& samplerLocations );

        const TInt32Vector& GetSamplerLocations( void ) const;

        TInt32Vector& GetSamplerLocations( void );

        /** Per uniform of the effect */
        void SetUniformLocations( const TInt32Vector& uniformLocations );

        const TInt32Vector& GetUniformLocations( void ) const;

        TInt32Vector& GetUniformLocations( void );

        private:

        UInt32 m_program;
        UInt32 m_revision;
        Int32 m_transformLocation;
        Int32 m_translateLocation;
        Int32 m_sizeLocation;
        Int32 m_scaleLocation;
        TInt32Vector m_samplerLocations;
        TInt32Vector m_uniformLocations;
    };

    /** A texture of the context, uploaded */
    class CTexture
    {
        public:

        CTexture( void );

        /** The GL name */
        void SetTexture( UInt32 texture );

        UInt32 GetTexture( void ) const;

        /** GL_TEXTURE_2D or GL_TEXTURE_CUBE_MAP */
        void SetTarget( UInt32 target );

        UInt32 GetTarget( void ) const;

        /** Of the texture of the context it was uploaded from */
        void SetRevision( UInt32 revision );

        UInt32 GetRevision( void ) const;

        private:

        UInt32 m_texture;
        UInt32 m_target;
        UInt32 m_revision;
    };


    typedef GUCEF::map< CORE::CString, CProgram > TProgramMap;
    typedef GUCEF::map< CORE::CString, CTexture > TTextureMap;
    typedef GUCEF::set< guidriverRmlUI::CRmlUIEffectDraw* > TCompiledSet;

    const CProgram* UseEffectProgram( const CORE::CString& name );

    const CTexture* UseTexture( const CORE::CString& alias );

    void DeleteProgram( CProgram& program );

    const char* GetVersionHeader( void );

    CRmlUIOpenGLRenderInterface( const CRmlUIOpenGLRenderInterface& src );
    CRmlUIOpenGLRenderInterface& operator=( const CRmlUIOpenGLRenderInterface& src );

    GUI::CGUIContext* m_context;
    TProgramMap m_programs;
    TTextureMap m_textures;
    TCompiledSet m_compiled;
    CORE::CString m_versionHeader;
    bool m_seamlessCubes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERRMLUIGL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUIDRIVERRMLUIGL_CRMLUIOPENGLRENDERINTERFACE_H ? */
