/*
 *  inputdriverDIRECTINPUT8: GUCEF input driver for DirectInput 8 and XInput devices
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#include "gucefINPUT_CGamepadMappingDatabase.h"
#define GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H ? */

#include "inputdriverDIRECTINPUT8_CDI8JoystickConverter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {
namespace DI8 {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CDI8JoystickConverter::Apply( const Int32* axes, const UInt32* povs, const UInt8* buttons, CRawJoystickReporter& reporter )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<AxisCount && a<reporter.GetAxisCount(); ++a )
        reporter.SetAxis( a, CRawJoystickReporter::NormaliseAxis( axes[ a ], AxisMinimum, AxisMaximum ) );
    for ( UInt32 p=0; p<PovCount && p<reporter.GetHatCount(); ++p )
    {
        // a centred POV reports 0xFFFF in its low word (some drivers 0xFFFFFFFF)
        const UInt32 value = povs[ p ];
        const Int32 angle = 0xFFFF == ( value & 0xFFFF ) ? -1 : (Int32) value;
        reporter.SetHat( p, CRawJoystickReporter::HatMaskFromAngle( angle ) );
    }
    for ( UInt32 b=0; b<ButtonCount && b<reporter.GetButtonCount(); ++b )
        reporter.SetButton( b, 0 != ( buttons[ b ] & 0x80 ) );
}

/*-------------------------------------------------------------------------*/

bool
CDI8JoystickConverter::IsXInputDevicePath( const CString& devicePath )
{GUCEF_TRACE;

    return devicePath.Uppercase().HasSubstr( "IG_" ) >= 0;
}

/*-------------------------------------------------------------------------*/

UInt16
CDI8JoystickConverter::GetVendorId( UInt32 productGuidData1 )
{GUCEF_TRACE;

    return (UInt16) ( productGuidData1 & 0xFFFF );
}

/*-------------------------------------------------------------------------*/

UInt16
CDI8JoystickConverter::GetProductId( UInt32 productGuidData1 )
{GUCEF_TRACE;

    return (UInt16) ( ( productGuidData1 >> 16 ) & 0xFFFF );
}

/*-------------------------------------------------------------------------*/

CString
CDI8JoystickConverter::BuildMappingGuid( UInt32 productGuidData1, const CString& name )
{GUCEF_TRACE;

    // DirectInput does not tell the bus; the mapping data of USB pads uses bus 3
    return CGamepadMappingDatabase::BuildGuid( 0x0003, GetVendorId( productGuidData1 ), GetProductId( productGuidData1 ), 0, name );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DI8 */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
