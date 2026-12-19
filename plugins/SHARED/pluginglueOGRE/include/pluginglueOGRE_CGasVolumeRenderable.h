/*
 *  pluginglueOGRE: draws the gas of a gas layer as a ray marched volume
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CGASVOLUMERENDERABLE_H
#define GUCEF_PLUGINGLUE_OGRE_CGASVOLUMERENDERABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#include "OgreMovableObject.h"
#include "OgreRenderable.h"
#include "OgreMaterial.h"
#include "OgreAxisAlignedBox.h"
#include "OgreTexture.h"
#include "OgreRenderOperation.h"

#ifndef GUCEF_SFX_CGASDEFINITION_H
#include "gucefSFX_CGasDefinition.h"
#define GUCEF_SFX_CGASDEFINITION_H
#endif /* GUCEF_SFX_CGASDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGASGRID_H
#include "pluginglueOGRE_CGasGrid.h"
#define GUCEF_PLUGINGLUE_OGRE_CGASGRID_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGASGRID_H ? */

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
 *  The volume of a gas layer: a movable object of the type "GucefGasVolume" that is also its own renderable. The
 *  geometry is the box of the gas (SFX::CGasDefinition::extents about SFX::CGasDefinition::pivot) in the frame of its scene node;
 *  its front faces are culled and the program ray marches from the camera through the box (data/GucefGas.program, see
 *  data/GucefGasRaymarch_ps.glsl for the model). The density and temperature of CGasGrid are uploaded as 3D textures of
 *  one 32 bit float channel each, the light transmittance grids of CGasGridSolver::BakeLighting as 3D textures of one
 *  byte, the temperature ramp of the definition as a 256 x 1 texture.
 *
 *  The volume is drawn after the opaque geometry, with depth test against its far faces and no depth write: scene
 *  geometry inside the volume is not blended with it (the depth of the scene is not read by the march).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CGasVolumeRenderable : public Ogre::MovableObject, public Ogre::Renderable
{
    public:

    static const Ogre::String& GetMovableTypeName( void );

    explicit CGasVolumeRenderable( const CORE::CString& name );

    virtual ~CGasVolumeRenderable() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Makes the box, the textures for a grid of nx * ny * nz cells and the clone of the material "GucefGas/Volume" with
     *  the constants of 'definition'. False with 'problem' when the data of pluginglueOGRE is not mounted, the program
     *  is not supported or a buffer cannot be made.
     */
    bool Create( const CORE::CString& resourceGroup, const SFX::CGasDefinition& definition, UInt32 nx, UInt32 ny, UInt32 nz, CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    /** Uploads the density and temperature of a grid of the size of Create() */
    bool UploadGrid( const CGasGrid& grid, CORE::CString& problem );

    /**
     *  Uploads the transmittance grid of a light (0 or 1) as made by CGasGridSolver::BakeLighting; a size of 0 clears the
     *  light (transmittance 1 everywhere)
     */
    bool UploadLighting( UInt32 light, const GUCEF::vector< UInt8 >& transmittance, UInt32 w, UInt32 h, UInt32 d, CORE::CString& problem );

    /** The colour of a light times its intensity (what the lit smoke scatters), linear */
    void SetLightColour( UInt32 light, Float32 r, Float32 g, Float32 b );

    /** A factor of the whole volume, 0 (nothing) to 1 */
    void SetOpacity( Float32 opacity );

    Float32 GetOpacity( void ) const;

    /** Takes the drawing constants of 'definition' (gains, ranges, tint, ramp) again, for a changed definition */
    bool ApplyDefinition( const SFX::CGasDefinition& definition, CORE::CString& problem );

    /** Ogre::MovableObject */
    virtual const Ogre::String& getMovableType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const Ogre::AxisAlignedBox& getBoundingBox( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual Ogre::Real getBoundingRadius( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void _updateRenderQueue( Ogre::RenderQueue* queue ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables = false ) GUCEF_VIRTUAL_OVERRIDE;

    /** Ogre::Renderable */
    virtual const Ogre::MaterialPtr& getMaterial( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void getRenderOperation( Ogre::RenderOperation& op ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void getWorldTransforms( Ogre::Matrix4* xform ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual Ogre::Real getSquaredViewDepth( const Ogre::Camera* cam ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const Ogre::LightList& getLights( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGasVolumeRenderable( const CGasVolumeRenderable& src );
    CGasVolumeRenderable& operator=( const CGasVolumeRenderable& src );

    bool MakeBox( const SFX::CGasDefinition& definition, CORE::CString& problem );
    bool MakeRamp( const SFX::CGasDefinition& definition, CORE::CString& problem );
    Ogre::TexturePtr MakeFieldTexture( const CORE::CString& name, UInt32 w, UInt32 h, UInt32 d, Ogre::PixelFormat format );
    void SetUnitTexture( UInt32 unitIndex, const Ogre::TexturePtr& texture );
    void ApplyConstants( void );

    CORE::CString m_resourceGroup;
    CORE::CString m_prefix;
    Ogre::MaterialPtr m_material;
    Ogre::TexturePtr m_density;
    Ogre::TexturePtr m_temperature;
    Ogre::TexturePtr m_ramp;
    Ogre::TexturePtr m_light[ 2 ];
    Ogre::TexturePtr m_white;
    Ogre::VertexData* m_vertexData;
    Ogre::IndexData* m_indexData;
    Ogre::AxisAlignedBox m_bounds;
    Ogre::Real m_radius;
    Ogre::LightList m_noLights;
    UInt32 m_cells[ 3 ];
    Float32 m_opacity;
    Float32 m_boxMin[ 3 ];
    Float32 m_boxSize[ 3 ];
    Float32 m_params[ 4 ];
    Float32 m_ranges[ 4 ];
    Float32 m_tint[ 4 ];
    Float32 m_lightColour[ 2 ][ 3 ];
    Float32 m_temperatureColourGain;
    bool m_created;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CGASVOLUMERENDERABLE_H ? */
