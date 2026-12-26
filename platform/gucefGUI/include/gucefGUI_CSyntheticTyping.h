/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CSYNTHETICTYPING_H
#define GUCEF_GUI_CSYNTHETICTYPING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Plans deterministic timed UTF-8 text typing samples without depending on CGUIContext.
 */
class GUCEF_GUI_PUBLIC_CPP CSyntheticTyping
{
    public:

    // GUCEF_STRUCT_JUSTIFIED: Simple timed sample value record akin to std::pair
    struct STypingSample
    {
        CString text;
        UInt32 timeMs;

        STypingSample( void ) : text(), timeMs( 0 ) {}
        STypingSample( const CString& s, UInt32 t ) : text( s ), timeMs( t ) {}

        bool operator==( const STypingSample& other ) const
        {
            return text == other.text && timeMs == other.timeMs;
        }

        bool operator!=( const STypingSample& other ) const
        {
            return !( *this == other );
        }
    };
    typedef struct STypingSample TTypingSample;
    typedef GUCEF::vector< STypingSample > TTypingSampleVector;

    CSyntheticTyping( void );

    virtual ~CSyntheticTyping();

    /** Sets typing rate in characters per second at 1x speed (default 18.0) */
    void SetCharsPerSecond( Float32 charsPerSecond );

    Float32 GetCharsPerSecond( void ) const;

    /** Sets relative per-character timing jitter in [0, 0.5] (default 0.2) */
    void SetJitterFraction( Float32 jitterFraction );

    Float32 GetJitterFraction( void ) const;

    /** Plans timed typing samples for text with deterministic seeded jitter */
    void PlanTyping( const CString& text             ,
                     UInt32 seed                     ,
                     Float32 speedMultiplier         ,
                     bool skipPresentation           ,
                     bool replaceExisting            ,
                     TTypingSampleVector& samplesOut ) const;

    /** Starts a stateful typing sequence */
    void Begin( const CString& text     ,
                UInt32 seed             ,
                Float32 speedMultiplier ,
                bool skipPresentation   ,
                bool replaceExisting    );

    /**
     *  Advances the active sequence by deltaMs, dynamically scaling against
     *  currentSpeedMultiplier. Appends any due text chunk into textOut and returns
     *  true when text was emitted.
     */
    bool Advance( UInt32 deltaMs                 ,
                  Float32 currentSpeedMultiplier ,
                  bool skipPresentation          ,
                  CString& textOut               );

    bool IsActive( void ) const;

    bool ShouldReplaceExisting( void ) const;

    void Cancel( void );

    const TTypingSampleVector& GetPlannedSamples( void ) const;

    private:

    Float32 m_charsPerSecond;
    Float32 m_jitterFraction;
    TTypingSampleVector m_samples;
    UInt32 m_nextSampleIndex;
    Float32 m_plannedSpeed;
    Float64 m_elapsedMs;
    bool m_replaceExisting;
    bool m_active;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CSYNTHETICTYPING_H ? */
