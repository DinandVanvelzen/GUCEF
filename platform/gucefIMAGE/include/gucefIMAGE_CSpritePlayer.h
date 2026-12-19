/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#ifndef GUCEF_IMAGE_CSPRITEPLAYER_H
#define GUCEF_IMAGE_CSPRITEPLAYER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CSPRITEANIMATION_H
#include "gucefIMAGE_CSpriteAnimation.h"
#define GUCEF_IMAGE_CSPRITEANIMATION_H
#endif /* GUCEF_IMAGE_CSPRITEANIMATION_H ? */

#ifndef GUCEF_IMAGE_CSPRITESHEET_H
#include "gucefIMAGE_CSpriteSheet.h"
#define GUCEF_IMAGE_CSPRITESHEET_H
#endif /* GUCEF_IMAGE_CSPRITESHEET_H ? */

#ifndef GUCEF_IMAGE_MACROS_H
#include "gucefIMAGE_macros.h"
#define GUCEF_IMAGE_MACROS_H
#endif /* GUCEF_IMAGE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Plays a CSpriteAnimation: time goes in with Step(), the frame that shows and the events that were passed come out, and
 *  GetPicture() says where that frame is on a sheet of any size. It has no clock and draws nothing. Step() takes no memory.
 *
 *  An event is passed when its frame starts to show: the first frame does so with the first Step() after a Restart(), and playing back and
 *  forth a frame shows on the way back as well. A step reports an event once, however often it was passed, so that a
 *  step of minutes does not give a flood of them.
 */
class GUCEF_IMAGE_EXPORT_CPP CSpritePlayer
{
    public:

    enum EMode
    {
        MODE_ONCE = 0   ,   /**< to the last frame, which stays */
        MODE_LOOP       ,   /**< the first frame follows the last one */
        MODE_PINGPONG       /**< to the last frame and back to the first one, over and over; neither of these shows twice in a row */
    };

    CSpritePlayer( void );

    ~CSpritePlayer();

    /** Plays the animation from its start, in the mode it is made for (IsLooping()); it has to outlive the player or be taken away with NULL. The direction stays when the animation has it */
    void SetAnimation( const CSpriteAnimation* animation );

    const CSpriteAnimation* GetAnimation( void ) const;

    /** The frame that shows stays */
    void SetMode( EMode mode );

    EMode GetMode( void ) const;

    /** Back to the start of the first frame */
    void Restart( void );

    /** Goes to the start of a frame without passing events; false for a frame that is not there */
    bool SetFrame( UInt32 frame );

    /** False, and nothing changes, for a direction that is not there */
    bool SetDirection( UInt32 direction );

    /** The direction nearest to an angle, see CSpriteAnimation::GetDirectionForAngle() */
    void SetAngle( Float32 degrees );

    /** Lets time pass; true when another frame shows */
    bool Step( UInt32 deltaInMs );

    UInt32 GetFrame( void ) const;

    UInt32 GetDirection( void ) const;

    /** Whether the last frame of MODE_ONCE has been shown for its time */
    bool IsFinished( void ) const;

    /** The events the last Step() passed, in the order they were passed */
    UInt32 GetPassedEventCount( void ) const;

    /** NULL for an index that is not there. Good until the animation or its events change */
    const CSpriteAnimation::SEvent* GetPassedEvent( UInt32 index ) const;

    /** The frame that shows, on a sheet of this animation; NULL when the sheet does not have it */
    const CSpriteSheet::SFrame* GetPicture( const CSpriteSheet& sheet ) const;

    private:

    CSpritePlayer( const CSpritePlayer& src );
    CSpritePlayer& operator=( const CSpritePlayer& src );

    /** The frames of one round: MODE_PINGPONG has those of the way back too */
    UInt32 GetRoundLength( void ) const;
    UInt32 GetFrameOfRound( UInt32 index ) const;
    UInt32 GetRoundDurationInMs( void ) const;
    void PassEventsOf( UInt32 frame );

    private:

    const CSpriteAnimation* m_animation;
    EMode m_mode;
    UInt32 m_index;                 /**< in the frames of a round */
    UInt32 m_timeInFrame;
    UInt32 m_direction;
    bool m_atStart;                 /**< the events of the first frame are still to be passed */
    bool m_finished;
    GUCEF::vector< UInt32 > m_passed;       /**< indexes of events; it has the room for all of them */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CSPRITEPLAYER_H ? */
