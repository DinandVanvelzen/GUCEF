/*
 *  guidriverOgre: gucefGUI window backend that gives Ogre render windows on the platform windows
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

#ifndef GUIDRIVEROGRE_COGREGUIEFFECTS_H
#define GUIDRIVEROGRE_COGREGUIEFFECTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreGpuProgram.h>
#include <OgreGpuProgramParams.h>
#include <OgreHardwareVertexBuffer.h>
#include <OgreRenderOperation.h>
#include <OgreTexture.h>
#include <OgreTextureUnitState.h>

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUIDRIVEROGRE_COGREGUIMATERIAL_H
#include "guidriverOgre_COgreGuiMaterial.h"
#define GUIDRIVEROGRE_COGREGUIMATERIAL_H
#endif /* GUIDRIVEROGRE_COGREGUIMATERIAL_H ? */

#ifndef GUIDRIVEROGRE_MACROS_H
#include "guidriverOgre_macros.h"
#define GUIDRIVEROGRE_MACROS_H
#endif /* GUIDRIVEROGRE_MACROS_H ? */

namespace Ogre { class RenderSystem; class VertexData; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Draws GUI effects (GUI::CGuiEffect) on Ogre for the GUI drivers on Ogre, with the GUI material of guidriverOgre
 *  (COgreGuiMaterial). An effect is a fragment program, made once per effect and revision from the GLSL of the effect
 *  (GLSL 3.30 on the "glsl" shading language of Ogre, GLSL ES 3.00 on "glsles") with the vertex program and the render state
 *  of the material: the geometry that is drawn carries the uv of the effect as its first texture coordinate and the
 *  opacity as the alpha of its vertex colour. The textures of the context (GUI::CGUIContext::RegisterTexture()) are
 *  Ogre textures (2D or cube, with the mip levels they bring or made by Ogre), made once per revision and drawn from
 *  texture units 1 and up.
 *
 *  Effects need GLSL: on a render system with only HLSL or glslang (Direct3D 11, Vulkan) there are none, and Initialise()
 *  says so. Everything is used on the render thread, with the render system current.
 */
class GUIDRIVEROGRE_PUBLIC_CPP COgreGuiEffects
{
    public:

    COgreGuiEffects( void );

    ~COgreGuiEffects();

    /** Looks at the render system of the Root: true when it has GLSL or GLSL ES, so effects can be drawn */
    bool Initialise( void );

    bool IsAvailable( void ) const;

    /** For the log: how effects are drawn, or why they are not */
    CORE::CString GetNote( void ) const;

    /** Lets go of the programs and textures; call it while the Root is still there */
    void Release( void );

    /**
     *  Draws the effect over the geometry of 'operation' (vertices in pixels of the GUI, uv 0..1 over the rectangle, the opacity in
     *  the alpha of the vertex colour) with the state the material was set to by BeginDrawing(). Nothing is drawn when the effect or
     *  one of its textures is not there. 'width', 'height' and 'scale' are the standard inputs of the effect (gucef_Size, gucef_Scale)
     */
    bool Draw( COgreGuiMaterial& material                   ,
               Ogre::RenderSystem& renderSystem             ,
               GUI::CGUIContext& context                    ,
               const CORE::CString& effectName              ,
               const GUI::CEffectParameters& parameters     ,
               float width                                  ,
               float height                                 ,
               float scale                                  ,
               const Ogre::RenderOperation& operation       );

    /**
     *  The same for a rectangle of the GUI ( pixels, as the vertices of the material ) filled with the effect at the opacity,
     *  with a quad of its own
     */
    bool DrawRectangle( COgreGuiMaterial& material                  ,
                        Ogre::RenderSystem& renderSystem            ,
                        GUI::CGUIContext& context                   ,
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

    /** For tests: the number of programs and textures made */
    UInt32 GetProgramCount( void ) const;
    UInt32 GetTextureCount( void ) const;

    private:

    COgreGuiEffects( const COgreGuiEffects& src );
    COgreGuiEffects& operator=( const COgreGuiEffects& src );

    /** The program of an effect, made from its description */
    class CProgram
    {
        public:

        CProgram( void );

        /** The fragment program of the effect */
        void SetProgram( const Ogre::GpuProgramPtr& program );

        const Ogre::GpuProgramPtr& GetProgram( void ) const;

        Ogre::GpuProgramPtr& GetProgram( void );

        /** Its parameters */
        void SetParameters( const Ogre::GpuProgramParametersPtr& parameters );

        const Ogre::GpuProgramParametersPtr& GetParameters( void ) const;

        Ogre::GpuProgramParametersPtr& GetParameters( void );

        /** Of the effect it was made from */
        void SetRevision( UInt32 revision );

        UInt32 GetRevision( void ) const;

        /** The program cannot be made */
        void SetFailed( bool failed );

        bool HasFailed( void ) const;

        private:

        Ogre::GpuProgramPtr m_program;
        Ogre::GpuProgramParametersPtr m_parameters;
        UInt32 m_revision;
        bool m_failed;
    };

    /** A texture of the context, made for Ogre */
    class CTexture
    {
        public:

        CTexture( void );

        /** The texture */
        void SetTexture( const Ogre::TexturePtr& texture );

        const Ogre::TexturePtr& GetTexture( void ) const;

        Ogre::TexturePtr& GetTexture( void );

        /** How it is sampled */
        void SetSampler( const Ogre::SamplerPtr& sampler );

        const Ogre::SamplerPtr& GetSampler( void ) const;

        Ogre::SamplerPtr& GetSampler( void );

        /** Of the texture of the context it was made from */
        void SetRevision( UInt32 revision );

        UInt32 GetRevision( void ) const;

        /** A cube map, else 2D */
        void SetCube( bool cube );

        bool IsCube( void ) const;

        private:

        Ogre::TexturePtr m_texture;
        Ogre::SamplerPtr m_sampler;
        UInt32 m_revision;
        bool m_cube;
    };

    typedef GUCEF::map< CORE::CString, CProgram > TProgramMap;
    typedef GUCEF::map< CORE::CString, CTexture > TTextureMap;

    CProgram* UseProgram( GUI::CGUIContext& context, const CORE::CString& effectName );
    const CTexture* UseTexture( GUI::CGUIContext& context, const CORE::CString& alias );
    void ReleaseProgram( CProgram& program );
    void ReleaseTexture( CTexture& texture );

    private:

    bool m_available;
    CORE::CString m_language;
    CORE::CString m_note;
    UInt32 m_id;
    UInt32 m_counter;
    TProgramMap m_programs;
    TTextureMap m_textures;
    Ogre::VertexData* m_quadData;
    Ogre::HardwareVertexBufferSharedPtr m_quadBuffer;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVEROGRE_COGREGUIEFFECTS_H ? */
