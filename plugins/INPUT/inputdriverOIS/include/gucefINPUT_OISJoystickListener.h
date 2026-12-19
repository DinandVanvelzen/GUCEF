/*
 *  inputdriverOIS: GUCEF plugin module proving an input driver backend
 *  Copyright (C) 2002 - 2008.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

#ifndef GUCEF_INPUT_OISJOYSTICKLISTENER_H
#define GUCEF_INPUT_OISJOYSTICKLISTENER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef OIS_Joystick_H
#include "OISJoyStick.h"
#define OIS_Joystick_H
#endif /* OIS_Joystick_H ? */

#ifndef GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#include "inputdriverpluginstructs.h"           /* plugin API structures */
#define GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#endif /* GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H ? */

#ifndef GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#include "gucefINPUT_CGamepadMappingDatabase.h"
#define GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H ? */

#ifndef GUCEF_INPUT_CRAWJOYSTICKREPORTER_H
#include "gucefINPUT_CRawJoystickReporter.h"
#define GUCEF_INPUT_CRAWJOYSTICKREPORTER_H
#endif /* GUCEF_INPUT_CRAWJOYSTICKREPORTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The listener of one OIS joystick. The joystick is a gamepad when the mapping database has a mapping with its name
 *  (OIS gives no vendor or product id), else a raw joystick: buttons by number, axes normalised to -1..1 followed by
 *  the x and y of each slider, POV hats as hats.
 */
class GUCEF_INPUT_PLUGIN_PRIVATE_CPP CJoyStickListener : public OIS::JoyStickListener
{
    public:

    CJoyStickListener( const TInputCallbacks& callbacks              ,
                       OIS::JoyStick& joystick                       ,
                       const CGamepadMappingDatabase* mappingDatabase );

    virtual ~CJoyStickListener();

    /** Announces the joystick and reports what it holds */
    void Attach( void );

    /** Releases what the joystick holds and announces that it is gone */
    void Detach( void );

    virtual bool buttonPressed( const OIS::JoyStickEvent& arg, int button );
    virtual bool buttonReleased( const OIS::JoyStickEvent& arg, int button );
    virtual bool axisMoved( const OIS::JoyStickEvent& arg, int axis );
    virtual bool sliderMoved( const OIS::JoyStickEvent& arg, int id );
    virtual bool povMoved( const OIS::JoyStickEvent& arg, int id );

    /** The direction mask of the reporter (1 up, 2 right, 4 down, 8 left) of an OIS POV direction */
    static UInt32 HatMaskFromPovDirection( int direction );

    private:

    CJoyStickListener( void );
    CJoyStickListener( const CJoyStickListener& src );
    CJoyStickListener& operator=( const CJoyStickListener& src );

    void ReadState( const OIS::JoyStickState& state );

    TInputCallbacks m_callbacks;
    UInt32 m_axisCount;
    UInt32 m_sliderCount;
    CRawJoystickReporter m_reporter;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_OISJOYSTICKLISTENER_H ? */
