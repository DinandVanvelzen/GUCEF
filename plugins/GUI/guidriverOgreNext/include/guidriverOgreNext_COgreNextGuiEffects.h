/*
 *  guidriverOgreNext: gucefGUI window backend that gives OgreNext windows on the platform windows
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

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIEFFECTS_H
#define GUIDRIVEROGRENEXT_COGRENEXTGUIEFFECTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreRenderSystem.h"
#include "OgreHighLevelGpuProgram.h"
#include "OgreGpuProgramParams.h"
#include "OgreHlmsSamplerblock.h"
#include "OgreTextureGpu.h"
#include "Vao/OgreVertexArrayObject.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CGUIEFFECT_H
#include "gucefGUI_CGuiEffect.h"
#define GUCEF_GUI_CGUIEFFECT_H
#endif /* GUCEF_GUI_CGUIEFFECT_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H
#include "guidriverOgreNext_COgreNextGuiMaterial.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H ? */

#ifndef GUIDRIVEROGRENEXT_MACROS_H
#include "guidriverOgreNext_macros.h"
#define GUIDRIVEROGRENEXT_MACROS_H
#endif /* GUIDRIVEROGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Draws GUI effects (GUI::CGuiEffect) on OgreNext for the GUI drivers on OgreNext, with the GUI material of this plugin
 *  (COgreNextGuiMaterial). An effect is a fragment program, made once per effect and revision from the GLSL of the effect with
 *  the vertex program and the render state of the material: the geometry that is drawn carries the uv of the effect as its
 *  first texture coordinate and the opacity as the alpha of its vertex colour. The textures of the context
 *  (GUI::CGUIContext::RegisterTexture()) are OgreNext textures (2D or cube, with the levels they bring or levels made by
 *  averaging 2x2 pixels), made once per revision and drawn from texture units 1 and up.
 *
 *  The programs are GLSL: on the render systems GL3Plus ("glsl") and Vulkan ("glslvk") the effect body is the same. For
 *  Vulkan the generated source declares the uniforms in a parameter block and each sampler as a texture and a sampler
 *  object that the effect sees as one sampler; the root layout is Standard for up to 3 samplers and High for up to 7.
 *  On Direct3D 11 ("hlsl") and Metal ("metal") there are no effects: Initialise() says so.
 *
 *  Everything is used on the render thread, with the render system current. The material has to outlive this object, or
 *  be released after Release().
 */
class GUIDRIVEROGRENEXT_PUBLIC_CPP COgreNextGuiEffects
{
    public:

    COgreNextGuiEffects( void );

    ~COgreNextGuiEffects();

    /**
     *  Makes the effects for the material: true when its render system has a shading language effects exist in. False,
     *  with the reason in GetNote() and the log, when it has none or lacks persistent buffer mapping
     */
    bool Initialise( COgreNextGuiMaterial& material );

    bool IsAvailable( void ) const;

    /** For the log: how effects are drawn, or why they are not */
    CORE::CString GetNote( void ) const;

    /** Lets go of the programs, textures and geometry; call it while the render system is still there */
    void Release( void );

    /** Whether effects are written in the shading language ("glsl", "glslvk"), false for "hlsl", "metal" and the empty language */
    static bool IsShadingLanguageSupported( const CORE::CString& language );

    /** The reason for the log that effects are not drawn in a shading language, empty for a language that has them */
    static CORE::CString GetUnsupportedNote( const CORE::CString& language );

    /** The fragment program source of the effect in the shading language: "glsl" or "glslvk" */
    static CORE::CString MakeFragmentSource( const GUI::CGuiEffect& effect, const CORE::CString& language );

    /**
     *  Makes the program of the effect and the textures of the parameters. Call it before the render pass that draws the
     *  effect: on Vulkan uploading a texture ends the pass that is open, so a draw leaves an effect out whose texture was
     *  not prepared. A caller that has the pass open restarts it afterwards (COgreNextGuiMaterial::RestartRenderPass()), also
     *  when this returns false. False when the effect or one of its textures cannot be made
     */
    bool Prepare( GUI::CGUIContext& context, const CORE::CString& effectName, const GUI::CEffectParameters& parameters );

    /**
     *  Draws the effect over 'indexCount' indices of the vertex array object, from index 'indexStart', with vertex 'vertexStart'
     *  as the first vertex (vertices in pixels of the GUI, uv 0..1 over the rectangle, the opacity in the alpha of the vertex
     *  colour), in the drawing the material is in. Nothing is drawn when the effect or one of its textures is not there.
     *  'width', 'height' and 'scale' are the standard inputs of the effect (gucef_Size, gucef_Scale)
     */
    bool Draw( GUI::CGUIContext& context                    ,
               const CORE::CString& effectName              ,
               const GUI::CEffectParameters& parameters     ,
               float width                                  ,
               float height                                 ,
               float scale                                  ,
               Ogre::VertexArrayObject* vao                 ,
               UInt32 indexStart                            ,
               UInt32 indexCount                            ,
               UInt32 vertexStart                           );

    /** The same for a rectangle of the GUI (pixels, as the vertices of the material) filled with the effect at the opacity, with a quad of its own */
    bool DrawRectangle( GUI::CGUIContext& context                   ,
                        const CORE::CString& effectName             ,
                        const GUI::CEffectParameters& parameters    ,
                        float left                                  ,
                        float top                                   ,
                        float right                                 ,
                        float bottom                                ,
                        float width                                 ,
                        float height                                ,
                        float scale                                 ,
                        float opacity                               );

    /** Lets go of the textures and programs of what the context no longer has; call it once a frame */
    void CollectUnused( GUI::CGUIContext& context );

    /** For tests: the number of programs and textures made, and of quads the geometry of DrawRectangle() has room for in a frame */
    UInt32 GetProgramCount( void ) const;
    UInt32 GetTextureCount( void ) const;
    UInt32 GetQuadCapacity( void ) const;

    private:

    COgreNextGuiEffects( const COgreNextGuiEffects& src );              /**< not implemented */
    COgreNextGuiEffects& operator=( const COgreNextGuiEffects& src );   /**< not implemented */

    /** The program of an effect, made from its description */
    class CProgram
    {
        public:

        CProgram( void );

        Ogre::HighLevelGpuProgramPtr program;
        Ogre::GpuProgramParametersSharedPtr parameters;
        UInt32 revision;
        bool failed;
    };

    /** A texture of the context, made for OgreNext */
    class CTexture
    {
        public:

        CTexture( void );

        Ogre::TextureGpu* texture;
        const Ogre::HlmsSamplerblock* samplerblock;
        UInt32 revision;
        bool cube;
    };

    typedef GUCEF::map< CORE::CString, CProgram > TProgramMap;
    typedef GUCEF::map< CORE::CString, CTexture > TTextureMap;

    CProgram* UseProgram( GUI::CGUIContext& context, const CORE::CString& effectName );
    /** The texture as it is now. One that has to be uploaded is made when 'mayEndPass' is set or no pass is open that the upload ends, otherwise there is none */
    const CTexture* UseTexture( GUI::CGUIContext& context, const CORE::CString& alias, bool mayEndPass );
    void ReleaseProgram( CProgram& program );
    void ReleaseTexture( CTexture& texture );
    bool UploadLevel( Ogre::TextureGpu* texture, UInt8 mipLevel, UInt32 slice, const UInt8* rgba, UInt32 width, UInt32 height );
    bool MakeQuadGeometry( UInt32 quadCapacity );
    void DestroyQuadGeometry( bool keepIndexBuffer );
    unsigned char* NextQuadVertices( UInt32& firstVertex );

    private:

    COgreNextGuiMaterial* m_material;
    bool m_available;
    CORE::CString m_language;
    CORE::CString m_note;
    UInt32 m_id;
    UInt32 m_counter;
    TProgramMap m_programs;
    TTextureMap m_textures;

    Ogre::VertexBufferPacked* m_quadVertexBuffer;
    Ogre::IndexBufferPacked* m_quadIndexBuffer;
    Ogre::VertexArrayObject* m_quadVao;
    unsigned char* m_quadVertices;          /**< the vertices of the current frame: the mapping of the buffer */
    UInt32 m_quadCapacity;
    UInt32 m_quadsInFrame;
    UInt32 m_quadFrame;                     /**< the frame of the VAO manager that m_quadVertices belongs to */
    bool m_quadFrameValid;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIEFFECTS_H ? */
