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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTSPRITESHEETPARAMETERS_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTSPRITESHEETPARAMETERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stdlib.h>
#include <ctype.h>

#include "OgreStringConverter.h"
#include "OgreStringInterface.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#include "OgrePlugin_GucefParticleFX_CTParameter.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H ? */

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
 *  The script parameters of a CSpriteSheetAnimation, for the affectors and renderers 'T' that have one behind
 *  GetAnimation().
 */
template< class T >
class CTSpriteSheetParameters
{
    public:

    static void AddTo( Ogre::ParamDictionary& dictionary )
    {
        static CTParameter< T > start( GetStart, SetStart );
        static CTParameter< T > count( GetCount, SetCount );
        static CTParameter< T > duration( GetDuration, SetDuration );
        static CTParameter< T > randomOffset( GetRandomOffset, SetRandomOffset );
        static CTParameter< T > cycles( GetCycles, SetCycles );
        static CTParameter< T > startPhase( GetStartPhase, SetStartPhase );
        static CTParameter< T > randomRow( GetRandomRow, SetRandomRow );
        static CTParameter< T > frameCurve( GetFrameCurve, SetFrameCurve );
        dictionary.addParameter( Ogre::ParameterDef( "texcoord_start", "The first cell of the animation", Ogre::PT_INT ), &start );
        dictionary.addParameter( Ogre::ParameterDef( "texcoord_count", "The number of cells of the animation, 0 for all from the first one on", Ogre::PT_INT ), &count );
        dictionary.addParameter( Ogre::ParameterDef( "duration", "The seconds of one pass over the cells, 0 for the life of the particle, below 0 for no animation", Ogre::PT_REAL ), &duration );
        dictionary.addParameter( Ogre::ParameterDef( "random_offset", "Whether every particle starts at a random cell of the animation", Ogre::PT_BOOL ), &randomOffset );
        dictionary.addParameter( Ogre::ParameterDef( "cycles", "The passes over the cells per life with the duration 0", Ogre::PT_REAL ), &cycles );
        dictionary.addParameter( Ogre::ParameterDef( "start_phase", "The lowest and the highest start of a particle, in passes over the cells", Ogre::PT_STRING ), &startPhase );
        dictionary.addParameter( Ogre::ParameterDef( "random_row", "Whether every particle picks a row of the sheet", Ogre::PT_BOOL ), &randomRow );
        dictionary.addParameter( Ogre::ParameterDef( "frame_curve", "Groups of the age and the lowest and the highest position in the cells, 0 to 1", Ogre::PT_STRING ), &frameCurve );
    }

    private:

    static unsigned int ParseCount( const Ogre::String& v ) { const int value = Ogre::StringConverter::parseInt( v, 0 ); return value > 0 ? (unsigned int) value : 0; }

    static Ogre::String GetStart( const T& t ) { return Ogre::StringConverter::toString( t.GetAnimation().GetStart() ); }
    static void SetStart( T& t, const Ogre::String& v ) { t.GetAnimation().SetStart( ParseCount( v ) ); }
    static Ogre::String GetCount( const T& t ) { return Ogre::StringConverter::toString( t.GetAnimation().GetCount() ); }
    static void SetCount( T& t, const Ogre::String& v ) { t.GetAnimation().SetCount( ParseCount( v ) ); }
    static Ogre::String GetDuration( const T& t ) { return Ogre::StringConverter::toString( t.GetAnimation().GetDuration() ); }
    static void SetDuration( T& t, const Ogre::String& v ) { t.GetAnimation().SetDuration( Ogre::StringConverter::parseReal( v, 0.0f ) ); }
    static Ogre::String GetRandomOffset( const T& t ) { return Ogre::StringConverter::toString( 0.0f == t.GetAnimation().GetStartPhaseLow() && 1.0f == t.GetAnimation().GetStartPhaseHigh() ); }
    static void SetRandomOffset( T& t, const Ogre::String& v ) { t.GetAnimation().SetStartPhase( 0.0f, Ogre::StringConverter::parseBool( v, false ) ? 1.0f : 0.0f ); }
    static Ogre::String GetCycles( const T& t ) { return Ogre::StringConverter::toString( t.GetAnimation().GetCycles() ); }
    static void SetCycles( T& t, const Ogre::String& v ) { t.GetAnimation().SetCycles( Ogre::StringConverter::parseReal( v, 1.0f ) ); }
    static Ogre::String GetStartPhase( const T& t ) { return Ogre::StringConverter::toString( t.GetAnimation().GetStartPhaseLow() ) + " " + Ogre::StringConverter::toString( t.GetAnimation().GetStartPhaseHigh() ); }
    static void SetStartPhase( T& t, const Ogre::String& v )
    {
        const char* cursor = v.c_str();
        char* end = GUCEF_NULL;
        const float low = strtof( cursor, &end );
        if ( end != cursor )
        {
            cursor = end;
            float high = strtof( cursor, &end );
            if ( end == cursor )
                high = low;
            t.GetAnimation().SetStartPhase( low, high );
        }
    }
    static Ogre::String GetRandomRow( const T& t ) { return Ogre::StringConverter::toString( t.GetAnimation().GetRandomRow() ); }
    static void SetRandomRow( T& t, const Ogre::String& v ) { t.GetAnimation().SetRandomRow( Ogre::StringConverter::parseBool( v, false ) ); }
    static Ogre::String GetFrameCurve( const T& t ) { return t.GetAnimation().GetFrameCurve(); }
    static void SetFrameCurve( T& t, const Ogre::String& v ) { t.GetAnimation().SetFrameCurve( v ); }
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

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTSPRITESHEETPARAMETERS_H ? */
