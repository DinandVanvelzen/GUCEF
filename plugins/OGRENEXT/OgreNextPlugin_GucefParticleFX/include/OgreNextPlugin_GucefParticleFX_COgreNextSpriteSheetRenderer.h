/*
 *  OgreNextPlugin_GucefParticleFX: OgreNext plugin with the particle affectors and renderers of GUCEF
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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERER_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreBillboardParticleRenderer.h"

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H
#include "OgreNextPlugin_GucefParticleFX_macros.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETANIMATION_H
#include "OgrePlugin_GucefParticleFX_CSpriteSheetAnimation.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETANIMATION_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETANIMATION_H ? */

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
 *  Particle system renderer "gucef_sprite_sheet": the billboard renderer with a texture animation. The billboard
 *  renderer of OgreNext plays the sprite sheet once per particle life from the last cell to the first and takes no
 *  influence on the frame. This renderer chooses the frame of every particle from the age of the particle with the
 *  parameters of a texture animation, as the texture animator affector of the 1.x line does.
 *
 *  All parameters of the billboard renderer apply (stacks, slices, billboard_type, ...). The grid has stacks * slices
 *  cells, numbered row by row from the top left.
 *
 *  Parameters:
 *  - texcoord_start: the first cell of the animation (default 0)
 *  - texcoord_count: the number of cells of the animation, 0 for all cells from the first one on (default 0)
 *  - duration: the seconds that one pass over the cells takes, 0 for the life of the particle, below 0 to play no
 *    animation and keep the cell of the start phase (default 0)
 *  - random_offset: whether every particle starts at a random cell of the animation (default false)
 *  - cycles: the passes over the cells per life with the duration 0 (default 1)
 *  - start_phase <low high>: the range of the start of the particles, in passes over the cells (default 0 0)
 *  - random_row: whether every particle picks a row of the sheet; the first cell and the count are within the row
 *    (default false)
 *  - frame_curve <t low high>...: the position in the cells, 0 to 1, over the age; a particle has a curve between the
 *    low and the high one (default: the age)
 *
 *  Without parameters the cells play forward once over the life of the particle.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP COgreNextSpriteSheetRenderer : public Ogre::v1::BillboardParticleRenderer
{
    public:

    static const Ogre::String TypeName;     /**< "gucef_sprite_sheet" */

    /** The memory manager is the one that the factory holds: it outlives the renderer */
    COgreNextSpriteSheetRenderer( Ogre::IdType id, Ogre::ObjectMemoryManager* memoryManager, Ogre::SceneManager* sceneManager );

    virtual ~COgreNextSpriteSheetRenderer() GUCEF_VIRTUAL_OVERRIDE;

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void _updateRenderQueue( Ogre::RenderQueue* queue                           ,
                                     Ogre::Camera* camera                               ,
                                     const Ogre::Camera* lodCamera                      ,
                                     Ogre::list< Ogre::Particle* >::type& currentParticles ,
                                     bool cullIndividually                              ,
                                     Ogre::RenderableArray& outRenderables              ) GUCEF_VIRTUAL_OVERRIDE;

    void SetTexcoordStart( Ogre::uint32 start );

    Ogre::uint32 GetTexcoordStart( void ) const;

    void SetTexcoordCount( Ogre::uint32 count );

    Ogre::uint32 GetTexcoordCount( void ) const;

    void SetDuration( float duration );

    float GetDuration( void ) const;

    void SetRandomOffset( bool randomOffset );

    bool GetRandomOffset( void ) const;

    /** The texture animation with all of its settings */
    CSpriteSheetAnimation& GetAnimation( void );
    const CSpriteSheetAnimation& GetAnimation( void ) const;

    /**
     *  The cell of a particle.
     *  @param timeToLive the remaining life of the particle in seconds
     *  @param totalTimeToLive the life of the particle in seconds
     *  @param phase the start phase of the particle as a fraction of one pass over the cells, from 0 to below 1
     *  @param cellCount the number of cells of the grid
     *  @param start the first cell of the animation
     *  @param count the number of cells of the animation, 0 for all from the first one on
     *  @param duration the seconds of one pass over the cells, 0 for the life of the particle, below 0 for none
     */
    static Ogre::uint32 ComputeFrame( float timeToLive, float totalTimeToLive, float phase, Ogre::uint32 cellCount, Ogre::uint32 start, Ogre::uint32 count, float duration );

    /** The cells that the particles got in the last render queue update, in the order of the particle list */
    const GUCEF::vector< Ogre::uint32 >& GetFrames( void ) const;

    private:

    COgreNextSpriteSheetRenderer( const COgreNextSpriteSheetRenderer& src );              /**< not implemented */
    COgreNextSpriteSheetRenderer& operator=( const COgreNextSpriteSheetRenderer& src );   /**< not implemented */

    /** The random value of a particle from 0 to below 1, new when the particle was born again since the last update */
    float GetRandomOf( const Ogre::Particle* particle );

    private:

    CSpriteSheetAnimation m_animation;
    GUCEF::map< const Ogre::Particle*, float > m_lastTimeToLive;
    GUCEF::map< const Ogre::Particle*, float > m_randomValues;
    GUCEF::vector< Ogre::uint32 > m_frames;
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

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERER_H ? */
