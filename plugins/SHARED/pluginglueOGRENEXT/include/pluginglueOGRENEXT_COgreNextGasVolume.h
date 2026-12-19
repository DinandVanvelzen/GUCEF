/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGASVOLUME_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGASVOLUME_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMovableObject.h"
#include "OgreRenderable.h"
#include "OgreMaterial.h"

#ifndef GUCEF_SFX_CGASDEFINITION_H
#include "gucefSFX_CGasDefinition.h"
#define GUCEF_SFX_CGASDEFINITION_H
#endif /* GUCEF_SFX_CGASDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGASGRID_H
#include "pluginglueOGRE_CGasGrid.h"
#define GUCEF_PLUGINGLUE_OGRE_CGASGRID_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGASGRID_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The volume of a gas layer in OgreNext, with the functions of CGasVolumeRenderable of Ogre 1.x: a movable object of the
 *  type "GucefGasVolume" that is also its own renderable, with a vertex array object. The geometry is the box of the gas
 *  (SFX::CGasDefinition::extents about SFX::CGasDefinition::pivot) in the frame of its scene node; its front faces are
 *  culled and the program ray marches from the camera through the box (data/shaders/GucefGasRaymarch_fs.glsl holds the
 *  model). The density and temperature of CGasGrid are uploaded as 3D textures of one 16 bit float channel each, which every
 *  render system filters, the light transmittance grids of CGasGridSolver::BakeLighting as 3D textures of one byte, the
 *  temperature ramp of the definition as a 256 x 1 texture.
 *
 *  The volume is drawn with a low level material that is made for it, in the render queue group RenderQueueGroup: after the
 *  opaque geometry and the sky and before the particles, with depth test against its far faces and no depth write. Scene
 *  geometry inside the volume is not blended with it (the depth of the scene is not read by the march).
 *
 *  Use on the thread that renders. Destroy it before the scene manager is gone.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextGasVolume : public Ogre::MovableObject, public Ogre::Renderable
{
    public:

    static const UInt8 RenderQueueGroup;    /**< 216 */

    static const Ogre::String& GetMovableTypeName( void );

    COgreNextGasVolume( Ogre::SceneManager& sceneManager, const CORE::CString& name );

    virtual ~COgreNextGasVolume() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Makes the box, the textures for a grid of nx * ny * nz cells and the material with the constants of 'definition'.
     *  False with 'problem' when the data of pluginglueOGRENEXT is not there, the render system has none of the shading
     *  languages of the programs or a buffer cannot be made.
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

    /** Ogre::Renderable. The first two are for v1 objects: the vertex array object and the scene node are used */
    virtual void getRenderOperation( Ogre::v1::RenderOperation& op, bool casterPass ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void getWorldTransforms( Ogre::Matrix4* xform ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const Ogre::LightList& getLights( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** The texture units of the pass, in the order of the samplers of the program */
    enum EGasUnit
    {
        UNIT_DENSITY = 0,
        UNIT_TEMPERATURE,
        UNIT_RAMP,
        UNIT_LIGHT0,
        UNIT_LIGHT1,
        UNIT_COUNT
    };

    COgreNextGasVolume( const COgreNextGasVolume& src );
    COgreNextGasVolume& operator=( const COgreNextGasVolume& src );

    void MakeBox( const SFX::CGasDefinition& definition );
    bool MakeMaterial( const CORE::CString& resourceGroup, CORE::CString& problem );
    void MakeTexture( EGasUnit unit, UInt32 w, UInt32 h, UInt32 d, Ogre::PixelFormatGpu format );

    /** Copies rows of 'cellSize' byte cells to the texture of a unit */
    bool UploadBytes( EGasUnit unit, const UInt8* cells, UInt32 cellSize );

    /** Copies 32 bit floats to the texture of a unit as 16 bit floats */
    bool UploadFloats( EGasUnit unit, const GUCEF::vector< Float32 >& cells );

    bool ClearLight( UInt32 light );
    void DestroyTexture( EGasUnit unit );
    void ApplyConstants( void );

    private:

    CORE::CString m_prefix;
    Ogre::MaterialPtr m_material;
    Ogre::TextureGpu* m_textures[ UNIT_COUNT ];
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

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGASVOLUME_H ? */
