/*
 *  pluginglueOGRE: the screen space subsurface scattering compositor of a viewport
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreCompositorInstance.h"
#include "OgreViewport.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#include "gucefMATERIAL_CSubsurfaceProfile.h"
#define GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#endif /* GUCEF_MATERIAL_CSUBSURFACEPROFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The screen space subsurface scattering of a viewport (Jimenez et al. 2015, "Separable Subsurface Scattering"), as a
 *  compositor in the chain of the viewport, in front of the other compositors of CSceneLook. The chain of the compositor:
 *
 *  1. the scene is drawn into a 16 bit float target as it is: a pass with the shading model subsurfaceProfile and the
 *     script option split on draws the sum of its diffuse and specular light there;
 *  2. in a target of two 32 bit float colour outputs on the depth buffer of that scene (the depth buffer pool of the
 *     targets is the same) the scene is drawn again in the material scheme of the subsurface pass: the passes with the
 *     option split on write their diffuse light to the first output (alpha: the view depth in metres) and their specular
 *     light and emissive colour to the second (alpha: 1 + the slot of their subsurface profile), every other pass fails
 *     every depth test (CSubsurfaceSchemeSubRenderState). What lies in front of a surface of the scene hides it here
 *     too, so a covered pixel is the nearest surface of the scene; the target is cleared to alpha 0, no surface;
 *  3. the diffuse output is blurred along the horizontal axis and the result along the vertical axis with the kernel of the
 *     profile of the pixel (CSubsurfaceProfile::BuildSeparableKernel(): offsets in metres, converted to texels by the depth
 *     of the pixel and the projection of the camera of the viewport), the specular output stays as it is;
 *  4. the scene colour where no such surface is, else the blurred diffuse light plus the specular light.
 *
 *  The exposure multiplies the diffuse light and the specular light of a pass; the fog applies to the diffuse light as to a
 *  colour and to the specular light as a transmittance only (the fog is affine in the colour). The sum of the two outputs
 *  therefore equals the colour of the pass in the first step, and a profile that scatters over no distance gives the image
 *  of the first step. Passes that blend are refused by name when the programs are made (CPbrLightingSubRenderState).
 *
 *  The profiles are registered per process, up to ProfileCount of them: CPbrLightingSubRenderState takes a slot with
 *  AcquireProfileSlot() while it makes the programs of a split pass, and the kernels of all slots are set into the blur
 *  passes of every instance. The slots are kept until ReleaseProfileSlots(). A profile with a mean free path of 0 in all
 *  colour channels has the kernel of weight 1 at offset 0.
 *
 *  The scheme of the subsurface pass is made by the owner (CSceneLook): the material scheme 'schemeName' of the shader
 *  generator with the sub render states of the look and CSubsurfaceSchemeSubRenderState.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSubsurfaceCompositor : public Ogre::CompositorInstance::Listener
{
    public:

    static const UInt32 ProfileCount = 8;               /**< the number of subsurface profiles that can be in use */
    static const UInt32 KernelTaps = 7;                 /**< the taps of the non negative side of a kernel, with the centre */
    static const UInt32 KernelSamples = 2 * KernelTaps - 1;
    static const Float32 KernelRange;                   /**< the share of the energy of the widest colour channel within the largest offset of a kernel: 0.99 */

    static const UInt32 PassBlurHorizontal = 1;         /**< the identifiers of the passes of the compositor */
    static const UInt32 PassBlurVertical = 2;
    static const UInt32 PassComposite = 3;

    /** Whether the render system holds what the compositor needs: float textures and two colour outputs of one target */
    static bool IsSupported( void );

    /**
     *  The slot of a subsurface profile that is in use by the passes of the programs: a profile that was given before under the
     *  same resource name keeps its slot (its kernel is made again when the values changed). False with 'problem' for a profile
     *  that has no kernel or when all slots are taken.
     */
    static bool AcquireProfileSlot( const CORE::CString& resourceName, const MATERIAL::CSubsurfaceProfile& profile, UInt32& slot, CORE::CString& problem );

    /** The kernel of a slot: KernelSamples x ( weights of the three colour channels, offset in metres ); false for a slot that is not in use */
    static bool GetKernel( UInt32 slot, Float32 kernel[ 4 * KernelSamples ] );

    /** The number of slots in use */
    static UInt32 GetProfileSlotCount( void );

    /** Frees every slot and forgets the split materials and the refused materials; the programs that hold a slot have to be made again */
    static void ReleaseProfileSlots( void );

    /**
     *  The lighting state of a material with the option split calls this when it makes the programs of the material, in any material
     *  scheme: from then on the compositors of the process run. Without such a material the passes of the compositor would draw the scene a
     *  second time for nothing.
     */
    static void NoteSplitMaterial( void );

    /** Whether a material that wants the subsurface pass was made since the start or since ReleaseProfileSlots() */
    static bool HasSplitMaterials( void );

    /** A material with the option split that the subsurface pass does not draw, and why */
    struct SRefusedMaterial
    {
        CORE::CString material;
        CORE::CString reason;
    };
    typedef GUCEF::vector< SRefusedMaterial > TRefusedMaterialVector;

    /**
     *  Notes that the subsurface pass does not draw (all of) the material 'material', with the reason; a second note of the same
     *  material replaces the first. The lighting states call this where they refuse a material by name.
     */
    static void NoteRefusedMaterial( const CORE::CString& material, const CORE::CString& reason );

    /** Takes a material off the list: the programs of the material were made again and nothing is refused of it */
    static void ClearRefusedMaterial( const CORE::CString& material );

    /** The materials that the subsurface pass refuses since the start or since ReleaseProfileSlots(), in the order they were noted */
    static void GetRefusedMaterials( TRefusedMaterialVector& materials );

    CSubsurfaceCompositor( void );

    virtual ~CSubsurfaceCompositor();

    /**
     *  Adds the compositor to the chain of 'viewport' as its first compositor (before any compositor that is added later). The
     *  material scheme 'schemeName' is the one of the subsurface pass. False with 'problem' when the render system cannot
     *  make the targets; nothing is left behind then.
     */
    bool Create( Ogre::Viewport* viewport, const CORE::CString& resourceGroup, const CORE::CString& schemeName, CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    /**
     *  Switches the compositor in the chain: off, the scene is drawn as the sum, with no second draw. The compositor of an instance
     *  that is switched on runs while HasSplitMaterials() is true; Update() keeps it so.
     */
    void SetEnabled( bool enabled );

    /** Whether the compositor is switched on (see SetEnabled()), not whether it is running */
    bool IsEnabled( void ) const;

    /** Runs the compositor of the chain when it is switched on and a material wants it: called once a frame by the owner */
    void Update( void );

    /** Whether the compositor is in the chain and runs, which is when its passes draw */
    bool IsRunning( void ) const;

    const CORE::CString& GetSchemeName( void ) const;

    /** The target the scene is drawn into (the first step); NULL without the compositor */
    Ogre::RenderTarget* GetSceneTarget( void ) const;

    /** The target of the two colour outputs (the second step); NULL without the compositor */
    Ogre::RenderTarget* GetBufferTarget( void ) const;

    /** The compositor instance in the chain, NULL when it is not created */
    Ogre::CompositorInstance* GetInstance( void ) const;

    virtual void notifyMaterialSetup( Ogre::uint32 passId, Ogre::MaterialPtr& material ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void notifyMaterialRender( Ogre::uint32 passId, Ogre::MaterialPtr& material ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSubsurfaceCompositor( const CSubsurfaceCompositor& src );              /**< not implemented */
    CSubsurfaceCompositor& operator=( const CSubsurfaceCompositor& src );   /**< not implemented */

    Ogre::Viewport* m_viewport;
    CORE::CString m_compositorName;
    CORE::CString m_resourceGroup;
    CORE::CString m_schemeName;
    Ogre::CompositorInstance* m_instance;
    bool m_isEnabled;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H ? */
