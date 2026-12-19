/*
 *  pluginglueOGRE: The sub render state that skins a mesh with up to 16 influences per vertex on the GPU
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMaterial.h"
#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H
#include "pluginglueOGRE_CSkinningLayout.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H ? */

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
 *  Skins the position of the vertex (and its normal and tangent) with the weighted sum of up to CSkinningLayout::MaxInfluences
 *  bone matrices of the palette texture (CSkinningPaletteTexture), in the space of the mesh, before the transform of the
 *  render state: the transform stage of Ogre, of GUCEF_Transform and the lighting of the pass see the skinned vertex.
 *  The vertex layout is that of CSkinningLayout (the global bone handles and weights in the blend elements and in the
 *  texture coordinate sets of the parameter "sets"); the weights of a vertex add up to one (the state does not
 *  normalise). A slot with weight 0 is not read. The normal is moved by the 3x3 part of the weighted matrix (the rule of
 *  Ogre's own skinning, exact for bones without non-uniform scale) and normalised; the tangent is moved the same way, its w
 *  stays.
 *
 *  The palette block of an entity comes per renderable: COgreSkinningPaletteUpdater sets it with SetPaletteBase() on the
 *  SubEntities; a renderable without a base is drawn in the bind pose. The program is marked as skeletal animation
 *  included, so Ogre does not skin the entity in software, and the world matrix stays that of the node of the entity (Ogre's
 *  bones in object space, MeshManager::getBonesUseObjectSpace()). Ogre's SRS_HARDWARE_SKINNING in the same pass excludes
 *  this state: the pass is made without it (error log naming the reason).
 *
 *  Instanced drawing: when the GUCEF_Transform of the pass is instanced (texture coordinate N), the palette base is read per
 *  instance from the x of texture coordinate N + 3, the first instance attribute (CInstancedCellRenderable keeps it for a mesh
 *  with this vertex layout, SetPaletteBases(); -1: bind pose). The skinned vertex is then placed by the instance matrix, as
 *  the instance transform runs after the skinning.
 *
 *  Shadow casters: the default caster of Ogre does not skin. The caster of a skinned material is a material of its own
 *  (the name of the material plus GetShadowCasterSuffix()) with the same skinning on the position only, made by
 *  EnsureShadowCaster() outside of the validation of the shader generator (COgreSkinningPaletteUpdater::Bind() calls it);
 *  the state only looks it up by name when it makes a pass and sets it on the technique that the shader generator made.
 *
 *  Parameters (setParameter, script "gucef_skinning <name> <value> ..."): "influences" (1 to 16, the influences of the
 *  vertices: decides the groups the shader reads), "sets" (the texture coordinate sets of the groups after the first, in
 *  the quoted form of CSkinningLayout::ToString(), "3 4 5 7"; none for up to 4 influences), "normals" (true: skin the
 *  normal, default true), "tangents" (true: skin the tangent, default false), "palette" (the name of the palette texture,
 *  default "GucefSkinningPalette"; it must exist when the pass is made).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CGucefSkinningSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GUCEF_Skinning" */
    static const Ogre::String& GetTypeName( void );

    /** The user object binding of a renderable that holds the slot of the first matrix of its palette block */
    static const Ogre::String& GetPaletteBaseKey( void );

    /** Sets the first slot of the palette block of what the renderable draws (CSkinningPaletteTexture::Allocate()) */
    static void SetPaletteBase( Ogre::Renderable& renderable, UInt32 base );

    /** Takes the binding off: the renderable is drawn in the bind pose */
    static void ClearPaletteBase( Ogre::Renderable& renderable );

    /** The first slot of the palette block of a renderable; false when it has none */
    static bool GetPaletteBase( const Ogre::Renderable& renderable, UInt32& base );

    /** The suffix of the name of the shadow caster material of a skinned material: "/skincaster" */
    static const Ogre::String& GetShadowCasterSuffix( void );

    /**
     *  Makes the shadow caster material of a material that has GUCEF_Skinning in the render state of its first pass of the shader
     *  generator scheme, if it is not there yet: a pass by SetUpShadowCasterPass() with the skinning of the pass on the
     *  position (normals and tangents are not needed for a shadow). The generated technique of the material is invalidated, so it takes the caster. Call it outside the validation of the shader generator. Returns the
     *  caster, null (and 'problem') when the material has no skinning state or the shader generator is not running.
     */
    static Ogre::MaterialPtr EnsureShadowCaster( Ogre::Material& material, CORE::CString& problem );

    /**
     *  Gives the pass of a shadow caster what it needs of the pass that is drawn: the culling, and for an alpha rejection its
     *  value and the first texture, of which only the opacity counts. The colour is the ambient light alone, which the scene manager
     *  sets to the colour of the shadow while it draws a shadow texture: a pass without lighting would cast a white shadow.
     */
    static void SetUpShadowCasterPass( const Ogre::Pass& source, Ogre::Pass& caster );

    CGucefSkinningSubRenderState( void );

    virtual ~CGucefSkinningSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool setParameter( const Ogre::String& name, const Ogre::String& value ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void updateGpuProgramsParams( Ogre::Renderable* rend, const Ogre::Pass* pass, const Ogre::AutoParamDataSource* source, const Ogre::LightList* lightList ) GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetInfluences( void ) const;
    const CSkinningLayout::TSetVector& GetSets( void ) const;
    bool GetSkinNormals( void ) const;
    bool GetSkinTangents( void ) const;
    const CORE::CString& GetPaletteName( void ) const;

    /** Whether the values describe a layout the shader can read; 'problem' says what is wrong */
    bool IsValid( CORE::CString& problem ) const;

    private:

    UInt32 m_influences;
    CSkinningLayout::TSetVector m_sets;
    bool m_skinNormals;
    bool m_skinTangents;
    CORE::CString m_paletteName;
    Int32 m_paletteUnit;
    UInt32 m_instanceBaseTexCoord;
    Ogre::RTShader::UniformParameterPtr m_baseUniform;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H ? */
