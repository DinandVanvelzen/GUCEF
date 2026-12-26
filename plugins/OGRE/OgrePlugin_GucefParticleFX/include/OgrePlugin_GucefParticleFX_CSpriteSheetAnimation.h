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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETANIMATION_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETANIMATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#include "OgrePrerequisites.h"
#include "OgreString.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H
#include "OgrePlugin_GucefParticleFX_ogreline.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H ? */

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
 *  Chooses the cell of a sprite sheet for a particle. The cells of the sheet are numbered row by row from the top left;
 *  an animation runs over 'count' cells from the cell 'start' on, or over the cells of a row that every particle picks
 *  at random. The position of a particle in the animation is
 *
 *      start phase + passes over the cells since the birth
 *
 *  with the cells repeating after every pass. The passes come from the seconds of a pass ('duration' above 0), or from
 *  the age: the value of the frame curve (0 to 1 over the cells; the age without a curve) times the cycles per life.
 */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP CSpriteSheetAnimation
{
    public:

    CSpriteSheetAnimation( void );

    void SetStart( unsigned int start );
    unsigned int GetStart( void ) const;

    /** The number of cells of the animation, 0 for all from the first one on */
    void SetCount( unsigned int count );
    unsigned int GetCount( void ) const;

    /** The seconds of one pass over the cells, 0 to animate over the life, below 0 to keep the cell of the start phase */
    void SetDuration( float duration );
    float GetDuration( void ) const;

    /** The passes over the cells per life with the duration 0 */
    void SetCycles( float cycles );
    float GetCycles( void ) const;

    /** The range of the start phase, in passes over the cells: every particle picks a phase in it */
    void SetStartPhase( float low, float high );
    float GetStartPhaseLow( void ) const;
    float GetStartPhaseHigh( void ) const;

    /** Every particle picks a row of the sheet; the first cell of the animation and the number of cells count within the row */
    void SetRandomRow( bool randomRow );
    bool GetRandomRow( void ) const;

    /** The keys "t low high" of the frame over the age, 0 to 1 over the cells: a particle has a curve between the low and the high one. An empty text removes them. */
    bool SetFrameCurve( const Ogre::String& keys );
    Ogre::String GetFrameCurve( void ) const;

    /** Whether the cell of a particle depends on the random values */
    bool IsRandom( void ) const;

    /**
     *  The cell of a particle.
     *  @param age the part of the life that passed, 0 to 1
     *  @param life the life of the particle in seconds
     *  @param phaseRandom picks the start phase in its range, 0 to 1
     *  @param rowRandom picks the row, 0 to 1
     *  @param curveRandom picks the curve between the low and the high one, 0 to 1
     *  @param rows the rows of the sheet
     *  @param columns the columns of the sheet
     */
    unsigned int GetCell( float age, float life, float phaseRandom, float rowRandom, float curveRandom, unsigned int rows, unsigned int columns ) const;

    private:

    unsigned int m_start;
    unsigned int m_count;
    float m_duration;
    float m_cycles;
    float m_startPhaseLow;
    float m_startPhaseHigh;
    bool m_randomRow;
    GUCEF::vector< float > m_frameCurve;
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

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETANIMATION_H ? */
