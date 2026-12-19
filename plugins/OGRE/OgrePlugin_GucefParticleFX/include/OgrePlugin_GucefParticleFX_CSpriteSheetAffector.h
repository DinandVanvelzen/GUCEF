/*
 *  OgrePlugin_GucefParticleFX: Ogre plugin with the particle affectors of GUCEF: curves over the age, drag and vortex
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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETAFFECTOR_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETAFFECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreParticleAffector.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H
#include "OgrePlugin_GucefParticleFX_ogreline.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H ? */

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
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Affector "GucefSpriteSheet": the texture animation of a particle system of Ogre 1.x with what the affector
 *  TextureAnimator of ParticleFX leaves out: passes per life of every particle, a frame curve over the age, a range of
 *  start frames, a random row, and one cell per particle in a part of the sheet. The renderer has the size of the
 *  sheet (texture_sheet_size of the billboard renderer, sub_uv of the mesh renderer); the affector repeats it.
 *
 *  Parameters:
 *  - sheet <rows columns>: the size of the sprite sheet
 *  - texcoord_start, texcoord_count, duration, random_offset: as those of TextureAnimator
 *  - cycles <passes>: the passes over the cells per life with the duration 0 (default 1)
 *  - start_phase <low high>: the range of the start of the particles, in passes over the cells
 *  - random_row <bool>: every particle picks a row of the sheet
 *  - frame_curve <t low high>...: the position in the cells, 0 to 1, over the age
 *
 *  A particle of Ogre 1.x numbers its cell with 8 bits: the cells from 256 on are not reached.
 */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP CSpriteSheetAffector : public Ogre::ParticleAffector
{
    public:

    explicit CSpriteSheetAffector( Ogre::ParticleSystem* system );

    virtual void _initParticle( Ogre::Particle* particle ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _affectParticles( Ogre::ParticleSystem* system, Ogre::Real timeElapsed ) GUCEF_VIRTUAL_OVERRIDE;

    CSpriteSheetAnimation& GetAnimation( void );
    const CSpriteSheetAnimation& GetAnimation( void ) const;

    void SetSheetSize( unsigned int rows, unsigned int columns );
    unsigned int GetRows( void ) const;
    unsigned int GetColumns( void ) const;

    private:

    void Apply( Ogre::Particle* particle ) const;

    private:

    CSpriteSheetAnimation m_animation;
    unsigned int m_rows;
    unsigned int m_columns;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETAFFECTOR_H ? */
