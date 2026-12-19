/*
 *  pluginglueOGRE: The sub render state that draws an impostor from its atlas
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"

#ifndef GUCEF_SFX_CIMPOSTORDEFINITION_H
#include "gucefSFX_CImpostorDefinition.h"
#define GUCEF_SFX_CIMPOSTORDEFINITION_H
#endif /* GUCEF_SFX_CIMPOSTORDEFINITION_H ? */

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
 *  Draws the impostor LOD of a mesh: a quad mesh whose texture coordinates 0 (u to the right, v = 0 at the top) become a
 *  square facing the camera through the centre of the impostor, large enough to cover its sphere in a perspective view
 *  (SFX::CImpostorMath::BillboardHalfSize); each pixel blends the three atlas frames nearest to the view direction of the centre
 *  at the points where its ray meets their planes (SFX::CImpostorMath, data/GucefImpostor.glsl). Works in the space of the mesh,
 *  so it is exact for every affine object to world matrix, also the per instance matrices of GUCEF_Transform "instanced"
 *  (the state reads the instance texture coordinate from the GUCEF_Transform state of the same render state). Perspective
 *  cameras only (the ray of a pixel starts at the camera position).
 *
 *  The colour of the pass after the texturing stage is multiplied by the blended colour and coverage (unlit: the impostor
 *  colour; Ogre's per pixel or Cook Torrance lighting: the base colour); a cutoff > 0 discards pixels with less coverage.
 *  With Ogre's per pixel or Cook Torrance lighting the blended normal of the normal atlas, taken to the view by the object
 *  to world matrix, is the normal of the lighting; a lit pass without a normal atlas, a pass with Ogre's per vertex
 *  lighting or with GucefPbrLighting is made without the state (error log naming the reason).
 *
 *  Parameters (setParameter, script "gucef_impostor <name> <value> ..."): "definition" (a "<name>.gupimpostor.<codec>"
 *  resource, SFX::CImpostorDefinition, read through the Ogre resource groups; sets all others), "frames" (frames per side),
 *  "mapping" (hemiOctahedral | octahedral), "centre" ("x y z"), "radius", "albedo" (texture of the albedo/coverage atlas),
 *  "normal" (texture of the normal/depth atlas), "cutoff" (0..1). REFUSED BY NAME: "depth_offset" (the pixel depth of the
 *  depth channel is not written: IsUnavailableParameter).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CImpostorSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GUCEF_Impostor" */
    static const Ogre::String& GetTypeName( void );

    /** Whether a parameter name is known but not available (refused by name) */
    static bool IsUnavailableParameter( const Ogre::String& name );

    CImpostorSubRenderState( void );

    virtual ~CImpostorSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool setParameter( const Ogre::String& name, const Ogre::String& value ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    /** The values of the impostor; the definition resource it was read from (empty when set by values) */
    const SFX::CImpostorDefinition& GetDefinition( void ) const;
    const CORE::CString& GetDefinitionResource( void ) const;

    /** Whether the last pass made with the state is lit (uses the normal atlas) and instanced; false before */
    bool IsLit( void ) const;
    bool IsInstanced( void ) const;

    private:

    SFX::CImpostorDefinition m_definition;
    CORE::CString m_definitionResource;
    bool m_isLit;
    UInt32 m_instanceTexCoord;
    Int32 m_firstUnit;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATE_H ? */
